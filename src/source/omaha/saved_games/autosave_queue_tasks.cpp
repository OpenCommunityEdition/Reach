/* ---------- headers */

#include "omaha\saved_games\autosave_queue_tasks.h"

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf_compress.h"
#include "omaha\saved_games\autosave_queue.h"
#include "omaha\saved_games\saved_game_files.h"
#include "omaha\shell\shell_xenon.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\autosave_queue_tasks.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void autosave_queue_sort_items_by_file_modification_date(
    s_autosave_queue_item * begin,
    s_autosave_queue_item * end)
{
    assert_tag_debug_untracked_jul_11_2011(27, end >= begin);
    unsigned int item_count = end - begin;
    if (item_count > 1)
    {
        qsort_elements(begin, item_count, sizeof(s_autosave_queue_item), item_compare_sort_by_file_modification_date, NULL);
    }
}

void autosave_queue_sort_items_by_metadata_display_name(
    s_autosave_queue_item * begin,
    s_autosave_queue_item * end)
{
    assert_tag_debug_untracked_jul_11_2011(42, end >= begin);
    unsigned int item_count = end - begin;
    if (item_count > 1)
    {
        qsort_elements(begin, item_count, sizeof(s_autosave_queue_item), item_compare_sort_by_metadata_display_name, NULL);
    }
}

bool c_autosave_queue_enumerate_async::submit(
    c_autosave_queue_enumerate_async * task,
    c_synchronized_int32 * cancel,
    c_async_task<e_async_completion> * out_task)
{
    bool success = false;
    if (shell_has_utility_drive())
    {
        success = async_function_submit(async_function_make(task, cancel), 0, 12, out_task);
    }
    return success;
}

c_autosave_queue_enumerate_async::c_autosave_queue_enumerate_async(
    e_content_item_type content_type,
    s_autosave_queue_item * out_items,
    unsigned int maximum_item_count,
    unsigned int * out_item_count) :
    m_out_items(out_items),
    m_maximum_item_count(maximum_item_count),
    m_out_item_count(out_item_count),
    m_state(_state_start_finding_files)
{
    assert_tag_debug_untracked_jul_11_2011(84, m_out_items);
    assert_tag_debug_untracked_jul_11_2011(85, m_out_item_count);
    char const * extension = saved_game_files_get_extension_for_type(content_type, true);
    file_reference_create_from_path(&m_directory, autosave_queue_get_directory_path(), true);
    m_search_spec.print("*.%s", extension ? extension : "*");
}

// async.h numbers the completions the other way around from their use here: the value 0 (named
// _async_completion_done) runs the task again, and the value 1 (named _async_completion_retry) ends it.
e_async_completion c_autosave_queue_enumerate_async::operator()(c_synchronized_int32 * cancel)
{
    e_async_completion result = _async_completion_done;
    switch (m_state)
    {
        case _state_start_finding_files:
            result = start_finding_files(cancel);
            break;
        case _state_find_next_file:
            result = find_next_file(cancel);
            break;
        case _state_read_metadata:
            result = read_metadata(cancel);
            break;
        case _state_finish_finding_files:
            result = finish_finding_files(cancel);
            break;
    }
    return result;
}

/* ---------- private code */

e_async_completion c_autosave_queue_enumerate_async::start_finding_files(c_synchronized_int32 * cancel)
{
    e_async_completion result = _async_completion_done;
    if (!is_canceled(cancel))
    {
        find_files_start_with_search_spec(&m_find_file_data, 0, &m_directory, m_search_spec.get_string());
        *m_out_item_count = 0;
        switch_state(_state_find_next_file);
    }
    else
    {
        result = _async_completion_retry;
    }
    return result;
}

void c_autosave_queue_enumerate_async::switch_state(e_state state)
{
    m_state = state;
}

e_async_completion c_autosave_queue_enumerate_async::find_next_file(c_synchronized_int32 * cancel)
{
    if (!is_canceled(cancel) &&
        VALID_INDEX(*m_out_item_count, m_maximum_item_count) &&
        find_files_next(&m_find_file_data, &m_current_file, &m_current_file_modification_date))
    {
        m_load_metadata_task.reset();
        switch_state(_state_read_metadata);
    }
    else
    {
        switch_state(_state_finish_finding_files);
    }
    return _async_completion_done;
}

e_async_completion c_autosave_queue_enumerate_async::read_metadata(c_synchronized_int32 * cancel)
{
    e_async_pending_bool read_result = m_load_metadata_task(&m_current_file, &m_current_metadata, cancel);
    if (read_result == _async_pending_bool_true)
    {
        s_autosave_queue_item * queue_item = &m_out_items[*m_out_item_count];
        (*m_out_item_count)++;

        s_static_string<256> file_path;
        file_reference_get_path(&m_current_file, file_path.get_buffer(), 256);
        file_reference_create_from_path(&queue_item->file, file_path.get_string(), false);
        queue_item->modification_date = m_current_file_modification_date;
        queue_item->file_size = 0;
        file_get_size(&m_current_file, &queue_item->file_size);
        queue_item->metadata = m_current_metadata;
        switch_state(_state_find_next_file);
    }
    else if (read_result == _async_pending_bool_false)
    {
        if (!is_canceled(cancel))
        {
            s_static_string<256> file_path;
            generate_event(
                _event_warning,
                "autosave_queue_enumerate_async:read_metadata: failed to read metadata for \"%s\"; deleting",
                file_reference_get_path(&m_current_file, file_path.get_buffer(), 256));
            file_delete(&m_current_file);
        }
        switch_state(_state_find_next_file);
    }
    return _async_completion_done;
}

e_async_completion c_autosave_queue_enumerate_async::finish_finding_files(c_synchronized_int32 * cancel)
{
    find_files_end(&m_find_file_data);
    return _async_completion_retry;
}

bool item_compare_sort_by_file_modification_date(
    void const * element0,
    void const * element1,
    void const * data)
{
    s_autosave_queue_item const * item0 = static_cast<s_autosave_queue_item const *>(element0);
    s_autosave_queue_item const * item1 = static_cast<s_autosave_queue_item const *>(element1);
    return file_compare_last_modification_dates(&item0->modification_date, &item1->modification_date) <= 0;
}

bool item_compare_sort_by_metadata_display_name(
    void const * element0,
    void const * element1,
    void const * data)
{
    s_autosave_queue_item const * item0 = static_cast<s_autosave_queue_item const *>(element0);
    s_autosave_queue_item const * item1 = static_cast<s_autosave_queue_item const *>(element1);
    return ustrncmp(
        reinterpret_cast<wchar_t const *>(&item0->metadata.m_data[k_content_item_metadata_display_name_offset]),
        reinterpret_cast<wchar_t const *>(&item1->metadata.m_data[k_content_item_metadata_display_name_offset]),
        k_content_item_metadata_display_name_length) > 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

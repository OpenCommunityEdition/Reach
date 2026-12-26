/* ---------- headers */

#include "omaha\interface\content\user_interface_transfer_enumerator.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "foundation\baselib\algorithms\binary_search.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\networking\online\files\online_file_transfer_manager.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\tag_files\files_windows.h"

/* ---------- constants */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\content\\user_interface_transfer_enumerator.cpp"

/* ---------- prototypes */

void sort_transfers_by_importance(c_online_file_transfer * first, c_online_file_transfer * last);
void sort_transfer_ptrs_by_key(c_online_file_transfer const ** first, c_online_file_transfer const ** last);
bool compare_transfer_ptrs_sort_by_key(void const * a, void const * b, void const * context);
c_online_file_transfer const * const * find_transfer_ptr_by_content_item_platform_handle(c_online_file_transfer const * const * first, c_online_file_transfer const * const * last, s_content_item_platform_handle const * content_item_platform_handle);
long compare_transfer_ptr_search_by_content_item_platform_handle(void const * key, void const * element, void const * context);
c_online_file_transfer const * const * find_transfer_ptr_by_online_file_metadata(c_online_file_transfer const * const * first, c_online_file_transfer const * const * last, s_online_file_metadata const * online_file_metadata);
long compare_transfer_ptr_search_by_online_file_metadata(void const * key, void const * element, void const * context);
c_online_file_transfer const * const * find_transfer_ptr_by_filename(c_online_file_transfer const * const * first, c_online_file_transfer const * const * last, char const * filename);
long compare_transfer_ptr_search_by_filename(void const * key, void const * element, void const * context);

bool compare_transfers_sort_by_importance(void const * a, void const * b, void const * context);

/* ---------- public code */

c_key::c_key(c_online_file_transfer const * transfer)
{
    if (transfer->is_upload())
    {
        if (transfer->is_upload_source_file())
        {
            m_type = _type_filename;
            transfer->get_upload_source_filename(&m_filename);
        }
        else if (transfer->is_upload_source_content_item())
        {
            m_type = _type_container_name;
            transfer->get_upload_source_content_item_container_name(&m_container_name);
        }
    }
    else if (transfer->is_download())
    {
        m_type = _type_file_id;
        m_file_id = transfer->get_download_file_id();
    }
}

c_key::c_key(char const * filename)
{
    assert_tag_debug_untracked_jul_11_2011(69, filename);
    m_type = _type_filename;
    m_filename.set(filename);
}

c_key::c_key(s_content_item_platform_handle const * content_item_platform_handle)
{
    m_type = _type_container_name;
    XCONTENT_DATA const * content_data = content_item_platform_handle->content_data.get_const();
    m_container_name.set_bounded(content_data->szFileName, XCONTENT_MAX_FILENAME_LENGTH);
}

c_key::c_key(s_online_file_metadata const * online_file_metadata)
{
    m_type = _type_file_id;
    m_file_id = online_file_metadata->general.unique_id;
}

long c_key::compare(c_key const & other) const
{
    long result = m_type - other.m_type;
    if (result == 0)
    {
        switch (m_type)
        {
        case _type_filename:
            result = csstrnicmp(m_filename.get_string(), other.m_filename.get_string(), sizeof(m_filename));
            break;
        case _type_container_name:
            result = strncmp(m_container_name.get_string(), other.m_container_name.get_string(), sizeof(m_container_name));
            break;
        case _type_file_id:
            if (m_file_id < other.m_file_id)
                result = -1;
            else if (m_file_id == other.m_file_id)
                result = 0;
            else
                result = 1;
            break;
        }
    }
    return result;
}

bool c_ui_transfer_enumerator::update(void)
{
    c_online_file_transfer_tracker * tracker = online_file_transfer_tracker_get();
    unsigned int tracker_token = tracker ? tracker->get_token() : 0;
    c_online_file_transfer const * current_transfer = online_file_transfer_manager_get_transfer();
    bool result = false;
    if (tracker_token != m_tracker_token)
    {
        m_tracker_token = tracker_token;
        ++m_current_token;
    }

    if (!m_enumerate_task.is_valid())
    {
        if (m_enumerated_token != m_current_token && (!tracker || !tracker->is_busy()))
        {
            c_controller_interface * controller = VALID_CONTROLLER(m_controller_index) ? controller_get(m_controller_index) : NULL;
            if (controller && controller->is_signed_in_to_live())
            {
                s_file_reference directory_reference;
                c_static_string<256> user_directory;
                m_enumerating_token = m_current_token;
                m_enumerating_transfers.clear();
                online_file_transfer_get_records_directory_reference(&directory_reference);
                user_directory.print("%016I64X", controller->get_player_xuid());
                file_reference_add_directory(&directory_reference, user_directory.get_string());
                m_enumerate_async.reset(&directory_reference);
                if (!c_enumerate_async::submit(&m_enumerate_async, &m_enumerating_transfers, &m_cancel, &m_enumerate_task))
                    generate_event(_event_error, "ui:transfer_enumerator: failed to submit enumerate task");
            }
        }
    }
    else if (m_enumerate_task.is_busy())
    {
        if (m_enumerating_token != m_current_token)
            m_cancel.set(1);
    }
    else if (m_enumerate_task.is_complete() && !m_cancel.peek())
    {
        m_enumerated_token = m_enumerating_token;
        m_transfers = m_enumerating_transfers;
        sort_transfers_by_importance(m_transfers.begin(), m_transfers.end());
        m_transfer_pointers.clear();
        for (c_online_file_transfer * transfer = m_transfers.begin(); transfer != m_transfers.end(); ++transfer)
            m_transfer_pointers.push_back(&*transfer);
        sort_transfer_ptrs_by_key(m_transfer_pointers.begin(), m_transfer_pointers.end());
        m_enumerate_task.reset();
        result = true;
    }

    for (c_online_file_transfer * transfer = m_transfers.begin(); transfer != m_transfers.end(); ++transfer)
    {
        if (current_transfer && current_transfer->is_valid() && current_transfer->get_id() == transfer->get_id())
            *transfer = *current_transfer;
        else
            transfer->set_status_pending();
    }
    return result;
}

bool c_ui_transfer_enumerator::c_enumerate_async::submit(c_enumerate_async * other, t_transfers * out_transfers, c_synchronized_int32 * cancel, c_async_task<e_async_completion> * out_task)
{
    assert_tag_debug_untracked_jul_11_2011(171, other);
    assert_tag_debug_untracked_jul_11_2011(172, out_transfers);
    assert_tag_debug_untracked_jul_11_2011(173, out_task);
    if (cancel)
        cancel->set(0);

    typedef s_async_indirect_function2<c_enumerate_async, t_transfers *, c_synchronized_int32 *> t_indirect_function;
    typedef c_async_function2<e_async_completion, t_indirect_function, t_transfers *, c_synchronized_int32 *> t_function;
    typedef t_function t_make_function(c_enumerate_async *, t_transfers *, c_synchronized_int32 *);
    return async_function_submit(static_cast<t_make_function *>(&async_function_make<c_enumerate_async, t_transfers *, c_synchronized_int32 *>)(other, out_transfers, cancel),
        k_transfer_select_async_priority, k_transfer_tracker_async_category, out_task);
}

void c_ui_transfer_enumerator::c_enumerate_async::reset(s_file_reference const * directory_reference)
{
    assert_tag_debug_untracked_jul_11_2011(185, directory_reference);
    find_files_start(&m_find_file_data, 1, directory_reference);
}

e_async_completion c_ui_transfer_enumerator::c_enumerate_async::operator()(t_transfers * out_transfers, c_synchronized_int32 * cancel)
{
    assert_tag_debug_untracked_jul_11_2011(194, out_transfers);
    bool done = true;
    s_file_reference file;
    if ((!cancel || !cancel->peek()) && find_files_next(&m_find_file_data, &file, NULL))
    {
        unsigned long error_code = 0;
        if (file_open(&file, _permission_read_bit, &error_code))
        {
            c_online_file_transfer transfer;
            if (file_read(&file, sizeof(transfer), true, &transfer) && transfer.is_valid() && !out_transfers->full())
                out_transfers->push_back(transfer);
            file_close(&file);
        }
        done = false;
    }
    if (done)
        find_files_end(&m_find_file_data);
    return done ? _async_completion_retry : _async_completion_done;
}

c_ui_transfer_enumerator::c_ui_transfer_enumerator(void) :
    m_controller_index(k_no_controller),
    m_tracker_token(0),
    m_current_token(0),
    m_enumerating_token(0),
    m_enumerated_token(0)
{
}

c_ui_transfer_enumerator::c_ui_transfer_enumerator(c_ui_transfer_enumerator const & other) :
    m_controller_index(other.m_controller_index),
    m_tracker_token(other.m_tracker_token),
    m_current_token(other.m_current_token),
    m_enumerating_token(other.m_enumerating_token),
    m_enumerated_token(other.m_enumerated_token),
    m_transfers(other.m_transfers),
    m_transfer_pointers(other.m_transfer_pointers)
{
}

c_ui_transfer_enumerator::~c_ui_transfer_enumerator(void)
{
    if (m_enumerate_task.is_busy())
    {
        m_cancel.set(1);
        m_enumerate_task.set_priority(k_transfer_commit_async_priority);
        m_enumerate_task.yield_until_done();
    }
}

void c_ui_transfer_enumerator::set_controller_index(e_controller_index controller_index)
{
    if (controller_index != m_controller_index)
    {
        m_controller_index = controller_index;
        ++m_current_token;
    }
}

/* ---------- private code */

void sort_transfers_by_importance(c_online_file_transfer * first, c_online_file_transfer * last)
{
    assert_tag_debug_untracked_jul_11_2011(419, first <= last);
    unsigned int count = last - first;
    if (count > 1)
        qsort_elements(first, count, sizeof(*first), compare_transfers_sort_by_importance, NULL);
}

bool compare_transfers_sort_by_importance(void const * a, void const * b, void const * context)
{
    c_online_file_transfer const * transfer_a = static_cast<c_online_file_transfer const *>(a);
    c_online_file_transfer const * transfer_b = static_cast<c_online_file_transfer const *>(b);
    return !(*transfer_a < *transfer_b);
}

void sort_transfer_ptrs_by_key(c_online_file_transfer const ** first, c_online_file_transfer const ** last)
{
    assert_tag_debug_untracked_jul_11_2011(490, first <= last);
    unsigned int count = last - first;
    if (count > 1)
        qsort_elements(first, count, sizeof(*first), compare_transfer_ptrs_sort_by_key, NULL);
}

bool compare_transfer_ptrs_sort_by_key(void const * a, void const * b, void const * context)
{
    c_online_file_transfer const * const * first = static_cast<c_online_file_transfer const * const *>(a);
    c_online_file_transfer const * const * second = static_cast<c_online_file_transfer const * const *>(b);
    c_key first_key(*first);
    c_key second_key(*second);
    return first_key.compare(second_key) > 0;
}

c_online_file_transfer const * c_ui_transfer_enumerator::get_by_content_item_platform_handle(s_content_item_platform_handle const * content_item_platform_handle) const
{
    assert_tag_debug_untracked_jul_11_2011(383, content_item_platform_handle);
    c_online_file_transfer const * const * result = find_transfer_ptr_by_content_item_platform_handle(m_transfer_pointers.begin(), m_transfer_pointers.end(), content_item_platform_handle);
    return result != m_transfer_pointers.end() ? *result : NULL;
}

c_online_file_transfer const * const * find_transfer_ptr_by_content_item_platform_handle(c_online_file_transfer const * const * first, c_online_file_transfer const * const * last, s_content_item_platform_handle const * content_item_platform_handle)
{
    assert_tag_debug_untracked_jul_11_2011(505, first <= last);
    long index = binary_search_elements(content_item_platform_handle, first, last - first, sizeof(*first), compare_transfer_ptr_search_by_content_item_platform_handle, NULL);
    return index != NONE ? first + index : last;
}

long compare_transfer_ptr_search_by_content_item_platform_handle(void const * key, void const * element, void const * context)
{
    s_content_item_platform_handle const * content_item_platform_handle = static_cast<s_content_item_platform_handle const *>(key);
    c_online_file_transfer const * const * transfer = static_cast<c_online_file_transfer const * const *>(element);
    c_key left_key(content_item_platform_handle);
    c_key right_key(*transfer);
    return left_key.compare(right_key);
}

c_online_file_transfer const * c_ui_transfer_enumerator::get_by_online_file_metadata(s_online_file_metadata const * online_file_metadata) const
{
    assert_tag_debug_untracked_jul_11_2011(394, online_file_metadata);
    c_online_file_transfer const * const * result = find_transfer_ptr_by_online_file_metadata(m_transfer_pointers.begin(), m_transfer_pointers.end(), online_file_metadata);
    return result != m_transfer_pointers.end() ? *result : NULL;
}

c_online_file_transfer const * const * find_transfer_ptr_by_online_file_metadata(c_online_file_transfer const * const * first, c_online_file_transfer const * const * last, s_online_file_metadata const * online_file_metadata)
{
    assert_tag_debug_untracked_jul_11_2011(518, first <= last);
    long index = binary_search_elements(online_file_metadata, first, last - first, sizeof(*first), compare_transfer_ptr_search_by_online_file_metadata, NULL);
    return index != NONE ? first + index : last;
}

long compare_transfer_ptr_search_by_online_file_metadata(void const * key, void const * element, void const * context)
{
    s_online_file_metadata const * metadata = static_cast<s_online_file_metadata const *>(key);
    c_online_file_transfer const * const * transfer = static_cast<c_online_file_transfer const * const *>(element);
    c_key left_key(metadata);
    c_key right_key(*transfer);
    return left_key.compare(right_key);
}

c_online_file_transfer const * c_ui_transfer_enumerator::get_by_filename(char const * filename) const
{
    assert_tag_debug_untracked_jul_11_2011(372, filename);
    c_online_file_transfer const * const * result = find_transfer_ptr_by_filename(m_transfer_pointers.begin(), m_transfer_pointers.end(), filename);
    return result != m_transfer_pointers.end() ? *result : NULL;
}

c_online_file_transfer const * const * find_transfer_ptr_by_filename(c_online_file_transfer const * const * first, c_online_file_transfer const * const * last, char const * filename)
{
    assert_tag_debug_untracked_jul_11_2011(531, first <= last);
    long index = binary_search_elements(filename, first, last - first, sizeof(*first), compare_transfer_ptr_search_by_filename, NULL);
    return index != NONE ? first + index : last;
}

long compare_transfer_ptr_search_by_filename(void const * key, void const * element, void const * context)
{
    char const * filename = static_cast<char const *>(key);
    c_online_file_transfer const * const * transfer = static_cast<c_online_file_transfer const * const *>(element);
    c_key left_key(filename);
    c_key right_key(*transfer);
    return left_key.compare(right_key);
}

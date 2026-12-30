/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include "omaha\saved_games\content\content.h"

#include <xtl.h>
#include <string.h>

#include "baselib\synchronized_value_windows.h"
#include "baselib\system_time_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\runtime_state.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_callbacks.h"
#include "omaha\saved_games\content\content_container_names.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\saved_games\content\content_overlapped_tasks.h"
#include "omaha\saved_games\saved_game_files.h"
#include "omaha\saved_games\storage_device.h"
#include "omaha\saved_games\storage_device_manager.h"
#include "omaha\tag_files\files.h"
#include "omaha\text\unicode.h"
#include "omaha\saved_games\content\content_internal.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\content\\content.cpp"


#define generate_event_direct(level, ...) \
    do { \
        static volatile long x_event_category_index = -1; \
        s_event_properties properties = { (level), 0, x_event_category_index }; \
        if (event_query(&properties)) \
        { \
            long event_id = event_process(&properties, __VA_ARGS__); \
            if (properties.category_index == -1) \
            { \
                event_store_category(event_id, &x_event_category_index); \
            } \
        } \
    } while (0)

/* ---------- definitions */

extern bool string_is_absolute_path(char const * path);
extern void wchar_string_to_utf8_string(wchar_t const * source, utf8 * destination, long max_chars, long * out_length);

/* ---------- prototypes */

void content_tracker_delete_item(long item_index);
long content_tracker_find_open_item(s_content_item_platform_handle const * const platform_handle);
e_async_completion content_open_items_task_async_work_callback(void * context);
e_open_item_tracker_result content_tracker_consider_open_attempt(e_controller_index controller_index, s_content_item_platform_handle const * platform_handle, s_opened_content_item * out_opened_item);
void content_tracker_handle_open_completion(e_controller_index controller_index, s_content_item_platform_handle const * platform_handle, s_opened_content_item const * opened_item);
e_async_completion content_open_cross_title_items_task_async_work_callback(void * context);
e_async_completion content_flush_items_task_async_work_callback(void * context);
e_async_completion content_close_items_task_async_work_callback(void * context);
e_open_item_tracker_result content_tracker_consider_close_attempt(s_content_item_platform_handle const * platform_handle);
void content_tracker_handle_close_completion(s_content_item_platform_handle const * const platform_handle);
void content_tracker_handle_close_completion_by_index(long item_index);
e_async_completion content_create_item_task_async_work_callback(void * context);
void content_build_container_full_path_from_xcontent(s_static_string<256> * const out_full_path, _XCONTENT_DATA const * const content_data, bool append_trailing_backslash);
void content_build_directory(s_opened_content_item const * const opened_content_item, s_static_string<256> * out_directory_path);
void content_async_task_support_set_overlapped_complete(s_async_task_support * async_task_support, bool succeeded);
void content_initialize_mini_metadata_for_creation(s_content_item_mini_metadata * const mini_metadata);

/* ---------- globals */

static c_content_globals_container content_globals;
static s_content_globals_non_threadsafe content_globals_non_threadsafe;

/* ---------- public code */

c_content_globals_accessor::c_content_globals_accessor(void)
{
    critical_section_enter_internal(g_omaha_critical_sections[_critical_section_user_content], _critical_section_recursive_0);
}

c_content_globals_accessor::~c_content_globals_accessor(void)
{
    critical_section_leave_internal(g_omaha_critical_sections[_critical_section_user_content], _critical_section_recursive_0);
}

s_content_globals const * c_content_globals_accessor::operator->(void) const
{
    return &content_globals.m_globals;
}

s_content_globals * c_content_globals_accessor::operator->(void)
{
    return &content_globals.m_globals;
}

void content_initialize(void)
{
    c_content_globals_accessor globals;
    globals->tracked_open_content_items = data_new(
        "tracked open content items",
        k_tracked_open_content_item_maximum_count,
        sizeof(s_tracked_open_content_item),
        0,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        411,
        g_runtime_state_allocation);
    globals->open_items_high_water_mark = 0;
    data_make_valid(globals->tracked_open_content_items);
    globals->currently_closing_content_item_index = NONE;
}

void content_dispose(void)
{
    c_content_globals_accessor globals;
    data_dispose(globals->tracked_open_content_items, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 425);
}

void content_update(void)
{
    c_content_globals_accessor globals;
    data_verify(globals->tracked_open_content_items);
    if (globals->currently_closing_content_item_index != NONE)
    {
        s_tracked_open_content_item * closing_item = static_cast<s_tracked_open_content_item *>(
            datum_try_and_get(globals->tracked_open_content_items, globals->currently_closing_content_item_index));
        assert_tag_debug_untracked_jul_11_2011(443, closing_item);
        assert_tag_debug_untracked_jul_11_2011(
            447,
            closing_item->flags.test(_close_active) && closing_item->pending_auto_closure_count>0);
        if (globals->close_task.is_complete())
        {
            closing_item->flags.set(_close_active, false);
            if (globals->close_task.is_complete_and_succeeded())
            {
                closing_item->pending_auto_closure_count--;
                globals->currently_closing_content_item_index = NONE;
                assert_tag_debug_untracked_jul_11_2011(460, closing_item->pending_auto_closure_count >= 0);
            }
            else
            {
                generate_event(
                    _event_warning,
                    "content: automatic close failed on item %s",
                    content_item_platform_handle_to_string(
                        *globals->close_task.m_close_items_data.get()->m_input_array).get_string());
                content_tracker_delete_item(globals->currently_closing_content_item_index);
                assert_tag_debug_untracked_jul_11_2011(476, globals->currently_closing_content_item_index==NONE);
                generate_event(
                    _event_warning,
                    "content: automatic close failed on item '%s' and the content controller state is not promising, forgetting about it forever",
                    content_item_platform_handle_to_string(
                        *globals->close_task.m_close_items_data.get()->m_input_array).get_string());
            }
            assert_tag_debug_untracked_jul_11_2011(487, globals->currently_closing_content_item_index==NONE);
        }
    }

    if (globals->currently_closing_content_item_index == NONE)
    {
        long item_index_to_close = NONE;
        c_data_iterator<s_tracked_open_content_item> iterator;
        iterator.begin(globals->tracked_open_content_items);
        while (iterator.next())
        {
            s_tracked_open_content_item * tracked_open_content_item = iterator.get_datum();
            assert_tag_debug_untracked_jul_11_2011(503, !tracked_open_content_item->flags.test(_close_active));
            if (tracked_open_content_item->pending_auto_closure_count > 0)
            {
                item_index_to_close = iterator.get_index();
                break;
            }
        }

        if (item_index_to_close != NONE)
        {
            s_tracked_open_content_item * item_to_close = static_cast<s_tracked_open_content_item *>(
                datum_try_and_get(globals->tracked_open_content_items, item_index_to_close));
            globals->close_task.initialize(&item_to_close->platform_handle, 1);
            item_to_close->flags.set(_close_active, true);
            if (content_submit_task(item_to_close->controller_index, &globals->close_task))
            {
                globals->currently_closing_content_item_index = item_index_to_close;
            }
            else
            {
                item_to_close->flags.set(_close_active, false);
                generate_event(
                    _event_warning,
                    "content: automatic close failed to submit on item %s",
                    content_item_platform_handle_to_string(
                        *globals->close_task.m_close_items_data.get()->m_input_array).get_string());
                content_tracker_delete_item(item_index_to_close);
                generate_event(
                    _event_warning,
                    "content: automatic close failed to submit item %s, but we're allegedly ready, forgetting about it forever",
                    content_item_platform_handle_to_string(
                        *globals->close_task.m_close_items_data.get()->m_input_array).get_string());
            }
        }
    }

    {
        c_data_iterator<s_tracked_open_content_item> item_iterator;
        item_iterator.begin(globals->tracked_open_content_items);
        while (item_iterator.next())
        {
            s_tracked_open_content_item * tracked_open_content_item = item_iterator.get_datum();
            if (tracked_open_content_item->flags.test(_close_active))
            {
            }
            else if (tracked_open_content_item->refcount >= 0)
            {
                assert_tag_debug_untracked_jul_11_2011(
                    567,
                    tracked_open_content_item->pending_auto_closure_count <= (tracked_open_content_item->refcount+1));
            }
        }
    }
}

e_content_controller_state content_get_controller_state(e_controller_index controller_index)
{
    c_storage_device_accessor storage_device(controller_index);
    e_content_controller_state state = _content_controller_state_none;
    if (storage_device->is_valid())
    {
        state = _content_controller_state_ready;
    }
    else if (storage_device->is_being_selected())
    {
        state = _content_controller_state_no_storage_device;
    }
    return state;
}

bool content_submit_task(e_controller_index controller_index, c_content_task * const task)
{
    bool success = false;
    content_task_pre_submit(task, controller_index);
    switch (content_task_get_type(task))
    {
    case _content_task_enumerate:
        {
            c_content_enumerate_items_task * enumerate_items_task = static_cast<c_content_enumerate_items_task *>(task);
            s_content_enumerate_items_private_data * task_private_data = enumerate_items_task->m_enumerate_items_data.get();
            c_content_enumerate_overlapped_task * overlapped_task = &task_private_data->m_overlapped_task;
            c_storage_device_accessor storage_device(controller_index);
            overlapped_task->initialize(
                controller_index,
                &content_globals_non_threadsafe.enumeration_callback,
                enumerate_items_task,
                storage_device->get_device_id(),
                task_private_data->m_origin_mask,
                task_private_data->m_item_type_mask,
                reinterpret_cast<s_content_enumeration_result *>(task_private_data->m_buffer),
                task_private_data->m_buffer_size / sizeof(s_content_enumeration_result),
                NULL,
                k_content_origin_none);
            success = overlapped_task_start_internal(overlapped_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 620);
            content_task_set_overlapped_handle(enumerate_items_task, overlapped_task);
        }
        break;
    case _content_task_enumerate_cross_title:
        {
            c_content_enumerate_cross_title_items_task * enumerate_task = static_cast<c_content_enumerate_cross_title_items_task *>(task);
            s_content_enumerate_cross_title_items_private_data * private_data = enumerate_task->m_enumerate_cross_title_items_data.get();
            c_content_enumerate_cross_title_overlapped_task * overlapped_task = &private_data->m_overlapped_task;
            overlapped_task->initialize(
                controller_index,
                &content_globals_non_threadsafe.cross_title_enumeration_callback,
                enumerate_task,
                0,
                private_data->m_origin_mask,
                reinterpret_cast<s_content_cross_title_enumeration_result *>(private_data->m_buffer),
                private_data->m_buffer_size / sizeof(s_content_cross_title_enumeration_result),
                NULL,
                k_content_origin_none);
            success = overlapped_task_start_internal(overlapped_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 643);
            content_task_set_overlapped_handle(enumerate_task, overlapped_task);
        }
        break;
    case _content_task_open:
        {
            c_content_open_items_task * open_task = static_cast<c_content_open_items_task *>(task);
            s_content_open_items_private_data * private_data = open_task->m_open_items_data.get();
            private_data->m_input_processing_index = 0;
            private_data->m_async_task_support.m_state = _async_task_state_consider_tracker;
            success = content_task_async_task_add(task, content_open_items_task_async_work_callback);
        }
        break;
    case _content_task_open_cross_title:
        {
            c_content_open_cross_title_items_task * open_task = static_cast<c_content_open_cross_title_items_task *>(task);
            s_content_open_cross_title_items_private_data * private_data = open_task->m_open_cross_title_items_data.get();
            private_data->m_input_processing_index = 0;
            private_data->m_async_task_support.m_state = _async_task_state_consider_tracker;
            success = content_task_async_task_add(task, content_open_cross_title_items_task_async_work_callback);
        }
        break;
    case _content_task_flush:
        {
            c_content_flush_items_task * flush_task = static_cast<c_content_flush_items_task *>(task);
            s_content_flush_items_private_data * task_private_data = flush_task->m_flush_items_data.get();
            task_private_data->m_input_processing_index = 0;
            task_private_data->m_async_task_support.m_state = 0;
            success = content_task_async_task_add(task, content_flush_items_task_async_work_callback);
        }
        break;
    case _content_task_close:
        {
            c_content_close_items_task * close_task = static_cast<c_content_close_items_task *>(task);
            s_content_close_items_private_data * task_private_data = close_task->m_close_items_data.get();
            task_private_data->m_input_processing_index = 0;
            task_private_data->m_async_task_support.m_state = _async_task_state_consider_tracker;
            for (long input_index = 0; input_index < task_private_data->m_input_array_count; input_index++)
            {
                if (content_tracker_find_open_item(&task_private_data->m_input_array[input_index]) == NONE)
                {
                    generate_event_direct(
                        _event_warning,
                        "content: close submitted for item that we don't believe is open. (%s)",
                        content_item_platform_handle_to_string(task_private_data->m_input_array[input_index]).get_string());
                }
            }
            success = content_task_async_task_add(task, content_close_items_task_async_work_callback);
        }
        break;
    case _content_task_create:
        {
            c_content_create_item_task * create_task = static_cast<c_content_create_item_task *>(task);
            s_content_create_item_private_data * private_data = create_task->m_create_item_data.get();
            private_data->m_async_task_support.m_state = _create_task_state_submit_open;
            success = content_task_async_task_add(task, content_create_item_task_async_work_callback);
        }
        break;
    case _content_task_delete:
        {
            c_content_delete_item_task * delete_task = static_cast<c_content_delete_item_task *>(task);
            s_content_delete_item_private_data * private_data = delete_task->m_delete_item_data.get();
            c_content_single_item_overlapped_task * overlapped_task = &private_data->m_overlapped_task;
            overlapped_task->initialize(
                controller_index,
                &content_globals_non_threadsafe.deletion_callback,
                delete_task);
            overlapped_task->initialize_delete(private_data->m_platform_handle.content_data.get_const());
            success = overlapped_task_start_internal(overlapped_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 729);
            content_task_set_overlapped_handle(delete_task, overlapped_task);
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(735, "unreachable");
        break;
    }
    content_task_post_submit(task, success);
    return success;
}

bool content_continue_enumerating_items(e_controller_index controller_index, c_content_enumerate_items_task * const task)
{
    bool success = false;
    s_content_enumerate_items_private_data * task_private_data = task->m_enumerate_items_data.get();
    c_content_enumerate_overlapped_task * overlapped_task = &task_private_data->m_overlapped_task;
    c_storage_device_accessor storage_device(controller_index);
    content_task_per_use_initialize(task);
    overlapped_task->initialize(
        controller_index,
        &content_globals_non_threadsafe.enumeration_callback,
        task,
        storage_device->get_device_id(),
        task_private_data->m_origin_mask,
        task_private_data->m_item_type_mask,
        reinterpret_cast<s_content_enumeration_result *>(task_private_data->m_buffer),
        task_private_data->m_buffer_size / sizeof(s_content_enumeration_result),
        task_private_data->m_overlapped_task.m_enumeration_handle,
        task_private_data->m_overlapped_task.m_content_origin);
    success = overlapped_task_start_internal(overlapped_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 766);
    content_task_set_overlapped_handle(task, overlapped_task);
    content_task_post_submit(task, success);
    return success;
}

bool content_continue_enumerating_items(e_controller_index controller_index, c_content_enumerate_cross_title_items_task * const task)
{
    bool success = false;
    s_content_enumerate_cross_title_items_private_data * task_private_data = task->m_enumerate_cross_title_items_data.get();
    c_content_enumerate_cross_title_overlapped_task * overlapped_task = &task_private_data->m_overlapped_task;
    content_task_per_use_initialize(task);
    overlapped_task->initialize(
        controller_index,
        &content_globals_non_threadsafe.cross_title_enumeration_callback,
        task,
        0,
        task_private_data->m_origin_mask,
        reinterpret_cast<s_content_cross_title_enumeration_result *>(task_private_data->m_buffer),
        task_private_data->m_buffer_size / sizeof(s_content_cross_title_enumeration_result),
        task_private_data->m_overlapped_task.m_enumeration_handle,
        task_private_data->m_overlapped_task.m_content_origin);
    success = overlapped_task_start_internal(overlapped_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 796);
    content_task_set_overlapped_handle(task, overlapped_task);
    content_task_post_submit(task, success);
    return success;
}

bool content_close_item(s_content_item_platform_handle const * const platform_handle)
{
    c_content_globals_accessor globals;
    bool success = false;
    long open_item_index = content_tracker_find_open_item(platform_handle);
    if (open_item_index != NONE)
    {
        s_tracked_open_content_item * tracked_open_content_item = static_cast<s_tracked_open_content_item *>(
            datum_try_and_get(globals->tracked_open_content_items, open_item_index));
        assert_tag_debug_untracked_jul_11_2011(816, tracked_open_content_item);
        assert_tag_debug_untracked_jul_11_2011(818, VALID_CONTROLLER(tracked_open_content_item->controller_index));
        tracked_open_content_item->pending_auto_closure_count++;
        if (tracked_open_content_item->flags.test(_close_active))
        {
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(
                834,
                tracked_open_content_item->pending_auto_closure_count <= (tracked_open_content_item->refcount+1));
        }
        success = true;
    }
    return success;
}

bool content_item_is_open(s_content_item_platform_handle const * platform_handle)
{
    long item_index = content_tracker_find_open_item(platform_handle);
    return item_index != NONE;
}

bool content_item_is_still_valid(s_content_item_platform_handle const * platform_handle)
{
    assert_tag_debug_untracked_jul_11_2011(854, platform_handle);
    XDEVICE_DATA device_data;
    return XContentGetDeviceData(platform_handle->content_data.get_const()->DeviceID, &device_data) == ERROR_SUCCESS;
}

long content_get_open_item_count(void)
{
    c_content_globals_accessor globals;
    return globals->tracked_open_content_items->actual_count;
}

void content_log_open_items(void)
{
    c_content_globals_accessor globals;
    c_data_iterator<s_tracked_open_content_item> iterator;
    iterator.begin(globals->tracked_open_content_items);
    while (iterator.next())
    {
        s_tracked_open_content_item * tracked_open_content_item = iterator.get_datum();
        generate_event(
            _event_message,
            "content:log_open_items: (%s)",
            content_item_platform_handle_to_string(tracked_open_content_item->platform_handle).get_string());
    }
}

void content_build_directory_reference(
    s_opened_content_item const * const opened_content_item,
    s_file_reference * out_file_reference)
{
    s_static_string<256> directory_path;
    content_build_directory(opened_content_item, &directory_path);
    file_reference_create_from_path(out_file_reference, directory_path, true);
}

void content_build_filename(
    s_content_item_platform_handle const * platform_handle,
    s_static_string<256> const * const filename_within_container,
    s_static_string<256> * out_filename)
{
    assert_tag_debug_untracked_jul_11_2011(902, platform_handle);
    assert_tag_debug_untracked_jul_11_2011(903, filename_within_container);
    assert_tag_debug_untracked_jul_11_2011(904, out_filename);
    content_build_container_full_path_from_xcontent(out_filename, platform_handle->content_data.get_const(), true);
    out_filename->append(*filename_within_container);
}

void content_build_file_reference(
    s_opened_content_item const * const opened_content_item,
    s_static_string<256> const * const filename_within_container,
    s_file_reference * out_file_reference)
{
    assert_tag_debug_untracked_jul_11_2011(917, out_file_reference);
    s_static_string<256> file_path;
    content_build_directory(opened_content_item, &file_path);
    file_path.append(*filename_within_container);
    file_reference_create_from_path(out_file_reference, file_path, false);
}

s_content_item_platform_handle::s_content_item_platform_handle(void)
{
    memset(content_data.get(), 0, sizeof(_XCONTENT_DATA));
}

bool s_content_item_platform_handle::is_valid(void) const
{
    unsigned long content_type = content_data.get_const()->dwContentType;
    bool valid_type =
        content_type == XCONTENTTYPE_SAVEDGAME ||
        content_type == XCONTENTTYPE_MARKETPLACE ||
        content_type == XCONTENTTYPE_PUBLISHER ||
        content_type == 0x7000;
    return valid_type && strlen(content_data.get_const()->szFileName) != 0;
}

void s_content_item_platform_handle::get_title(c_static_wchar_string<128> * const out_title) const
{
    out_title->print(content_data.get_const()->szDisplayName);
}

bool s_content_item_platform_handle::operator==(s_content_item_platform_handle const & other) const
{
    _XCONTENT_DATA const * this_content_data = content_data.get_const();
    _XCONTENT_DATA const * other_content_data = other.content_data.get_const();
    return this_content_data->DeviceID == other_content_data->DeviceID &&
        this_content_data->dwContentType == other_content_data->dwContentType &&
        strncmp(this_content_data->szFileName, other_content_data->szFileName, XCONTENT_MAX_FILENAME_LENGTH) == 0;
}

c_static_string<256> content_item_platform_handle_to_string(s_content_item_platform_handle const & platform_handle)
{
    c_static_string<256> result;
    if (platform_handle.is_valid())
    {
        _XCONTENT_DATA const * data = platform_handle.content_data.get_const();
        c_static_string<128> display_name;
        wchar_string_to_utf8_string(data->szDisplayName, reinterpret_cast<utf8 *>(display_name.get_buffer()), 128, NULL);
        result.print("%X:%s (\"%s\")", data->DeviceID, data->szFileName, display_name.get_string());
    }
    else
    {
        result.set("<invalid>");
    }
    return result;
}

bool c_content_task::in_progress(void) const
{
    return content_task_in_progress(this);
}

bool c_content_task::is_complete(void) const
{
    return content_task_is_complete(this);
}

bool c_content_task::is_complete_and_succeeded(void) const
{
    return content_task_is_complete_and_succeeded(this);
}

bool c_content_task::is_complete_and_failed(void) const
{
    return content_task_is_complete_and_failed(this);
}

void c_content_task::block_until_complete(void)
{
    content_task_block_until_complete(this);
}

e_controller_index c_content_task::get_controller_index(void) const
{
    return content_task_get_controller_index(this);
}

c_content_enumerate_items_task::c_content_enumerate_items_task(void) :
    c_content_task(),
    m_enumerate_items_data()
{
    if (m_enumerate_items_data.alive())
    {
        m_enumerate_items_data.destruct();
    }
    m_enumerate_items_data.construct();
}

c_content_enumerate_items_task::~c_content_enumerate_items_task(void)
{
    if (m_enumerate_items_data.alive())
    {
        m_enumerate_items_data.destruct();
    }
}

void c_content_enumerate_items_task::initialize(
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
    c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types,
    unsigned char * const buffer,
    long buffer_size)
{
    content_task_initialize(this, _content_task_enumerate);
    if (m_enumerate_items_data.alive())
    {
        m_enumerate_items_data.destruct();
    }
    m_enumerate_items_data.construct();
    m_enumerate_items_data.get()->m_origin_mask = origins;
    m_enumerate_items_data.get()->m_item_type_mask = types;
    m_enumerate_items_data.get()->m_buffer = buffer;
    m_enumerate_items_data.get()->m_buffer_size = buffer_size;
}

void c_content_enumerate_items_task::dispose(void)
{
    if (m_enumerate_items_data.get()->m_overlapped_task.m_enumeration_handle != NULL &&
        m_enumerate_items_data.get()->m_overlapped_task.m_enumeration_handle != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_enumerate_items_data.get()->m_overlapped_task.m_enumeration_handle);
        m_enumerate_items_data.get()->m_overlapped_task.m_enumeration_handle = NULL;
    }
}

c_content_enumerate_items_task::s_results const * c_content_enumerate_items_task::get_results(void) const
{
    return &m_enumerate_items_data.get_const()->m_results;
}

void c_enumeration_callback::complete(bool succeeded, void * const user_data)
{
    c_content_enumerate_items_task * task = static_cast<c_content_enumerate_items_task *>(user_data);
    s_content_enumerate_items_private_data * task_private_data = task->m_enumerate_items_data.get();
    assert_tag_debug_untracked_jul_11_2011(1092, content_task_get_type(task)==_content_task_enumerate);
    task_private_data->m_results.result_count = task_private_data->m_overlapped_task.m_results_array_valid_length;
    task_private_data->m_results.results = reinterpret_cast<s_enumerated_content_item *>(task_private_data->m_buffer);
    task_private_data->m_results.more_results_available = task_private_data->m_overlapped_task.m_more_items_available;
    content_task_set_complete(task, succeeded);
}

c_content_enumerate_cross_title_items_task::c_content_enumerate_cross_title_items_task(void) :
    c_content_task(),
    m_enumerate_cross_title_items_data()
{
    if (m_enumerate_cross_title_items_data.alive())
    {
        m_enumerate_cross_title_items_data.destruct();
    }
    m_enumerate_cross_title_items_data.construct();
}

c_content_enumerate_cross_title_items_task::~c_content_enumerate_cross_title_items_task(void)
{
    if (m_enumerate_cross_title_items_data.alive())
    {
        m_enumerate_cross_title_items_data.destruct();
    }
}

void c_content_enumerate_cross_title_items_task::initialize(
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
    unsigned char * const buffer,
    long buffer_size)
{
    content_task_initialize(this, _content_task_enumerate_cross_title);
    if (m_enumerate_cross_title_items_data.alive())
    {
        m_enumerate_cross_title_items_data.destruct();
    }
    m_enumerate_cross_title_items_data.construct();
    m_enumerate_cross_title_items_data.get()->m_origin_mask = origins;
    m_enumerate_cross_title_items_data.get()->m_buffer = buffer;
    m_enumerate_cross_title_items_data.get()->m_buffer_size = buffer_size;
}

void c_content_enumerate_cross_title_items_task::dispose(void)
{
    if (m_enumerate_cross_title_items_data.get()->m_overlapped_task.m_enumeration_handle != NULL &&
        m_enumerate_cross_title_items_data.get()->m_overlapped_task.m_enumeration_handle != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_enumerate_cross_title_items_data.get()->m_overlapped_task.m_enumeration_handle);
        m_enumerate_cross_title_items_data.get()->m_overlapped_task.m_enumeration_handle = NULL;
    }
}

c_content_enumerate_cross_title_items_task::s_results const * c_content_enumerate_cross_title_items_task::get_results(void) const
{
    return &m_enumerate_cross_title_items_data.get_const()->m_results;
}

void c_cross_title_enumeration_callback::complete(bool succeeded, void * const user_data)
{
    c_content_enumerate_cross_title_items_task * task = static_cast<c_content_enumerate_cross_title_items_task *>(user_data);
    s_content_enumerate_cross_title_items_private_data * task_private_data = task->m_enumerate_cross_title_items_data.get();
    assert_tag_debug_untracked_jul_11_2011(1162, content_task_get_type(task)==_content_task_enumerate_cross_title);
    task_private_data->m_results.result_count = task_private_data->m_overlapped_task.m_results_array_valid_length;
    task_private_data->m_results.results = reinterpret_cast<s_enumerated_cross_title_content_item *>(task_private_data->m_buffer);
    task_private_data->m_results.more_results_available = task_private_data->m_overlapped_task.m_more_items_available;
    content_task_set_complete(task, succeeded);
}

c_content_open_items_task::c_content_open_items_task(void) :
    c_content_task(),
    m_open_items_data()
{
    if (m_open_items_data.alive())
    {
        m_open_items_data.destruct();
    }
    m_open_items_data.construct();
}

c_content_open_items_task::~c_content_open_items_task(void)
{
    if (m_open_items_data.alive())
    {
        m_open_items_data.destruct();
    }
}

void c_content_open_items_task::initialize(s_input const * inputs, long input_count, unsigned char * const buffer, long buffer_size)
{
    content_task_initialize(this, _content_task_open);
    if (m_open_items_data.alive())
    {
        m_open_items_data.destruct();
    }
    m_open_items_data.construct();
    m_open_items_data.get()->m_input_array = inputs;
    m_open_items_data.get()->m_input_array_count = input_count;
    m_open_items_data.get()->m_output_buffer = buffer;
    m_open_items_data.get()->m_output_buffer_size = buffer_size;
    m_open_items_data.get()->m_results.results = reinterpret_cast<s_opened_content_item const *>(buffer);
    m_open_items_data.get()->m_results.result_count = input_count;
    m_open_items_data.get()->m_create_new = false;
}

c_content_open_items_task::s_results const * c_content_open_items_task::get_results(void) const
{
    return &m_open_items_data.get_const()->m_results;
}

void c_open_callback::complete(bool succeeded, void * const user_data)
{
    c_content_open_items_task * task = static_cast<c_content_open_items_task *>(user_data);
    s_content_open_items_private_data * task_private_data = task->m_open_items_data.get();
    assert_tag_debug_untracked_jul_11_2011(1229, content_task_get_type(task)==_content_task_open);
    content_async_task_support_set_overlapped_complete(&task_private_data->m_async_task_support, succeeded);
}

c_content_open_cross_title_items_task::c_content_open_cross_title_items_task(void) :
    c_content_task(),
    m_open_cross_title_items_data()
{
    if (m_open_cross_title_items_data.alive())
    {
        m_open_cross_title_items_data.destruct();
    }
    m_open_cross_title_items_data.construct();
}

c_content_open_cross_title_items_task::~c_content_open_cross_title_items_task(void)
{
    if (m_open_cross_title_items_data.alive())
    {
        m_open_cross_title_items_data.destruct();
    }
}

void c_content_open_cross_title_items_task::initialize(
    s_content_cross_title_enumeration_result const * inputs,
    long input_count,
    unsigned char * const buffer,
    long buffer_size)
{
    content_task_initialize(this, _content_task_open_cross_title);
    if (m_open_cross_title_items_data.alive())
    {
        m_open_cross_title_items_data.destruct();
    }
    m_open_cross_title_items_data.construct();
    m_open_cross_title_items_data.get()->m_input_array = inputs;
    m_open_cross_title_items_data.get()->m_input_array_count = input_count;
    m_open_cross_title_items_data.get()->m_output_buffer = buffer;
    m_open_cross_title_items_data.get()->m_output_buffer_size = buffer_size;
    m_open_cross_title_items_data.get()->m_results.results = reinterpret_cast<s_opened_content_item const *>(buffer);
    m_open_cross_title_items_data.get()->m_results.result_count = input_count;
}

c_content_open_cross_title_items_task::s_results const * c_content_open_cross_title_items_task::get_results(void) const
{
    return &m_open_cross_title_items_data.get_const()->m_results;
}

void c_open_cross_title_callback::complete(bool succeeded, void * const user_data)
{
    c_content_open_cross_title_items_task * task = static_cast<c_content_open_cross_title_items_task *>(user_data);
    s_content_open_cross_title_items_private_data * task_private_data = task->m_open_cross_title_items_data.get();
    assert_tag_debug_untracked_jul_11_2011(1287, content_task_get_type(task)==_content_task_open_cross_title);
    content_async_task_support_set_overlapped_complete(&task_private_data->m_async_task_support, succeeded);
}

c_content_flush_items_task::c_content_flush_items_task(void) :
    c_content_task(),
    m_flush_items_data()
{
    if (m_flush_items_data.alive())
    {
        m_flush_items_data.destruct();
    }
    m_flush_items_data.construct();
}

c_content_flush_items_task::~c_content_flush_items_task(void)
{
    if (m_flush_items_data.alive())
    {
        m_flush_items_data.destruct();
    }
}

void c_content_flush_items_task::initialize(s_content_item_platform_handle const * platform_handles, long platform_handle_count)
{
    content_task_initialize(this, _content_task_flush);
    if (m_flush_items_data.alive())
    {
        m_flush_items_data.destruct();
    }
    m_flush_items_data.construct();
    m_flush_items_data.get()->m_input_array = platform_handles;
    m_flush_items_data.get()->m_input_array_count = platform_handle_count;
}

void c_flush_callback::complete(bool succeeded, void * const user_data)
{
    c_content_flush_items_task * task = static_cast<c_content_flush_items_task *>(user_data);
    s_content_flush_items_private_data * task_private_data = task->m_flush_items_data.get();
    assert_tag_debug_untracked_jul_11_2011(1334, content_task_get_type(task)==_content_task_flush);
    content_async_task_support_set_overlapped_complete(&task_private_data->m_async_task_support, succeeded);
}

c_content_close_items_task::c_content_close_items_task(void) :
    c_content_task(),
    m_close_items_data()
{
    if (m_close_items_data.alive())
    {
        m_close_items_data.destruct();
    }
    m_close_items_data.construct();
}

c_content_close_items_task::~c_content_close_items_task(void)
{
    if (m_close_items_data.alive())
    {
        m_close_items_data.destruct();
    }
}

void c_content_close_items_task::initialize(s_content_item_platform_handle const * const platform_handles, long platform_handle_count)
{
    content_task_initialize(this, _content_task_close);
    if (m_close_items_data.alive())
    {
        m_close_items_data.destruct();
    }
    m_close_items_data.construct();
    m_close_items_data.get()->m_input_array = platform_handles;
    m_close_items_data.get()->m_input_array_count = platform_handle_count;
}

void c_close_callback::complete(bool succeeded, void * const user_data)
{
    c_content_close_items_task * task = static_cast<c_content_close_items_task *>(user_data);
    s_content_close_items_private_data * task_private_data = task->m_close_items_data.get();
    assert_tag_debug_untracked_jul_11_2011(1382, content_task_get_type(task)==_content_task_close);
    content_async_task_support_set_overlapped_complete(&task_private_data->m_async_task_support, succeeded);
}

c_content_create_item_task::c_content_create_item_task(void) :
    c_content_task(),
    m_create_item_data()
{
    if (m_create_item_data.alive())
    {
        m_create_item_data.destruct();
    }
    m_create_item_data.construct();
}

c_content_create_item_task::~c_content_create_item_task(void)
{
    if (m_create_item_data.alive())
    {
        m_create_item_data.destruct();
    }
}

void c_content_create_item_task::initialize(
    s_content_item_mini_metadata_input const * mini_metadata,
    c_static_wchar_string<128> const * display_name,
    long maximum_size)
{
    content_task_initialize(this, _content_task_create);
    if (m_create_item_data.alive())
    {
        m_create_item_data.destruct();
    }
    m_create_item_data.construct();
    s_content_item_mini_metadata * task_mini_metadata = &m_create_item_data.get()->m_mini_metadata;
    task_mini_metadata->initialize_to_defaults();
    *static_cast<s_content_item_mini_metadata_input *>(task_mini_metadata) = *mini_metadata;
    content_initialize_mini_metadata_for_creation(&m_create_item_data.get()->m_mini_metadata);
    m_create_item_data.get()->m_display_name = *display_name;
    m_create_item_data.get()->m_maximum_size = maximum_size;
}

c_content_create_item_task::s_result const * c_content_create_item_task::get_result(void) const
{
    return &m_create_item_data.get_const()->m_result;
}

c_content_delete_item_task::c_content_delete_item_task(void) :
    c_content_task(),
    m_delete_item_data()
{
    if (m_delete_item_data.alive())
    {
        m_delete_item_data.destruct();
    }
    m_delete_item_data.construct();
}

c_content_delete_item_task::~c_content_delete_item_task(void)
{
    if (m_delete_item_data.alive())
    {
        m_delete_item_data.destruct();
    }
}

void c_content_delete_item_task::initialize(s_content_item_platform_handle const * platform_handle)
{
    content_task_initialize(this, _content_task_delete);
    if (m_delete_item_data.alive())
    {
        m_delete_item_data.destruct();
    }
    m_delete_item_data.construct();
    m_delete_item_data.get()->m_platform_handle = *platform_handle;
}

void c_deletion_callback::complete(bool succeeded, void * const user_data)
{
    c_content_delete_item_task * task = static_cast<c_content_delete_item_task *>(user_data);
    assert_tag_debug_untracked_jul_11_2011(1475, content_task_get_type(task)==_content_task_delete);
    content_task_set_complete(task, succeeded);
}

/* ---------- private code */

void content_tracker_delete_item(long item_index)
{
    c_content_globals_accessor globals;
    if (globals->currently_closing_content_item_index == item_index)
    {
        globals->currently_closing_content_item_index = NONE;
    }
    datum_delete(globals->tracked_open_content_items, item_index);
}

long content_tracker_find_open_item(s_content_item_platform_handle const * const platform_handle)
{
    c_content_globals_accessor globals;
    long found_index = NONE;
    c_data_iterator<s_tracked_open_content_item> iterator;
    iterator.begin(globals->tracked_open_content_items);
    while (iterator.next())
    {
        s_tracked_open_content_item * tracked_open_content_item = iterator.get_datum();
        if (tracked_open_content_item->platform_handle == *platform_handle)
        {
            found_index = iterator.get_index();
            break;
        }
    }
    return found_index;
}

e_open_item_tracker_result content_tracker_consider_open_attempt(
    e_controller_index controller_index,
    s_content_item_platform_handle const * platform_handle,
    s_opened_content_item * out_opened_item)
{
    c_content_globals_accessor globals;
    e_open_item_tracker_result result = _tracker_result_proceed;
    long open_item_index = content_tracker_find_open_item(platform_handle);
    if (open_item_index != NONE)
    {
        s_tracked_open_content_item * item = static_cast<s_tracked_open_content_item *>(
            datum_try_and_get(globals->tracked_open_content_items, open_item_index));
        if (item->refcount >= 0)
        {
            item->refcount++;
            *out_opened_item = item->opened_content_item;
            result = _tracker_result_already_open;
        }
        else
        {
            switch (item->refcount)
            {
            case s_tracked_open_content_item::k_refcount_close_in_progress:
                result = _tracker_result_wait;
                break;
            case s_tracked_open_content_item::k_refcount_open_in_progress:
                result = _tracker_result_wait;
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(1545, "unreachable");
                break;
            }
        }
    }
    else
    {
        long new_item_index = datum_new(globals->tracked_open_content_items);
        if (new_item_index != NONE)
        {
            s_tracked_open_content_item * new_item = static_cast<s_tracked_open_content_item *>(
                datum_try_and_get(globals->tracked_open_content_items, new_item_index));
            new_item->platform_handle = *platform_handle;
            memset(&new_item->opened_content_item, 0, sizeof(s_opened_content_item));
            new_item->controller_index = controller_index;
            new_item->flags.clear();
            new_item->refcount = s_tracked_open_content_item::k_refcount_open_in_progress;
            new_item->pending_auto_closure_count = 0;

            if (globals->tracked_open_content_items->actual_count > globals->open_items_high_water_mark)
            {
                globals->open_items_high_water_mark = globals->tracked_open_content_items->actual_count;
                generate_event(
                    _event_warning,
                    "content:open_items_high_water_mark: New high water mark of open content items is %d (XDS recommends keeping this well below 15, and we don't believe we ever use more than ~5)",
                    globals->open_items_high_water_mark);
            }
        }
        else
        {
            generate_event(
                _event_error,
                "content: Failed to add item to the tracked open items list - more than %d open items?  Non-fatal, but freaking scary.",
                k_tracked_open_content_item_maximum_count);
        }
    }
    return result;
}

void content_tracker_handle_open_completion(
    e_controller_index controller_index,
    s_content_item_platform_handle const * platform_handle,
    s_opened_content_item const * opened_item)
{
    c_content_globals_accessor globals;
    long item_index = content_tracker_find_open_item(platform_handle);
    assert_tag_debug_untracked_jul_11_2011(1598, item_index != NONE);
    if (item_index != NONE)
    {
        s_tracked_open_content_item * item = static_cast<s_tracked_open_content_item *>(
            datum_try_and_get(globals->tracked_open_content_items, item_index));
        if (opened_item->valid())
        {
            assert_tag_debug_untracked_jul_11_2011(1606, item->refcount == s_tracked_open_content_item::k_refcount_open_in_progress);
            assert_tag_debug_untracked_jul_11_2011(1607, item->controller_index == controller_index);
            item->refcount = 0;
            item->opened_content_item = *opened_item;
        }
        else
        {
            content_tracker_delete_item(item_index);
        }
    }
}

e_async_completion content_open_items_task_async_work_callback(void * context)
{
    c_content_task * task = *static_cast<c_content_task **>(context);
    c_content_open_items_task * open_items_task = static_cast<c_content_open_items_task *>(task);
    s_content_open_items_private_data * task_private_data = open_items_task->m_open_items_data.get();
    bool completed = false;
    bool succeeded = false;
    bool can_advance = false;

    assert_tag_debug_untracked_jul_11_2011(1763, content_task_get_type(task) == _content_task_open);

    switch (task_private_data->m_async_task_support.m_state)
    {
    case _async_task_state_consider_tracker:
        {
            s_opened_content_item * out_item = &const_cast<s_opened_content_item *>(task_private_data->m_results.results)[task_private_data->m_input_processing_index];
            e_open_item_tracker_result tracker_result = content_tracker_consider_open_attempt(
                task->get_controller_index(),
                &task_private_data->m_input_array[task_private_data->m_input_processing_index].platform_handle,
                out_item);
            switch (tracker_result)
            {
            case _tracker_result_already_open:
                can_advance = true;
                break;
            case _tracker_result_wait:
                break;
            case _tracker_result_proceed:
                task_private_data->m_async_task_support.m_state = _async_task_state_submit_overlapped;
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(1792, "unreachable");
                break;
            }
        }
        break;
    case _async_task_state_submit_overlapped:
        {
            c_content_single_item_overlapped_task * item_overlapped_task = &task_private_data->m_overlapped_task;
            assert_tag_debug_untracked_jul_11_2011(1803, VALID_INDEX(task_private_data->m_input_processing_index, task_private_data->m_input_array_count));
            item_overlapped_task->initialize(
                task->get_controller_index(),
                &content_globals_non_threadsafe.open_callback,
                open_items_task);
            c_flags<e_content_creation_flag, unsigned char, k_content_creation_flag_count> creation_flags;
            s_content_item_platform_handle const * item_handle = &task_private_data->m_input_array[task_private_data->m_input_processing_index].platform_handle;
            _XCONTENT_DATA const * content_data = item_handle->content_data.get_const();
            if (task_private_data->m_create_new)
            {
                creation_flags.set(_content_create_always_bit, true);
            }
            else
            {
                creation_flags.set(_content_create_open_existing_bit, true);
            }
            if (task_private_data->m_no_profile_transfer)
            {
                creation_flags.set(_content_create_no_profile_transfer_bit, true);
            }
            s_static_string<256> content_container_path;
            content_build_container_full_path_from_xcontent(&content_container_path, content_data, false);
            item_overlapped_task->initialize_create(content_data, creation_flags, 0, &content_container_path);
            task_private_data->m_async_task_support.m_overlapped_complete.set(0);
            succeeded = overlapped_task_start_internal(item_overlapped_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1843);
            if (succeeded)
            {
                task_private_data->m_async_task_support.m_state = _async_task_state_wait_for_overlapped;
            }
            else
            {
                completed = true;
            }
        }
        break;
    case _async_task_state_wait_for_overlapped:
        {
            if (task_private_data->m_async_task_support.m_overlapped_complete.peek())
            {
                s_opened_content_item * out_item = &const_cast<s_opened_content_item *>(task_private_data->m_results.results)[task_private_data->m_input_processing_index];
                c_content_open_items_task::s_input const * input = &task_private_data->m_input_array[task_private_data->m_input_processing_index];
                memset(out_item, 0, sizeof(s_opened_content_item));
                can_advance = true;
                if (task_private_data->m_async_task_support.m_overlapped_succeeded)
                {
                    reinterpret_cast<s_opened_content_item_fields *>(out_item)->flags.set(s_opened_content_item::_opened_content_item_valid_bit, true);
                    reinterpret_cast<s_opened_content_item_fields *>(out_item)->platform_handle = input->platform_handle;
                    reinterpret_cast<s_opened_content_item_fields *>(out_item)->disposition = task_private_data->m_overlapped_task.m_task_data.create.disposition;
                    if (input->container_path.length() > 0)
                    {
                        s_file_reference file_reference;
                        content_build_file_reference(out_item, &input->container_path, &file_reference);
                        if (saved_game_read_metadata_from_file_blocking(&file_reference, &reinterpret_cast<s_opened_content_item_fields *>(out_item)->metadata))
                        {
                            reinterpret_cast<s_opened_content_item_fields *>(out_item)->flags.set(s_opened_content_item::_opened_content_item_valid_metadata_bit, true);
                        }
                        else
                        {
                            reinterpret_cast<s_opened_content_item_fields *>(out_item)->flags.set(s_opened_content_item::_opened_content_item_corrupt_bit, true);
                            generate_event(
                                _event_warning,
                                "content: saved_game_read_metadata_from_file_blocking() failed for content item '%s', marking as corrupt",
                                content_item_platform_handle_to_string(input->platform_handle).get_string());
                        }
                    }
                }
                else
                {
                    reinterpret_cast<s_opened_content_item_fields *>(out_item)->flags.set(s_opened_content_item::_opened_content_item_valid_bit, false);
                }
                content_tracker_handle_open_completion(task->get_controller_index(), &input->platform_handle, out_item);
            }
        }
        break;
    case 3:
        halt_tag_debug_untracked_jul_11_2011(1948, "unreachable");
        can_advance = true;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1954, "unreachable");
        break;
    }

    if (can_advance)
    {
        task_private_data->m_input_processing_index++;
        task_private_data->m_async_task_support.m_state = _async_task_state_submit_overlapped;
        assert_tag_debug_untracked_jul_11_2011(1964, task_private_data->m_input_processing_index<=task_private_data->m_input_array_count);
        if (task_private_data->m_input_processing_index >= task_private_data->m_input_array_count)
        {
            succeeded = true;
            completed = true;
        }
    }

    if (completed)
    {
        if (!succeeded)
        {
            generate_event(_event_error, "content: Open task failed.");
        }
        content_task_set_complete(task, succeeded);
    }

    // async.h currently swaps the names of status 0 (retry) and status 1 (done).
    return completed ? _async_completion_retry : _async_completion_done;
}

e_async_completion content_open_cross_title_items_task_async_work_callback(void * context)
{
    c_content_task * task = *static_cast<c_content_task **>(context);
    c_content_open_cross_title_items_task * open_task = static_cast<c_content_open_cross_title_items_task *>(task);
    s_content_open_cross_title_items_private_data * task_private_data = open_task->m_open_cross_title_items_data.get();
    bool completed = false;
    bool succeeded = false;
    bool can_advance = false;

    assert_tag_debug_untracked_jul_11_2011(2001, content_task_get_type(task) == _content_task_open_cross_title);

    switch (task_private_data->m_async_task_support.m_state)
    {
    case _async_task_state_consider_tracker:
        {
            s_opened_content_item * out_item = &const_cast<s_opened_content_item *>(task_private_data->m_results.results)[task_private_data->m_input_processing_index];
            e_open_item_tracker_result tracker_result = content_tracker_consider_open_attempt(
                task->get_controller_index(),
                &task_private_data->m_input_array[task_private_data->m_input_processing_index].platform_handle,
                out_item);
            switch (tracker_result)
            {
            case _tracker_result_already_open:
                can_advance = true;
                break;
            case _tracker_result_wait:
                break;
            case _tracker_result_proceed:
                task_private_data->m_async_task_support.m_state = _async_task_state_submit_overlapped;
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(2030, "unreachable");
                break;
            }
        }
        break;
    case _async_task_state_submit_overlapped:
        {
            c_content_single_item_overlapped_task * item_overlapped_task = &task_private_data->m_overlapped_task;
            assert_tag_debug_untracked_jul_11_2011(2041, VALID_INDEX(task_private_data->m_input_processing_index, task_private_data->m_input_array_count));
            item_overlapped_task->initialize(
                task->get_controller_index(),
                &content_globals_non_threadsafe.open_cross_title_callback,
                open_task);
            s_content_cross_title_enumeration_result const * input_data = &task_private_data->m_input_array[task_private_data->m_input_processing_index];
            s_static_string<256> full_container_path;
            content_build_container_full_path_from_xcontent(&full_container_path, input_data->platform_handle.content_data.get_const(), false);
            item_overlapped_task->initialize_cross_title_create(
                reinterpret_cast<XCONTENT_CROSS_TITLE_DATA const *>(input_data->platform_handle.content_data.get_const()),
                &full_container_path);
            task_private_data->m_async_task_support.m_overlapped_complete.set(0);
            succeeded = overlapped_task_start_internal(item_overlapped_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2064);
            if (succeeded)
            {
                task_private_data->m_async_task_support.m_state = _async_task_state_wait_for_overlapped;
            }
            else
            {
                completed = true;
            }
        }
        break;
    case _async_task_state_wait_for_overlapped:
        {
            if (task_private_data->m_async_task_support.m_overlapped_complete.peek())
            {
                s_opened_content_item * out_item = &const_cast<s_opened_content_item *>(task_private_data->m_results.results)[task_private_data->m_input_processing_index];
                s_content_cross_title_enumeration_result const * input = &task_private_data->m_input_array[task_private_data->m_input_processing_index];
                memset(out_item, 0, sizeof(s_opened_content_item));
                can_advance = true;
                if (task_private_data->m_async_task_support.m_overlapped_succeeded)
                {
                    reinterpret_cast<s_opened_content_item_fields *>(out_item)->flags.set(s_opened_content_item::_opened_content_item_valid_bit, true);
                    reinterpret_cast<s_opened_content_item_fields *>(out_item)->platform_handle = input->platform_handle;
                    reinterpret_cast<s_opened_content_item_fields *>(out_item)->disposition = task_private_data->m_overlapped_task.m_task_data.create.disposition;
                }
                else
                {
                    reinterpret_cast<s_opened_content_item_fields *>(out_item)->flags.set(s_opened_content_item::_opened_content_item_valid_bit, false);
                }
                content_tracker_handle_open_completion(task->get_controller_index(), &input->platform_handle, out_item);
            }
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(2115, "unreachable");
        break;
    }

    if (can_advance)
    {
        task_private_data->m_input_processing_index++;
        task_private_data->m_async_task_support.m_state = _async_task_state_submit_overlapped;
        assert_tag_debug_untracked_jul_11_2011(2125, task_private_data->m_input_processing_index<=task_private_data->m_input_array_count);
        if (task_private_data->m_input_processing_index >= task_private_data->m_input_array_count)
        {
            succeeded = true;
            completed = true;
        }
    }

    if (completed)
    {
        if (!succeeded)
        {
            generate_event(_event_error, "content: Open task failed.");
        }
        content_task_set_complete(task, succeeded);
    }

    // async.h currently swaps the names of status 0 (retry) and status 1 (done).
    return completed ? _async_completion_retry : _async_completion_done;
}

e_async_completion content_flush_items_task_async_work_callback(void * context)
{
    c_content_task * task = *static_cast<c_content_task **>(context);
    c_content_flush_items_task * flush_task = static_cast<c_content_flush_items_task *>(task);
    s_content_flush_items_private_data * task_private_data = flush_task->m_flush_items_data.get();
    bool completed = false;
    bool succeeded = false;
    bool can_advance = false;

    assert_tag_debug_untracked_jul_11_2011(2162, content_task_get_type(task) == _content_task_flush);

    switch (task_private_data->m_async_task_support.m_state)
    {
    case 0:
        {
            c_content_single_item_overlapped_task * flush_overlapped_task = &task_private_data->m_overlapped_task;
            assert_tag_debug_untracked_jul_11_2011(2171, VALID_INDEX(task_private_data->m_input_processing_index, task_private_data->m_input_array_count));
            flush_overlapped_task->initialize(
                task->get_controller_index(),
                &content_globals_non_threadsafe.flush_callback,
                flush_task);
            _XCONTENT_DATA const * content_data = task_private_data->m_input_array[task_private_data->m_input_processing_index].content_data.get_const();
            s_static_string<256> container_path;
            content_build_container_full_path_from_xcontent(&container_path, content_data, false);
            flush_overlapped_task->initialize_flush(&container_path);
            task_private_data->m_async_task_support.m_overlapped_complete.set(0);
            succeeded = overlapped_task_start_internal(flush_overlapped_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2188);
            if (succeeded)
            {
                task_private_data->m_async_task_support.m_state = 1;
            }
            else
            {
                completed = true;
            }
        }
        break;
    case 1:
        {
            if (task_private_data->m_async_task_support.m_overlapped_complete.peek())
            {
                if (!task_private_data->m_async_task_support.m_overlapped_succeeded)
                {
                    generate_event(_event_error, "content: Flush failed on a file.  Ignoring.");
                }
                can_advance = true;
            }
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(2218, "unreachable");
        break;
    }

    if (can_advance)
    {
        task_private_data->m_input_processing_index++;
        task_private_data->m_async_task_support.m_state = 0;
        assert_tag_debug_untracked_jul_11_2011(2228, task_private_data->m_input_processing_index<=task_private_data->m_input_array_count);
        if (task_private_data->m_input_processing_index >= task_private_data->m_input_array_count)
        {
            succeeded = true;
            completed = true;
        }
    }

    if (completed)
    {
        if (!succeeded)
        {
            generate_event(_event_error, "content: Flush task failed.");
        }
        content_task_set_complete(task, succeeded);
    }

    // async.h currently swaps the names of status 0 (retry) and status 1 (done).
    return completed ? _async_completion_retry : _async_completion_done;
}

e_async_completion content_close_items_task_async_work_callback(void * context)
{
    c_content_task * task = *static_cast<c_content_task **>(context);
    c_content_close_items_task * close_task = static_cast<c_content_close_items_task *>(task);
    s_content_close_items_private_data * task_private_data = close_task->m_close_items_data.get();
    bool completed = false;
    bool success = false;
    bool can_advance = false;
    bool close_completed = false;

    assert_tag_debug_untracked_jul_11_2011(2265, content_task_get_type(task) == _content_task_close);

    switch (task_private_data->m_async_task_support.m_state)
    {
    case _async_task_state_consider_tracker:
        {
            e_open_item_tracker_result tracker_result = content_tracker_consider_close_attempt(&task_private_data->m_input_array[task_private_data->m_input_processing_index]);
            switch (tracker_result)
            {
            case _tracker_result_already_open:
                can_advance = true;
                close_completed = false;
                break;
            case _tracker_result_wait:
                break;
            case _tracker_result_proceed:
                task_private_data->m_async_task_support.m_state = _async_task_state_submit_overlapped;
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(2290, "unreachable");
                break;
            }
        }
        break;
    case _async_task_state_submit_overlapped:
        {
            c_content_single_item_overlapped_task * item_overlapped_task = &task_private_data->m_overlapped_task;
            assert_tag_debug_untracked_jul_11_2011(2300, VALID_INDEX(task_private_data->m_input_processing_index, task_private_data->m_input_array_count));
            item_overlapped_task->initialize(
                task->get_controller_index(),
                &content_globals_non_threadsafe.close_callback,
                close_task);
            _XCONTENT_DATA const * content_data = task_private_data->m_input_array[task_private_data->m_input_processing_index].content_data.get_const();
            s_static_string<256> container_path;
            content_build_container_full_path_from_xcontent(&container_path, content_data, false);
            item_overlapped_task->initialize_close(&container_path);
            task_private_data->m_async_task_support.m_overlapped_complete.set(0);
            success = overlapped_task_start_internal(item_overlapped_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2317);
            if (success)
            {
                task_private_data->m_async_task_support.m_state = _async_task_state_wait_for_overlapped;
            }
            else
            {
                generate_event(
                    _event_warning,
                    "content: Close failed to submit overlapped task on '%s'",
                    content_item_platform_handle_to_string(task_private_data->m_input_array[task_private_data->m_input_processing_index]).get_string());
                can_advance = true;
                close_completed = true;
            }
        }
        break;
    case _async_task_state_wait_for_overlapped:
        {
            if (task_private_data->m_async_task_support.m_overlapped_complete.peek())
            {
                if (task_private_data->m_async_task_support.m_overlapped_succeeded)
                {
                }
                else
                {
                    generate_event(
                        _event_warning,
                        "content: Close failed on '%s'",
                        content_item_platform_handle_to_string(task_private_data->m_input_array[task_private_data->m_input_processing_index]).get_string());
                }
                can_advance = true;
                close_completed = true;
            }
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(2361, "unreachable");
        break;
    }

    if (can_advance)
    {
        assert_tag_debug_untracked_jul_11_2011(2368, VALID_INDEX(task_private_data->m_input_processing_index, task_private_data->m_input_array_count));
        if (close_completed)
        {
            content_tracker_handle_close_completion(&task_private_data->m_input_array[task_private_data->m_input_processing_index]);
        }
        task_private_data->m_input_processing_index++;
        task_private_data->m_async_task_support.m_state = _async_task_state_submit_overlapped;
        assert_tag_debug_untracked_jul_11_2011(2382, task_private_data->m_input_processing_index<=task_private_data->m_input_array_count);
        if (task_private_data->m_input_processing_index >= task_private_data->m_input_array_count)
        {
            success = true;
            completed = true;
        }
    }

    if (completed)
    {
        if (!success)
        {
            generate_event(_event_warning, "content: Close task failed.");
        }
        content_task_set_complete(task, success);
    }

    // async.h currently swaps the names of status 0 (retry) and status 1 (done).
    return completed ? _async_completion_retry : _async_completion_done;
}

e_open_item_tracker_result content_tracker_consider_close_attempt(s_content_item_platform_handle const * platform_handle)
{
    c_content_globals_accessor globals;
    e_open_item_tracker_result result = _tracker_result_proceed;
    long open_item_index = content_tracker_find_open_item(platform_handle);
    if (open_item_index != NONE)
    {
        s_tracked_open_content_item * item = static_cast<s_tracked_open_content_item *>(
            datum_try_and_get(globals->tracked_open_content_items, open_item_index));
        if (item->refcount >= 0)
        {
            if (item->refcount == 0)
            {
                result = _tracker_result_proceed;
                item->refcount = s_tracked_open_content_item::k_refcount_close_in_progress;
            }
            else
            {
                result = _tracker_result_already_open;
                item->refcount--;
            }
        }
        else
        {
            switch (item->refcount)
            {
            case s_tracked_open_content_item::k_refcount_close_in_progress:
                generate_event(
                    _event_error,
                    "content: consider_close_attempt called even though all references have already been given up.");
                break;
            case s_tracked_open_content_item::k_refcount_open_in_progress:
                generate_event(
                    _event_error,
                    "content: consider_close_attempt called even though no-one can have a reference yet (open in progress).");
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(1662, "unreachable");
                break;
            }
        }
    }
    assert_tag_debug_untracked_jul_11_2011(1669, result != _tracker_result_wait);
    return result;
}

void content_tracker_handle_close_completion(s_content_item_platform_handle const * const platform_handle)
{
    long item_index = content_tracker_find_open_item(platform_handle);
    if (item_index != NONE)
    {
        content_tracker_handle_close_completion_by_index(item_index);
    }
    else
    {
        generate_event_direct(
            _event_warning,
            "content: close attempt completed, but we don't think the item was open in the first place. (%s)",
            content_item_platform_handle_to_string(*platform_handle).get_string());
    }
}

void content_tracker_handle_close_completion_by_index(long item_index)
{
    c_content_globals_accessor globals;
    s_tracked_open_content_item * tracked_open_content_item = static_cast<s_tracked_open_content_item *>(
        datum_try_and_get(globals->tracked_open_content_items, item_index));
    if (tracked_open_content_item)
    {
        assert_tag_debug_untracked_jul_11_2011(
            1703,
            tracked_open_content_item->refcount == s_tracked_open_content_item::k_refcount_close_in_progress);
        content_tracker_delete_item(item_index);
    }
    else
    {
        generate_event(
            _event_error,
            "content: Failed to get an item by index to handle close.  Not expected.");
    }
}

e_async_completion content_create_item_task_async_work_callback(void * context)
{
    c_content_task * task = *static_cast<c_content_task **>(context);
    c_content_create_item_task * create_task = static_cast<c_content_create_item_task *>(task);
    s_content_create_item_private_data * task_private_data = create_task->m_create_item_data.get();
    bool completed = false;
    bool succeeded = false;

    assert_tag_debug_untracked_jul_11_2011(2416, content_task_get_type(task) == _content_task_create);

    switch (task_private_data->m_async_task_support.m_state)
    {
    case _create_task_state_submit_open:
        {
            c_static_string<k_content_container_name_length_with_null> created_container_name;
            content_item_build_container_name_from_mini_metadata(&created_container_name, &task_private_data->m_mini_metadata);

            s_content_item_mini_metadata decoded_metadata;
            c_static_string<k_content_container_name_length_with_null> verified_container_name;
            content_item_build_mini_metadata_from_container_name(&decoded_metadata, &created_container_name);
            content_item_build_container_name_from_mini_metadata(&verified_container_name, &decoded_metadata);
            vassert_tag_debug_untracked_jul_11_2011(2442, verified_container_name.is_equal(created_container_name.get_string()), "decoded mini-metadata encodes to different container name");

            {
                c_storage_device_accessor storage_device(task->get_controller_index());
                _XCONTENT_DATA content_data;
                content_data.DeviceID = storage_device->get_device_id();
                content_data.dwContentType = XCONTENTTYPE_SAVEDGAME;
                ustrnzcpy(content_data.szDisplayName, task_private_data->m_display_name, 128);
                content_build_raw_container_name_from_container_name(content_data.szFileName, &created_container_name);
                *task_private_data->m_open_input.platform_handle.content_data.get() = content_data;
            }
            task_private_data->m_open_input.container_path.clear();
            task_private_data->m_open_task.initialize(
                &task_private_data->m_open_input,
                1,
                task_private_data->m_open_buffer,
                sizeof(task_private_data->m_open_buffer));
            task_private_data->m_open_task.m_open_items_data.get()->m_create_new = true;
            task_private_data->m_open_task.m_open_items_data.get()->m_no_profile_transfer = task_private_data->m_mini_metadata.bound_to_profile;

            succeeded = content_submit_task(task->get_controller_index(), &task_private_data->m_open_task);
            if (succeeded)
            {
                task_private_data->m_async_task_support.m_state = _create_task_state_wait_for_open;
            }
            else
            {
                completed = true;
            }
        }
        break;
    case _create_task_state_wait_for_open:
        {
            if (task_private_data->m_open_task.is_complete())
            {
                if (task_private_data->m_open_task.is_complete_and_succeeded())
                {
                    c_content_open_items_task::s_results const * open_results = task_private_data->m_open_task.get_results();
                    assert_tag_debug_untracked_jul_11_2011(2502, open_results->result_count==1);
                    task_private_data->m_result.platform_handle = task_private_data->m_open_input.platform_handle;
                    task_private_data->m_result.opened_content_item = open_results->results[0];
                    succeeded = true;
                    completed = true;
                }
                else
                {
                    completed = true;
                    succeeded = false;
                }
            }
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(2527, "unreachable");
        break;
    }

    if (completed)
    {
        if (!succeeded)
        {
            generate_event(_event_error, "content: Create task failed.");
        }
        content_task_set_complete(task, succeeded);
    }

    // async.h currently swaps the names of status 0 (retry) and status 1 (done).
    return completed ? _async_completion_retry : _async_completion_done;
}

void content_build_container_full_path_from_xcontent(
    s_static_string<256> * const out_full_path,
    _XCONTENT_DATA const * const content_data,
    bool append_trailing_backslash)
{
    c_static_string<k_content_container_name_length_with_null> container_name;
    content_build_container_name_from_raw_container_name(&container_name, content_data->szFileName);
    if (append_trailing_backslash && !string_is_absolute_path(container_name))
    {
        out_full_path->print("%s:\\", container_name.get_string());
    }
    else
    {
        out_full_path->set(container_name.get_string());
    }
}

void content_build_directory(
    s_opened_content_item const * const opened_content_item,
    s_static_string<256> * out_directory_path)
{
    assert_tag_debug_untracked_jul_11_2011(2572, out_directory_path);
    if (content_tracker_find_open_item(&opened_content_item->platform_handle) == NONE)
    {
        c_static_string<k_content_container_name_length_with_null> container_name;
        content_build_container_name_from_raw_container_name(
            &container_name,
            opened_content_item->platform_handle.content_data.get_const()->szFileName);
        generate_event(
            _event_error,
            "content: Creating a directory path w/ an s_opened_content_item instance that isn't in our open items tracker. This probably got closed a while ago, and this file reference is probably invalid. (%s)",
            content_item_platform_handle_to_string(opened_content_item->platform_handle).get_string());
    }
    content_build_container_full_path_from_xcontent(
        out_directory_path,
        opened_content_item->platform_handle.content_data.get_const(),
        true);
}

void content_async_task_support_set_overlapped_complete(s_async_task_support * async_task_support, bool succeeded)
{
    async_task_support->m_overlapped_succeeded = succeeded;
    async_task_support->m_overlapped_complete.set(1);
}

void content_initialize_mini_metadata_for_creation(s_content_item_mini_metadata * const mini_metadata)
{
    static c_synchronized_int32 session_salt;
    unsigned char salt = static_cast<unsigned char>(session_salt.increment() & 0xFF);
    mini_metadata->timestamp = system_seconds_since_1970();
    mini_metadata->session_salt = salt;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

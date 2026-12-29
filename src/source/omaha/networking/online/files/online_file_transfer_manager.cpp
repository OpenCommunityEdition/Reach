/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include "omaha\networking\online\files\online_file_transfer_manager.h"
#include "omaha\networking\online\files\online_file_transfer_manager_private.h"

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\game\game.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\main\loading.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\networking\online\files\online_file_transfer_tasks.h"
#include "omaha\networking\online\files\online_file_transfer_tracker.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\tools\http_client.h"
#include "omaha\networking\tools\network_blf_compress.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\saved_games\saved_game_files.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\saved_games\storage_device.h"
#include "omaha\saved_games\storage_device_manager.h"
#include "omaha\sound\game_sound.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_transfer_manager.cpp"

/* ---------- constants */

enum
{
    k_online_file_transfer_zlib_buffer_size = 307200,
    k_online_file_transfer_io_buffer_size = 4096,
    k_toast_file_transfer_failed = 262236,
    k_toast_file_upload_banned = 262238,
    k_toast_file_upload_quota_exceeded = 262240,
};

/* ---------- definitions */

class c_online_file_transfer_manager
{
public:
    enum e_state
    {
        _state_idle = 0,
        _state_compress_file = 1,
        _state_compress_content_item = 2,
        _state_upload = 3,
        _state_download = 4,
        _state_decompress_file = 5,
        _state_decompress_content_item = 6,
        k_state_count = 7,
    };

    c_online_file_transfer_manager(c_online_file_transfer_tracker * tracker, c_http_client * http_client);
    ~c_online_file_transfer_manager(void);

    void start(void)
    {
        m_running = true;
    }
    void stop(void);
    bool is_running(void) const
    {
        return m_running;
    }
    c_online_file_transfer const * get_transfer(void) const
    {
        return &m_transfer;
    }
    void update(void);
    void delete_transfer(c_online_file_transfer const * transfer);

private:
    void switch_state(e_state new_state)
    {
        m_desired_state = new_state;
    }
    void exit_current_state(void);

    void update_idle(void);
    bool enter_compress_file(void);
    void update_compress_file(void);
    void exit_compress_file(void);
    bool enter_compress_content_item(void);
    void update_compress_content_item(void);
    void exit_compress_content_item(void);
    bool enter_upload(void);
    void update_upload(void);
    void exit_upload(void);
    bool enter_download(void);
    void update_download(void);
    void exit_download(void);
    bool enter_decompress_file(void);
    void update_decompress_file(void);
    void exit_decompress_file(void);
    bool enter_decompress_content_item(void);
    void update_decompress_content_item(void);
    void exit_decompress_content_item(void);

    c_online_file_transfer_tracker * m_tracker;
    c_http_client * m_http_client;
    s_network_blf_zlib_parameters m_zlib_parameters;
    bool m_running;
    e_state m_current_state;
    e_state m_desired_state;
    c_online_file_transfer m_transfer;
    unsigned __int64 m_user_xuid;
    s_file_reference m_temp_file_reference;
    s_file_reference m_target_file_reference;
    s_content_item_platform_handle m_platform_handle;
    s_content_item_mini_metadata m_mini_metadata;
    unsigned char m_input_buffer[k_online_file_transfer_io_buffer_size];
    unsigned char m_output_buffer[k_online_file_transfer_io_buffer_size];
    __declspec(align(8)) union
    {
        c_opaque_data<c_network_blf_compress_to_utility_drive_async, 4240, 4> m_compress_file;
        c_opaque_data<c_content_open_close_item_async<c_compress_content_item_to_utility_drive_async>, 7836, 4> m_compress_content_item;
        c_opaque_data<c_online_file_transfer_upload_async, 3600, 8> m_upload;
        c_opaque_data<c_online_file_transfer_download_with_client_async, 7256, 8> m_download;
        c_opaque_data<c_network_blf_decompress_to_utility_drive_async, 4232, 4> m_decompress_file;
        c_opaque_data<c_content_create_close_item_async<c_decompress_to_content_item_async>, 5424, 8> m_decompress_content_item;
    };
    c_async_task<e_async_pending_bool> m_async_task;
    c_synchronized_int32 m_cancel_async;
    c_synchronized_int32 m_cancel_http;
};

/* ---------- prototypes */

e_controller_index get_transfer_controller_index(c_online_file_transfer const & transfer);

/* ---------- globals */

long g_test_upstream_quota_override = NONE;
static c_http_client g_http_client;
static c_typed_opaque_data<c_online_file_transfer_manager, 18008, 8> g_transfer_manager;

/* ---------- public code */

c_compress_content_item_to_utility_drive_async::c_compress_content_item_to_utility_drive_async(
    s_network_blf_zlib_parameters * zlib_parameters,
    void * input_buffer,
    unsigned int input_buffer_size,
    void * output_buffer,
    unsigned int output_buffer_size,
    s_file_reference * target_file_reference) :
    c_network_blf_compress_to_utility_drive_async(zlib_parameters, input_buffer, input_buffer_size, output_buffer, output_buffer_size),
    m_target_file_reference(target_file_reference)
{
}

c_compress_content_item_to_utility_drive_async * c_compress_content_item_to_utility_drive_async::initialize(
    s_content_item_mini_metadata const * mini_metadata,
    s_opened_content_item * opened_content_item)
{
    assert_tag_debug_untracked_jul_11_2011(97, mini_metadata);
    assert_tag_debug_untracked_jul_11_2011(98, VALID_INDEX(mini_metadata->type, k_content_item_type_count));
    assert_tag_debug_untracked_jul_11_2011(99, opened_content_item);

    s_static_string<256> filename;
    filename.set(saved_game_files_get_filename_for_type(mini_metadata->type));
    content_build_file_reference(opened_content_item, &filename, &m_source_file_reference);
    return this;
}

c_decompress_to_content_item_async::c_decompress_to_content_item_async(
    s_network_blf_zlib_parameters * zlib_parameters,
    void * input_buffer,
    unsigned int input_buffer_size,
    void * output_buffer,
    unsigned int output_buffer_size,
    s_file_reference * source_file_reference) :
    c_network_blf_decompress_async(zlib_parameters, input_buffer, input_buffer_size, output_buffer, output_buffer_size),
    m_source_file_reference(source_file_reference)
{
}

c_decompress_to_content_item_async * c_decompress_to_content_item_async::initialize(
    s_content_item_mini_metadata const * mini_metadata,
    s_opened_content_item * opened_content_item)
{
    assert_tag_debug_untracked_jul_11_2011(168, mini_metadata);
    assert_tag_debug_untracked_jul_11_2011(169, VALID_INDEX(mini_metadata->type, k_content_item_type_count));
    assert_tag_debug_untracked_jul_11_2011(170, opened_content_item);

    s_static_string<256> filename;
    filename.set(saved_game_files_get_filename_for_type(mini_metadata->type));
    content_build_file_reference(opened_content_item, &filename, &m_target_file_reference);
    return this;
}

c_online_file_transfer_manager::c_online_file_transfer_manager(
    c_online_file_transfer_tracker * tracker,
    c_http_client * http_client) :
    m_tracker(tracker),
    m_http_client(http_client),
    m_zlib_parameters(),
    m_running(false),
    m_current_state(_state_idle),
    m_desired_state(_state_idle),
    m_transfer(),
    m_user_xuid(0),
    m_platform_handle(),
    m_mini_metadata(),
    m_async_task(),
    m_cancel_async(),
    m_cancel_http()
{
    assert_tag_debug_untracked_jul_11_2011(328, m_tracker);
    assert_tag_debug_untracked_jul_11_2011(329, m_http_client);
    m_zlib_parameters.buffer = _physical_memory_malloc(
        static_cast<memory_stage>(4),
        "online_files",
        k_online_file_transfer_zlib_buffer_size,
        1,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        332);
    if (m_zlib_parameters.buffer != NULL)
    {
        m_zlib_parameters.buffer_size = k_online_file_transfer_zlib_buffer_size;
    }
}

c_online_file_transfer_manager::~c_online_file_transfer_manager(void)
{
    if (m_async_task.is_busy())
    {
        m_cancel_http.set(1);
        m_cancel_async.set(1);
        m_async_task.set_priority(6);
        m_async_task.yield_until_done();
        update();
    }
    exit_current_state();
    if (m_zlib_parameters.buffer != NULL)
    {
        physical_memory_free(m_zlib_parameters.buffer);
    }
}

void c_online_file_transfer_manager::stop(void)
{
    if (m_async_task.is_busy())
    {
        m_cancel_http.set(1);
        m_cancel_async.set(1);
    }
    m_running = false;
}

void c_online_file_transfer_manager::exit_current_state(void)
{
    switch (m_current_state)
    {
    case _state_compress_file:
        exit_compress_file();
        break;
    case _state_compress_content_item:
        exit_compress_content_item();
        break;
    case _state_upload:
        exit_upload();
        break;
    case _state_download:
        exit_download();
        break;
    case _state_decompress_file:
        exit_decompress_file();
        break;
    case _state_decompress_content_item:
        exit_decompress_content_item();
        break;
    default:
        break;
    }
}

void c_online_file_transfer_manager::update(void)
{
    c_online_file_transfer const * selected_transfer = m_tracker->get_selected_transfer();
    if ((selected_transfer->get_id() != m_transfer.get_id() || !main_loading_is_idle()) && m_async_task.is_busy())
    {
        m_cancel_http.set(1);
        m_cancel_async.set(1);
        generate_event(_event_message, "networking:online_files:manager: tracker transfer differs from current transfer; interrupting current task");
    }

    if (m_desired_state != m_current_state)
    {
        bool entered = false;
        exit_current_state();
        switch (m_desired_state)
        {
        case _state_compress_file:
            entered = enter_compress_file();
            break;
        case _state_compress_content_item:
            entered = enter_compress_content_item();
            break;
        case _state_upload:
            entered = enter_upload();
            break;
        case _state_download:
            entered = enter_download();
            break;
        case _state_decompress_file:
            entered = enter_decompress_file();
            break;
        case _state_decompress_content_item:
            entered = enter_decompress_content_item();
            break;
        default:
            break;
        }
        if (entered)
        {
            m_current_state = m_desired_state;
        }
        else
        {
            m_current_state = _state_idle;
            m_desired_state = _state_idle;
        }
        m_async_task.reset();
        m_cancel_async.set(0);
        m_cancel_http.set(0);
    }

    switch (m_current_state)
    {
    case _state_idle:
        update_idle();
        break;
    case _state_compress_file:
        update_compress_file();
        break;
    case _state_compress_content_item:
        update_compress_content_item();
        break;
    case _state_upload:
        update_upload();
        break;
    case _state_download:
        update_download();
        break;
    case _state_decompress_file:
        update_decompress_file();
        break;
    case _state_decompress_content_item:
        update_decompress_content_item();
        break;
    default:
        break;
    }
}

void c_online_file_transfer_manager::delete_transfer(c_online_file_transfer const * transfer)
{
    if (m_transfer.get_id() == transfer->get_id())
    {
        m_transfer.set_status_failed();
        if (m_async_task.is_valid())
        {
            m_cancel_http.set(1);
            m_cancel_async.set(1);
        }
    }
    m_tracker->enqueue_delete(*transfer);
}

void c_online_file_transfer_manager::update_idle(void)
{
    c_online_file_transfer const * selected_transfer = m_tracker->get_selected_transfer();
    if (game_in_progress() && game_is_ui_shell() && g_shared_files_enable && m_running && main_loading_is_idle())
    {
        if (selected_transfer->get_id() != m_transfer.get_id())
        {
            m_transfer = *selected_transfer;
        }
        if (m_transfer.is_valid())
        {
            if (m_transfer.is_status_complete() || m_transfer.is_status_failed())
            {
                if (!m_tracker->is_busy())
                {
                    m_tracker->enqueue_delete(m_transfer);
                    generate_event(_event_message, "networking:online_files:manager: retrying delete for complete/failed transfer");
                }
            }
            else if (m_transfer.is_upload())
            {
                if (m_transfer.is_status_uploading())
                {
                    switch_state(_state_upload);
                }
                else
                {
                    switch_state(m_transfer.is_upload_source_file() ? _state_compress_file : _state_compress_content_item);
                }
            }
            else if (m_transfer.is_download())
            {
                if (m_transfer.is_status_decompressing())
                {
                    switch_state(m_transfer.is_download_target_file() ? _state_decompress_file : _state_decompress_content_item);
                }
                else
                {
                    switch_state(_state_download);
                }
            }
        }
    }
}

bool c_online_file_transfer_manager::enter_compress_file(void)
{
    bool success = false;
    if (network_blf_zlib_parameters_valid(m_zlib_parameters))
    {
        m_transfer.set_status_compressing();
        m_transfer.get_upload_source_file_reference(&m_target_file_reference);
        m_transfer.get_temp_file_reference(&m_temp_file_reference);
        new (m_compress_file.get()) c_network_blf_compress_to_utility_drive_async(
            &m_zlib_parameters,
            m_input_buffer,
            k_online_file_transfer_io_buffer_size,
            m_output_buffer,
            k_online_file_transfer_io_buffer_size);
        success = true;
    }
    return success;
}

void c_online_file_transfer_manager::update_compress_file(void)
{
    c_network_blf_compress_to_utility_drive_async * task = m_compress_file.get();
    if (!m_async_task.is_valid())
    {
        if (m_cancel_async.peek() == 0)
        {
            if (!c_network_blf_compress_to_utility_drive_async::submit(
                task,
                &m_target_file_reference,
                &m_temp_file_reference,
                &m_cancel_async,
                &m_async_task))
            {
                generate_event(_event_error, "networking:online_files:manager: failed to submit compress file task");
            }
        }
        else
        {
            switch_state(_state_idle);
        }
    }
    else if (m_async_task.is_busy())
    {
        m_transfer.set_progress(task->get_progress());
    }
    else if (m_async_task.is_complete())
    {
        m_transfer.set_progress(task->get_progress());
        if (m_async_task.get_result() != _async_pending_bool_false)
        {
            m_transfer.set_status_uploading();
            m_tracker->enqueue_update(m_transfer);
            switch_state(m_cancel_async.peek() == 0 ? _state_upload : _state_idle);
            generate_event(_event_message, "networking:online_files:manager: compress file succeeded");
        }
        else
        {
            if (m_cancel_async.peek() != 0)
            {
                m_tracker->enqueue_update(m_transfer);
                generate_event(_event_warning, "networking:online_files:manager: compress file canceled");
            }
            else
            {
                m_transfer.set_status_failed();
                m_tracker->enqueue_delete(m_transfer);
                if (m_transfer.is_owner_user())
                {
                    user_interface_error_manager_get()->post_toast(k_toast_file_transfer_failed);
                }
                generate_event(_event_error, "networking:online_files:manager: compress file failed");
            }
            switch_state(_state_idle);
        }
    }
}

void c_online_file_transfer_manager::exit_compress_file(void)
{
    m_compress_file.get();
}

bool c_online_file_transfer_manager::enter_compress_content_item(void)
{
    bool success = false;
    e_controller_index controller_index = get_transfer_controller_index(m_transfer);
    _XCONTENT_DATA * content_data;
    if (controller_index != k_no_controller &&
        content_get_controller_state(controller_index) == _content_controller_state_ready &&
        network_blf_zlib_parameters_valid(m_zlib_parameters))
    {
        m_transfer.set_status_compressing();
        m_transfer.get_temp_file_reference(&m_temp_file_reference);
        content_data = m_platform_handle.content_data.get();
        c_storage_device_accessor storage_device_accessor(controller_index);
        c_static_string<k_online_file_transfer_container_name_length> container_name;
        content_data->DeviceID = storage_device_accessor->get_device_id();
        content_data->dwContentType = XCONTENTTYPE_SAVEDGAME;
        memset(content_data->szDisplayName, 0, sizeof(content_data->szDisplayName));
        m_transfer.get_upload_source_content_item_container_name(&container_name);
        content_build_raw_container_name_from_container_name(content_data->szFileName, &container_name);
        new (m_compress_content_item.get()) c_content_open_close_item_async<c_compress_content_item_to_utility_drive_async>(
            controller_index,
            &m_platform_handle,
            c_flags<e_content_open_close_async_configuration_flag, unsigned char, k_content_open_close_async_configuration_flag_count>(),
            c_compress_content_item_to_utility_drive_async(
                &m_zlib_parameters,
                m_input_buffer,
                k_online_file_transfer_io_buffer_size,
                m_output_buffer,
                k_online_file_transfer_io_buffer_size,
                &m_temp_file_reference));
        success = true;
    }
    return success;
}

void c_online_file_transfer_manager::update_compress_content_item(void)
{
    c_content_open_close_item_async<c_compress_content_item_to_utility_drive_async> * task = m_compress_content_item.get();
    if (!m_async_task.is_valid())
    {
        if (m_cancel_async.peek() == 0)
        {
            if (!c_content_open_close_item_async<c_compress_content_item_to_utility_drive_async>::submit(
                task,
                &m_cancel_async,
                &m_async_task))
            {
                generate_event(_event_error, "networking:online_files:manager: failed to submit compress file task");
            }
        }
        else
        {
            switch_state(_state_idle);
        }
    }
    else if (m_async_task.is_busy())
    {
        m_transfer.set_progress(task->get_inner_function().get_progress());
    }
    else if (m_async_task.is_complete())
    {
        m_transfer.set_progress(task->get_inner_function().get_progress());
        if (m_async_task.get_result() != _async_pending_bool_false)
        {
            m_transfer.set_status_uploading();
            m_tracker->enqueue_update(m_transfer);
            switch_state(m_cancel_async.peek() == 0 ? _state_upload : _state_idle);
            generate_event(_event_message, "networking:online_files:manager: compress file succeeded");
        }
        else
        {
            if (m_cancel_async.peek() != 0)
            {
                m_tracker->enqueue_update(m_transfer);
                generate_event(_event_warning, "networking:online_files:manager: compress file canceled");
            }
            else
            {
                m_transfer.set_status_failed();
                m_tracker->enqueue_delete(m_transfer);
                if (m_transfer.is_owner_user())
                {
                    user_interface_error_manager_get()->post_toast(k_toast_file_transfer_failed);
                }
                generate_event(_event_error, "networking:online_files:manager: compress file failed");
            }
            switch_state(_state_idle);
        }
    }
}

void c_online_file_transfer_manager::exit_compress_content_item(void)
{
    m_compress_content_item.get()->~c_content_open_close_item_async<c_compress_content_item_to_utility_drive_async>();
}

bool c_online_file_transfer_manager::enter_upload(void)
{
    e_controller_index controller_index = get_transfer_controller_index(m_transfer);
    bool success = false;
    if (controller_index != k_no_controller && online_is_connected_to_live())
    {
        m_user_xuid = m_transfer.get_user_xuid();
        if (m_user_xuid == 0)
        {
            c_controller_interface const * controller = controller_get(controller_index);
            m_user_xuid = controller->get_player_xuid();
        }
        m_transfer.get_temp_file_reference(&m_temp_file_reference);
        new (m_upload.get()) c_online_file_transfer_upload_async(
            m_input_buffer,
            k_online_file_transfer_io_buffer_size,
            m_http_client);
        success = true;
    }
    return success;
}

void c_online_file_transfer_manager::update_upload(void)
{
    c_online_file_transfer_upload_async * task = m_upload.get();
    if (!m_async_task.is_valid())
    {
        if (m_cancel_http.peek() == 0)
        {
            s_content_item_metadata metadata;
            m_transfer.get_metadata(&metadata);
            s_online_file_transfer_upload_parameters parameters;
            if (m_transfer.is_upload_target_share())
            {
                parameters = s_online_file_transfer_upload_parameters(
                    m_user_xuid,
                    m_transfer.get_upload_share_id(),
                    metadata.general.uid,
                    metadata.general.type,
                    metadata.general.file_size,
                    m_transfer.get_upload_file_id());
            }
            else if (m_transfer.is_upload_target_recent_screenshots())
            {
                parameters = s_online_file_transfer_upload_parameters(
                    m_user_xuid,
                    metadata.general.uid,
                    metadata.general.type,
                    metadata.general.file_size);
            }
            else if (m_transfer.is_upload_target_user_image())
            {
                parameters = s_online_file_transfer_upload_parameters(m_user_xuid);
            }
            else
            {
                halt_tag_debug_untracked_jul_11_2011(812, "unreachable");
            }

            if (!c_online_file_transfer_upload_async::submit(
                task,
                parameters,
                &m_temp_file_reference,
                NULL,
                &m_cancel_http,
                &m_async_task))
            {
                generate_event(_event_error, "networking:online_files:manager: failed to submit upload task");
            }
            else
            {
                if (m_transfer.is_upload_target_share())
                {
                    c_url_string url;
                    if (parameters.server_file_id != 0)
                    {
                        online_url_make_shared_files_get_upload_progress(&url, m_user_xuid, parameters.share_id, parameters.server_file_id);
                        generate_event(_event_message, "networking:online_files:manager: starting resume upload task for %s", url.get_string());
                    }
                    else
                    {
                        online_url_make_shared_files_new_upload(&url, m_user_xuid, parameters.share_id, parameters.unique_id, parameters.content_type, parameters.file_size, 0);
                        generate_event(_event_message, "networking:online_files:manager: starting new upload task for %s", url.get_string());
                    }
                }
                else if (m_transfer.is_upload_target_recent_screenshots())
                {
                    c_downloader_url url;
                    online_url_make_upload_saved_screenshot(&url);
                    generate_event(_event_message, "networking:online_files:manager: starting new recent screenshot upload task for %s", url.get_url()->get_string());
                }
                else if (m_transfer.is_upload_target_user_image())
                {
                    c_url_string url;
                    online_url_make_user_update_image(&url);
                    generate_event(_event_message, "networking:online_files:manager: starting new user image upload task for %s", url.get_string());
                }
                else
                {
                    halt_tag_debug_untracked_jul_11_2011(870, "unreachable");
                }
            }
        }
        else
        {
            switch_state(_state_idle);
        }
    }
    else if (m_async_task.is_busy())
    {
        m_transfer.set_upload_file_id(task->get_server_file_id());
        m_transfer.set_progress(task->get_progress());
    }
    else if (m_async_task.is_complete())
    {
        m_transfer.set_upload_file_id(task->get_server_file_id());
        m_transfer.set_progress(task->get_progress());
        if (m_async_task.get_result() != _async_pending_bool_false)
        {
            if (m_cancel_http.peek() != 0)
            {
                m_tracker->enqueue_update(m_transfer);
                generate_event(_event_message, "networking:online_files:manager: upload paused");
            }
            else
            {
                m_transfer.set_progress(1.0f);
                m_transfer.set_status_complete();
                m_tracker->enqueue_delete(m_transfer);
                if (m_transfer.is_owner_user() && !m_transfer.is_upload_target_recent_screenshots())
                {
                    e_controller_index controller_index = get_transfer_controller_index(m_transfer);
                    s_content_item_metadata metadata;
                    m_transfer.get_metadata(&metadata);
                    user_interface_networking_notify_file_upload_complete(controller_index, &metadata);
                }
                generate_event(_event_message, "networking:online_files:manager: upload succeeded");
            }
        }
        else
        {
            m_transfer.set_status_failed();
            m_tracker->enqueue_delete(m_transfer);
            if (m_transfer.is_owner_user() && !m_transfer.is_upload_target_recent_screenshots())
            {
                long toast_name = NONE;
                switch (task->get_http_response_code())
                {
                case 450:
                    toast_name = k_toast_file_upload_quota_exceeded;
                    break;
                case 451:
                    toast_name = k_toast_file_upload_banned;
                    break;
                default:
                    toast_name = k_toast_file_transfer_failed;
                    break;
                }
                user_interface_error_manager_get()->post_toast(toast_name);
            }
            generate_event(
                _event_error,
                "networking:online_files:manager: upload failed (state: %s, error: %s)",
                c_online_file_transfer_upload_async::get_state_string(task->get_error_state()),
                c_online_file_transfer_async_base::get_error_string(task->get_error()));
        }
        switch_state(_state_idle);
    }
}

void c_online_file_transfer_manager::exit_upload(void)
{
    m_upload.get();
}

bool c_online_file_transfer_manager::enter_download(void)
{
    e_controller_index controller_index = get_transfer_controller_index(m_transfer);
    bool success = false;
    if (controller_index != k_no_controller && online_is_connected_to_live())
    {
        m_transfer.set_status_downloading();
        m_user_xuid = m_transfer.get_user_xuid();
        if (m_user_xuid == 0)
        {
            c_controller_interface const * controller = controller_get(controller_index);
            m_user_xuid = controller->get_player_xuid();
        }
        m_transfer.get_temp_file_reference(&m_temp_file_reference);
        new (m_download.get()) c_online_file_transfer_download_with_client_async(
            m_input_buffer,
            k_online_file_transfer_io_buffer_size,
            m_http_client);
        success = true;
    }
    return success;
}

void c_online_file_transfer_manager::update_download(void)
{
    c_online_file_transfer_download_with_client_async * task = m_download.get();
    if (!m_async_task.is_valid())
    {
        if (m_cancel_http.peek() == 0)
        {
            s_online_file_transfer_download_parameters parameters(
                m_user_xuid,
                m_transfer.get_download_share_id(),
                m_transfer.get_download_file_id(),
                m_transfer.is_download_from_auto_queue());
            if (!c_online_file_transfer_download_with_client_async::submit(
                task,
                parameters,
                &m_temp_file_reference,
                NULL,
                &m_cancel_http,
                &m_async_task))
            {
                generate_event(_event_error, "networking:online_files:manager: failed to submit download task");
            }
            else
            {
                c_downloader_url url;
                online_url_make_shared_files_stage_for_download(
                    &url,
                    parameters.user_xuid,
                    parameters.share_id,
                    parameters.server_file_id,
                    0,
                    parameters.from_auto_queue ? 1 : 0,
                    0);
                generate_event(_event_message, "networking:online_files:manager: starting download task for %s", url.get_string());
            }
        }
        else
        {
            switch_state(_state_idle);
        }
    }
    else if (m_async_task.is_busy())
    {
        m_transfer.set_progress(task->get_progress());
    }
    else if (m_async_task.is_complete())
    {
        m_transfer.set_progress(task->get_progress());
        if (m_async_task.get_result() != _async_pending_bool_false)
        {
            if (m_cancel_http.peek() != 0)
            {
                switch_state(_state_idle);
                generate_event(_event_message, "networking:online_files:manager: download paused");
            }
            else
            {
                m_transfer.set_status_decompressing();
                switch_state(m_transfer.is_download_target_file() ? _state_decompress_file : _state_decompress_content_item);
                generate_event(_event_message, "networking:online_files:manager: download succeeded");
            }
            m_tracker->enqueue_update(m_transfer);
        }
        else
        {
            m_transfer.set_status_failed();
            m_tracker->enqueue_delete(m_transfer);
            if (m_transfer.is_owner_user())
            {
                user_interface_error_manager_get()->post_toast(k_toast_file_transfer_failed);
            }
            generate_event(
                _event_error,
                "networking:online_files:manager: download failed (state: %s, error: %s)",
                c_online_file_transfer_download_with_client_async::get_state_string(task->get_error_state()),
                c_online_file_transfer_async_base::get_error_string(task->get_error()));
            switch_state(_state_idle);
        }
    }
}

void c_online_file_transfer_manager::exit_download(void)
{
    m_download.get();
}

bool c_online_file_transfer_manager::enter_decompress_file(void)
{
    bool success = false;
    if (network_blf_zlib_parameters_valid(m_zlib_parameters))
    {
        m_transfer.get_temp_file_reference(&m_temp_file_reference);
        m_transfer.get_download_target_file_reference(&m_target_file_reference);
        new (m_decompress_file.get()) c_network_blf_decompress_to_utility_drive_async(
            &m_zlib_parameters,
            m_input_buffer,
            k_online_file_transfer_io_buffer_size,
            m_output_buffer,
            k_online_file_transfer_io_buffer_size);
        success = true;
    }
    return success;
}

void c_online_file_transfer_manager::update_decompress_file(void)
{
    c_network_blf_decompress_to_utility_drive_async * task = m_decompress_file.get();
    if (!m_async_task.is_valid())
    {
        if (m_cancel_async.peek() == 0)
        {
            if (!c_network_blf_decompress_to_utility_drive_async::submit(
                task,
                &m_temp_file_reference,
                &m_target_file_reference,
                &m_cancel_async,
                &m_async_task))
            {
                generate_event(_event_error, "networking:online_files:manager: failed to submit decompress file task");
            }
        }
        else
        {
            switch_state(_state_idle);
        }
    }
    else if (m_async_task.is_busy())
    {
        m_transfer.set_progress(task->get_progress());
    }
    else if (m_async_task.is_complete())
    {
        m_transfer.set_progress(task->get_progress());
        if (m_async_task.get_result() != _async_pending_bool_false)
        {
            m_transfer.set_progress(1.0f);
            m_transfer.set_status_complete();
            m_tracker->enqueue_delete(m_transfer);
            if (m_transfer.is_owner_user())
            {
                s_content_item_metadata metadata;
                m_transfer.get_metadata(&metadata);
                user_interface_networking_notify_file_download_complete(&metadata);
            }
            generate_event(_event_message, "networking:online_files:manager: decompress file succeeded");
        }
        else if (m_cancel_async.peek() != 0)
        {
            m_tracker->enqueue_update(m_transfer);
            generate_event(_event_warning, "networking:online_files:manager: decompress file canceled");
        }
        else
        {
            m_transfer.set_status_failed();
            m_tracker->enqueue_delete(m_transfer);
            if (m_transfer.is_owner_user())
            {
                user_interface_error_manager_get()->post_toast(k_toast_file_transfer_failed);
            }
            generate_event(_event_error, "networking:online_files:manager: decompress file failed");
        }
        switch_state(_state_idle);
    }
}

void c_online_file_transfer_manager::exit_decompress_file(void)
{
    m_decompress_file.get();
}

bool c_online_file_transfer_manager::enter_decompress_content_item(void)
{
    e_controller_index controller_index = get_transfer_controller_index(m_transfer);
    bool success = false;
    if (controller_index != k_no_controller &&
        content_get_controller_state(controller_index) == _content_controller_state_ready)
    {
        c_static_wchar_string<128> display_name;
        m_transfer.get_temp_file_reference(&m_temp_file_reference);
        s_content_item_metadata metadata;
        m_transfer.get_metadata(&metadata);
        content_item_build_mini_metadata_from_metadata(&m_mini_metadata, &metadata);
        display_name.set(metadata.display.name);
        new (m_decompress_content_item.get()) c_content_create_close_item_async<c_decompress_to_content_item_async>(
            controller_index,
            &m_mini_metadata,
            &display_name,
            metadata.general.file_size,
            true,
            c_decompress_to_content_item_async(
                &m_zlib_parameters,
                m_input_buffer,
                k_online_file_transfer_io_buffer_size,
                m_output_buffer,
                k_online_file_transfer_io_buffer_size,
                &m_temp_file_reference));
        success = true;
    }
    return success;
}

void c_online_file_transfer_manager::update_decompress_content_item(void)
{
    c_content_create_close_item_async<c_decompress_to_content_item_async> * task = m_decompress_content_item.get();
    if (!m_async_task.is_valid())
    {
        if (m_cancel_async.peek() == 0)
        {
            if (!c_content_create_close_item_async<c_decompress_to_content_item_async>::submit(
                task,
                &m_cancel_async,
                &m_async_task))
            {
                generate_event(_event_error, "networking:online_files:manager: failed to submit decompress content item task");
            }
        }
        else
        {
            switch_state(_state_idle);
        }
    }
    else if (m_async_task.is_busy())
    {
        m_transfer.set_progress(task->get_inner_function().get_progress());
    }
    else if (m_async_task.is_complete())
    {
        m_transfer.set_progress(task->get_inner_function().get_progress());
        if (m_async_task.get_result() != _async_pending_bool_false)
        {
            m_transfer.set_progress(1.0f);
            m_transfer.set_status_complete();
            m_tracker->enqueue_delete(m_transfer);
            if (m_transfer.is_owner_user())
            {
                s_content_item_metadata metadata;
                m_transfer.get_metadata(&metadata);
                user_interface_networking_notify_file_download_complete(&metadata);
            }
            s_content_enumeration_result enumeration_result;
            enumeration_result.mini_metadata = m_mini_metadata;
            enumeration_result.platform_handle = *task->get_platform_handle();
            user_interface_content_broadcast_addition_change(
                get_transfer_controller_index(m_transfer),
                enumeration_result);
            generate_event(_event_message, "networking:online_files:manager: decompress content item succeeded");
        }
        else if (m_cancel_async.peek() != 0)
        {
            m_tracker->enqueue_update(m_transfer);
            generate_event(_event_warning, "networking:online_files:manager: decompress content item canceled");
        }
        else
        {
            m_transfer.set_status_failed();
            m_tracker->enqueue_delete(m_transfer);
            if (m_transfer.is_owner_user())
            {
                user_interface_error_manager_get()->post_toast(k_toast_file_transfer_failed);
            }
            generate_event(_event_error, "networking:online_files:manager: decompress content item failed");
        }
        switch_state(_state_idle);
    }
}

void c_online_file_transfer_manager::exit_decompress_content_item(void)
{
    m_decompress_content_item.get()->~c_content_create_close_item_async<c_decompress_to_content_item_async>();
}

void online_file_transfer_manager_memory_initialize(e_map_memory_configuration configuration)
{
    if (map_memory_configuration_is_main_menu(configuration))
    {
        g_transfer_manager.construct(online_file_transfer_tracker_get(), &g_http_client);
    }
}

void online_file_transfer_manager_memory_dispose(void)
{
    if (g_transfer_manager.alive())
    {
        g_transfer_manager.destruct();
    }
}

void online_file_transfer_manager_update(void)
{
    if (g_transfer_manager.alive())
    {
        g_transfer_manager.get()->update();
    }
}

bool online_file_transfer_manager_start(void)
{
    bool started = false;
    if (g_transfer_manager.alive())
    {
        g_transfer_manager.get()->start();
        started = true;
    }
    return started;
}

bool online_file_transfer_manager_stop(void)
{
    bool stopped = false;
    if (g_transfer_manager.alive())
    {
        g_transfer_manager.get()->stop();
        stopped = true;
    }
    return stopped;
}

void online_file_transfer_manager_set_upstream_quota(long bytes_per_second)
{
    long upstream_quota = g_test_upstream_quota_override != NONE ? g_test_upstream_quota_override : bytes_per_second;
    g_http_client.set_upstream_quota(upstream_quota);
}

bool online_file_transfer_manager_processing_system_transfers(void)
{
    bool processing = false;
    if (g_transfer_manager.alive())
    {
        c_online_file_transfer_manager const * manager = g_transfer_manager.get_const();
        if (game_in_progress() &&
            game_is_ui_shell() &&
            g_shared_files_enable &&
            manager->is_running() &&
            online_is_connected_to_live())
        {
            c_online_file_transfer const * transfer = manager->get_transfer();
            processing = transfer->is_valid() && transfer->is_owner_system();
        }
    }
    return processing;
}

c_online_file_transfer const * online_file_transfer_manager_get_transfer(void)
{
    c_online_file_transfer const * transfer = NULL;
    if (g_transfer_manager.alive())
    {
        transfer = g_transfer_manager.get_const()->get_transfer();
    }
    return transfer;
}

void online_file_transfer_manager_delete_transfer(c_online_file_transfer const * transfer)
{
    assert_tag_debug_untracked_jul_11_2011(1401, transfer);
    assert_tag_debug_untracked_jul_11_2011(1402, transfer->is_valid());
    if (g_transfer_manager.alive())
    {
        g_transfer_manager.get()->delete_transfer(transfer);
    }
    else
    {
        generate_event(_event_critical, "networking:online_files:manager: manager not available; can't delete transfer!");
    }
}

void online_file_transfer_manager_set_test_upstream_quota_override(long bytes_per_second)
{
    g_test_upstream_quota_override = bytes_per_second;
    g_http_client.set_upstream_quota(g_test_upstream_quota_override);
}

/* ---------- private code */

e_controller_index get_transfer_controller_index(c_online_file_transfer const & transfer)
{
    e_controller_index result = k_no_controller;
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        c_controller_interface const * controller = controller_get(controller_index);
        if (controller->is_signed_in_to_live())
        {
            if (transfer.get_owner() == s_online_file_transfer_types::_owner_system ||
                controller->get_player_xuid() == transfer.get_user_xuid())
            {
                result = controller_index;
                break;
            }
        }
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

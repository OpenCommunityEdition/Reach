/* ---------- headers */

#include <xtl.h>
#include <string.h>

#include "omaha\saved_games\storage_device.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\storage_device_manager.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\storage_device.cpp"

/* ---------- constants */

enum
{
    _string_id_dialog_no_storage_device_chosen = 0x203CB,
    _string_id_error_invalid_storage_device = 0x40003,
};

/* ---------- prototypes */

extern unsigned long online_guide_show_device_selector_ui(
    e_controller_index controller_index,
    unsigned long bytes_requested,
    bool force_show_ui,
    unsigned long * device_id,
    void * overlapped);

extern c_cui_dialog_reference * user_interface_controller_get_no_storage_device_chosen_reference(void);

/* ---------- public code */

unsigned long c_storage_device_selector_overlapped_task::start(void * overlapped)
{
    unsigned long result = 0;

    assert_tag_debug_untracked_jul_11_2011(34, VALID_CONTROLLER(m_controller_index));
    assert_tag_debug_untracked_jul_11_2011(35, m_storage_device!=NULL);
    assert_tag_debug_untracked_jul_11_2011(36, m_device_id!=NULL);

    m_storage_device->set_device_selection_cancelled(false);
    result = online_guide_show_device_selector_ui(
        m_controller_index,
        m_bytes_requested,
        m_force_show_ui,
        m_device_id,
        overlapped);

    return result;
}

void c_storage_device::set_device_selection_cancelled(bool cancelled)
{
    m_flags.set(_storage_device_flag_selection_cancelled, cancelled);
}

void c_storage_device_selector_overlapped_task::success(unsigned long return_result)
{
    c_overlapped_task::success(return_result);
    m_storage_device->storage_device_selection_succeeded(return_result);
}

void c_storage_device_selector_overlapped_task::failure(
    unsigned long calling_result,
    unsigned long overlapped_error,
    unsigned long overlapped_extended_error)
{
    if (overlapped_error == ERROR_CANCELLED ||
        (overlapped_error == ERROR_FUNCTION_FAILED && overlapped_extended_error == ERROR_CANCELLED))
    {
        c_cui_dialog_reference * dialog_reference = user_interface_controller_get_no_storage_device_chosen_reference();
        m_storage_device->storage_device_selection_cancelled();
        generate_event(_event_message, "storage: user cancelled out of storage device selection");
        if (!cui_screen_manager_available() || dialog_reference == NULL)
        {
            generate_event(_event_error, "storage: Device selector task failed but we couldn't alert the user because we're between levels!");
        }
        else
        {
            c_game_tag_defense_push_scope outer(false);
            c_cui_screen_parameters options(_console_window, get_controller_index());
            c_cui_dialog_parameters dialog_parameters;
            cui_dialog_parameters_load(_string_id_dialog_no_storage_device_chosen, &dialog_parameters);
            dialog_parameters.dialog_result_callback = storage_device_manager_handle_dialog_result_message;
            if (!dialog_reference->create(cui_screen_manager_get(), &options, &dialog_parameters))
            {
                generate_event(_event_error, "ui: failed to create dialog reference for storage device opportunity");
            }
        }
    }
    else
    {
        c_overlapped_task::failure(calling_result, overlapped_error, overlapped_extended_error);
        m_storage_device->storage_device_selection_failed();
    }
}

e_controller_index c_storage_device_selector_overlapped_task::get_controller_index(void) const
{
    return m_controller_index;
}

void c_storage_device_selector_overlapped_task::initialize(
    c_storage_device * storage_device,
    e_controller_index controller_index,
    unsigned long bytes_requested,
    unsigned long * device_id)
{
    assert_tag_debug_untracked_jul_11_2011(105, storage_device!=NULL);
    assert_tag_debug_untracked_jul_11_2011(106, VALID_CONTROLLER(controller_index) || controller_index==k_no_controller);
    assert_tag_debug_untracked_jul_11_2011(107, device_id!=NULL);

    m_storage_device = storage_device;
    m_controller_index = controller_index;
    m_bytes_requested = bytes_requested;
    m_device_id = device_id;

    c_controller_interface * controller = controller_get(controller_index);
    m_force_show_ui = controller->get_storage_device_selection_performed() || controller->get_always_show_device_selector_ui();
}

c_storage_device::c_storage_device(void) :
    m_flags(0),
    m_device_id(k_storage_device_invalid_id),
    m_controller_index(k_no_controller),
    m_device_selector_task(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 131)
{
}

c_storage_device_selector_overlapped_task::c_storage_device_selector_overlapped_task(char const * file, long line) :
    c_overlapped_task(file, line)
{
}

char const * c_storage_device_selector_overlapped_task::get_context_string(void) const
{
    return "XShowDeviceSelectorUI";
}

void c_storage_device::select_device(unsigned long bytes_requested)
{
    if (is_being_selected())
    {
        generate_event(_event_warning, "storage: already selecting storage device for controller #%d", get_controller_index());
    }
    else
    {
        release();
        m_device_selector_task.initialize(this, get_controller_index(), bytes_requested, &m_device_id);
        if (overlapped_task_start_internal(&m_device_selector_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 152))
        {
            c_controller_interface * controller = controller_get(get_controller_index());
            controller->set_storage_device_selection_performed(true);
        }
        else
        {
            generate_event(_event_error, "storage: failed to start device selector task for controller index #%ld", get_controller_index());
        }
    }
}

e_controller_index c_storage_device::get_controller_index(void) const
{
    return m_controller_index;
}

void c_storage_device::storage_device_selection_succeeded(unsigned long result)
{
    e_storage_device_type batch = _storage_device_type_invalid;
    unsigned __int64 total_bytes;
    unsigned __int64 free_bytes;
    wchar_t first[k_storage_device_max_name_length];
    bool high;

    high = get_device_data(
        get_device_id(),
        &batch,
        &total_bytes,
        &free_bytes,
        first,
        k_storage_device_max_name_length);

    if (get_is_alpha_version() && batch != _storage_device_type_hard_drive)
    {
        user_interface_error_manager_get()->post_error(_string_id_error_invalid_storage_device, get_controller_index(), false);
        controller_get(get_controller_index())->set_storage_device_selection_performed(false);
        release();
        high = false;
    }

    m_flags.set(_storage_device_flag_valid, high);

    if (is_valid())
    {
        c_player_profile_interface * world;
        c_cui_dialog_reference * dialog_reference;
        char pending[k_storage_device_max_name_length];
        long extent;
        wchar_string_to_ascii_string(first, pending, k_storage_device_max_name_length, &extent);
        generate_event(_event_status, "storage: mounted storage device '%s' for controller #%d", pending, get_controller_index());

        world = controller_get(get_controller_index())->get_player_profile_interface_writable();
        if (world != NULL)
        {
            world->mark_for_update_to_storage();
        }

        dialog_reference = user_interface_controller_get_no_storage_device_chosen_reference();
        if (dialog_reference != NULL)
        {
            dialog_reference->destroy();
        }
    }
    else
    {
        generate_event(_event_warning, "storage: successfully mounted storage device for controller #%d but it appears to be invalid!!!", get_controller_index());
    }
}

bool c_storage_device::is_valid(void) const
{
    return m_flags.test(_storage_device_flag_valid);
}

void c_storage_device::storage_device_selection_failed(void)
{
    if (VALID_CONTROLLER(m_controller_index))
    {
        c_controller_interface * controller = controller_get(m_controller_index);
        controller->set_storage_device_selection_performed(false);
    }
    release();
}

void c_storage_device::storage_device_selection_cancelled(void)
{
    release();
    set_device_selection_cancelled(true);
}

void c_storage_device::release(void)
{
    m_flags.set(_storage_device_flag_valid, false);
    m_device_id = k_storage_device_invalid_id;
}

e_storage_device_type c_storage_device::get_device_type(void) const
{
    e_storage_device_type device_type;
    if (!get_device_data(get_device_id(), &device_type, NULL, NULL, NULL, 0))
    {
        device_type = _storage_device_type_invalid;
    }
    return device_type;
}

unsigned long c_storage_device::get_device_id(void) const
{
    return m_device_id;
}

unsigned __int64 c_storage_device::get_total_storage_bytes(void) const
{
    unsigned __int64 total_bytes;
    if (!get_device_data(get_device_id(), NULL, &total_bytes, NULL, NULL, 0))
    {
        total_bytes = 0;
    }
    return total_bytes;
}

unsigned __int64 c_storage_device::get_total_free_bytes(void) const
{
    unsigned __int64 free_bytes;
    if (!get_device_data(get_device_id(), NULL, NULL, &free_bytes, NULL, 0))
    {
        free_bytes = 0;
    }
    return free_bytes;
}

wchar_t * c_storage_device::get_display_name(wchar_t * display_name, long maximum_characters) const
{
    assert_tag_debug_untracked_jul_11_2011(320, display_name!=NULL && maximum_characters>0);
    if (!get_device_data(get_device_id(), NULL, NULL, NULL, display_name, maximum_characters))
    {
        *display_name = 0;
    }
    return display_name;
}

bool c_storage_device::get_device_data(
    unsigned long device_id,
    e_storage_device_type * out_device_type,
    unsigned __int64 * out_total_bytes,
    unsigned __int64 * out_free_bytes,
    wchar_t * out_display_name,
    long display_name_length)
{
    bool success = false;
    if (device_id != k_storage_device_invalid_id)
    {
        XDEVICE_DATA device_data = { 0 };
        device_data.DeviceID = device_id;
        unsigned long error = XContentGetDeviceData(device_id, &device_data);
        switch (error)
        {
        case ERROR_SUCCESS:
            success = true;
            if (out_device_type != NULL)
            {
                switch (device_data.DeviceType)
                {
                case XCONTENTDEVICETYPE_HDD:
                    *out_device_type = _storage_device_type_hard_drive;
                    break;
                case XCONTENTDEVICETYPE_MU:
                    *out_device_type = _storage_device_type_none;
                    break;
                default:
                    *out_device_type = _storage_device_type_invalid;
                    break;
                }
            }
            if (out_total_bytes != NULL)
            {
                *out_total_bytes = device_data.ulDeviceBytes;
            }
            if (out_free_bytes != NULL)
            {
                *out_free_bytes = device_data.ulDeviceFreeBytes;
            }
            if (out_display_name != NULL && display_name_length > 0)
            {
                ustrnzcpy(out_display_name, device_data.wszFriendlyName, display_name_length);
            }
            break;

        case ERROR_DEVICE_NOT_CONNECTED:
            generate_event(_event_warning, "content_catalogue: XContentGetDeviceData() failed with ERROR_DEVICE_NOT_CONNECTED for device id #%ld", device_id);
            break;

        default:
            generate_event(_event_warning, "content_catalogue: XContentGetDeviceData() failed with 0x%08lX for device id #%ld", device_id);
            break;
        }
    }
    return success;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

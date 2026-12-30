/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\interface\waypoint_profile_manager.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\cseries\async_xoverlapped_memory.h"
#include "omaha\interface\c_controller.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>
#include <xtl.h>

/* ---------- constants */

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\waypoint_profile_manager.cpp"

enum
{
    k_waypoint_profile_setting_id = 0x63E83FFF,
    k_waypoint_profile_title_id = 0x4D5308CE,
    k_waypoint_profile_min_version = 0xCA0004
};

static unsigned long const k_waypoint_profile_setting_ids[1] =
{
    k_waypoint_profile_setting_id
};

/* ---------- definitions */

struct s_waypoint_profile_header
{
    unsigned long version;
    unsigned long flags;
};

/* ---------- prototypes */

void waypoint_profile_manager_initialize_controller(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
void waypoint_profile_manager_update_read_task(void);

/* ---------- globals */

static s_waypoint_manager_globals waypoint_manager_globals;

/* ---------- public code */

void waypoint_profile_manager_initialize(void)
{
    waypoint_manager_globals.read_task = new (
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        158,
        _overlapped_allocation_marker) c_waypoint_profile_read_overlapped_task(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 158);
    vassert_tag_debug_untracked_jul_11_2011(159, waypoint_manager_globals.read_task != NULL, "waypoint_manager_globals.read_task");
    controller_change_notification_register(&waypoint_manager_globals.controller_monitor);
    waypoint_manager_globals.initialized = true;
}

c_waypoint_profile_read_overlapped_task::c_waypoint_profile_read_overlapped_task(char const * file, long line) :
    c_overlapped_task(file, line)
{
}

char const * c_waypoint_profile_read_overlapped_task::get_context_string(void) const
{
    return "Waypoint XUserReadProfileSettings";
}

unsigned long c_waypoint_profile_read_overlapped_task::start(void * platform_handle)
{
    unsigned long result;
    {
        unsigned long required_bytes = 0;
        unsigned long hr = XUserReadProfileSettings(
            k_waypoint_profile_title_id,
            m_controller_index,
            1,
            k_waypoint_profile_setting_ids,
            &required_bytes,
            NULL,
            NULL);
        vassert_tag_debug_untracked_jul_11_2011(55, hr == ERROR_INSUFFICIENT_BUFFER, "hr==ERROR_INSUFFICIENT_BUFFER");
        assert_tag_debug_untracked_jul_11_2011(56, required_bytes <= sizeof(m_result_buffer));
    }

    result = controller_get(m_controller_index)->is_signed_in_to_machine()
        ? XUserReadProfileSettings(
            k_waypoint_profile_title_id,
            m_controller_index,
            1,
            k_waypoint_profile_setting_ids,
            &m_result_buffer_size,
            reinterpret_cast<XUSER_READ_PROFILE_SETTING_RESULT *>(m_result_buffer),
            static_cast<XOVERLAPPED *>(platform_handle))
        : E_FAIL;
    return result;
}

void waypoint_profile_manager_update(void)
{
    if (waypoint_manager_globals.initialized)
    {
        waypoint_profile_manager_update_read_task();
    }
}

void waypoint_profile_manager_dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(183, waypoint_manager_globals.initialized);
    overlapped_task_block_until_finished(waypoint_manager_globals.read_task);
    waypoint_manager_globals.read_task->reset();
    overlapped_track_delete(waypoint_manager_globals.read_task);
    bool unregistration_success = controller_change_notification_unregister(&waypoint_manager_globals.controller_monitor);
    assert_tag_debug_untracked_jul_11_2011(193, unregistration_success);
    waypoint_manager_globals.initialized = false;
}

bool waypoint_profile_manager_get_controller_data(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index,
    s_waypoint_controller_data * out_controller_data)
{
    bool result = false;

    if (waypoint_manager_globals.initialized
        && waypoint_manager_globals.controller_monitor.controller_being_monitored(controller_index))
    {
        s_waypoint_manager_internal_controller_data * controller_data = &waypoint_manager_globals.controllers[controller_index];
        if (controller_data->flags.test(_waypoint_manager_controller_data_valid_bit))
        {
            *out_controller_data = controller_data->data;
            result = true;
        }
    }

    return result;
}

void waypoint_profile_manager_set_unlock_flag(e_controller_index controller_index, long flag_index, bool value)
{
    if (waypoint_manager_globals.initialized)
    {
        if (!waypoint_manager_globals.controller_monitor.controller_being_monitored(controller_index))
        {
            generate_event(_event_warning, "networking:waypoint: controller %d not signed in", controller_index);
        }
        else
        {
            s_waypoint_manager_internal_controller_data * controller_data = &waypoint_manager_globals.controllers[controller_index];
            if (!controller_data->flags.test(_waypoint_manager_controller_data_valid_bit))
            {
                generate_event(_event_warning, "networking:waypoint: controller %d not valid", controller_index);
            }
            else if (flag_index < 0 || flag_index >= k_waypoint_profile_unlock_flags_count)
            {
                generate_event(_event_warning, "networking:waypoint: flag %d not valid", flag_index);
            }
            else
            {
                generate_event(
                    _event_warning,
                    "networking:waypoint: set flag %d for controller %d to %s",
                    flag_index,
                    controller_index,
                    value ? "TRUE" : "FALSE");
                controller_data->data.unlock_flags.set(static_cast<e_waypoint_profile_unlock_flags>(flag_index), value);
            }
        }
    }
}

void waypoint_profile_manager_initialize_controller(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
{
    s_waypoint_manager_internal_controller_data * controller_data = &waypoint_manager_globals.controllers[controller_index];
    memset(controller_data, 0, sizeof(s_waypoint_manager_internal_controller_data));
}

void waypoint_profile_manager_update_read_task(void)
{
    e_overlapped_task_state task_state = waypoint_manager_globals.read_task->get_task_state();
    if (task_state != _overlapped_task_state_none && !waypoint_manager_globals.read_task->busy())
    {
        e_controller_index controller_index = waypoint_manager_globals.read_task->get_controller_index();
        unsigned __int64 controller_xuid = waypoint_manager_globals.read_task->get_controller_xuid();
        if (!waypoint_manager_globals.controller_monitor.controller_being_monitored(controller_index))
        {
        }
        else
        {
            if (waypoint_manager_globals.controller_monitor.controller_get_xuid(controller_index) != controller_xuid)
            {
                generate_event(
                    _event_warning,
                    "networking:waypoint: read complete, but with different controller xuid [cont %d]",
                    controller_index);
            }
            else
            {
                s_waypoint_manager_internal_controller_data * controller_data = &waypoint_manager_globals.controllers[controller_index];
                if (task_state != _overlapped_task_state_succeeded)
                {
                    generate_event(_event_message, "networking:waypoint: read failed for controler %d", controller_index);
                }
                else
                {
                    XUSER_READ_PROFILE_SETTING_RESULT const * results =
                        reinterpret_cast<XUSER_READ_PROFILE_SETTING_RESULT const *>(waypoint_manager_globals.read_task->get_results());
                    generate_event(
                        _event_message,
                        "networking:waypoint: read succeeded for controler %d [%d returned]",
                        controller_index,
                        results->dwSettingsLen);
                    for (unsigned long setting_index = 0; setting_index < results->dwSettingsLen; setting_index++)
                    {
                        XUSER_PROFILE_SETTING const * setting = &results->pSettings[setting_index];
                        if (setting->source == XSOURCE_TITLE
                            && setting->data.type == XUSER_DATA_TYPE_BINARY
                            && setting->dwSettingId == k_waypoint_profile_setting_id
                            && setting->data.binary.pbData != NULL
                            && setting->data.binary.cbData >= sizeof(s_waypoint_profile_header))
                        {
                            s_waypoint_profile_header const * header =
                                reinterpret_cast<s_waypoint_profile_header const *>(setting->data.binary.pbData);
                            if (header->version < k_waypoint_profile_min_version)
                            {
                                generate_event(
                                    _event_message,
                                    "networking:waypoint: found block for controller %d, but has invalid version %d",
                                    controller_index,
                                    header->version);
                            }
                            else
                            {
                                unsigned short raw_flags = static_cast<unsigned short>(header->flags);
                                unsigned short flags = static_cast<unsigned short>(raw_flags >> 3);
                                controller_data->data.unlock_flags.set_unsafe(flags);
                                generate_event(
                                    _event_message,
                                    "networking:waypoint: read flags fopr controller %d [%s/%d]",
                                    controller_index,
                                    controller_data->data.unlock_flags.to_string().get_string(),
                                    header->version);
                            }
                            break;
                        }
                    }
                }
                controller_data->flags.set(_waypoint_manager_controller_data_valid_bit, true);
            }
        }
        waypoint_manager_globals.read_task->reset();
    }

    if (waypoint_manager_globals.read_task->get_task_state() == _overlapped_task_state_none)
    {
        for (e_controller_index controller_index = first_controller();
            controller_index != k_no_controller;
            controller_index = next_controller(controller_index))
        {
            if (waypoint_manager_globals.controller_monitor.controller_being_monitored(controller_index))
            {
                s_waypoint_manager_internal_controller_data * controller_data = &waypoint_manager_globals.controllers[controller_index];
                if (controller_data->flags.test(_waypoint_manager_controller_data_pending_read_bit))
                {
                    assert_tag_debug_untracked_jul_11_2011(382, !controller_data->flags.test(_waypoint_manager_controller_data_valid_bit));
                    waypoint_manager_globals.read_task->initialize(
                        controller_index,
                        waypoint_manager_globals.controller_monitor.controller_get_xuid(controller_index));
                    if (overlapped_task_start_internal(
                        waypoint_manager_globals.read_task,
                        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                        388))
                    {
                        generate_event(_event_message, "networking:waypoint: launched read task for controller %d", controller_index);
                        controller_data->flags.set(_waypoint_manager_controller_data_pending_read_bit, false);
                    }
                    else
                    {
                        generate_event(_event_warning, "networking:waypoint: failed to launch read task for controller %d", controller_index);
                        waypoint_manager_globals.read_task->reset();
                    }
                    break;
                }
            }
        }
    }
}

void c_waypoint_profile_read_overlapped_task::initialize(e_controller_index controller_index, unsigned __int64 controller_xuid)
{
    m_controller_index = controller_index;
    m_controller_xuid = controller_xuid;
    memset(m_result_buffer, 0, sizeof(m_result_buffer[0]));
    m_result_buffer_size = sizeof(m_result_buffer);
}

e_controller_index c_waypoint_profile_read_overlapped_task::get_controller_index(void) const
{
    return m_controller_index;
}

unsigned __int64 c_waypoint_profile_read_overlapped_task::get_controller_xuid(void) const
{
    return m_controller_xuid;
}

unsigned char const * c_waypoint_profile_read_overlapped_task::get_results(void) const
{
    return m_result_buffer;
}

bool c_waypoint_profile_controller_monitor::controller_should_be_monitored(
    e_controller_index controller_index,
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    bool result = false;
    result = flags.test(_controller_monitor_flag_1_bit) && !flags.test(_controller_monitor_guest_bit);
    return result;
}

void c_waypoint_profile_controller_monitor::handle_controller_sign_in(e_controller_index controller_index)
{
    s_waypoint_manager_internal_controller_data * controller_data = &waypoint_manager_globals.controllers[controller_index];
    generate_event(_event_message, "networking:waypoint: controller %d being tracked for waypoint", controller_index);
    waypoint_profile_manager_initialize_controller(controller_index);
    controller_data->flags.set(_waypoint_manager_controller_data_pending_read_bit, true);
}

void c_waypoint_profile_controller_monitor::handle_controller_sign_out(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:waypoint: controller %d no longer being tracked for waypoint", controller_index);
    waypoint_profile_manager_initialize_controller(controller_index);
}

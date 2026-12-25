/* ---------- headers */

#include "omaha\networking\logic\network_friends.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\cseries\async_xoverlapped_memory.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\networking\online\online_friend_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <new>
#include <string.h>

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_friends.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_network_friends_globals * network_friends_globals = NULL;

/* ---------- public code */

bool network_friends_initialize(void)
{
    return true;
}

void network_friends_memory_initialize(e_map_memory_configuration configuration)
{
    if (configuration == _map_memory_configuration_main_menu)
    {
        network_friends_initialize_internal();
    }
}

void network_friends_memory_dispose(void)
{
    network_friends_dispose();
}

void network_friends_update(void)
{
    if (network_friends_globals)
    {
        network_friends_update_enumeration();
    }
}

void network_friends_dispose(void)
{
    if (network_friends_globals)
    {
        network_friends_dispose_internal();
    }
}

bool network_friends_notify_controller_friend_state_changed(unsigned __int64 controller_xuid)
{
    bool result = false;

    if (network_friends_globals)
    {
        for (e_controller_index controller_index = first_controller();
            controller_index != k_no_controller;
            controller_index = next_controller(controller_index))
        {
            s_network_friend_controller * friend_controller = &network_friends_globals->controllers[controller_index];

            if (network_friends_globals->controller_monitor.controller_being_monitored(controller_index) &&
                network_friends_globals->controller_monitor.controller_get_xuid(controller_index) == controller_xuid)
            {
                friend_controller->flags.set(_network_friend_controller_friends_dirty_bit, true);
                result = true;
            }
        }
    }

    return result;
}

bool network_friends_get_friend_count(unsigned __int64 controller_xuid, long * friend_count)
{
    bool result = false;

    *friend_count = 0;

    if (network_friends_globals)
    {
        for (e_controller_index controller_index = first_controller();
            controller_index != k_no_controller;
            controller_index = next_controller(controller_index))
        {
            s_network_friend_controller const * friend_controller = &network_friends_globals->controllers[controller_index];

            if (network_friends_globals->controller_monitor.controller_being_monitored(controller_index) &&
                network_friends_globals->controller_monitor.controller_get_xuid(controller_index) == controller_xuid)
            {
                *friend_count = friend_controller->friend_count;
                result = true;
                break;
            }
        }
    }

    return result;
}

bool network_friends_get_friend(unsigned __int64 controller_xuid, long friend_index, s_online_friend * online_friend)
{
    bool result = false;

    memset(online_friend, 0, sizeof(*online_friend));

    if (network_friends_globals)
    {
        for (e_controller_index controller_index = first_controller();
            controller_index != k_no_controller;
            controller_index = next_controller(controller_index))
        {
            s_network_friend_controller const * friend_controller = &network_friends_globals->controllers[controller_index];

            if (network_friends_globals->controller_monitor.controller_being_monitored(controller_index) &&
                network_friends_globals->controller_monitor.controller_get_xuid(controller_index) == controller_xuid)
            {
                assert_tag_debug_untracked_jul_11_2011(188, VALID_INDEX(friend_index, friend_controller->friend_count));
                *online_friend = friend_controller->friends[friend_index];
                result = true;
                break;
            }
        }
    }

    return result;
}

/* ---------- private code */

void network_friends_initialize_internal(void)
{
    assert_tag_debug_untracked_jul_11_2011(213, !network_friends_globals);
    network_friends_globals = static_cast<s_network_friends_globals *>(_physical_memory_malloc(
        _memory_stage_map_type_configuration,
        "network-friends",
        sizeof(s_network_friends_globals),
        1,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        214));
    assert_tag_debug_untracked_jul_11_2011(215, network_friends_globals);
    network_friends_initialize_state();

    network_friends_globals->friend_enumeration_task =
        new (__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 219, _overlapped_allocation_marker)
            c_online_friends_enumerate_task(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 219);
    assert_tag_debug_untracked_jul_11_2011(220, network_friends_globals->friend_enumeration_task);
    network_friends_register_online_user_notification();
}

void network_friends_initialize_state(void)
{
    memset(network_friends_globals, 0, sizeof(*network_friends_globals));
}

void network_friends_dispose_internal(void)
{
    assert_tag_debug_untracked_jul_11_2011(230, network_friends_globals);
    network_friends_unregister_online_user_notification();

    overlapped_task_block_until_finished(network_friends_globals->friend_enumeration_task);
    network_friends_globals->friend_enumeration_task->reset();
    overlapped_track_delete(network_friends_globals->friend_enumeration_task);

    physical_memory_free(network_friends_globals);
    network_friends_globals = NULL;
}

bool c_friends_controller_monitor::controller_should_be_monitored(
    e_controller_index controller_index,
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    bool result = false;

    result = flags.test(_controller_monitor_signed_in_to_live_bit) && !flags.test(_controller_monitor_guest_bit);

    return result;
}

void c_friends_controller_monitor::handle_controller_sign_in(e_controller_index controller_index)
{
    s_network_friend_controller * friend_controller = &network_friends_globals->controllers[controller_index];

    generate_event(_event_message, "networking:friends: controller %d being tracked for friends", controller_index);
    friend_controller->flags.set(_network_friend_controller_friends_dirty_bit, true);
}

void c_friends_controller_monitor::handle_controller_sign_out(e_controller_index controller_index)
{
    s_network_friend_controller * friend_controller = &network_friends_globals->controllers[controller_index];

    generate_event(_event_message, "networking:friends: controller %d no longer tracked for friends", controller_index);
    memset(friend_controller, 0, sizeof(*friend_controller));
}

void network_friends_register_online_user_notification(void)
{
    assert_tag_debug_untracked_jul_11_2011(288, network_friends_globals);

    new (&network_friends_globals->controller_monitor) c_friends_controller_monitor;
    controller_change_notification_register(&network_friends_globals->controller_monitor);
}

void network_friends_unregister_online_user_notification(void)
{
    bool unregistration_success = controller_change_notification_unregister(&network_friends_globals->controller_monitor);

    assert_tag_debug_untracked_jul_11_2011(303, unregistration_success);
}

void network_friends_update_enumeration(void)
{
    e_overlapped_task_state task_state = network_friends_globals->friend_enumeration_task->get_task_state();

    if (task_state != _overlapped_task_state_none && !network_friends_globals->friend_enumeration_task->busy())
    {
        e_controller_index controller_index = network_friends_globals->friend_enumeration_task->get_controller_index();
        s_network_friend_controller * enumerated_friend_controller = &network_friends_globals->controllers[controller_index];

        if (!network_friends_globals->controller_monitor.controller_being_monitored(controller_index))
        {
            // the controller stopped being tracked during the enumeration, so its results are no longer wanted
        }
        else if (network_friends_globals->controller_monitor.controller_get_xuid(controller_index) != network_friends_globals->friend_enumeration_xuid)
        {
            generate_event(
                _event_message,
                "networking:friends: friends enumeration complete, but with different controller xuid [cont %d]",
                controller_index);
        }
        else if (task_state != _overlapped_task_state_succeeded)
        {
            generate_event(
                _event_warning,
                "networking:friends: friends enumeration failed for controller %d, marking dirty again",
                controller_index);
            enumerated_friend_controller->friend_count = 0;
            enumerated_friend_controller->flags.set(_network_friend_controller_friends_dirty_bit, true);
        }
        else
        {
            long friend_count = network_friends_globals->friend_enumeration_task->get_friends_count();

            enumerated_friend_controller->friend_count = 0;

            for (long friend_index = 0; friend_index < friend_count; friend_index++)
            {
                s_online_friend online_friend;

                memset(&online_friend, 0, sizeof(online_friend));
                network_friends_globals->friend_enumeration_task->get_friend_absolute_index(friend_index, &online_friend);

                if (online_friend_is_actual_friend(&online_friend))
                {
                    enumerated_friend_controller->friends[enumerated_friend_controller->friend_count] = online_friend;
                    enumerated_friend_controller->friend_count++;
                }
            }
        }

        network_friends_globals->friend_enumeration_xuid = 0;
        network_friends_globals->friend_enumeration_task->reset();
    }

    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        s_network_friend_controller * friend_controller = &network_friends_globals->controllers[controller_index];

        if (network_friends_globals->controller_monitor.controller_being_monitored(controller_index) &&
            network_friends_globals->controller_monitor.controller_get_monitored_time_milliseconds(controller_index) >
                k_network_friends_minimum_monitored_time_milliseconds &&
            friend_controller->flags.test(_network_friend_controller_friends_dirty_bit) &&
            network_friends_globals->friend_enumeration_task->get_task_state() == _overlapped_task_state_none)
        {
            network_friends_globals->friend_enumeration_task->initialize(controller_index);

            if (overlapped_task_start_internal(network_friends_globals->friend_enumeration_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 388))
            {
                friend_controller->flags.set(_network_friend_controller_friends_dirty_bit, false);
                network_friends_globals->friend_enumeration_xuid =
                    network_friends_globals->controller_monitor.controller_get_xuid(controller_index);
            }
            else
            {
                generate_event(
                    _event_warning,
                    "networking:friends: failed to launch friend enumeration task for controller %d",
                    controller_index);
                network_friends_globals->friend_enumeration_task->reset();
            }
        }
    }
}

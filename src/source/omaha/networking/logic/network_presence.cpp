#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_presence.cpp"

/* ---------- headers */

#include "omaha\networking\logic\network_presence.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <new>
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void network_presence_initialize_internal(void);
void network_presence_initialize_state(void);
void network_presence_dispose_internal(void);
void network_presence_update_enumeration(void);
void network_presence_register_online_user_notification(void);
void network_presence_unregister_online_user_notification(void);

/* ---------- globals */

static s_network_presence_globals * network_presence_globals = NULL;

/* ---------- public code */

bool network_presence_initialize(void)
{
    online_presence_initialize(k_maximum_online_presence_players);
    return true;
}

void network_presence_memory_initialize(e_map_memory_configuration memory_configuration)
{
    if (memory_configuration == _map_memory_configuration_main_menu)
    {
        network_presence_initialize_internal();
    }
}

void network_presence_memory_dispose(void)
{
    network_presence_dispose();
}

void network_presence_update(void)
{
    if (network_presence_globals)
    {
        network_presence_update_enumeration();
    }
}

void network_presence_dispose(void)
{
    if (network_presence_globals)
    {
        network_presence_dispose_internal();
    }
}

bool network_presence_set_desired_players(unsigned __int64 controller_xuid, long desired_player_count, unsigned __int64 const * desired_players)
{
    bool success = false;

    if (desired_player_count > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(141, desired_players);
    }

    if (network_presence_globals)
    {
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            s_network_presence_controller * presence_controller = &network_presence_globals->controllers[controller_index];

            if (network_presence_globals->controller_monitor.controller_being_monitored(controller_index) &&
                network_presence_globals->controller_monitor.controller_get_xuid(controller_index) == controller_xuid)
            {
                assert_tag_debug_untracked_jul_11_2011(155, VALID_COUNT(desired_player_count, NUMBEROF(presence_controller->desired_presence_players)));

                if (desired_player_count == presence_controller->desired_presence_player_count &&
                    (desired_player_count == 0 ||
                    memcmp(desired_players, presence_controller->desired_presence_players.get_elements(), sizeof(unsigned __int64) * desired_player_count) == 0))
                {
                    success = true;
                }
                else
                {
                    if (presence_controller->desired_presence_player_count > 0)
                    {
                        if (!online_presence_unsubscribe(controller_index, presence_controller->desired_presence_player_count, presence_controller->desired_presence_players.get_elements()))
                        {
                            generate_event(_event_warning, "networking:presence: failed to unsubscribe %d players from controller %d", presence_controller->desired_presence_player_count, controller_index);
                        }
                        else
                        {
                            presence_controller->desired_presence_player_count = 0;
                            presence_controller->desired_presence_players.set_memory(0);
                        }
                    }

                    if (desired_player_count > 0 && !online_presence_subscribe(controller_index, desired_player_count, desired_players))
                    {
                        generate_event(_event_warning, "networking:presence: failed to subscribe %d players from controller %d", desired_player_count, controller_index);
                    }
                    else
                    {
                        presence_controller->desired_presence_player_count = desired_player_count;
                        presence_controller->flags.clear();
                        presence_controller->subscription_time = network_time_get();

                        if (presence_controller->desired_presence_player_count > 0)
                        {
                            memcpy(presence_controller->desired_presence_players.get_elements(), desired_players, sizeof(unsigned __int64) * desired_player_count);
                            presence_controller->flags.set(_network_presence_controller_recently_subscribed_bit, true);
                            presence_controller->flags.set(_network_presence_controller_dirty_bit, true);
                        }

                        success = true;
                    }
                }

                break;
            }
        }
    }

    return success;
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

bool network_presence_get_available_player_count(unsigned __int64 controller_xuid, long * player_count)
{
    bool success = false;

    if (network_presence_globals)
    {
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            if (network_presence_globals->controller_monitor.controller_being_monitored(controller_index) &&
                network_presence_globals->controller_monitor.controller_get_xuid(controller_index) == controller_xuid)
            {
                s_network_presence_controller const * presence_controller = &network_presence_globals->controllers[controller_index];

                *player_count = presence_controller->presence_player_count;
                success = true;
                break;
            }
        }
    }

    return success;
}

bool network_presence_get_player(unsigned __int64 controller_xuid, long absolute_player_index, s_online_presence * online_presence)
{
    bool success = false;

    memset(online_presence, 0, sizeof(*online_presence));

    if (network_presence_globals)
    {
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            if (network_presence_globals->controller_monitor.controller_being_monitored(controller_index) &&
                network_presence_globals->controller_monitor.controller_get_xuid(controller_index) == controller_xuid)
            {
                s_network_presence_controller * presence_controller = &network_presence_globals->controllers[controller_index];

                assert_tag_debug_untracked_jul_11_2011(262, VALID_INDEX(absolute_player_index, presence_controller->presence_player_count));
                *online_presence = presence_controller->presence_players[absolute_player_index];
                success = true;
                break;
            }
        }
    }

    return success;
}

bool network_presence_notify_controller_presence_changed(unsigned __int64 controller_xuid)
{
    bool success = false;

    if (network_presence_globals)
    {
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            if (network_presence_globals->controller_monitor.controller_being_monitored(controller_index) &&
                network_presence_globals->controller_monitor.controller_get_xuid(controller_index) == controller_xuid)
            {
                s_network_presence_controller * presence_controller = &network_presence_globals->controllers[controller_index];

                presence_controller->flags.set(_network_presence_controller_dirty_bit, true);
            }
        }
    }

    return success;
}

/* ---------- private code */

void network_presence_initialize_internal(void)
{
    assert_tag_debug_untracked_jul_11_2011(308, !network_presence_globals);

    network_presence_globals = static_cast<s_network_presence_globals *>(_physical_memory_malloc(_memory_stage_map_type_configuration, "network-presence", sizeof(s_network_presence_globals), 1, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 310));
    assert_tag_debug_untracked_jul_11_2011(311, network_presence_globals);

    network_presence_initialize_state();

    network_presence_globals->presence_enumeration_task = new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 315, _overlapped_allocation_marker) c_online_presence_enumerate_task(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 315);
    assert_tag_debug_untracked_jul_11_2011(316, network_presence_globals->presence_enumeration_task);

    network_presence_register_online_user_notification();
}

void network_presence_initialize_state(void)
{
    memset(network_presence_globals, 0, sizeof(*network_presence_globals));
}

void network_presence_dispose_internal(void)
{
    assert_tag_debug_untracked_jul_11_2011(326, network_presence_globals);

    network_presence_unregister_online_user_notification();

    overlapped_task_block_until_finished(network_presence_globals->presence_enumeration_task);
    network_presence_globals->presence_enumeration_task->reset();
    overlapped_track_delete(network_presence_globals->presence_enumeration_task);

    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        s_network_presence_controller const * presence_controller = &network_presence_globals->controllers[controller_index];

        if (network_presence_globals->controller_monitor.controller_being_monitored(controller_index))
        {
            online_presence_unsubscribe(controller_index, presence_controller->desired_presence_player_count, presence_controller->desired_presence_players.get_elements());
        }
    }

    physical_memory_free(network_presence_globals);
    network_presence_globals = NULL;
}

void network_presence_update_enumeration(void)
{
    e_overlapped_task_state task_state = network_presence_globals->presence_enumeration_task->get_task_state();

    if (task_state != _overlapped_task_state_none && !network_presence_globals->presence_enumeration_task->busy())
    {
        e_controller_index controller_index = network_presence_globals->presence_enumeration_task->get_controller_index();
        s_network_presence_controller * presence_controller = &network_presence_globals->controllers[controller_index];

        if (!network_presence_globals->controller_monitor.controller_being_monitored(controller_index))
        {
            // the controller signed out while the enumeration was running, its results are discarded
        }
        else if (network_presence_globals->controller_monitor.controller_get_xuid(controller_index) != network_presence_globals->presence_enumeration_xuid)
        {
            generate_event(_event_message, "networking:presence: presence enumeration complete, but with different controller xuid [cont %d]", controller_index);
        }
        else if (task_state != _overlapped_task_state_succeeded)
        {
            generate_event(_event_warning, "networking:presence: presence enumeration failed for controller %d, marking dirty again", controller_index);
            presence_controller->presence_player_count = 0;
            presence_controller->flags.set(_network_presence_controller_dirty_bit, true);
        }
        else
        {
            presence_controller->presence_player_count = network_presence_globals->presence_enumeration_task->get_player_count();

            for (long player_index = 0; player_index < presence_controller->presence_player_count; player_index++)
            {
                network_presence_globals->presence_enumeration_task->get_player_presence(player_index, &presence_controller->presence_players[player_index]);
            }
        }

        network_presence_globals->presence_enumeration_xuid = 0;
        network_presence_globals->presence_enumeration_task->reset();
    }

    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        s_network_presence_controller * presence_controller = &network_presence_globals->controllers[controller_index];

        if (network_presence_globals->controller_monitor.controller_being_monitored(controller_index) &&
            presence_controller->flags.test(_network_presence_controller_dirty_bit) &&
            presence_controller->desired_presence_player_count > 0 &&
            network_presence_globals->presence_enumeration_task->get_task_state() == _overlapped_task_state_none)
        {
            if (presence_controller->flags.test(_network_presence_controller_recently_subscribed_bit) &&
                network_time_since(presence_controller->subscription_time) < k_network_presence_subscription_delay_milliseconds)
            {
                // give a new subscription time to take effect before enumerating it
            }
            else
            {
                network_presence_globals->presence_enumeration_task->initialize(controller_index, presence_controller->desired_presence_player_count, presence_controller->desired_presence_players.get_elements());

                if (overlapped_task_start_internal(network_presence_globals->presence_enumeration_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 424))
                {
                    presence_controller->flags.set(_network_presence_controller_dirty_bit, false);
                    presence_controller->flags.set(_network_presence_controller_recently_subscribed_bit, false);
                    network_presence_globals->presence_enumeration_xuid = network_presence_globals->controller_monitor.controller_get_xuid(controller_index);
                }
                else
                {
                    generate_event(_event_warning, "networking:presence: failed to launch presence enumeration task for controller %d", controller_index);
                    network_presence_globals->presence_enumeration_task->reset();
                }
            }
        }
    }
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

bool c_presence_controller_monitor::controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    bool should_be_monitored = false;

    should_be_monitored = flags.test(_controller_monitor_signed_in_to_live_bit) && !flags.test(_controller_monitor_guest_bit);

    return should_be_monitored;
}

void c_presence_controller_monitor::handle_controller_sign_in(e_controller_index controller_index)
{
    s_network_presence_controller * presence_controller = &network_presence_globals->controllers[controller_index];

    generate_event(_event_message, "networking:presence: controller %d being tracked for presence", controller_index);
    presence_controller->flags.set(_network_presence_controller_dirty_bit, true);
}

void c_presence_controller_monitor::handle_controller_sign_out(e_controller_index controller_index)
{
    s_network_presence_controller * presence_controller = &network_presence_globals->controllers[controller_index];

    generate_event(_event_message, "networking:presence: controller %d no longer being tracked for presence", controller_index);
    memset(presence_controller, 0, sizeof(*presence_controller));
}

void network_presence_register_online_user_notification(void)
{
    assert_tag_debug_untracked_jul_11_2011(489, network_presence_globals);

    new(&network_presence_globals->controller_monitor) c_presence_controller_monitor();
    controller_change_notification_register(&network_presence_globals->controller_monitor);
}

void network_presence_unregister_online_user_notification(void)
{
    bool unregistration_success = controller_change_notification_unregister(&network_presence_globals->controller_monitor);
    assert_tag_debug_untracked_jul_11_2011(503, unregistration_success);
}

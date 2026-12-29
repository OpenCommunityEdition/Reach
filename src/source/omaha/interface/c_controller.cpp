/* ---------- headers */

#include "omaha\interface\c_controller.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_appearance.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\players.h"
#include "omaha\input\input.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\online\online_guide.h"
#include "omaha\networking\online\online_user_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\emblems.h"
#include "omaha\render\render_debug.h"
#include "omaha\saved_games\storage_device_manager.h"
#include "omaha\text\unicode.h"
#include "omaha\units\units.h"

#include <string.h>
#include <xtl.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\c_controller.cpp"

/* ---------- external declarations not yet in live headers */

extern void * operator new(unsigned int size, void * where);
extern unsigned long system_milliseconds(void);

inline unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

inline unsigned long network_time_get(void)
{
    unsigned long result;
    if (network_time_globals.clock_paused)
    {
        result = network_time_globals.time;
    }
    else
    {
        result = network_time_get_exact();
    }
    return result;
}

inline long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

inline long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}
extern void c_player_profile_initialize(void);
extern void c_player_profile_dispose(void);
extern void storage_device_manager_display_device_selection_guide_interface(e_controller_index controller_index);
extern bool storage_device_manager_device_selection_active(e_controller_index controller_index);
extern bool online_user_is_signed_in_to_machine(e_controller_index controller_index);
extern unsigned __int64 online_user_get_xuid(e_controller_index controller_index);
extern wchar_t const * online_user_get_name(e_controller_index controller_index);
extern unsigned __int64 online_user_get_player_identifier(e_controller_index controller_index);
extern bool network_get_random_player_name(wchar_t * buffer, long max_chars);
extern void user_interface_content_invalidate_cache(e_controller_index controller_index);

class c_storage_device
{
public:
    bool is_valid(void) const;
};

extern e_window_index operator++(e_window_index & window_index, int);

/* ---------- constants */

enum
{
    k_maximum_controller_monitors = 17,
    k_controller_sign_out_grace_period_ms = 1000,
    k_maximum_single_player_levels = 64,
    k_maximum_insertion_points = 12,
    k_maximum_display_name_length = 16,
    k_random_display_name_attempts = 20,
    k_controller_hash_fixed_bits = 16,
};

/* ---------- definitions */

struct s_controller_change_notification_state
{
    s_controller_change_notification_state(void);

    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags;
    unsigned __int64 xuid;
};

struct s_controller_globals
{
    s_controller_globals(void);
    ~s_controller_globals(void);

    s_static_array<c_controller_interface, k_number_of_controllers> controllers; // 0x0000
    s_static_array<c_verify_strings_task<2, 5>, k_number_of_controllers> service_tag_verify_tasks; // 0x2E20
    e_window_index game_render_windows[k_number_of_controllers]; // 0x2F60
    c_flags<long, unsigned long, k_maximum_controller_monitors> registered_monitor_flags; // 0x2F70
    s_static_array<c_controller_monitor *, k_maximum_controller_monitors> registered_monitors; // 0x2F74
    c_player_profile_interface default_profile; // 0x2FB8
    bool input_devices_changed; // 0x3AC0
    bool debug_temporary_user_controllers_always_attached; // 0x3AC1
    bool initialized; // 0x3AC2
};

class c_signed_in_users_watcher
{
public:
    enum e_watched_state
    {
        _watched_state_signed_in_to_machine = 0,
        _watched_state_signed_in_to_live = 1,
    };

    c_signed_in_users_watcher(e_watched_state watched_state);
    bool have_users_changed(void);

private:
    e_watched_state m_watched_state;
    s_player_identifier m_identifiers[k_number_of_controllers];
};

/* ---------- prototypes */

void controllers_process_messages(void);
bool output_user_valid_and_signed_in(e_output_user_index output_user_index);
void controller_change_notification_initialize(void);
void controller_change_notification_notify_controller_signed_in(
    e_controller_index controller_index,
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
void controller_change_notification_notify_controller_signed_out(e_controller_index controller_index);
void controller_change_notification_notify_controller_state_changed(
    e_controller_index controller_index,
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);

/* ---------- globals */

static s_controller_globals g_controller_globals;
static bool s_cached_silver_or_gold_live[k_number_of_controllers];
static bool s_cached_gold_live[k_number_of_controllers];

/* ---------- constructors/destructors */

s_controller_globals::s_controller_globals(void) :
    registered_monitor_flags(),
    default_profile()
{
}

s_controller_globals::~s_controller_globals(void)
{
}

s_controller_change_notification_state::s_controller_change_notification_state(void) :
    flags()
{
}

/* ---------- public code */

void controllers_initialize(void)
{
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        g_controller_globals.controllers[controller_index].initialize();
        g_controller_globals.controllers[controller_index].get_player_profile_interface_unsafe()->initialize(
            controller_index,
            &g_controller_globals.service_tag_verify_tasks[controller_index]);
        g_controller_globals.game_render_windows[controller_index] = static_cast<e_window_index>(k_number_of_player_windows);
    }

    new (&g_controller_globals.default_profile) c_player_profile_interface();
    g_controller_globals.input_devices_changed = true;
    g_controller_globals.debug_temporary_user_controllers_always_attached = false;
    c_player_profile_initialize();
    controller_change_notification_initialize();
    g_controller_globals.initialized = true;
}

c_player_profile_interface * c_controller_interface::get_player_profile_interface_unsafe(void)
{
    return &m_player_profile;
}

void controllers_dispose(void)
{
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        g_controller_globals.controllers[controller_index].dispose();
    }

    c_player_profile_dispose();
}

void controllers_update(unsigned long now)
{
    controllers_process_messages();

    e_controller_index controller_index;
    for (controller_index = first_controller();
        static_cast<unsigned long>(controller_index) < k_number_of_controllers;
        controller_index++)
    {
        g_controller_globals.controllers[controller_index].update(now);
        g_controller_globals.game_render_windows[controller_index] = static_cast<e_window_index>(k_number_of_player_windows);
    }

    bool in_game = game_in_progress();
    if (in_game)
    {
        e_window_index window_index = _window_0;
        for (e_output_user_index output_user_index = first_output_user();
            output_user_index != k_output_user_none;
            output_user_index = next_output_user(output_user_index))
        {
            e_controller_index controller_index = controller_index_from_output_user_index(output_user_index);
            if (controller_index != k_no_controller)
            {
#line 161
                assert_tag_debug_untracked_jul_11_2011(161, VALID_CONTROLLER(controller_index));
                g_controller_globals.game_render_windows[controller_index] = g_controller_globals.controllers[controller_index].in_use()
                    ? window_index++
                    : static_cast<e_window_index>(k_number_of_player_windows);
            }
        }
    }

    g_controller_globals.input_devices_changed = false;
}

void controllers_render(void)
{
    for (e_controller_index controller_index = first_controller();
        static_cast<unsigned long>(controller_index) < k_number_of_controllers;
        controller_index++)
    {
        g_controller_globals.controllers[controller_index].render();
    }
}

c_controller_interface * controller_get(e_controller_index controller_index)
{
#line 192
    assert_tag_debug_untracked_jul_11_2011(192, VALID_CONTROLLER(controller_index));
    return &g_controller_globals.controllers[controller_index];
}

e_controller_index controller_get_first_signed_in_controller(void)
{
    e_controller_index controller_index;
    for (controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (controller_get(controller_index)->is_signed_in_to_machine())
        {
            break;
        }
    }
    return controller_index;
}

e_controller_index controller_get_first_non_guest_signed_in_controller(void)
{
    e_controller_index controller_index;
    for (controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (controller_get(controller_index)->is_signed_in_to_machine() &&
            !controller_get(controller_index)->is_guest())
        {
            break;
        }
    }
    return controller_index;
}

e_controller_index controller_get_first_signed_in_controller_with_real_profile(void)
{
    e_controller_index controller_index;
    for (controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (controller_get(controller_index)->is_signed_in_to_machine() &&
            !controller_get(controller_index)->is_unsigned_in_user() &&
            !controller_get(controller_index)->is_guest())
        {
            break;
        }
    }
    return controller_index;
}

e_controller_index controller_index_from_output_user_index(e_output_user_index output_user_index)
{
    e_controller_index controller_index = k_no_controller;
    if (output_user_index != k_output_user_none)
    {
#line 256
        assert_tag_debug_untracked_jul_11_2011(256, VALID_INDEX(output_user_index, k_number_of_output_users));
        for (controller_index = first_controller();
            controller_index != k_no_controller;
            controller_index = next_controller(controller_index))
        {
            c_controller_interface * controller = controller_get(controller_index);
            if (controller->was_in_use() && controller->get_output_user_index() == output_user_index)
            {
                break;
            }
        }
    }
    return controller_index;
}

bool c_controller_interface::was_in_use(void) const
{
    return was_signed_in_to_machine() || is_unsigned_in_user();
}

bool c_controller_interface::was_signed_in_to_machine(void) const
{
    return m_was_signed_in_to_machine;
}

e_controller_index debug_controller_index_from_output_user_index(e_output_user_index output_user_index)
{
    e_controller_index controller_index = k_no_controller;
    if (output_user_index != k_output_user_none)
    {
#line 286
        assert_tag_debug_untracked_jul_11_2011(286, VALID_INDEX(output_user_index, k_number_of_output_users));
        for (controller_index = first_controller();
            controller_index != k_no_controller;
            controller_index = next_controller(controller_index))
        {
            c_controller_interface * controller = controller_get(controller_index);
            if (controller->get_output_user_index() == output_user_index)
            {
                break;
            }
        }
    }

    if (controller_index == k_no_controller)
    {
        long player_index = player_mapping_get_player_by_output_user(output_user_index);
        if (player_index != NONE)
        {
            e_controller_index input_controller = player_mapping_get_input_controller(player_index);
            controller_index = input_controller;
        }
    }

    return controller_index;
}

e_window_index controller_get_game_render_window(e_controller_index controller_index)
{
#line 321
    assert_tag_debug_untracked_jul_11_2011(321, VALID_CONTROLLER(controller_index));
    return g_controller_globals.game_render_windows[controller_index];
}

void controller_activate_as_unsigned_in_user(e_controller_index controller_index, bool activate)
{
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (activate)
        {
            if (controller->is_unsigned_in_user())
            {
                generate_event(_event_warning, "ui: cannot set controller #%ld to unsigned-in user because it is already in this state", controller_index);
            }
            else if (controller->is_signed_in_to_machine())
            {
                generate_event(_event_warning, "ui: cannot set controller #%ld to unsigned-in user because it is already signed into the guide", controller_index);
            }
            else
            {
                controller->set_as_unsigned_in_user(activate);
            }
        }
        else
        {
            if (!controller->is_unsigned_in_user())
            {
                generate_event(_event_warning, "ui: cannot clear controller #%ld from unsigned-in user state because it is not in this state", controller_index);
            }
            else
            {
                controller->set_as_unsigned_in_user(activate);
            }
        }
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller #%d passed to controller_activate_as_unsigned_in_user()", controller_index);
    }
}

void controller_display_storage_device_selection(e_controller_index controller_index)
{
    if (VALID_CONTROLLER(controller_index))
    {
        storage_device_manager_display_device_selection_guide_interface(controller_index);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller #%d passed to controller_display_storage_device_selection()", controller_index);
    }
}

e_controller_index get_controller_index_from_xuid(unsigned __int64 player_xuid)
{
    e_controller_index result = k_no_controller;
    for (long controller_index = 0; controller_index < k_number_of_controllers; controller_index++)
    {
        c_controller_interface * controller = controller_get(static_cast<e_controller_index>(controller_index));
        bool signed_in = controller->is_signed_in_to_live();
        if (controller != NULL && signed_in && controller->get_player_xuid() == player_xuid)
        {
            result = static_cast<e_controller_index>(controller_index);
            break;
        }
    }
    return result;
}

void debug_set_controller_look_inverted(e_controller_index controller_index, bool inverted)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_controller_look_inverted(inverted, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_controller_vibration_enabled(e_controller_index controller_index, bool enabled)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        generate_event(_event_warning, "ui: vibration must be set through the guide");
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_controller_flight_stick_aircraft_controls(e_controller_index controller_index, bool enabled)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_controller_flight_stick_aircraft_controls(enabled, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_controller_auto_center_look(e_controller_index controller_index, bool enabled)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_controller_auto_center_look(enabled, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_controller_crouch_lock(e_controller_index controller_index, bool enabled)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_controller_crouch_lock_enabled(enabled, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_controller_southpaw(e_controller_index controller_index, bool enabled)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_controller_southpaw(enabled, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_controller_clench_protection(e_controller_index controller_index, bool enabled)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_controller_clench_protection(enabled, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_button_preset(e_controller_index controller_index, e_button_presets preset)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_button_preset(preset, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_custom_button(e_controller_index controller_index, long action, long button)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        if (VALID_INDEX(action, 10))
        {
            if (VALID_INDEX(button, k_number_of_remappable_buttons))
            {
                controller_get(controller_index)->get_player_profile_interface_writable()->set_custom_button(
                    static_cast<e_button_action>(action),
                    static_cast<e_remappable_button>(button),
                    false);
                controller_get(controller_index)->get_player_profile_interface_writable()->mark_for_update_to_storage();
            }
            else
            {
                generate_event(_event_error, "ui: remappable button %d must be in range (0, %d)", button, k_number_of_remappable_buttons);
            }
        }
        else
        {
            generate_event(_event_error, "ui: remappable action %d must be in range (0, %d)", action, 10);
        }
    }
    else
    {
        generate_event(_event_error, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_joystick_preset(e_controller_index controller_index, e_joystick_presets preset)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_joystick_preset(preset, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_look_sensitivity(e_controller_index controller_index, short look_sensitivity)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_look_sensitivity(
            static_cast<e_look_sensitivity>(look_sensitivity),
            true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_unlock_all_single_player_levels(e_controller_index controller_index)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_player_profile_interface * profile = controller_get(controller_index)->get_player_profile_interface_writable();
        if (profile != NULL)
        {
            for (long level_index = 0; level_index < k_maximum_single_player_levels; level_index++)
            {
                for (long mode = 0; mode < k_campaign_game_mode_count; mode++)
                {
                    for (long difficulty = 0; difficulty < 4; difficulty++)
                    {
                        profile->set_map_completed_at_difficulty_level(
                            static_cast<e_campaign_game_mode>(mode),
                            level_index,
                            static_cast<e_campaign_difficulty_level>(difficulty),
                            true,
                            true);
                    }
                }
                profile->player_campaign_progress_set_map(static_cast<short>(level_index), true, true);
                for (long insertion_index = 0; insertion_index < k_maximum_insertion_points; insertion_index++)
                {
                    profile->player_campaign_progress_set_insertion_point(
                        static_cast<short>(level_index),
                        static_cast<short>(insertion_index),
                        true,
                        true);
                }
            }
        }
        else
        {
            generate_event(_event_warning, "ui: controller (#%ld) not writable", controller_index);
        }
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_lock_all_single_player_levels(e_controller_index controller_index)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_player_profile_interface * profile = controller_get(controller_index)->get_player_profile_interface_writable();
        for (long level_index = 0; level_index < k_maximum_single_player_levels; level_index++)
        {
            for (long mode = 0; mode < k_campaign_game_mode_count; mode++)
            {
                for (long difficulty = 0; difficulty < 4; difficulty++)
                {
                    profile->set_map_completed_at_difficulty_level(
                        static_cast<e_campaign_game_mode>(mode),
                        level_index,
                        static_cast<e_campaign_difficulty_level>(difficulty),
                        false,
                        true);
                }
            }
            profile->player_campaign_progress_set_map(static_cast<short>(level_index), false, true);
            for (long insertion_index = 0; insertion_index < k_maximum_insertion_points; insertion_index++)
            {
                profile->player_campaign_progress_set_insertion_point(
                    static_cast<short>(level_index),
                    static_cast<short>(insertion_index),
                    false,
                    true);
            }
        }
        profile->player_campaign_progress_set_map(0, true, true);
        profile->player_campaign_progress_set_insertion_point(0, 0, true, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_unlock_all_skulls(e_controller_index controller_index)
{
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->in_use())
        {
            c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
            c_flags<e_game_skulls, unsigned long, 17> skulls;
            skulls.set_all();
            profile->set_campaign_awarded_skull_bitvector(skulls, true);
        }
    }
}

void debug_lock_all_skulls(e_controller_index controller_index)
{
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->in_use())
        {
            c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
            c_flags<e_game_skulls, unsigned long, 17> skulls;
            skulls.clear();
            profile->set_campaign_awarded_skull_bitvector(skulls, true);
        }
    }
}

void debug_unlock_all_models(e_controller_index controller_index)
{
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->in_use())
        {
            c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
            profile->set_achievements_report_as_obtained(true);
        }
    }
}

void c_player_profile_interface::set_achievements_report_as_obtained(bool report)
{
    m_achievements_report_as_obtained = report;
}

void debug_lock_all_models(e_controller_index controller_index)
{
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->in_use())
        {
            c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
            profile->set_achievements_report_as_obtained(false);
        }
    }
}

void debug_set_single_player_level_completed(
    e_controller_index controller_index,
    long level_index,
    bool coop,
    e_campaign_difficulty_level difficulty,
    bool completed)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        if (level_index < k_maximum_single_player_levels)
        {
            controller_get(controller_index)->get_player_profile_interface_writable()->set_map_completed_at_difficulty_level(
                static_cast<e_campaign_game_mode>(coop ? _campaign_game_mode_coop : _campaign_game_mode_solo),
                level_index,
                difficulty,
                completed,
                true);
        }
        else
        {
            generate_event(_event_warning, "ui: invalid level index");
        }
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_single_player_level_unlocked(e_controller_index controller_index, short level_index, bool unlocked)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use() && level_index < k_maximum_single_player_levels)
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->in_use())
        {
            c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
            profile->player_campaign_progress_set_map(level_index, unlocked, true);
        }
    }
}

void debug_set_primary_change_color(e_controller_index controller_index, short color_index)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_primary_change_color(
            static_cast<e_player_color_index>(color_index),
            true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_secondary_change_color(e_controller_index controller_index, short color_index)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_secondary_change_color(
            static_cast<e_player_color_index>(color_index),
            true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_tertiary_change_color(e_controller_index controller_index, short color_index)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_tertiary_change_color(
            static_cast<e_player_color_index>(color_index),
            true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_primary_emblem_color(e_controller_index controller_index, short color_index)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_controller_interface * controller = controller_get(controller_index);
        s_emblem_info emblem = controller->get_player_profile_interface_writable()->get_emblem_info();
        emblem.primary_color_index = static_cast<e_player_color_index>(PIN(color_index, 0, 31));
        controller->get_player_profile_interface_writable()->set_emblem_info(&emblem, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_secondary_emblem_color(e_controller_index controller_index, short color_index)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_controller_interface * controller = controller_get(controller_index);
        s_emblem_info emblem = controller->get_player_profile_interface_writable()->get_emblem_info();
        emblem.secondary_color_index = static_cast<e_player_color_index>(PIN(color_index, 0, 31));
        controller->get_player_profile_interface_writable()->set_emblem_info(&emblem, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_background_emblem_color(e_controller_index controller_index, short color_index)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_controller_interface * controller = controller_get(controller_index);
        s_emblem_info emblem = controller->get_player_profile_interface_writable()->get_emblem_info();
        emblem.background_color_index = static_cast<e_player_color_index>(PIN(color_index, 0, 31));
        controller->get_player_profile_interface_writable()->set_emblem_info(&emblem, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_player_model_choice(e_controller_index controller_index, e_player_model_choice model_choice)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_player_model_choice(model_choice, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_emblem_info(e_controller_index controller_index, short foreground_index, short background_index)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        s_emblem_info emblem = {
            static_cast<unsigned char>(foreground_index),
            static_cast<unsigned char>(background_index),
            c_emblem_info_flags(),
            c_emblem_player_color_index(),
            c_emblem_player_color_index(),
            c_emblem_player_color_index(),
            0
        };
        controller_get(controller_index)->get_player_profile_interface_writable()->set_emblem_info(&emblem, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_voice_output_setting(e_controller_index controller_index, e_voice_output_setting setting)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_voice_output_setting(setting, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_subtitle_setting(e_controller_index controller_index, e_subtitle_setting setting)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        controller_get(controller_index)->get_player_profile_interface_writable()->set_subtitle_setting(setting, true);
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void debug_set_nag_message_data(short controller_index, long global_id, long per_user_id, long global_view_count, long per_user_view_count)
{
    if (controller_index >= 0 && controller_index < k_number_of_controllers &&
        controller_get(static_cast<e_controller_index>(controller_index))->in_use())
    {
        c_player_profile_interface * profile = controller_get(static_cast<e_controller_index>(controller_index))->get_player_profile_interface_writable();
        if (profile != NULL)
        {
            profile->set_nag_nessage_data(
                global_id,
                per_user_id,
                global_view_count,
                per_user_view_count);
        }
    }
    else
    {
        generate_event(_event_warning, "ui: invalid controller (#%ld)", controller_index);
    }
}

void set_debug_temporary_user_controllers_always_attached(bool always_attached)
{
    g_controller_globals.debug_temporary_user_controllers_always_attached = always_attached;
}

bool get_debug_temporary_user_controllers_always_attached(void)
{
    return g_controller_globals.debug_temporary_user_controllers_always_attached;
}

void debug_set_new_user_experience(e_controller_index controller_index, bool value)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_controller_interface * controller = controller_get(controller_index);
        c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
        if (profile != NULL)
        {
            profile->set_new_user_experience_flag(_new_user_experience_0, value, true);
        }
    }
}

void debug_set_initial_bonus(e_controller_index controller_index, bool value)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_controller_interface * controller = controller_get(controller_index);
        c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
        if (profile != NULL)
        {
            profile->set_new_user_experience_flag(_new_user_experience_1, value, true);
        }
    }
}

void debug_set_loyalty_bonus(e_controller_index controller_index, short bonus)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_controller_interface * controller = controller_get(controller_index);
        c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
        if (profile != NULL)
        {
            profile->set_new_user_loyalty_bonus(bonus, true);
        }
    }
}

void debug_set_generic_bonus(e_controller_index controller_index, short bonus)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_controller_interface * controller = controller_get(controller_index);
        c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
        if (profile != NULL)
        {
            profile->set_generic_bonus(bonus, true);
        }
    }
}

void player_profile_clear_to_default_values_hs(e_controller_index controller_index)
{
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_controller_interface * controller = controller_get(controller_index);
        c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
        if (profile != NULL && !profile->get_async_io_busy())
        {
            profile->initialize_to_default_settings();
            profile->mark_for_update_to_storage();
        }
        else
        {
            generate_event(_event_error, "controller: Failed to clear profile to default values because profile is not yet available for writing.");
        }
    }
}

bool c_player_profile_interface::get_async_io_busy(void) const
{
    return m_flags.test(_async_io_busy_bit);
}

c_player_profile_interface const * controller_get_default_profile(void)
{
    c_player_profile_interface const * result = &g_controller_globals.default_profile;
    return result;
}

void controllers_process_messages(void)
{
    c_message const * message = NULL;
    while (user_interface_messaging_get_next_message(-1, k_any_controller, static_cast<e_window_index>(0xFF), &message))
    {
        if (message->get_type() == _ui_message_type_xenon)
        {
            c_xenon_message const * xenon_message = static_cast<c_xenon_message const *>(message);
            bool handled = false;
            switch (xenon_message->get_xenon_message_type())
            {
            case c_xenon_message::_xenon_message_type_signin_changed:
                {
                    long mask = xenon_message->get_event_value();
                    for (e_controller_index controller_index = first_controller();
                        controller_index != k_no_controller;
                        controller_index = next_controller(controller_index))
                    {
                        if ((mask & (1 << controller_index)) != 0 &&
                            g_controller_globals.controllers[controller_index].in_use())
                        {
                            g_controller_globals.controllers[controller_index].sign_in_state_changed();
                        }
                    }
                    handled = true;
                }
                break;

            case c_xenon_message::_xenon_message_type_profile_setting_changed:
                {
                    long mask = xenon_message->get_event_value();
                    for (e_controller_index controller_index = first_controller();
                        controller_index != k_no_controller;
                        controller_index = next_controller(controller_index))
                    {
                        if ((mask & (1 << controller_index)) != 0)
                        {
                            g_controller_globals.controllers[controller_index].get_player_profile_interface_unsafe()->mark_for_update_from_storage(false);
                        }
                    }
                    handled = true;
                }
                break;

            case c_xenon_message::_xenon_message_type_input_devices_changed:
                g_controller_globals.input_devices_changed = true;
                handled = true;
                break;
            }

            if (handled)
            {
                user_interface_messaging_pop(message);
                ui_track_delete(message);
                message = NULL;
            }
        }
    }
}

void c_player_profile_interface::mark_for_update_from_storage(bool unsafe_to_save)
{
    m_flags.set(_update_from_storage_bit, true);
    if (unsafe_to_save)
    {
        m_flags.set(_unsafe_to_save_bit, true);
    }
}

c_controller_interface::c_controller_interface(void) :
    m_state_flags(),
    m_output_user_index(k_output_user_none),
    m_player_profile(true)
{
    unsigned __int64 * display_name_qwords = reinterpret_cast<unsigned __int64 *>(m_display_name);
    display_name_qwords[0] = 0;
    display_name_qwords[1] = 0;
    display_name_qwords[2] = 0;
    display_name_qwords[3] = 0;
    m_hash_bits = 0;
    m_hash_game_instance_id = 0;
    controller_reset_achievements();
    memset(m_tab_states, 0, sizeof(m_tab_states));
}

void c_controller_interface::set_output_user_index(e_output_user_index output_user_index, bool force)
{
#line 1425
    assert_tag_debug_untracked_jul_11_2011(1425, VALID_INDEX(output_user_index, k_number_of_output_users) || output_user_index==NONE);
    m_output_user_index = output_user_index;
    if (force && !online_user_get_flags(get_controller_index()).test(_online_user_signed_in_to_live_bit))
    {
        set_as_unsigned_in_user(true);
    }
}

e_controller_index c_controller_interface::get_controller_index(void) const
{
    e_controller_index result = static_cast<e_controller_index>(this - &g_controller_globals.controllers[0]);
    return result;
}

void c_controller_interface::reset_output_user_index(void)
{
    if (m_output_user_index != k_output_user_none)
    {
#line 1452
        vassert_tag_debug_untracked_jul_11_2011(1452, network_session_interface_get_local_user_state(get_output_user_index()) == _network_interface_user_state_none, "network_session_interface_get_local_user_state(get_output_user_index()) == _network_session_interface_user_state_none");
    }
    m_output_user_index = k_output_user_none;
}

e_output_user_index c_controller_interface::get_or_create_output_user_index(void)
{
    e_output_user_index output_user_index = m_output_user_index;
    if (output_user_index == NONE)
    {
        bool index_used[k_number_of_output_users] = { false };
        for (long controller_index = 0; controller_index < k_number_of_controllers; controller_index++)
        {
            c_controller_interface * controller = controller_get(static_cast<e_controller_index>(controller_index));
            if (controller->get_output_user_index() != NONE)
            {
#line 1475
                assert_tag_debug_untracked_jul_11_2011(1475, controller->get_output_user_index() >= 0 && controller->get_output_user_index() < k_number_of_output_users);
#line 1476
                assert_tag_debug_untracked_jul_11_2011(1476, index_used[controller->get_output_user_index()] == false);
                index_used[controller->get_output_user_index()] = true;
            }
        }

        for (unsigned long i = 0; i < k_number_of_output_users; i++)
        {
            if (!index_used[i])
            {
                output_user_index = static_cast<e_output_user_index>(i);
                break;
            }
        }

#line 1491
        assert_tag_debug_untracked_jul_11_2011(1491, output_user_index!=k_output_user_none);
        set_output_user_index(output_user_index, false);
    }
    return output_user_index;
}

s_player_identifier const * c_controller_interface::get_player_identifier(s_player_identifier * player_identifier) const
{
#line 1502
    assert_tag_debug_untracked_jul_11_2011(1502, player_identifier!=NULL);
    bool result = false;
    e_output_user_index output_user_index = get_output_user_index();
    if (VALID_INDEX(output_user_index, k_number_of_output_users) &&
        network_session_interface_get_local_user_identifier(output_user_index, player_identifier, true))
    {
        result = true;
    }

    if (!result)
    {
        memset(player_identifier, 0, sizeof(*player_identifier));
    }
    return player_identifier;
}

unsigned __int64 const c_controller_interface::get_player_xuid(void) const
{
    unsigned __int64 xuid = 0;
    e_output_user_index output_user_index = get_output_user_index();
    if (VALID_INDEX(output_user_index, k_number_of_output_users))
    {
        xuid = network_session_interface_get_local_user_xuid(output_user_index);
    }
    return xuid;
}

long c_controller_interface::get_button_down_frames(e_gamepad_button button)
{
    s_game_input_state * input_state;
    input_abstraction_get_input_state(get_controller_index(), &input_state);
    return input_state->abstract_gamepad_buttons[button].down_frames();
}

c_player_profile_interface const * c_controller_interface::get_player_profile_interface(void) const
{
    c_player_profile_interface const * result = &g_controller_globals.default_profile;
    if (m_player_profile.contents_are_valid())
    {
        result = &m_player_profile;
    }
    return result;
}

bool c_player_profile_interface::contents_are_valid(void) const
{
    return !get_unsafe_to_save();
}

bool c_player_profile_interface::get_unsafe_to_save(void) const
{
    return m_flags.test(_unsafe_to_save_bit);
}

c_player_profile_interface * c_controller_interface::get_player_profile_interface_writable(void)
{
    c_player_profile_interface * result = try_and_get_player_profile_interface_writable();
    if (result == NULL)
    {
        generate_event(_event_error, "controller:profile: Failed to get writable access to the player profile - if this is safe, use try_and_get.");
    }
    return result;
}

c_player_profile_interface * c_controller_interface::try_and_get_player_profile_interface_writable(void)
{
    c_player_profile_interface * result = NULL;
    if (m_player_profile.contents_are_valid())
    {
        result = &m_player_profile;
    }
    return result;
}

bool c_controller_interface::player_profile_interface_has_valid_contents(void) const
{
    return m_player_profile.contents_are_valid();
}

bool c_controller_interface::storage_device_valid(void)
{
    c_storage_device_accessor accessor(get_controller_index());
    bool result = accessor->is_valid();
    return result;
}

void c_controller_interface::set_as_unsigned_in_user(bool unsigned_in)
{
    if (unsigned_in)
    {
        generate_random_display_name();
    }
    else
    {
        memset(m_display_name, 0, sizeof(m_display_name));
    }
    m_state_flags.set(_controller_state_flag_unsigned_in_user, unsigned_in);
}

void c_controller_interface::sign_in_state_changed(void)
{
}

bool c_controller_interface::is_signed_in_to_machine(void) const
{
    e_output_user_index output_user_index;
    bool found = false;
    output_user_index = get_output_user_index();
    if (VALID_INDEX(output_user_index, k_number_of_output_users))
    {
        found = (network_session_interface_local_user_exists(output_user_index) &&
            !m_state_flags.test(_controller_state_flag_unsigned_in_user) &&
            online_user_is_signed_in_to_machine(get_controller_index()));
    }
    return found;
}

bool c_controller_interface::is_signed_in_to_live(void) const
{
    bool result = false;
    if (VALID_INDEX(get_output_user_index(), k_number_of_output_users))
    {
        result = (is_signed_in_to_machine() &&
            is_silver_or_gold_live() &&
            online_user_is_signed_in_to_live(get_controller_index()));
    }
    return result;
}

bool c_controller_interface::is_silver_or_gold_live(void) const
{
    bool result = false;
    if (VALID_INDEX(get_output_user_index(), k_number_of_output_users))
    {
        e_controller_index controller_index = get_controller_index();
        if (user_interface_xbox_guide_is_active())
        {
            result = s_cached_silver_or_gold_live[controller_index];
        }
        else
        {
            result = online_user_get_flags(controller_index).test(static_cast<e_online_user_flags>(1));
            s_cached_silver_or_gold_live[controller_index] = result;
        }
    }
    return result;
}

bool c_controller_interface::is_gold_live(void) const
{
    bool result = false;
    if (VALID_INDEX(get_output_user_index(), k_number_of_output_users))
    {
        e_controller_index controller_index = get_controller_index();
        if (user_interface_xbox_guide_is_active())
        {
            result = s_cached_gold_live[controller_index];
        }
        else
        {
            result = (is_silver_or_gold_live() &&
                is_allowed_online_multiplayer_gaming() &&
                !is_guest() &&
                !online_user_get_flags(controller_index).test(static_cast<e_online_user_flags>(3)));
            s_cached_gold_live[controller_index] = result;
        }
    }
    return result;
}

bool c_controller_interface::is_guest(void) const
{
    e_output_user_index output_user_index;
    bool success = false;
    output_user_index = get_output_user_index();
    if (VALID_INDEX(output_user_index, k_number_of_output_users))
    {
        success = online_xuid_is_guest_account(network_session_interface_get_local_user_xuid(output_user_index));
    }
    return success;
}

bool c_controller_interface::is_zombie(void) const
{
    e_output_user_index output_user_index;
    bool valid = false;
    output_user_index = get_output_user_index();
    if (VALID_INDEX(output_user_index, k_number_of_output_users))
    {
        valid = network_session_interface_get_is_zombie_local_user(output_user_index);
    }
    return valid;
}

bool c_controller_interface::is_allowed_online_multiplayer_gaming(void) const
{
    bool result = false;
    result = online_user_get_flags(get_controller_index()).test(static_cast<e_online_user_flags>(14));
    return result;
}

bool c_controller_interface::is_allowed_communications(bool * friends_only) const
{
#line 1764
    assert_tag_debug_untracked_jul_11_2011(1764, friends_only!=NULL);
    *friends_only = m_state_flags.test(_controller_state_flag_7);
    bool result = (m_state_flags.test(_controller_state_flag_7) || m_state_flags.test(_controller_state_flag_6));
    return result;
}

bool c_controller_interface::is_allowed_profile_viewing(bool * friends_only) const
{
#line 1781
    assert_tag_debug_untracked_jul_11_2011(1781, friends_only!=NULL);
    *friends_only = m_state_flags.test(_controller_state_flag_9);
    bool result = (m_state_flags.test(_controller_state_flag_8) || m_state_flags.test(_controller_state_flag_9));
    return result;
}

bool c_controller_interface::is_allowed_presence(bool * friends_only) const
{
#line 1798
    assert_tag_debug_untracked_jul_11_2011(1798, friends_only!=NULL);
    *friends_only = m_state_flags.test(_controller_state_flag_12);
    bool result = (m_state_flags.test(_controller_state_flag_11) || m_state_flags.test(_controller_state_flag_12));
    return result;
}

bool c_controller_interface::is_allowed_user_created_content(bool * friends_only) const
{
#line 1842
    assert_tag_debug_untracked_jul_11_2011(1842, friends_only!=NULL);
    *friends_only = m_state_flags.test(_controller_state_flag_14);
    bool result = m_state_flags.test(_controller_state_flag_13);
    return result;
}

bool c_controller_interface::is_content_created_by_xuid_allowed(unsigned __int64 xuid) const
{
    return online_user_get_content_created_by_xuid_allowed(get_controller_index(), xuid);
}

unsigned __int64 c_controller_interface::get_hash_bits(long bit_count)
{
    unsigned __int64 game_instance = (game_options_valid() && game_options_get() != NULL)
        ? game_options_get()->game_instance
        : 0;

    if (m_hash_bits == 0 || game_instance != m_hash_game_instance_id)
    {
        unsigned long hash_lower = 0;
        unsigned long hash_session = 0;
        long constant_bits = k_controller_hash_fixed_bits;
        long bits_for_game_instance = bit_count - 16;
#line 1870
        assert_tag_debug_untracked_jul_11_2011(1870, bits_for_game_instance >= 0);

        m_hash_game_instance_id = game_instance;

        unsigned __int64 input_xuid = get_player_xuid();
        XHASH_STATE xuid_context;
        unsigned char id_bytes[XHASHMEMORY_DIGEST_SIZE];
        XHashMemoryBegin(&xuid_context);
        XHashMemoryUpdate(&xuid_context, reinterpret_cast<BYTE *>(&input_xuid), sizeof(input_xuid));
        XHashMemoryEnd(&xuid_context, id_bytes);
        hash_lower = *reinterpret_cast<unsigned long *>(id_bytes);

        XHASH_STATE instance_context;
        unsigned char digest_game[XHASHMEMORY_DIGEST_SIZE];
        XHashMemoryBegin(&instance_context);
        XHashMemoryUpdate(&instance_context, reinterpret_cast<BYTE *>(&game_instance), sizeof(game_instance));
        XHashMemoryEnd(&instance_context, digest_game);
        hash_session = *reinterpret_cast<unsigned long *>(digest_game);

        m_hash_bits = static_cast<unsigned __int64>(
            ((hash_session & static_cast<unsigned long>((1ULL << bits_for_game_instance) - 1)) << k_controller_hash_fixed_bits) | (hash_lower & 0xFFFF));
    }

    return m_hash_bits;
}

c_flags<e_controller_state_flags, unsigned long, k_controller_state_flag_count> c_controller_interface::get_state_flags(void) const
{
    return m_state_flags;
}

void c_controller_interface::initialize(void)
{
    m_marketplace = c_player_marketplace::get(get_controller_index());
    m_marketplace->initialize();
}

void c_controller_interface::dispose(void)
{
    m_marketplace->dispose();
}

void c_controller_interface::update(unsigned long now)
{
    update_controller_properties();

    if (is_signed_in_to_machine())
    {
        bool deferred = user_interface_get_storage_device_selection_deferred();
        if (!deferred &&
            !storage_device_valid() &&
            !get_storage_device_selection_performed() &&
            !storage_device_manager_device_selection_active(get_controller_index()) &&
            !user_interface_error_manager_get()->any_error_active_for_controller(get_controller_index()))
        {
            storage_device_manager_display_device_selection_guide_interface(get_controller_index());
        }
    }

    m_was_signed_in_to_machine = is_signed_in_to_machine();

    if (in_use())
    {
        get_player_profile_interface_unsafe()->update(get_controller_index());
    }

    m_marketplace->update();
}

void c_controller_interface::render(void)
{
    if (game_in_progress() && !game_is_ui_shell())
    {
        if (player_mapping_get_player_by_input_controller(get_controller_index()) != NONE &&
            m_output_user_index == k_output_user_none)
        {
            render_debug_string("You are not signed in to a profile.");
        }
    }
}

void c_controller_interface::update_controller_properties(void)
{
    e_controller_index controller_idx = get_controller_index();
    bool has_user = false;
    bool is_changed = false;
    bool was_signed_in = online_user_get_flags(controller_idx).test(_online_user_signed_in_to_live_bit);
    bool previously_attached = is_attached();
    bool is_attached = input_has_gamepad(static_cast<short>(controller_idx));

    s_controller_change_notification_state start_state;
    memset(&start_state, 0, sizeof(start_state));
    start_state.flags = c_controller_monitor::build_flags_from_controller_state_flags(get_state_flags());
    start_state.xuid = get_player_xuid();

    has_user = output_user_valid_and_signed_in(get_output_user_index());
    if (!has_user &&
        get_output_user_index() != k_output_user_none &&
        network_session_interface_get_local_user_state(get_output_user_index()) == _network_interface_user_state_none)
    {
        m_output_user_index = k_output_user_none;
    }

    bool voice_ready = is_attached && voice_device_is_connected(controller_idx);

    if (was_signed_in && !has_user)
    {
        bool another_controller_signed_in = false;
        for (e_controller_index other_index = first_controller();
            other_index != k_no_controller;
            other_index = next_controller(other_index))
        {
            if (other_index != controller_idx)
            {
                c_controller_interface * alt_controller = controller_get(other_index);
                e_output_user_index other_local_user = alt_controller->get_output_user_index();
                bool peer_has_user = output_user_valid_and_signed_in(other_local_user);
                bool other_signed_in = online_user_get_flags(other_index).test(_online_user_signed_in_to_live_bit);
                bool peer_unsigned = alt_controller->is_unsigned_in_user();
                if (peer_has_user && !other_signed_in && !peer_unsigned)
                {
                    another_controller_signed_in = true;
                    break;
                }
            }
        }
        if (another_controller_signed_in)
        {
            was_signed_in = false;
        }
    }

    if (was_signed_in || m_state_flags.test(_controller_state_flag_unsigned_in_user))
    {
        bool will_sign_in = !has_user;
        unsigned __int64 old_user_identifier = 0;
        unsigned __int64 next_identifier = 0;
        unsigned __int64 old_xuid = 0;
        unsigned __int64 next_xuid = 0;
        bool had_silver_or_gold = false;
        bool prev_online_enabled = false;
        bool prev_unsigned = false;
        bool new_live_paid = false;
        bool is_online_enabled = false;
        bool unsigned_in_new = false;
        bool trial_gold = false;
        bool ucc_permitted = false;
        bool is_friends_only_ucc = false;

        c_flags<e_online_user_flags, unsigned long, k_online_user_flag_count> queried_online_flags = online_user_get_flags(controller_idx);
#line 2140
        assert_tag_debug_untracked_jul_11_2011(2140, k_online_user_flag_count <= 32);

        if (has_user)
        {
            get_player_identifier(reinterpret_cast<s_player_identifier *>(&old_user_identifier));
            old_xuid = network_session_interface_get_local_user_xuid(get_output_user_index());
            had_silver_or_gold = network_session_interface_is_local_user_silver_or_gold_live(get_output_user_index());
            prev_online_enabled = network_session_interface_is_local_user_online_enabled(get_output_user_index());
        }
        prev_unsigned = m_state_flags.test(_controller_state_flag_unsigned_in_user);

        if (was_signed_in)
        {
            next_xuid = online_user_get_xuid(controller_idx);
            new_live_paid = queried_online_flags.test(static_cast<e_online_user_flags>(1));
            is_online_enabled = queried_online_flags.test(static_cast<e_online_user_flags>(14));
            trial_gold = queried_online_flags.test(static_cast<e_online_user_flags>(3));
            unsigned_in_new = false;
        }
        else
        {
            unsigned_in_new = prev_unsigned;
        }

        next_identifier = online_user_get_player_identifier(controller_idx);

        if (will_sign_in || old_user_identifier != next_identifier || prev_unsigned != unsigned_in_new)
        {
            update_for_sign_in_change();
            if (has_user)
            {
                sign_out_controller(true);
            }
            if (!unsigned_in_new && !is_guest())
            {
                get_player_profile_interface_unsafe()->mark_for_update_from_storage(true);
            }
            sign_in_controller(reinterpret_cast<s_player_identifier const *>(&next_identifier), unsigned_in_new);
        }

        if (!unsigned_in_new)
        {
            memset(m_display_name, 0, sizeof(m_display_name));
            if (online_user_get_name(controller_idx) != NULL)
            {
                ustrnzcpy(m_display_name, online_user_get_name(controller_idx), k_maximum_display_name_length);
            }
        }

        m_state_flags.set(_controller_state_flag_has_gamepad, voice_ready);
        m_state_flags.set(_controller_state_flag_6, queried_online_flags.test(static_cast<e_online_user_flags>(4)));
        m_state_flags.set(_controller_state_flag_7, queried_online_flags.test(static_cast<e_online_user_flags>(5)));
        m_state_flags.set(_controller_state_flag_8, queried_online_flags.test(static_cast<e_online_user_flags>(6)));
        m_state_flags.set(_controller_state_flag_9, queried_online_flags.test(static_cast<e_online_user_flags>(7)));
        m_state_flags.set(_controller_state_flag_10, queried_online_flags.test(static_cast<e_online_user_flags>(8)));
        m_state_flags.set(_controller_state_flag_11, queried_online_flags.test(static_cast<e_online_user_flags>(9)));
        m_state_flags.set(_controller_state_flag_12, queried_online_flags.test(static_cast<e_online_user_flags>(10)));
        m_state_flags.set(_controller_state_flag_13, queried_online_flags.test(static_cast<e_online_user_flags>(15)));
        m_state_flags.set(_controller_state_flag_14, queried_online_flags.test(static_cast<e_online_user_flags>(16)));

        ucc_permitted = is_allowed_user_created_content(&is_friends_only_ucc);
        network_session_interface_set_local_user_xuid(
            get_output_user_index(),
            next_xuid,
            new_live_paid,
            is_online_enabled,
            trial_gold,
            ucc_permitted,
            is_friends_only_ucc);

        m_state_flags.set(_controller_state_flag_has_output_user, has_user);
        m_state_flags.set(_controller_state_flag_signed_in_to_live, online_user_is_signed_in_to_live(controller_idx));
        m_state_flags.set(_controller_state_flag_signed_in_to_machine, online_user_is_signed_in_to_machine(controller_idx));
        m_state_flags.set(_controller_state_flag_guest, is_guest());

        m_sign_out_timer = 0;
    }
    else if (has_user)
    {
        if (m_sign_out_timer == 0)
        {
            m_sign_out_timer = network_time_get();
        }
        else if (network_time_since(m_sign_out_timer) > k_controller_sign_out_grace_period_ms)
        {
            sign_out_controller(false);
            m_state_flags.clear();
            memset(m_display_name, 0, sizeof(m_display_name));
            m_sign_out_timer = 0;
            is_changed = true;
        }
    }

    m_state_flags.set(_controller_state_flag_attached, is_attached);
    if (is_attached != previously_attached)
    {
        if (is_attached)
        {
            if (in_use())
            {
                user_interface_controller_attached(controller_idx);
            }
        }
        else
        {
            if (in_use())
            {
                user_interface_controller_detached(controller_idx);
            }
        }
    }

    if (has_user && !was_signed_in && is_changed)
    {
#line 2266
        assert_tag_debug_untracked_jul_11_2011(2266, !m_state_flags.test(_notified_of_sign_out));
        controller_change_notification_notify_controller_signed_out(controller_idx);
        m_state_flags.set(_notified_of_sign_out, true);
    }
    else if (!m_state_flags.test(_notified_of_sign_in) && m_state_flags.test(_controller_state_flag_has_output_user))
    {
        c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> monitor_flags =
            c_controller_monitor::build_flags_from_controller_state_flags(get_state_flags());
        controller_change_notification_notify_controller_signed_in(controller_idx, monitor_flags);
        m_state_flags.set(_notified_of_sign_in, true);
        m_state_flags.set(_notified_of_sign_out, false);
    }
    else if (has_user && m_state_flags.test(_controller_state_flag_has_output_user))
    {
        s_controller_change_notification_state current_state;
#line 2290
        assert_tag_debug_untracked_jul_11_2011(2290, m_state_flags.test(_notified_of_sign_in));
#line 2291
        assert_tag_debug_untracked_jul_11_2011(2291, !m_state_flags.test(_notified_of_sign_out));
        memset(&current_state, 0, sizeof(current_state));
        current_state.flags = c_controller_monitor::build_flags_from_controller_state_flags(get_state_flags());
        current_state.xuid = get_player_xuid();
        if (memcmp(&start_state, &current_state, sizeof(start_state)) != 0)
        {
            controller_change_notification_notify_controller_state_changed(controller_idx, current_state.flags);
        }
    }
}

bool output_user_valid_and_signed_in(e_output_user_index output_user_index)
{
    bool result = false;
    if (VALID_INDEX(output_user_index, k_number_of_output_users))
    {
        result = network_session_interface_get_is_user_signed_in(output_user_index);
    }
    return result;
}

void c_controller_interface::sign_in_controller(s_player_identifier const * player_identifier, bool unsigned_in)
{
    network_session_interface_add_local_user(get_or_create_output_user_index(), player_identifier);
    m_state_flags.set(_controller_state_flag_unsigned_in_user, unsigned_in);
    user_interface_controller_update_network_properties(get_controller_index());
    m_hash_bits = 0;

    c_datamine datamine(0, "controller-sign-in", 2, "ui", "controller");
    datamine.add_wchar_string("gamertag", get_display_name());
}

void c_controller_interface::remove_controller_from_network_session(void)
{
    e_output_user_index output_user_index = get_output_user_index();
    if (output_user_index != k_output_user_none)
    {
        network_session_interface_remove_local_user(output_user_index);
    }
}

void c_controller_interface::generate_random_display_name(void)
{
    wchar_t display_name[k_maximum_display_name_length] = L"";
    const long max_attempts = k_random_display_name_attempts;
    for (long attempt = 0; attempt < max_attempts; attempt++)
    {
        bool unique = true;
        if (network_get_random_player_name(display_name, k_maximum_display_name_length))
        {
            for (long controller_index = 0; static_cast<unsigned long>(controller_index) < k_number_of_controllers; controller_index++)
            {
                if (ustrncmp(display_name, g_controller_globals.controllers[controller_index].get_display_name(), k_maximum_display_name_length) == 0)
                {
                    unique = false;
                    break;
                }
            }
            if (unique)
            {
                break;
            }
        }
    }

    memset(m_display_name, 0, sizeof(m_display_name));
    ustrnzcpy(m_display_name, display_name, k_maximum_display_name_length);
}

void c_controller_interface::sign_out_controller(bool full_sign_out)
{
    e_controller_index controller_index = get_controller_index();
    remove_controller_from_network_session();
    get_player_profile_interface_unsafe()->signed_out();
    set_storage_device_selection_performed(false);
    user_interface_controller_reset(controller_index);
    m_hash_bits = 0;
    controller_reset_achievements();
    m_state_flags.set(_controller_state_flag_3, false);
    user_interface_content_invalidate_cache(get_controller_index());
}

void c_controller_interface::update_for_sign_in_change(void)
{
    set_storage_device_selection_performed(false);
    m_state_flags.set(_controller_state_flag_3, false);
}

void c_controller_interface::controller_reset_achievements(void)
{
    m_achievements.clear();
}

bool c_controller_interface::controller_has_achievement(e_achievement achievement) const
{
    bool result = false;
    if (c_big_flags_typed_no_init<long, 256>::valid_bit(achievement))
    {
        result = m_achievements.test(achievement);
    }
    return result;
}

void c_controller_interface::controller_get_achievements(c_big_flags_typed_no_init<long, 256> * achievements) const
{
#line 2457
    assert_tag_debug_untracked_jul_11_2011(2457, achievements!=NULL);
    *achievements = m_achievements;
}

void c_controller_interface::controller_grant_achievement(e_achievement achievement)
{
    if (c_big_flags_typed_no_init<long, 256>::valid_bit(achievement))
    {
        m_achievements.set(achievement, true);
    }
}

c_signed_in_users_watcher::c_signed_in_users_watcher(e_watched_state watched_state) :
    m_watched_state(watched_state)
{
    memset(m_identifiers, 0, sizeof(m_identifiers));
}

bool c_signed_in_users_watcher::have_users_changed(void)
{
    bool changed = false;
    for (long controller_index = 0; controller_index < k_number_of_controllers; controller_index++)
    {
        c_controller_interface * controller = controller_get(static_cast<e_controller_index>(controller_index));
        s_player_identifier identifier;
        memset(&identifier, 0, sizeof(identifier));
        if (m_watched_state != _watched_state_signed_in_to_live || controller->is_signed_in_to_live())
        {
            controller->get_player_identifier(&identifier);
        }
        if (memcmp(&identifier, &m_identifiers[controller_index], sizeof(identifier)) != 0)
        {
            memcpy(&m_identifiers[controller_index], &identifier, sizeof(identifier));
            changed = true;
        }
    }
    return changed;
}

c_controller_monitor::c_controller_monitor(void)
{
    m_controllers.set_memory(0);
}

c_controller_monitor::s_controller_monitor_controller::s_controller_monitor_controller(void) :
    flags()
{
}

c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count>
c_controller_monitor::build_flags_from_controller_state_flags(
    c_flags<e_controller_state_flags, unsigned long, k_controller_state_flag_count> state_flags)
{
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> result;
    result.set(_controller_monitor_signed_in_to_live_bit, state_flags.test(_controller_state_flag_signed_in_to_live));
    result.set(_controller_monitor_flag_1_bit, state_flags.test(_controller_state_flag_signed_in_to_machine));
    result.set(_controller_monitor_guest_bit, state_flags.test(_controller_state_flag_guest));
    return result;
}

bool c_controller_monitor::controller_being_monitored(e_controller_index controller_index) const
{
    return m_controllers[controller_index].flags.test(_controller_being_monitored_bit);
}

unsigned __int64 c_controller_monitor::controller_get_xuid(e_controller_index controller_index) const
{
#line 2540
    assert_tag_debug_untracked_jul_11_2011(2540, controller_being_monitored(controller_index));
    return m_controllers[controller_index].xuid;
}

unsigned long c_controller_monitor::controller_get_monitored_time_milliseconds(e_controller_index controller_index) const
{
#line 2548
    assert_tag_debug_untracked_jul_11_2011(2548, controller_being_monitored(controller_index));
    return system_milliseconds() - m_controllers[controller_index].monitor_start_time;
}

void c_controller_monitor::notify_controller_sign_in(
    e_controller_index controller_index,
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
#line 2557
    assert_tag_debug_untracked_jul_11_2011(2557, !controller_being_monitored(controller_index));
    if (controller_should_be_monitored(controller_index, flags))
    {
        controller_start_monitor(controller_index);
    }
}

void c_controller_monitor::notify_controller_sign_out(e_controller_index controller_index)
{
    if (controller_being_monitored(controller_index))
    {
        controller_stop_monitor(controller_index);
    }
}

void c_controller_monitor::notify_controller_state_changed(
    e_controller_index controller_index,
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    s_controller_monitor_controller * entry = &m_controllers[controller_index];
    if (controller_being_monitored(controller_index))
    {
        if (!controller_should_be_monitored(controller_index, flags))
        {
            controller_stop_monitor(controller_index);
        }
        else
        {
            c_controller_interface * controller = controller_get(controller_index);
            unsigned __int64 xuid = controller->get_player_xuid();
            if (xuid != entry->xuid)
            {
                controller_stop_monitor(controller_index);
                controller_start_monitor(controller_index);
            }
        }
    }
    else
    {
        if (controller_should_be_monitored(controller_index, flags))
        {
            controller_start_monitor(controller_index);
        }
    }
}

void c_controller_monitor::controller_start_monitor(e_controller_index controller_index)
{
    s_controller_monitor_controller * entry = &m_controllers[controller_index];
    c_controller_interface * controller = controller_get(controller_index);
#line 2622
    assert_tag_debug_untracked_jul_11_2011(2622, !controller_being_monitored(controller_index));
    entry->flags.set(_controller_being_monitored_bit, true);
    entry->xuid = controller->get_player_xuid();
    entry->monitor_start_time = system_milliseconds();
    handle_controller_sign_in(controller_index);
}

void c_controller_monitor::controller_stop_monitor(e_controller_index controller_index)
{
    s_controller_monitor_controller * entry = &m_controllers[controller_index];
#line 2638
    assert_tag_debug_untracked_jul_11_2011(2638, controller_being_monitored(controller_index));
    handle_controller_sign_out(controller_index);
    memset(entry, 0, sizeof(*entry));
}

void controller_change_notification_initialize(void)
{
    g_controller_globals.registered_monitor_flags.clear();
    c_controller_monitor * null_monitor = NULL;
    g_controller_globals.registered_monitors.set_all(null_monitor);
}

void controller_change_notification_notify_controller_signed_in(
    e_controller_index controller_index,
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    generate_event(_event_message, "networking:controller: controller %d signed in, notifying handlers [start]", controller_index);
    for (long slot = 0; slot < g_controller_globals.registered_monitors.get_count(); slot++)
    {
        if (g_controller_globals.registered_monitor_flags.test(slot))
        {
            g_controller_globals.registered_monitors[slot]->notify_controller_sign_in(controller_index, flags);
        }
    }
    generate_event(_event_message, "networking:controller: handlers notified", controller_index);
}

void controller_change_notification_notify_controller_signed_out(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:controller: controller %d signed out, notifying handlers [start]", controller_index);
    for (long slot = 0; slot < g_controller_globals.registered_monitors.get_count(); slot++)
    {
        if (g_controller_globals.registered_monitor_flags.test(slot))
        {
            g_controller_globals.registered_monitors[slot]->notify_controller_sign_out(controller_index);
        }
    }
    generate_event(_event_message, "networking:controller: handlers notified", controller_index);
}

void controller_change_notification_notify_controller_state_changed(
    e_controller_index controller_index,
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    generate_event(_event_message, "networking:controller: controller %d state changed, notifying handlers", controller_index);
    for (long slot = 0; slot < g_controller_globals.registered_monitors.get_count(); slot++)
    {
        if (g_controller_globals.registered_monitor_flags.test(slot))
        {
            g_controller_globals.registered_monitors[slot]->notify_controller_state_changed(controller_index, flags);
        }
    }
    generate_event(_event_message, "networking:controller: handlers notified", controller_index);
}

bool controller_change_notification_register(c_controller_monitor * monitor)
{
    bool success = false;
    bool found_free_slot = false;
#line 2724
    assert_tag_debug_untracked_jul_11_2011(2724, g_controller_globals.initialized);
#line 2725
    assert_tag_debug_untracked_jul_11_2011(2725, monitor);

    for (long slot = 0; slot < g_controller_globals.registered_monitors.get_count(); slot++)
    {
        if (g_controller_globals.registered_monitor_flags.test(slot))
        {
            if (g_controller_globals.registered_monitors[slot] == monitor)
            {
#line 2737
                halt_tag_debug_untracked_jul_11_2011(2737, "Registering the same controller change notification handler twice!");
            }
        }
        else if (!found_free_slot)
        {
            g_controller_globals.registered_monitors[slot] = monitor;
            g_controller_globals.registered_monitor_flags.set(slot, true);
            found_free_slot = true;
            break;
        }
    }

#line 2752
    assert_tag_debug_untracked_jul_11_2011(2752, found_free_slot);
    if (found_free_slot)
    {
        success = true;
        for (e_controller_index controller_index = first_controller();
            controller_index != k_no_controller;
            controller_index = next_controller(controller_index))
        {
            c_controller_interface * controller = controller_get(controller_index);
            if (controller->has_notified_monitors_of_sign_in())
            {
                c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> monitor_flags =
                    c_controller_monitor::build_flags_from_controller_state_flags(controller->get_state_flags());
                monitor->notify_controller_sign_in(controller_index, monitor_flags);
            }
        }
    }
    return success;
}

bool c_controller_interface::has_notified_monitors_of_sign_in(void) const
{
    return m_state_flags.test(_notified_of_sign_in);
}

bool controller_change_notification_unregister(c_controller_monitor * monitor)
{
    bool success = false;
#line 2782
    assert_tag_debug_untracked_jul_11_2011(2782, g_controller_globals.initialized);
#line 2783
    assert_tag_debug_untracked_jul_11_2011(2783, monitor);

    for (long slot = 0; slot < g_controller_globals.registered_monitors.get_count(); slot++)
    {
        if (g_controller_globals.registered_monitor_flags.test(slot) &&
            g_controller_globals.registered_monitors[slot] == monitor)
        {
            g_controller_globals.registered_monitors[slot] = NULL;
            g_controller_globals.registered_monitor_flags.set(slot, false);
            success = true;
            break;
        }
    }

#line 2797
    assert_tag_debug_untracked_jul_11_2011(2797, success);
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (monitor->controller_being_monitored(controller_index))
        {
            monitor->notify_controller_sign_out(controller_index);
        }
    }
    return success;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#ifndef __C_PLAYER_PROFILE_H__
#define __C_PLAYER_PROFILE_H__
#pragma once

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_remappable_button
{
    _remappable_button_left_trigger = 0,
    _remappable_button_right_trigger = 1,
    _remappable_button_left_thumb = 2,
    _remappable_button_right_thumb = 3,
    _remappable_button_a = 4,
    _remappable_button_b = 5,
    _remappable_button_x = 6,
    _remappable_button_y = 7,
    _remappable_button_left_bumper = 8,
    _remappable_button_right_bumper = 9,
    k_remappable_button_count = 10
};

enum e_waypoint_integration_flags
{
    _waypoint_integration_flag_0 = 0,
    k_waypoint_integration_flags_count = 1
};

enum e_new_user_experience
{
    _new_user_experience_0 = 0,
    _new_user_experience_1 = 1,
    _new_user_experience_2 = 2,
    _new_user_experience_3 = 3,
    k_new_user_experience_count = 4
};

// indexed by button action: jump, switch grenade, switch weapon, context primary, melee attack,
// equipment, throw grenade, fire primary, crouch, scope zoom
static c_enum<e_remappable_button, char, 0, k_remappable_button_count> const k_remappable_action_defaults[] =
{
    _remappable_button_a,
    _remappable_button_x,
    _remappable_button_y,
    _remappable_button_right_bumper,
    _remappable_button_b,
    _remappable_button_left_bumper,
    _remappable_button_left_trigger,
    _remappable_button_right_trigger,
    _remappable_button_left_thumb,
    _remappable_button_right_thumb
};

/* ---------- definitions */

enum e_player_color_index;
enum e_button_presets;
enum e_joystick_presets;
enum e_look_sensitivity;
enum e_campaign_game_mode;
enum e_campaign_difficulty_level;

enum e_campaign_game_mode
{
    _campaign_game_mode_solo = 0,
    _campaign_game_mode_coop = 1,
    k_campaign_game_mode_count = 2
};

struct s_player_appearance;
struct s_online_file_search_query;

struct s_network_social_preferences;

struct s_profile_user_reward_state;

class c_player_profile_interface
{
public:
    e_controller_index get_controller_index(void) const
    {
        return m_controller_index;
    }

    c_flags<e_waypoint_integration_flags, unsigned long, k_waypoint_integration_flags_count> get_waypoint_integration_flags(void) const
    {
        return m_waypoint_integration_flags;
    }
    void set_waypoint_integration_flags(c_flags<e_waypoint_integration_flags, unsigned long, k_waypoint_integration_flags_count> flags);

    void set_new_user_loyalty_bonus(short bonus, bool dirty);
    void set_generic_bonus(short bonus, bool dirty);
    long get_pending_bonus_value(void) const;
    bool get_map_completed_at_difficulty_level(e_campaign_game_mode mode, long level_index, e_campaign_difficulty_level difficulty) const;
    void get_reward_state(s_profile_user_reward_state * out_reward_state) const;
    void set_reward_state(s_profile_user_reward_state const * reward_state, bool dirty);
    void set_recently_advanced_grades(bool recently_advanced);
    void set_recently_advanced_sub_grades(bool recently_advanced);

    unsigned __int64 get_file_share_timestamp(void) const;
    void set_file_share_timestamp(unsigned __int64 timestamp, bool dirty);
    unsigned __int64 get_recommendations_timestamp(void) const;
    void set_recommendations_timestamp(unsigned __int64 timestamp, bool dirty);
    unsigned __int64 get_predefined_search_timestamp(unsigned __int64 predefined_search_id) const;
    void set_predefined_search_timestamp(unsigned __int64 predefined_search_id, unsigned __int64 timestamp, bool dirty);
    unsigned __int64 get_saved_search_timestamp(long saved_search_index) const;
    void set_saved_search_timestamp(long saved_search_index, unsigned __int64 timestamp, bool dirty);
    unsigned __int64 get_saved_search_share_id(long saved_search_index) const;
    s_online_file_search_query const * get_saved_search_query(long saved_search_index) const;
    long get_saved_search_count(void) const;
    void get_social_preferences(s_network_social_preferences * out_preferences) const;
    void set_social_preferences(s_network_social_preferences const * preferences, bool save);

    e_player_color_index get_primary_change_color(void) const;
    e_button_presets get_button_preset(void) const;
    e_joystick_presets get_joystick_preset(void) const;
    e_look_sensitivity get_look_sensitivity(void) const;
    bool get_controller_look_inverted(void) const;
    bool get_controller_flight_stick_aircraft_controls(void) const;
    bool get_controller_crouch_lock_enabled(void) const;
    void set_controller_look_inverted(bool inverted, bool mark_dirty);
    bool get_controller_auto_center_look(void) const;
    bool get_controller_southpaw(void) const;
    bool get_controller_clench_protection(void) const;
    void get_player_appearance(s_player_appearance * out_appearance) const;
    void set_new_user_experience_flag(e_new_user_experience flag, bool value, bool mark_dirty);

    bool get_recently_advanced_grades(void) const;
    bool get_recently_advanced_sub_grades(void) const;
    bool test_new_user_experience_flag(e_new_user_experience flag) const;

private:
    unsigned char m_pad_000[0x00C];
    e_controller_index m_controller_index; // 0x00C
    union
    {
    unsigned char m_pad_010[0xAF4 - 0x010];
        struct
        {
            unsigned char m_data_010[0x1BB - 0x010];
            c_flags_no_init<e_new_user_experience, unsigned char, k_new_user_experience_count> m_new_user_experience_flags; // 0x1BB
            unsigned char m_data_1BC[0xAE0 - 0x1BC];
            bool m_recently_advanced_grades; // 0xAE0
            bool m_recently_advanced_sub_grades; // 0xAE1
            unsigned char m_pad_AE2[0xAF4 - 0xAE2];
        };
    };
    c_flags<e_waypoint_integration_flags, unsigned long, k_waypoint_integration_flags_count> m_waypoint_integration_flags; // 0xAF4
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __C_PLAYER_PROFILE_H__

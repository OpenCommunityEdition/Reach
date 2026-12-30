#ifndef __C_PLAYER_PROFILE_H__
#define __C_PLAYER_PROFILE_H__
#pragma once

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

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
// k_remappable_action_defaults is defined in omaha\input\controllers.h

/* ---------- definitions */

union argb_color;

enum e_player_color_index;
enum e_button_presets;
enum e_joystick_presets;
enum e_gamepad_button;
enum e_look_sensitivity;
enum e_campaign_game_mode;
enum e_campaign_difficulty_level;
enum e_player_grade;
enum e_player_sub_grade;
enum e_game_skulls;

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
struct s_emblem_info;
enum e_player_model_choice;

enum e_look_sensitivity;
enum e_camera_panning;
enum e_camera_flying_movement;
enum e_camera_look_sensitivity;
enum e_camera_flying_thrust;
enum e_voice_mute_setting;
enum e_voice_output_setting;
enum e_voice_matchmaking_setting;
enum e_subtitle_setting;
enum e_display_brightness;
enum e_button_action;
struct s_lsp_leaderboard_profile_arena_data;
enum e_button_remapping_failure_reason;

template<unsigned long t_max_string_count, unsigned long t_max_string_length>
class c_verify_strings_task;

class c_player_profile_interface
{
public:
    friend void player_profile_clear_to_default_values_hs(e_controller_index controller_index);
    enum e_player_profile_interface_flags
    {
        _player_profile_interface_flag_dirty_7 = 7,
        _update_from_storage_bit = 8,
        _player_profile_interface_flag_dirty_9 = 9,
        _async_io_busy_bit = 10,
        _unsafe_to_save_bit = 12,
        k_player_profile_interface_flags_count = 15
    };

    long get_last_global_nag_message_id(void) const
    {
        return *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(this) + 0xABC);
    }
    long get_last_per_user_nag_message_id(void) const
    {
        return *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(this) + 0xAC0);
    }
    long get_last_global_nag_message_view_count(void) const
    {
        return *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(this) + 0xAC4);
    }
    long get_last_per_user_nag_message_view_count(void) const
    {
        return *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(this) + 0xAC8);
    }
    void set_viewed_global_nag_message(long message_id);
    void set_viewed_per_user_nag_message(long message_id);
    c_player_profile_interface(void);
    c_player_profile_interface(bool is_controller_profile);
    void initialize(e_controller_index controller_index, c_verify_strings_task<2, 5> * verify_strings_task);
    void signed_out(void);
    void update(e_controller_index controller_index);
    void mark_for_update_to_storage(void)
    {
        reinterpret_cast<c_flags<e_player_profile_interface_flags, unsigned short, k_player_profile_interface_flags_count> *>(m_pad_000)->set(_player_profile_interface_flag_dirty_7, true);
        reinterpret_cast<c_flags<e_player_profile_interface_flags, unsigned short, k_player_profile_interface_flags_count> *>(m_pad_000)->set(_player_profile_interface_flag_dirty_9, true);
    }
    void mark_for_update_from_storage(bool unsafe_to_save);
    bool contents_are_valid(void) const;
    bool get_unsafe_to_save(void) const;
    void set_achievements_report_as_obtained(bool report);
    void set_map_completed_at_difficulty_level(e_campaign_game_mode mode, long level_index, e_campaign_difficulty_level difficulty, bool completed, bool mark_dirty);
    void player_campaign_progress_set_map(short level_index, bool unlocked, bool mark_dirty);
    void player_campaign_progress_set_insertion_point(short level_index, short insertion_index, bool unlocked, bool mark_dirty);
    void set_campaign_awarded_skull_bitvector(c_flags<e_game_skulls, unsigned long, 17> bitvector, bool mark_dirty);
    void set_primary_change_color(e_player_color_index color, bool mark_dirty);
    void set_secondary_change_color(e_player_color_index color, bool mark_dirty);
    void set_tertiary_change_color(e_player_color_index color, bool mark_dirty);
    void set_nag_nessage_data(long global_id, long per_user_id, long global_view_count, long per_user_view_count);

    e_controller_index get_controller_index(void) const
    {
        return m_controller_index;
    }

    c_flags<e_waypoint_integration_flags, unsigned long, k_waypoint_integration_flags_count> get_waypoint_integration_flags(void) const
    {
        return m_waypoint_integration_flags;
    }
    void set_waypoint_integration_flags(c_flags<e_waypoint_integration_flags, unsigned long, k_waypoint_integration_flags_count> flags);

    short get_new_user_loyalty_bonus(void) const;
    void set_new_user_loyalty_bonus(short bonus, bool dirty);
    short get_generic_bonus(void) const;
    void set_generic_bonus(short bonus, bool dirty);
    long get_pending_bonus_value(void) const;
    bool get_map_completed_at_difficulty_level(e_campaign_game_mode mode, long level_index, e_campaign_difficulty_level difficulty) const;
    bool player_campaign_progress_test_map(short level_index) const;
    bool player_campaign_progress_test_insertion_point(short level_index, short insertion_index) const;
    c_flags<e_game_skulls, unsigned long, 17> get_campaign_awarded_skull_bitvector(void) const;
    void get_reward_state(s_profile_user_reward_state * out_reward_state) const;
    void set_reward_state(s_profile_user_reward_state const * reward_state, bool dirty);
    void set_recently_advanced_grades(bool recently_advanced);
    void set_recently_advanced_sub_grades(bool recently_advanced);
    void set_viewed_daily_challenge(long challenge_set_id);
    void set_viewed_weekly_challenge(long challenge_set_id);
    long get_last_viewed_daily_challenge_set_id(void) const;
    long get_last_viewed_weekly_challenge_set_id(void) const;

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
    bool is_saved_search_storage_full(void) const
    {
        return m_saved_search_count == 5;
    }
    void add_saved_search(unsigned __int64 timestamp, wchar_t const * name, unsigned __int64 share_id, s_online_file_search_query const * query);
    void delete_saved_search(long saved_search_index);
    wchar_t const * get_saved_search_name(long saved_search_index) const;
    void set_saved_search_name(long saved_search_index, wchar_t const * name, bool dirty);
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
    e_player_grade get_last_viewed_player_grade(void) const;
    e_player_sub_grade get_last_viewed_player_sub_grade(void) const;
    void set_last_viewed_player_grade(e_player_grade grade, bool mark_dirty);
    void set_last_viewed_player_sub_grade(e_player_sub_grade sub_grade, bool mark_dirty);
    c_big_flags<256> get_viewed_purchase_flags(void) const;
    void set_viewed_purchase_flags(c_big_flags<256> viewed_purchase_flags, bool mark_dirty);
    c_big_flags<256> get_notified_purchase_flags(void) const
    {
        return m_notified_purchase_flags;
    }
    void set_notified_purchase_flags(c_big_flags<256> notified_purchase_flags, bool mark_dirty);
    bool get_async_io_busy(void) const;
    s_emblem_info get_emblem_info(void) const;
    void set_emblem_info(s_emblem_info const * emblem_info, bool mark_dirty);
    bool get_female_voice_enabled(void) const;
    void set_female_voice_enabled(bool enabled, bool mark_dirty);
    e_player_model_choice get_player_model_choice(void) const;
    void set_player_model_choice(e_player_model_choice model_choice, bool mark_dirty);

    void set_controller_flight_stick_aircraft_controls(bool enabled, bool mark_dirty);
    void set_look_sensitivity(e_look_sensitivity sensitivity, bool mark_dirty);
    void set_button_preset(e_button_presets preset, bool mark_dirty);
    void set_joystick_preset(e_joystick_presets preset, bool mark_dirty);
    void set_controller_auto_center_look(bool enabled, bool mark_dirty);
    void set_controller_crouch_lock_enabled(bool enabled, bool mark_dirty);
    void set_controller_southpaw(bool enabled, bool mark_dirty);
    void set_controller_clench_protection(bool enabled, bool mark_dirty);
    void set_camera_panning(e_camera_panning panning, bool mark_dirty);
    void set_camera_flying_movement(e_camera_flying_movement movement, bool mark_dirty);
    void set_camera_look_sensitivity(e_camera_look_sensitivity sensitivity, bool mark_dirty);
    void set_camera_flying_thrust(e_camera_flying_thrust thrust, bool mark_dirty);
    wchar_t const * get_desired_service_tag(void) const;
    void set_desired_service_tag(wchar_t const * service_tag, bool mark_dirty);
    void set_player_appearance(s_player_appearance const * appearance, bool mark_dirty);
    bool has_appearance_changed_recently(void) const;
    void set_appearance_changed_recently(bool changed);
    void set_voice_mute_setting(e_voice_mute_setting setting, bool mark_dirty);
    void set_voice_output_setting(e_voice_output_setting setting, bool mark_dirty);
    void set_voice_matchmaking_setting(e_voice_matchmaking_setting setting, bool mark_dirty);
    void set_guide_voice_muted(bool muted);
    void set_subtitle_setting(e_subtitle_setting setting, bool mark_dirty);
    void set_display_brightness(e_display_brightness brightness, bool mark_dirty);
    void set_custom_button(c_enum<e_button_action, char, 0, 10> action, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button, bool mark_dirty);
    e_button_remapping_failure_reason get_first_button_remapping_failure_reason(void) const;
    bool is_button_remapping_valid(void) const;
    e_camera_panning get_camera_panning(void) const;
    e_camera_flying_movement get_camera_flying_movement(void) const;
    e_camera_look_sensitivity get_camera_look_sensitivity(void) const;
    e_camera_flying_thrust get_camera_flying_thrust(void) const;
    wchar_t const * get_service_tag_validated(void) const;
    e_voice_mute_setting get_voice_mute_setting(void) const;
    e_voice_output_setting get_voice_output_setting(void) const;
    e_voice_matchmaking_setting get_voice_matchmaking_setting(void) const;
    bool get_guide_voice_muted(void) const;
    e_subtitle_setting get_subtitle_setting(void) const;
    e_display_brightness get_display_brightness(void) const;
    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button(c_enum<e_button_action, char, 0, 10> action) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button(c_enum<e_button_action, char, 0, 36> action) const;
    bool is_button_remapping_failure_reason_multiple_actions_mapped_to_the_same_button(void) const;
    bool is_button_remapping_failure_reason_fire_weapon_not_on_trigger(void) const;
    bool is_button_remapping_failure_reason_reload_on_trigger(void) const;
    bool is_button_remapping_failure_reason_action_outside_remappable_button_range(void) const;
    c_enum<e_button_action, char, 0, 10> get_custom_action(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button) const;
    void get_lsp_arena_data(s_lsp_leaderboard_profile_arena_data * out_data) const;
    void set_lsp_arena_data(s_lsp_leaderboard_profile_arena_data const * data);
    c_enum<e_button_action, char, 0, 36> get_first_actual_action(c_enum<e_gamepad_button, unsigned char, 0, 25> button) const;
    void set_last_campaign_played_time(e_campaign_game_mode mode, unsigned __int64 time, bool dirty);


private:
    void initialize_to_default_settings(void);
    union
    {
    unsigned char m_pad_000[0x00C];
        c_flags_no_init<e_player_profile_interface_flags, unsigned short, k_player_profile_interface_flags_count> m_flags; // 0x000
    };
    e_controller_index m_controller_index; // 0x00C
    union
    {
    unsigned char m_pad_010[0xAF4 - 0x010];
        bool m_achievements_report_as_obtained; // 0x010
        struct
        {
            unsigned char m_data_010[0x1BB - 0x010];
            c_flags_no_init<e_new_user_experience, unsigned char, k_new_user_experience_count> m_new_user_experience_flags; // 0x1BB
            unsigned char m_data_1BC[0xAE0 - 0x1BC];
            bool m_recently_advanced_grades; // 0xAE0
            bool m_recently_advanced_sub_grades; // 0xAE1
            unsigned char m_pad_AE2[0xAF4 - 0xAE2];
        };
        struct
        {
            unsigned char m_data_010_notified[0x754 - 0x010];
            c_big_flags<256> m_notified_purchase_flags; // 0x754
        };
        struct
        {
            unsigned char m_data_saved_search[0x830 - 0x010];
            long m_saved_search_count; // 0x830
        };
    };
    c_flags<e_waypoint_integration_flags, unsigned long, k_waypoint_integration_flags_count> m_waypoint_integration_flags; // 0xAF4
    unsigned char m_pad_AF8[0xB08 - 0xAF8];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern long player_profile_number_of_available_primary_colors(void);
extern long player_visor_number_of_available_colors(void);
extern argb_color player_profile_get_argb_color(long index);
extern argb_color player_visor_get_argb_color(long index);

#endif // __C_PLAYER_PROFILE_H__

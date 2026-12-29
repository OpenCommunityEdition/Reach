#ifndef __PROFILE_DATA_COMPONENT_BASE_H__
#define __PROFILE_DATA_COMPONENT_BASE_H__
#pragma once

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\input\input.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\emblems.h"
#include "omaha\rasterizer\xenon\rasterizer_xenon_main.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_configuration;
class c_cui_string_id;
class c_controller_interface;

class c_profile_data_component_base :
    public c_cui_object_component
{
protected:
    c_profile_data_component_base(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table);

    virtual bool do_get_property(long property_index, long element_index, s_cui_property_value * value) const;
    virtual bool do_set_property(long property_index, long element_index, s_cui_property_value const * value);
    virtual void do_update(c_cui_update_context * context);

public:
    c_profile_data_component_base(c_profile_data_component_base const & other);
    wchar_t const * get_service_tag_validated(void) const;
    wchar_t const * get_display_name(void) const;
    bool is_temporary_profile(void) const;
    bool is_guest_profile(void) const;
    bool is_temporary_or_guest_profile(void) const;
    bool is_signed_into_live(void) const;
    bool is_live_account(void) const;
    bool is_live_enabled(void) const;
    bool has_storage_device(void) const;
    bool has_utility_drive(void) const;
    bool can_use_recent_files(void) const;
    bool can_use_local_content(void) const;
    bool can_use_file_shares(void) const;
    bool can_use_any_content(void) const;
    long get_total_cookie_count(void) const;
    long get_cookie_count(void) const;
    long get_cookie_progress(void) const;
    long get_cookie_target(void) const;
    unsigned __int64 get_player_xuid(void) const;
    c_cui_string_id get_grade_name(void) const;
    c_cui_string_id get_next_grade_name(void) const;
    bool get_has_new_supply_depot_items(void) const;

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const;
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);

    bool get_controller_look_inverted(void) const;
    void set_controller_look_inverted(bool inverted);

    bool get_controller_flight_stick_aircraft_controls(void) const;
    void set_controller_flight_stick_aircraft_controls(bool enabled);

    c_enum<e_look_sensitivity, unsigned char, 0, 10> get_controller_look_sensitivity(void) const;
    void set_controller_look_sensitivity(c_enum<e_look_sensitivity, unsigned char, 0, 10> sensitivity);

    c_enum<e_button_presets, unsigned char, 0, 7> get_controller_button_preset(void) const;
    void set_controller_button_preset(c_enum<e_button_presets, unsigned char, 0, 7> preset);

    c_enum<e_joystick_presets, unsigned char, 0, 4> get_controller_joystick_preset(void) const;
    void set_controller_joystick_preset(c_enum<e_joystick_presets, unsigned char, 0, 4> preset);

    bool get_controller_auto_center_look(void) const;
    void set_controller_auto_center_look(bool enabled);

    bool get_controller_crouch_lock_enabled(void) const;
    void set_controller_crouch_lock_enabled(bool enabled);

    bool get_controller_southpaw(void) const;
    void set_controller_southpaw(bool enabled);

    bool get_controller_clench_protection(void) const;
    void set_controller_clench_protection(bool enabled);

    c_enum<e_camera_panning, unsigned char, 0, 2> get_camera_panning(void) const;
    void set_camera_panning(c_enum<e_camera_panning, unsigned char, 0, 2> panning);

    c_enum<e_camera_flying_movement, unsigned char, 0, 4> get_camera_flying_movement(void) const;
    void set_camera_flying_movement(c_enum<e_camera_flying_movement, unsigned char, 0, 4> movement);

    c_enum<e_camera_look_sensitivity, unsigned char, 0, 4> get_camera_look_sensitivity(void) const;
    void set_camera_look_sensitivity(c_enum<e_camera_look_sensitivity, unsigned char, 0, 4> sensitivity);

    c_enum<e_camera_flying_thrust, unsigned char, 0, 3> get_camera_flying_thrust(void) const;
    void set_camera_flying_thrust(c_enum<e_camera_flying_thrust, unsigned char, 0, 3> thrust);

    wchar_t const * get_service_tag_desired(void) const;
    void set_service_tag_desired(wchar_t const * service_tag);

    long get_emblem_foreground_index(void) const;
    void set_emblem_foreground_index(long index);

    long get_emblem_background_index(void) const;
    void set_emblem_background_index(long index);

    c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> get_emblem_flags(void) const;
    void set_emblem_flags(c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> flags);

    argb_color get_emblem_primary_color(void) const;
    void set_emblem_primary_color(argb_color color);

    argb_color get_emblem_secondary_color(void) const;
    void set_emblem_secondary_color(argb_color color);

    argb_color get_emblem_background_color(void) const;
    void set_emblem_background_color(argb_color color);

    s_emblem_info get_emblem_info(void) const;
    void set_emblem_info(s_emblem_info const & emblem_info);

    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * configuration);

    bool get_female_voice_enabled(void) const;
    void set_female_voice_enabled(bool enabled);

    c_enum<e_voice_mute_setting, unsigned char, 0, 2> get_voice_mute_setting(void) const;
    void set_voice_mute_setting(c_enum<e_voice_mute_setting, unsigned char, 0, 2> setting);

    c_enum<e_voice_output_setting, unsigned char, 0, 2> get_voice_output_setting(void) const;
    void set_voice_output_setting(c_enum<e_voice_output_setting, unsigned char, 0, 2> setting);

    c_enum<e_voice_matchmaking_setting, unsigned char, 0, 2> get_voice_matchmaking_setting(void) const;
    void set_voice_matchmaking_setting(c_enum<e_voice_matchmaking_setting, unsigned char, 0, 2> setting);

    bool get_guide_voice_muted(void) const;
    void set_guide_voice_muted(bool muted);

    c_enum<e_subtitle_setting, unsigned char, 0, 3> get_subtitle_setting(void) const;
    void set_subtitle_setting(c_enum<e_subtitle_setting, unsigned char, 0, 3> setting);

    c_enum<e_display_brightness, unsigned char, 0, 5> get_display_brightness(void) const;
    void set_display_brightness(c_enum<e_display_brightness, unsigned char, 0, 5> brightness);

    long get_custom_button_count(void) const;
    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button(long action_index) const;
    void set_custom_button(long action_index, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button);

    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button_action_jump(void) const;
    void set_custom_button_action_jump(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button);
    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button_action_switch_grenade(void) const;
    void set_custom_button_action_switch_grenade(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button);
    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button_action_switch_weapon(void) const;
    void set_custom_button_action_switch_weapon(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button);
    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button_action_context_primary(void) const;
    void set_custom_button_action_context_primary(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button);
    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button_action_melee_attack(void) const;
    void set_custom_button_action_melee_attack(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button);
    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button_action_equipment(void) const;
    void set_custom_button_action_equipment(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button);
    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button_action_throw_grenade(void) const;
    void set_custom_button_action_throw_grenade(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button);
    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button_action_fire_primary(void) const;
    void set_custom_button_action_fire_primary(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button);
    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button_action_crouch(void) const;
    void set_custom_button_action_crouch(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button);
    c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> get_custom_button_action_scope_zoom(void) const;
    void set_custom_button_action_scope_zoom(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button);

    long get_actual_button_count(void) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button(long action_index) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button_action_jump(void) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button_action_switch_grenade(void) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button_action_switch_weapon(void) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button_action_context_primary(void) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button_action_melee_attack(void) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button_action_equipment(void) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button_action_throw_grenade(void) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button_action_fire_primary(void) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button_action_crouch(void) const;
    c_enum<e_gamepad_button, unsigned char, 0, 25> get_actual_button_action_scope_zoom(void) const;

    c_enum<e_button_remapping_failure_reason, unsigned char, 0, 4> get_first_button_remapping_failure_reason(void) const;
    bool is_button_remapping_valid(void) const;
    bool is_button_remapping_failure_reason_multiple_actions_mapped_to_the_same_button(void) const;
    bool is_button_remapping_failure_reason_fire_weapon_not_on_trigger(void) const;
    bool is_button_remapping_failure_reason_reload_on_trigger(void) const;
    bool is_button_remapping_failure_reason_action_outside_remappable_button_range(void) const;

    long get_custom_action_count(void) const;
    c_enum<e_button_action, char, 0, 10> get_custom_action(long button_index) const;
    c_enum<e_button_action, char, 0, 10> get_custom_remappable_button_left_trigger(void) const;
    c_enum<e_button_action, char, 0, 10> get_custom_remappable_button_right_trigger(void) const;
    c_enum<e_button_action, char, 0, 10> get_custom_remappable_button_left_thumb(void) const;
    c_enum<e_button_action, char, 0, 10> get_custom_remappable_button_right_thumb(void) const;
    c_enum<e_button_action, char, 0, 10> get_custom_remappable_button_a(void) const;
    c_enum<e_button_action, char, 0, 10> get_custom_remappable_button_b(void) const;
    c_enum<e_button_action, char, 0, 10> get_custom_remappable_button_x(void) const;
    c_enum<e_button_action, char, 0, 10> get_custom_remappable_button_y(void) const;
    c_enum<e_button_action, char, 0, 10> get_custom_remappable_button_left_bumper(void) const;
    c_enum<e_button_action, char, 0, 10> get_custom_remappable_button_right_bumper(void) const;

    long get_actual_action_count(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_action(long button_index) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_analog_button_left_trigger(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_analog_button_right_trigger(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_dpad_up(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_dpad_down(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_dpad_left(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_dpad_right(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_start(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_back(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_left_thumb(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_right_thumb(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_a(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_b(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_x(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_y(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_left_bumper(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_binary_button_right_bumper(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_stick_direction_left_stick_left(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_stick_direction_left_stick_right(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_stick_direction_left_stick_up(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_stick_direction_left_stick_down(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_stick_direction_right_stick_left(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_stick_direction_right_stick_right(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_stick_direction_right_stick_up(void) const;
    c_enum<e_button_action, char, 0, 36> get_first_actual_gamepad_stick_direction_right_stick_down(void) const;

private:
    c_player_profile_interface const * get_profile(void) const;
    c_player_profile_interface * get_profile_writable(void) const;
    void update_player_configuration(void);
    argb_color index_to_emblem_color(long color_index) const;
    c_controller_interface * get_controller_interface(void) const;

    unsigned char m_profile_data[0x128 - 0x38];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PROFILE_DATA_COMPONENT_BASE_H__


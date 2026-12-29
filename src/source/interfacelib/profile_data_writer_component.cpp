/* ---------- headers */

#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\profile_data_writer_component.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\player_control.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_profile_data_writer_component_type_name = 0x0010010E,
    k_profile_data_writer_component_category = 9
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_profile_data_writer_component_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_controller_index, short, k_no_controller, k_any_controller>, &c_profile_data_component_base::get_controller_index>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_controller_index, short, k_no_controller, k_any_controller>, &c_profile_data_component_base::set_controller_index>
    },
    {
        { 0x000E0180, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_look_inverted>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, bool, &c_profile_data_component_base::set_controller_look_inverted>
    },
    {
        { 0x000E017C, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_flight_stick_aircraft_controls>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, bool, &c_profile_data_component_base::set_controller_flight_stick_aircraft_controls>
    },
    {
        { 0x000E0181, _cui_property_type_long, 1, &g_look_sensitivity_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_look_sensitivity, unsigned char, 0, 10>, &c_profile_data_component_base::get_controller_look_sensitivity>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_look_sensitivity, unsigned char, 0, 10>, &c_profile_data_component_base::set_controller_look_sensitivity>
    },
    {
        { 0x000E0156, _cui_property_type_long, 1, &g_button_presets_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_presets, unsigned char, 0, 7>, &c_profile_data_component_base::get_controller_button_preset>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_button_presets, unsigned char, 0, 7>, &c_profile_data_component_base::set_controller_button_preset>
    },
    {
        { 0x000E017F, _cui_property_type_long, 1, &g_joystick_presets_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_joystick_presets, unsigned char, 0, 4>, &c_profile_data_component_base::get_controller_joystick_preset>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_joystick_presets, unsigned char, 0, 4>, &c_profile_data_component_base::set_controller_joystick_preset>
    },
    {
        { 0x000E0152, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_auto_center_look>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, bool, &c_profile_data_component_base::set_controller_auto_center_look>
    },
    {
        { 0x000E0161, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_crouch_lock_enabled>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, bool, &c_profile_data_component_base::set_controller_crouch_lock_enabled>
    },
    {
        { 0x000E0183, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_southpaw>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, bool, &c_profile_data_component_base::set_controller_southpaw>
    },
    {
        { 0x000E015E, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_clench_protection>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, bool, &c_profile_data_component_base::set_controller_clench_protection>
    },
    {
        { 0x000E0068, _cui_property_type_long, 1, &g_camera_panning_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_camera_panning, unsigned char, 0, 2>, &c_profile_data_component_base::get_camera_panning>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_camera_panning, unsigned char, 0, 2>, &c_profile_data_component_base::set_camera_panning>
    },
    {
        { 0x000E0064, _cui_property_type_long, 1, &g_camera_flying_movement_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_camera_flying_movement, unsigned char, 0, 4>, &c_profile_data_component_base::get_camera_flying_movement>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_camera_flying_movement, unsigned char, 0, 4>, &c_profile_data_component_base::set_camera_flying_movement>
    },
    {
        { 0x000E0066, _cui_property_type_long, 1, &g_camera_look_sensitivity_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_camera_look_sensitivity, unsigned char, 0, 4>, &c_profile_data_component_base::get_camera_look_sensitivity>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_camera_look_sensitivity, unsigned char, 0, 4>, &c_profile_data_component_base::set_camera_look_sensitivity>
    },
    {
        { 0x000E0065, _cui_property_type_long, 1, &g_camera_flying_thrust_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_camera_flying_thrust, unsigned char, 0, 3>, &c_profile_data_component_base::get_camera_flying_thrust>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_camera_flying_thrust, unsigned char, 0, 3>, &c_profile_data_component_base::set_camera_flying_thrust>
    },
    {
        { 0x000E059A, _cui_property_type_const_wchar_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, wchar_t const *, &c_profile_data_component_base::get_service_tag_desired>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, wchar_t const *, &c_profile_data_component_base::set_service_tag_desired>
    },
    {
        { 0x000E01FB, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, long, &c_profile_data_component_base::get_emblem_foreground_index>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, long, &c_profile_data_component_base::set_emblem_foreground_index>
    },
    {
        { 0x000E01F9, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, long, &c_profile_data_component_base::get_emblem_background_index>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, long, &c_profile_data_component_base::set_emblem_background_index>
    },
    {
        { 0x000E01FA, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count>, &c_profile_data_component_base::get_emblem_flags>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count>, &c_profile_data_component_base::set_emblem_flags>
    },
    {
        { 0x000E01FD, _cui_property_type_argb_color, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, argb_color, &c_profile_data_component_base::get_emblem_primary_color>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, argb_color, &c_profile_data_component_base::set_emblem_primary_color>
    },
    {
        { 0x000E01FE, _cui_property_type_argb_color, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, argb_color, &c_profile_data_component_base::get_emblem_secondary_color>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, argb_color, &c_profile_data_component_base::set_emblem_secondary_color>
    },
    {
        { 0x000E01F8, _cui_property_type_argb_color, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, argb_color, &c_profile_data_component_base::get_emblem_background_color>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, argb_color, &c_profile_data_component_base::set_emblem_background_color>
    },
    {
        { 0x000E01FC, _cui_property_type_emblem_info, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, s_emblem_info, &c_profile_data_component_base::get_emblem_info>,
        cui_set_scalar_property_by_const_reference<c_profile_data_component_base, s_emblem_info, &c_profile_data_component_base::set_emblem_info>
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, s_player_configuration const *, &c_profile_data_component_base::get_player_configuration>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, s_player_configuration const *, &c_profile_data_component_base::set_player_configuration>
    },
    {
        { 0x000E0210, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_female_voice_enabled>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, bool, &c_profile_data_component_base::set_female_voice_enabled>
    },
    {
        { 0x000E068D, _cui_property_type_long, 1, &g_voice_mute_setting_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_voice_mute_setting, unsigned char, 0, 2>, &c_profile_data_component_base::get_voice_mute_setting>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_voice_mute_setting, unsigned char, 0, 2>, &c_profile_data_component_base::set_voice_mute_setting>
    },
    {
        { 0x000E068E, _cui_property_type_long, 1, &g_voice_output_setting_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_voice_output_setting, unsigned char, 0, 2>, &c_profile_data_component_base::get_voice_output_setting>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_voice_output_setting, unsigned char, 0, 2>, &c_profile_data_component_base::set_voice_output_setting>
    },
    {
        { 0x000E068C, _cui_property_type_long, 1, &g_voice_matchmaking_setting_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_voice_matchmaking_setting, unsigned char, 0, 2>, &c_profile_data_component_base::get_voice_matchmaking_setting>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_voice_matchmaking_setting, unsigned char, 0, 2>, &c_profile_data_component_base::set_voice_matchmaking_setting>
    },
    {
        { 0x000E0291, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_guide_voice_muted>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, bool, &c_profile_data_component_base::set_guide_voice_muted>
    },
    {
        { 0x000E0611, _cui_property_type_long, 1, &g_subtitle_setting_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_subtitle_setting, unsigned char, 0, 3>, &c_profile_data_component_base::get_subtitle_setting>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_subtitle_setting, unsigned char, 0, 3>, &c_profile_data_component_base::set_subtitle_setting>
    },
    {
        { 0x000E01E9, _cui_property_type_long, 1, &g_display_brightness_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_display_brightness, unsigned char, 0, 5>, &c_profile_data_component_base::get_display_brightness>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_display_brightness, unsigned char, 0, 5>, &c_profile_data_component_base::set_display_brightness>
    },
    {
        { 0x000E016D, _cui_property_type_long, 3, &g_remappable_buttons_enum_table },
        cui_object_component_get_property_element_count<c_profile_data_component_base, &c_profile_data_component_base::get_custom_button_count>,
        cui_get_array_property_element_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_count, &c_profile_data_component_base::get_custom_button>,
        cui_set_array_property_element_by_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_count, &c_profile_data_component_base::set_custom_button>
    },
    {
        { 0x000E0174, _cui_property_type_long, 3, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_jump>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::set_custom_button_action_jump>
    },
    {
        { 0x000E0177, _cui_property_type_long, 3, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_switch_grenade>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::set_custom_button_action_switch_grenade>
    },
    {
        { 0x000E0178, _cui_property_type_long, 3, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_switch_weapon>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::set_custom_button_action_switch_weapon>
    },
    {
        { 0x000E016E, _cui_property_type_long, 3, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_context_primary>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::set_custom_button_action_context_primary>
    },
    {
        { 0x000E0175, _cui_property_type_long, 3, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_melee_attack>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::set_custom_button_action_melee_attack>
    },
    {
        { 0x000E0170, _cui_property_type_long, 3, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_equipment>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::set_custom_button_action_equipment>
    },
    {
        { 0x000E0179, _cui_property_type_long, 3, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_throw_grenade>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::set_custom_button_action_throw_grenade>
    },
    {
        { 0x000E0171, _cui_property_type_long, 3, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_fire_primary>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::set_custom_button_action_fire_primary>
    },
    {
        { 0x000E016F, _cui_property_type_long, 3, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_crouch>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::set_custom_button_action_crouch>
    },
    {
        { 0x000E0176, _cui_property_type_long, 3, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_scope_zoom>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::set_custom_button_action_scope_zoom>
    },
    {
        { 0x000E0143, _cui_property_type_long, 3, &g_gamepad_buttons_enum_table },
        cui_object_component_get_property_element_count<c_profile_data_component_base, &c_profile_data_component_base::get_actual_button_count>,
        cui_get_array_property_element_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_count, &c_profile_data_component_base::get_actual_button>,
        NULL
    },
    {
        { 0x000E014A, _cui_property_type_long, 3, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_jump>,
        NULL
    },
    {
        { 0x000E014D, _cui_property_type_long, 3, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_switch_grenade>,
        NULL
    },
    {
        { 0x000E014E, _cui_property_type_long, 3, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_switch_weapon>,
        NULL
    },
    {
        { 0x000E0144, _cui_property_type_long, 3, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_context_primary>,
        NULL
    },
    {
        { 0x000E014B, _cui_property_type_long, 3, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_melee_attack>,
        NULL
    },
    {
        { 0x000E0146, _cui_property_type_long, 3, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_equipment>,
        NULL
    },
    {
        { 0x000E014F, _cui_property_type_long, 3, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_throw_grenade>,
        NULL
    },
    {
        { 0x000E0147, _cui_property_type_long, 3, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_fire_primary>,
        NULL
    },
    {
        { 0x000E0145, _cui_property_type_long, 3, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_crouch>,
        NULL
    },
    {
        { 0x000E014C, _cui_property_type_long, 3, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_scope_zoom>,
        NULL
    },
    {
        { 0x000E0159, _cui_property_type_long, 3, &g_button_remapping_failure_reason_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_remapping_failure_reason, unsigned char, 0, 4>, &c_profile_data_component_base::get_first_button_remapping_failure_reason>,
        NULL
    },
    {
        { 0x000E015D, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_button_remapping_valid>,
        NULL
    },
    {
        { 0x000E015A, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_button_remapping_failure_reason_multiple_actions_mapped_to_the_same_button>,
        NULL
    },
    {
        { 0x000E0158, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_button_remapping_failure_reason_fire_weapon_not_on_trigger>,
        NULL
    },
    {
        { 0x000E015B, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_button_remapping_failure_reason_reload_on_trigger>,
        NULL
    },
    {
        { 0x000E0157, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_button_remapping_failure_reason_action_outside_remappable_button_range>,
        NULL
    },
    {
        { 0x000E0162, _cui_property_type_long, 3, &g_button_actions_enum_table },
        cui_object_component_get_property_element_count<c_profile_data_component_base, &c_profile_data_component_base::get_custom_action_count>,
        cui_get_array_property_element_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_action_count, &c_profile_data_component_base::get_custom_action>,
        NULL
    },
    {
        { 0x000E0167, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_left_trigger>,
        NULL
    },
    {
        { 0x000E016A, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_right_trigger>,
        NULL
    },
    {
        { 0x000E0166, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_left_thumb>,
        NULL
    },
    {
        { 0x000E0169, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_right_thumb>,
        NULL
    },
    {
        { 0x000E0163, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_a>,
        NULL
    },
    {
        { 0x000E0164, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_b>,
        NULL
    },
    {
        { 0x000E016B, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_x>,
        NULL
    },
    {
        { 0x000E016C, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_y>,
        NULL
    },
    {
        { 0x000E0165, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_left_bumper>,
        NULL
    },
    {
        { 0x000E0168, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_right_bumper>,
        NULL
    },
    {
        { 0x000E012A, _cui_property_type_long, 3, &g_button_actions_enum_table },
        cui_object_component_get_property_element_count<c_profile_data_component_base, &c_profile_data_component_base::get_actual_action_count>,
        cui_get_array_property_element_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_actual_action_count, &c_profile_data_component_base::get_first_actual_action>,
        NULL
    },
    {
        { 0x000E0138, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_analog_button_left_trigger>,
        NULL
    },
    {
        { 0x000E013F, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_analog_button_right_trigger>,
        NULL
    },
    {
        { 0x000E0131, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_up>,
        NULL
    },
    {
        { 0x000E012E, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_down>,
        NULL
    },
    {
        { 0x000E012F, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_left>,
        NULL
    },
    {
        { 0x000E0130, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_right>,
        NULL
    },
    {
        { 0x000E0140, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_start>,
        NULL
    },
    {
        { 0x000E012D, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_back>,
        NULL
    },
    {
        { 0x000E0137, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_left_thumb>,
        NULL
    },
    {
        { 0x000E013E, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_right_thumb>,
        NULL
    },
    {
        { 0x000E012B, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_a>,
        NULL
    },
    {
        { 0x000E012C, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_b>,
        NULL
    },
    {
        { 0x000E0141, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_x>,
        NULL
    },
    {
        { 0x000E0142, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_y>,
        NULL
    },
    {
        { 0x000E0132, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_left_bumper>,
        NULL
    },
    {
        { 0x000E0139, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_right_bumper>,
        NULL
    },
    {
        { 0x000E0134, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_left>,
        NULL
    },
    {
        { 0x000E0135, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_right>,
        NULL
    },
    {
        { 0x000E0136, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_up>,
        NULL
    },
    {
        { 0x000E0133, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_down>,
        NULL
    },
    {
        { 0x000E013B, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_left>,
        NULL
    },
    {
        { 0x000E013C, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_right>,
        NULL
    },
    {
        { 0x000E013D, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_up>,
        NULL
    },
    {
        { 0x000E013A, _cui_property_type_long, 3, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_down>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_profile_data_writer_component>::g_instance =
{
    NULL,
    k_profile_data_writer_component_type_name,
    k_profile_data_writer_component_category,
    cui_component_create<c_profile_data_writer_component>,
    cui_component_clone<c_profile_data_writer_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_profile_data_writer_component>::g_instance(
    g_profile_data_writer_component_properties,
    sizeof(g_profile_data_writer_component_properties) / sizeof(g_profile_data_writer_component_properties[0]));

/* ---------- public code */

c_profile_data_writer_component::c_profile_data_writer_component(void) :
    c_profile_data_component_base(
        c_cui_class_component_description<c_profile_data_writer_component>::get(),
        c_cui_class_property_table<c_profile_data_writer_component>::get_instance())
{
}

void c_profile_data_component_base::set_controller_look_inverted(bool inverted)
{
    get_profile_writable()->set_controller_look_inverted(inverted, true);
}

void c_profile_data_component_base::set_controller_flight_stick_aircraft_controls(bool enabled)
{
    get_profile_writable()->set_controller_flight_stick_aircraft_controls(enabled, true);
}

void c_profile_data_component_base::set_controller_look_sensitivity(c_enum<e_look_sensitivity, unsigned char, 0, 10> sensitivity)
{
    get_profile_writable()->set_look_sensitivity(sensitivity, true);
}

void c_profile_data_component_base::set_controller_button_preset(c_enum<e_button_presets, unsigned char, 0, 7> preset)
{
    get_profile_writable()->set_button_preset(preset, true);
}

void c_profile_data_component_base::set_controller_joystick_preset(c_enum<e_joystick_presets, unsigned char, 0, 4> preset)
{
    get_profile_writable()->set_joystick_preset(preset, true);
}

void c_profile_data_component_base::set_controller_auto_center_look(bool enabled)
{
    get_profile_writable()->set_controller_auto_center_look(enabled, true);
}

void c_profile_data_component_base::set_controller_crouch_lock_enabled(bool enabled)
{
    get_profile_writable()->set_controller_crouch_lock_enabled(enabled, true);
}

void c_profile_data_component_base::set_controller_southpaw(bool enabled)
{
    get_profile_writable()->set_controller_southpaw(enabled, true);
}

void c_profile_data_component_base::set_controller_clench_protection(bool enabled)
{
    get_profile_writable()->set_controller_clench_protection(enabled, true);
}

void c_profile_data_component_base::set_camera_panning(c_enum<e_camera_panning, unsigned char, 0, 2> panning)
{
    get_profile_writable()->set_camera_panning(panning, true);
}

void c_profile_data_component_base::set_camera_flying_movement(c_enum<e_camera_flying_movement, unsigned char, 0, 4> movement)
{
    get_profile_writable()->set_camera_flying_movement(movement, true);
}

void c_profile_data_component_base::set_camera_look_sensitivity(c_enum<e_camera_look_sensitivity, unsigned char, 0, 4> sensitivity)
{
    get_profile_writable()->set_camera_look_sensitivity(sensitivity, true);
}

void c_profile_data_component_base::set_camera_flying_thrust(c_enum<e_camera_flying_thrust, unsigned char, 0, 3> thrust)
{
    get_profile_writable()->set_camera_flying_thrust(thrust, true);
}

wchar_t const * c_profile_data_component_base::get_service_tag_desired(void) const
{
    return get_profile()->get_desired_service_tag();
}

void c_profile_data_component_base::set_service_tag_desired(wchar_t const * service_tag)
{
    get_profile_writable()->set_desired_service_tag(service_tag, true);
}

void c_profile_data_component_base::set_emblem_foreground_index(long index)
{
    s_emblem_info emblem_info = get_profile()->get_emblem_info();
    emblem_info.foreground_emblem_index = static_cast<unsigned char>(index);
    get_profile_writable()->set_emblem_info(&emblem_info, true);
}

void c_profile_data_component_base::set_emblem_background_index(long index)
{
    s_emblem_info emblem_info = get_profile()->get_emblem_info();
    emblem_info.background_emblem_index = static_cast<unsigned char>(index);
    get_profile_writable()->set_emblem_info(&emblem_info, true);
}

void c_profile_data_component_base::set_emblem_flags(c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> flags)
{
    s_emblem_info emblem_info = get_profile()->get_emblem_info();
    emblem_info.emblem_info_flags = flags;
    get_profile_writable()->set_emblem_info(&emblem_info, true);
}

void c_profile_data_component_base::set_emblem_primary_color(argb_color color)
{
}

void c_profile_data_component_base::set_emblem_secondary_color(argb_color color)
{
}

void c_profile_data_component_base::set_emblem_background_color(argb_color color)
{
}

void c_profile_data_component_base::set_emblem_info(s_emblem_info const & emblem_info)
{
    get_profile_writable()->set_emblem_info(&emblem_info, true);
}

void c_profile_data_component_base::set_player_configuration(s_player_configuration const * configuration)
{
    if (configuration != NULL)
    {
        get_profile_writable()->set_player_appearance(&configuration->client.appearance, true);
    }
}

void c_profile_data_component_base::set_female_voice_enabled(bool enabled)
{
    get_profile_writable()->set_female_voice_enabled(enabled, true);
}

void c_profile_data_component_base::set_voice_mute_setting(c_enum<e_voice_mute_setting, unsigned char, 0, 2> setting)
{
    get_profile_writable()->set_voice_mute_setting(setting, true);
}

void c_profile_data_component_base::set_voice_output_setting(c_enum<e_voice_output_setting, unsigned char, 0, 2> setting)
{
    get_profile_writable()->set_voice_output_setting(setting, true);
}

void c_profile_data_component_base::set_voice_matchmaking_setting(c_enum<e_voice_matchmaking_setting, unsigned char, 0, 2> setting)
{
    get_profile_writable()->set_voice_matchmaking_setting(setting, true);
}

void c_profile_data_component_base::set_guide_voice_muted(bool muted)
{
    get_profile_writable()->set_guide_voice_muted(muted);
}

void c_profile_data_component_base::set_subtitle_setting(c_enum<e_subtitle_setting, unsigned char, 0, 3> setting)
{
    get_profile_writable()->set_subtitle_setting(setting, true);
}

void c_profile_data_component_base::set_display_brightness(c_enum<e_display_brightness, unsigned char, 0, 5> brightness)
{
    get_profile_writable()->set_display_brightness(brightness, true);
}

void c_profile_data_component_base::set_custom_button(long action_index, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button)
{
    get_profile_writable()->set_custom_button(static_cast<e_button_action>(action_index), button, true);
}

void c_profile_data_component_base::set_custom_button_action_jump(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button)
{
    set_custom_button(0, button);
}

void c_profile_data_component_base::set_custom_button_action_switch_grenade(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button)
{
    set_custom_button(1, button);
}

void c_profile_data_component_base::set_custom_button_action_switch_weapon(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button)
{
    set_custom_button(2, button);
}

void c_profile_data_component_base::set_custom_button_action_context_primary(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button)
{
    set_custom_button(3, button);
}

void c_profile_data_component_base::set_custom_button_action_melee_attack(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button)
{
    set_custom_button(4, button);
}

void c_profile_data_component_base::set_custom_button_action_equipment(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button)
{
    set_custom_button(5, button);
}

void c_profile_data_component_base::set_custom_button_action_throw_grenade(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button)
{
    set_custom_button(6, button);
}

void c_profile_data_component_base::set_custom_button_action_fire_primary(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button)
{
    set_custom_button(7, button);
}

void c_profile_data_component_base::set_custom_button_action_crouch(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button)
{
    set_custom_button(8, button);
}

void c_profile_data_component_base::set_custom_button_action_scope_zoom(c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> button)
{
    set_custom_button(9, button);
}

c_enum<e_button_remapping_failure_reason, unsigned char, 0, 4> c_profile_data_component_base::get_first_button_remapping_failure_reason(void) const
{
    return get_profile()->get_first_button_remapping_failure_reason();
}

bool c_profile_data_component_base::is_button_remapping_valid(void) const
{
    return get_profile()->is_button_remapping_valid();
}

long c_profile_data_component_base::get_custom_action_count(void) const
{
    return k_number_of_remappable_buttons;
}

/* ---------- private code */

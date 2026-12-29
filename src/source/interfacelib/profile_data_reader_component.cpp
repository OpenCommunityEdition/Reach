/* ---------- headers */

#include <string.h>

#include "blamlib\player_grades.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\profile_data_reader_component.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\game\player_rewards\player_cookies.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\shell\shell_xenon.h"
#include "omaha\units\units.h"

/* ---------- constants */

#define m_controller_index (*reinterpret_cast<e_controller_index *>(const_cast<unsigned char *>(m_profile_data)))
#define m_player_configuration (*reinterpret_cast<s_player_configuration *>(const_cast<unsigned char *>(m_profile_data + 8)))


enum
{
    k_profile_data_reader_component_type_name = 0x0010010D,
    k_profile_data_reader_component_category = 9
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_profile_data_reader_component_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_controller_index, short, k_no_controller, k_any_controller>, &c_profile_data_component_base::get_controller_index>,
        cui_set_scalar_property_by_value<c_profile_data_component_base, c_enum<e_controller_index, short, k_no_controller, k_any_controller>, &c_profile_data_component_base::set_controller_index>
    },
    {
        { 0x000E0180, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_look_inverted>,
        NULL
    },
    {
        { 0x000E017C, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_flight_stick_aircraft_controls>,
        NULL
    },
    {
        { 0x000E0181, _cui_property_type_long, 2, &g_look_sensitivity_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_look_sensitivity, unsigned char, 0, 10>, &c_profile_data_component_base::get_controller_look_sensitivity>,
        NULL
    },
    {
        { 0x000E0156, _cui_property_type_long, 2, &g_button_presets_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_presets, unsigned char, 0, 7>, &c_profile_data_component_base::get_controller_button_preset>,
        NULL
    },
    {
        { 0x000E017F, _cui_property_type_long, 2, &g_joystick_presets_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_joystick_presets, unsigned char, 0, 4>, &c_profile_data_component_base::get_controller_joystick_preset>,
        NULL
    },
    {
        { 0x000E0152, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_auto_center_look>,
        NULL
    },
    {
        { 0x000E0161, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_crouch_lock_enabled>,
        NULL
    },
    {
        { 0x000E0183, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_southpaw>,
        NULL
    },
    {
        { 0x000E015E, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_controller_clench_protection>,
        NULL
    },
    {
        { 0x000E0068, _cui_property_type_long, 2, &g_camera_panning_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_camera_panning, unsigned char, 0, 2>, &c_profile_data_component_base::get_camera_panning>,
        NULL
    },
    {
        { 0x000E0064, _cui_property_type_long, 2, &g_camera_flying_movement_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_camera_flying_movement, unsigned char, 0, 4>, &c_profile_data_component_base::get_camera_flying_movement>,
        NULL
    },
    {
        { 0x000E0066, _cui_property_type_long, 2, &g_camera_look_sensitivity_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_camera_look_sensitivity, unsigned char, 0, 4>, &c_profile_data_component_base::get_camera_look_sensitivity>,
        NULL
    },
    {
        { 0x000E0065, _cui_property_type_long, 2, &g_camera_flying_thrust_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_camera_flying_thrust, unsigned char, 0, 3>, &c_profile_data_component_base::get_camera_flying_thrust>,
        NULL
    },
    {
        { 0x000E059B, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, wchar_t const *, &c_profile_data_component_base::get_service_tag_validated>,
        NULL
    },
    {
        { 0x000E01EC, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, wchar_t const *, &c_profile_data_component_base::get_display_name>,
        NULL
    },
    {
        { 0x000E01FB, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, long, &c_profile_data_component_base::get_emblem_foreground_index>,
        NULL
    },
    {
        { 0x000E01F9, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, long, &c_profile_data_component_base::get_emblem_background_index>,
        NULL
    },
    {
        { 0x000E01FA, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count>, &c_profile_data_component_base::get_emblem_flags>,
        NULL
    },
    {
        { 0x000E01FD, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, argb_color, &c_profile_data_component_base::get_emblem_primary_color>,
        NULL
    },
    {
        { 0x000E01FE, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, argb_color, &c_profile_data_component_base::get_emblem_secondary_color>,
        NULL
    },
    {
        { 0x000E01F8, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, argb_color, &c_profile_data_component_base::get_emblem_background_color>,
        NULL
    },
    {
        { 0x000E0210, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_female_voice_enabled>,
        NULL
    },
    {
        { 0x000E068D, _cui_property_type_long, 2, &g_voice_mute_setting_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_voice_mute_setting, unsigned char, 0, 2>, &c_profile_data_component_base::get_voice_mute_setting>,
        NULL
    },
    {
        { 0x000E068E, _cui_property_type_long, 2, &g_voice_output_setting_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_voice_output_setting, unsigned char, 0, 2>, &c_profile_data_component_base::get_voice_output_setting>,
        NULL
    },
    {
        { 0x000E068C, _cui_property_type_long, 2, &g_voice_matchmaking_setting_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_voice_matchmaking_setting, unsigned char, 0, 2>, &c_profile_data_component_base::get_voice_matchmaking_setting>,
        NULL
    },
    {
        { 0x000E0291, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_guide_voice_muted>,
        NULL
    },
    {
        { 0x000E0611, _cui_property_type_long, 2, &g_subtitle_setting_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_subtitle_setting, unsigned char, 0, 3>, &c_profile_data_component_base::get_subtitle_setting>,
        NULL
    },
    {
        { 0x000E01E9, _cui_property_type_long, 2, &g_display_brightness_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_display_brightness, unsigned char, 0, 5>, &c_profile_data_component_base::get_display_brightness>,
        NULL
    },
    {
        { 0x000E062D, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_temporary_profile>,
        NULL
    },
    {
        { 0x000E028F, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_guest_profile>,
        NULL
    },
    {
        { 0x000E062C, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_temporary_or_guest_profile>,
        NULL
    },
    {
        { 0x000E0317, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_signed_into_live>,
        NULL
    },
    {
        { 0x000E03B9, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_live_account>,
        NULL
    },
    {
        { 0x000E03BA, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_live_enabled>,
        NULL
    },
    {
        { 0x000E029A, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::has_storage_device>,
        NULL
    },
    {
        { 0x000E029B, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::has_utility_drive>,
        NULL
    },
    {
        { 0x000E00A5, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::can_use_recent_files>,
        NULL
    },
    {
        { 0x000E00A4, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::can_use_local_content>,
        NULL
    },
    {
        { 0x000E00A2, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::can_use_file_shares>,
        NULL
    },
    {
        { 0x000E00A1, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::can_use_any_content>,
        NULL
    },
    {
        { 0x000E018A, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, long, &c_profile_data_component_base::get_total_cookie_count>,
        NULL
    },
    {
        { 0x000E0187, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, long, &c_profile_data_component_base::get_cookie_count>,
        NULL
    },
    {
        { 0x000E0185, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, long, &c_profile_data_component_base::get_cookie_progress>,
        NULL
    },
    {
        { 0x000E0186, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, long, &c_profile_data_component_base::get_cookie_target>,
        NULL
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, s_player_configuration const *, &c_profile_data_component_base::get_player_configuration>,
        NULL
    },
    {
        { 0x000E0504, _cui_property_type_qword, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, unsigned __int64, &c_profile_data_component_base::get_player_xuid>,
        NULL
    },
    {
        { 0x000E01FC, _cui_property_type_emblem_info, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, s_emblem_info, &c_profile_data_component_base::get_emblem_info>,
        NULL
    },
    {
        { 0x000E028E, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_cui_string_id, &c_profile_data_component_base::get_grade_name>,
        NULL
    },
    {
        { 0x000E0463, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_cui_string_id, &c_profile_data_component_base::get_next_grade_name>,
        NULL
    },
    {
        { 0x000E0298, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::get_has_new_supply_depot_items>,
        NULL
    },
    {
        { 0x000E016D, _cui_property_type_long, 2, &g_remappable_buttons_enum_table },
        cui_object_component_get_property_element_count<c_profile_data_component_base, &c_profile_data_component_base::get_custom_button_count>,
        cui_get_array_property_element_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_count, &c_profile_data_component_base::get_custom_button>,
        NULL
    },
    {
        { 0x000E0174, _cui_property_type_long, 2, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_jump>,
        NULL
    },
    {
        { 0x000E0177, _cui_property_type_long, 2, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_switch_grenade>,
        NULL
    },
    {
        { 0x000E0178, _cui_property_type_long, 2, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_switch_weapon>,
        NULL
    },
    {
        { 0x000E016E, _cui_property_type_long, 2, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_context_primary>,
        NULL
    },
    {
        { 0x000E0175, _cui_property_type_long, 2, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_melee_attack>,
        NULL
    },
    {
        { 0x000E0170, _cui_property_type_long, 2, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_equipment>,
        NULL
    },
    {
        { 0x000E0179, _cui_property_type_long, 2, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_throw_grenade>,
        NULL
    },
    {
        { 0x000E0171, _cui_property_type_long, 2, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_fire_primary>,
        NULL
    },
    {
        { 0x000E016F, _cui_property_type_long, 2, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_crouch>,
        NULL
    },
    {
        { 0x000E0176, _cui_property_type_long, 2, &g_remappable_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons>, &c_profile_data_component_base::get_custom_button_action_scope_zoom>,
        NULL
    },
    {
        { 0x000E0143, _cui_property_type_long, 2, &g_gamepad_buttons_enum_table },
        cui_object_component_get_property_element_count<c_profile_data_component_base, &c_profile_data_component_base::get_actual_button_count>,
        cui_get_array_property_element_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_count, &c_profile_data_component_base::get_actual_button>,
        NULL
    },
    {
        { 0x000E014A, _cui_property_type_long, 2, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_jump>,
        NULL
    },
    {
        { 0x000E014D, _cui_property_type_long, 2, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_switch_grenade>,
        NULL
    },
    {
        { 0x000E014E, _cui_property_type_long, 2, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_switch_weapon>,
        NULL
    },
    {
        { 0x000E0144, _cui_property_type_long, 2, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_context_primary>,
        NULL
    },
    {
        { 0x000E014B, _cui_property_type_long, 2, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_melee_attack>,
        NULL
    },
    {
        { 0x000E0146, _cui_property_type_long, 2, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_equipment>,
        NULL
    },
    {
        { 0x000E014F, _cui_property_type_long, 2, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_throw_grenade>,
        NULL
    },
    {
        { 0x000E0147, _cui_property_type_long, 2, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_fire_primary>,
        NULL
    },
    {
        { 0x000E0145, _cui_property_type_long, 2, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_crouch>,
        NULL
    },
    {
        { 0x000E014C, _cui_property_type_long, 2, &g_gamepad_buttons_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_gamepad_button, unsigned char, 0, 25>, &c_profile_data_component_base::get_actual_button_action_scope_zoom>,
        NULL
    },
    {
        { 0x000E015A, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_button_remapping_failure_reason_multiple_actions_mapped_to_the_same_button>,
        NULL
    },
    {
        { 0x000E0158, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_button_remapping_failure_reason_fire_weapon_not_on_trigger>,
        NULL
    },
    {
        { 0x000E015B, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_button_remapping_failure_reason_reload_on_trigger>,
        NULL
    },
    {
        { 0x000E0157, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, bool, &c_profile_data_component_base::is_button_remapping_failure_reason_action_outside_remappable_button_range>,
        NULL
    },
    {
        { 0x000E0167, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_left_trigger>,
        NULL
    },
    {
        { 0x000E016A, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_right_trigger>,
        NULL
    },
    {
        { 0x000E0166, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_left_thumb>,
        NULL
    },
    {
        { 0x000E0169, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_right_thumb>,
        NULL
    },
    {
        { 0x000E0163, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_a>,
        NULL
    },
    {
        { 0x000E0164, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_b>,
        NULL
    },
    {
        { 0x000E016B, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_x>,
        NULL
    },
    {
        { 0x000E016C, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_y>,
        NULL
    },
    {
        { 0x000E0165, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_left_bumper>,
        NULL
    },
    {
        { 0x000E0168, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 10>, &c_profile_data_component_base::get_custom_remappable_button_right_bumper>,
        NULL
    },
    {
        { 0x000E012A, _cui_property_type_long, 2, &g_button_actions_enum_table },
        cui_object_component_get_property_element_count<c_profile_data_component_base, &c_profile_data_component_base::get_actual_action_count>,
        cui_get_array_property_element_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_actual_action_count, &c_profile_data_component_base::get_first_actual_action>,
        NULL
    },
    {
        { 0x000E0138, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_analog_button_left_trigger>,
        NULL
    },
    {
        { 0x000E013F, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_analog_button_right_trigger>,
        NULL
    },
    {
        { 0x000E0131, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_up>,
        NULL
    },
    {
        { 0x000E012E, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_down>,
        NULL
    },
    {
        { 0x000E012F, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_left>,
        NULL
    },
    {
        { 0x000E0130, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_right>,
        NULL
    },
    {
        { 0x000E0140, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_start>,
        NULL
    },
    {
        { 0x000E012D, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_back>,
        NULL
    },
    {
        { 0x000E0137, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_left_thumb>,
        NULL
    },
    {
        { 0x000E013E, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_right_thumb>,
        NULL
    },
    {
        { 0x000E012B, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_a>,
        NULL
    },
    {
        { 0x000E012C, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_b>,
        NULL
    },
    {
        { 0x000E0141, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_x>,
        NULL
    },
    {
        { 0x000E0142, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_y>,
        NULL
    },
    {
        { 0x000E0132, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_left_bumper>,
        NULL
    },
    {
        { 0x000E0139, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_binary_button_right_bumper>,
        NULL
    },
    {
        { 0x000E0134, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_left>,
        NULL
    },
    {
        { 0x000E0135, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_right>,
        NULL
    },
    {
        { 0x000E0136, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_up>,
        NULL
    },
    {
        { 0x000E0133, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_down>,
        NULL
    },
    {
        { 0x000E013B, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_left>,
        NULL
    },
    {
        { 0x000E013C, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_right>,
        NULL
    },
    {
        { 0x000E013D, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_up>,
        NULL
    },
    {
        { 0x000E013A, _cui_property_type_long, 2, &g_button_actions_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_profile_data_component_base, c_enum<e_button_action, char, 0, 36>, &c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_down>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_profile_data_reader_component>::g_instance =
{
    NULL,
    k_profile_data_reader_component_type_name,
    k_profile_data_reader_component_category,
    cui_component_create<c_profile_data_reader_component>,
    cui_component_clone<c_profile_data_reader_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_profile_data_reader_component>::g_instance(
    g_profile_data_reader_component_properties,
    sizeof(g_profile_data_reader_component_properties) / sizeof(g_profile_data_reader_component_properties[0]));

/* ---------- public code */

c_profile_data_reader_component::c_profile_data_reader_component(void) :
    c_profile_data_component_base(
        c_cui_class_component_description<c_profile_data_reader_component>::get(),
        c_cui_class_property_table<c_profile_data_reader_component>::get_instance())
{
}

c_profile_data_component_base::c_profile_data_component_base(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table)
{
    m_controller_index = k_no_controller;
    m_player_configuration.s_player_configuration::s_player_configuration();
}

c_profile_data_component_base::c_profile_data_component_base(c_profile_data_component_base const & other) :
    c_cui_object_component(other)
{
    m_controller_index = *reinterpret_cast<e_controller_index const *>(other.m_profile_data);
    m_player_configuration = *reinterpret_cast<s_player_configuration const *>(other.m_profile_data + 8);
}

bool c_profile_data_component_base::do_get_property(long property_index, long element_index, s_cui_property_value * value) const
{
    bool is_controller_index_property = (do_get_property_index(0x000E017E) == property_index);
    bool is_profile_valid;
    is_profile_valid = (VALID_CONTROLLER(m_controller_index) && controller_get(m_controller_index)->in_use() && get_profile() != NULL);
    if (is_controller_index_property || is_profile_valid)
    {
        return c_cui_object_component::do_get_property(property_index, element_index, value);
    }
    return false;
}

bool c_profile_data_component_base::do_set_property(long property_index, long element_index, s_cui_property_value const * value)
{
    bool is_controller_index_property = (do_get_property_index(0x000E017E) == property_index);
    bool is_profile_valid;
    is_profile_valid = (VALID_CONTROLLER(m_controller_index) && controller_get(m_controller_index)->in_use() && get_profile_writable() != NULL);
    if (is_controller_index_property || is_profile_valid)
    {
        return c_cui_object_component::do_set_property(property_index, element_index, value);
    }
    return false;
}

void c_profile_data_component_base::do_update(c_cui_update_context * context)
{
    c_cui_component::do_update(context);
    bool has_profile = (VALID_CONTROLLER(m_controller_index) && controller_get(m_controller_index)->in_use() && get_profile() != NULL);
    if (has_profile)
    {
        update_player_configuration();
    }
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_profile_data_component_base::get_controller_index(void) const
{
    return m_controller_index;
}

void c_profile_data_component_base::set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
{
    m_controller_index = controller_index;
}

bool c_profile_data_component_base::get_controller_look_inverted(void) const
{
    return get_profile()->get_controller_look_inverted();
}

bool c_profile_data_component_base::get_controller_flight_stick_aircraft_controls(void) const
{
    return get_profile()->get_controller_flight_stick_aircraft_controls();
}

c_enum<e_look_sensitivity, unsigned char, 0, 10> c_profile_data_component_base::get_controller_look_sensitivity(void) const
{
    return get_profile()->get_look_sensitivity();
}

c_enum<e_button_presets, unsigned char, 0, 7> c_profile_data_component_base::get_controller_button_preset(void) const
{
    return get_profile()->get_button_preset();
}

c_enum<e_joystick_presets, unsigned char, 0, 4> c_profile_data_component_base::get_controller_joystick_preset(void) const
{
    return get_profile()->get_joystick_preset();
}

bool c_profile_data_component_base::get_controller_auto_center_look(void) const
{
    return get_profile()->get_controller_auto_center_look();
}

bool c_profile_data_component_base::get_controller_crouch_lock_enabled(void) const
{
    return get_profile()->get_controller_crouch_lock_enabled();
}

bool c_profile_data_component_base::get_controller_southpaw(void) const
{
    return get_profile()->get_controller_southpaw();
}

bool c_profile_data_component_base::get_controller_clench_protection(void) const
{
    return get_profile()->get_controller_clench_protection();
}

c_enum<e_camera_panning, unsigned char, 0, 2> c_profile_data_component_base::get_camera_panning(void) const
{
    return get_profile()->get_camera_panning();
}

c_enum<e_camera_flying_movement, unsigned char, 0, 4> c_profile_data_component_base::get_camera_flying_movement(void) const
{
    return get_profile()->get_camera_flying_movement();
}

c_enum<e_camera_look_sensitivity, unsigned char, 0, 4> c_profile_data_component_base::get_camera_look_sensitivity(void) const
{
    return get_profile()->get_camera_look_sensitivity();
}

c_enum<e_camera_flying_thrust, unsigned char, 0, 3> c_profile_data_component_base::get_camera_flying_thrust(void) const
{
    return get_profile()->get_camera_flying_thrust();
}

wchar_t const * c_profile_data_component_base::get_service_tag_validated(void) const
{
    return online_is_connected_to_live() ? get_profile()->get_service_tag_validated() : get_profile()->get_desired_service_tag();
}

wchar_t const * c_profile_data_component_base::get_display_name(void) const
{
    return controller_get(m_controller_index)->get_display_name();
}

long c_profile_data_component_base::get_emblem_foreground_index(void) const
{
    return get_profile()->get_emblem_info().foreground_emblem_index;
}

long c_profile_data_component_base::get_emblem_background_index(void) const
{
    return get_profile()->get_emblem_info().background_emblem_index;
}

c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> c_profile_data_component_base::get_emblem_flags(void) const
{
    return get_profile()->get_emblem_info().emblem_info_flags;
}

argb_color c_profile_data_component_base::get_emblem_primary_color(void) const
{
    return index_to_emblem_color(get_profile()->get_emblem_info().primary_color_index);
}

argb_color c_profile_data_component_base::get_emblem_secondary_color(void) const
{
    return index_to_emblem_color(get_profile()->get_emblem_info().secondary_color_index);
}

argb_color c_profile_data_component_base::get_emblem_background_color(void) const
{
    return index_to_emblem_color(get_profile()->get_emblem_info().background_color_index);
}

bool c_profile_data_component_base::get_female_voice_enabled(void) const
{
    return get_profile()->get_female_voice_enabled();
}

c_enum<e_voice_mute_setting, unsigned char, 0, 2> c_profile_data_component_base::get_voice_mute_setting(void) const
{
    return get_profile()->get_voice_mute_setting();
}

c_enum<e_voice_output_setting, unsigned char, 0, 2> c_profile_data_component_base::get_voice_output_setting(void) const
{
    return get_profile()->get_voice_output_setting();
}

c_enum<e_voice_matchmaking_setting, unsigned char, 0, 2> c_profile_data_component_base::get_voice_matchmaking_setting(void) const
{
    return get_profile()->get_voice_matchmaking_setting();
}

bool c_profile_data_component_base::get_guide_voice_muted(void) const
{
    return get_profile()->get_guide_voice_muted();
}

c_enum<e_subtitle_setting, unsigned char, 0, 3> c_profile_data_component_base::get_subtitle_setting(void) const
{
    return get_profile()->get_subtitle_setting();
}

c_enum<e_display_brightness, unsigned char, 0, 5> c_profile_data_component_base::get_display_brightness(void) const
{
    return get_profile()->get_display_brightness();
}

bool c_profile_data_component_base::is_temporary_profile(void) const
{
    return get_controller_interface()->is_unsigned_in_user();
}

bool c_profile_data_component_base::is_guest_profile(void) const
{
    return get_controller_interface()->is_guest();
}

bool c_profile_data_component_base::is_temporary_or_guest_profile(void) const
{
    return is_temporary_profile() || is_guest_profile();
}

bool c_profile_data_component_base::is_signed_into_live(void) const
{
    return controller_get(m_controller_index)->is_signed_in_to_live();
}

bool c_profile_data_component_base::is_live_account(void) const
{
    return controller_get(m_controller_index)->is_silver_or_gold_live();
}

bool c_profile_data_component_base::is_live_enabled(void) const
{
    return controller_get(m_controller_index)->is_allowed_online_multiplayer_gaming();
}

bool c_profile_data_component_base::has_storage_device(void) const
{
    return controller_get(m_controller_index)->storage_device_valid();
}

bool c_profile_data_component_base::has_utility_drive(void) const
{
    return shell_has_utility_drive();
}

bool c_profile_data_component_base::can_use_recent_files(void) const
{
    return has_utility_drive();
}

bool c_profile_data_component_base::can_use_local_content(void) const
{
    return has_storage_device() && !is_temporary_or_guest_profile();
}

bool c_profile_data_component_base::can_use_file_shares(void) const
{
    return has_utility_drive() && is_live_account() && is_live_enabled() && !is_temporary_or_guest_profile();
}

bool c_profile_data_component_base::can_use_any_content(void) const
{
    return has_utility_drive() || can_use_local_content() || can_use_file_shares();
}

long c_profile_data_component_base::get_total_cookie_count(void) const
{
    return is_temporary_or_guest_profile() ? 0 : player_rewards_get_cookie_total(m_controller_index);
}

long c_profile_data_component_base::get_cookie_count(void) const
{
    return is_temporary_or_guest_profile() ? 0 : player_rewards_get_available_cookies(m_controller_index);
}

long c_profile_data_component_base::get_cookie_progress(void) const
{
    return is_temporary_or_guest_profile() ? 0 : player_rewards_get_cookie_total(m_controller_index) - player_rewards_get_controller_current_grade_cookie_threshold(m_controller_index);
}

long c_profile_data_component_base::get_cookie_target(void) const
{
    return is_temporary_or_guest_profile() ? 0 : player_rewards_get_controller_next_grade_cookie_threshold(m_controller_index) - player_rewards_get_controller_current_grade_cookie_threshold(m_controller_index);
}

s_player_configuration const * c_profile_data_component_base::get_player_configuration(void) const
{
    return &m_player_configuration;
}

unsigned __int64 c_profile_data_component_base::get_player_xuid(void) const
{
    return m_player_configuration.client.player_xuid;
}

s_emblem_info c_profile_data_component_base::get_emblem_info(void) const
{
    return m_player_configuration.client.appearance.emblem_info;
}

c_cui_string_id c_profile_data_component_base::get_grade_name(void) const
{
    return c_cui_string_id(is_temporary_or_guest_profile() ? 0 : player_rewards_get_controller_current_grade_name(m_controller_index));
}

c_cui_string_id c_profile_data_component_base::get_next_grade_name(void) const
{
    return c_cui_string_id(is_temporary_or_guest_profile() ? 0 : player_rewards_get_controller_next_grade_name(m_controller_index));
}

bool c_profile_data_component_base::get_has_new_supply_depot_items(void) const
{
    bool has_new_items = false;
    if (!is_temporary_or_guest_profile())
    {
        c_flags<e_cookie_purchase_flags, unsigned char, k_cookie_purchase_flags_count> exclude_flags;
        exclude_flags.set(_cookie_purchase_flag_does_not_count_toward_percent_complete, true);
        has_new_items = cookie_purchase_item_test_new_items(
            m_controller_index,
            get_profile()->get_viewed_purchase_flags(),
            true,
            false,
            false,
            true,
            NULL);
    }
    return has_new_items;
}

long c_profile_data_component_base::get_custom_button_count(void) const
{
    return 10;
}

c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> c_profile_data_component_base::get_custom_button(long action_index) const
{
    return get_profile()->get_custom_button(static_cast<e_button_action>(action_index));
}

c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> c_profile_data_component_base::get_custom_button_action_jump(void) const
{
    return get_custom_button(0);
}

c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> c_profile_data_component_base::get_custom_button_action_switch_grenade(void) const
{
    return get_custom_button(1);
}

c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> c_profile_data_component_base::get_custom_button_action_switch_weapon(void) const
{
    return get_custom_button(2);
}

c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> c_profile_data_component_base::get_custom_button_action_context_primary(void) const
{
    return get_custom_button(3);
}

c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> c_profile_data_component_base::get_custom_button_action_melee_attack(void) const
{
    return get_custom_button(4);
}

c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> c_profile_data_component_base::get_custom_button_action_equipment(void) const
{
    return get_custom_button(5);
}

c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> c_profile_data_component_base::get_custom_button_action_throw_grenade(void) const
{
    return get_custom_button(6);
}

c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> c_profile_data_component_base::get_custom_button_action_fire_primary(void) const
{
    return get_custom_button(7);
}

c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> c_profile_data_component_base::get_custom_button_action_crouch(void) const
{
    return get_custom_button(8);
}

c_enum<e_remappable_button, char, _remappable_button_0, k_number_of_remappable_buttons> c_profile_data_component_base::get_custom_button_action_scope_zoom(void) const
{
    return get_custom_button(9);
}

long c_profile_data_component_base::get_actual_button_count(void) const
{
    return 36;
}

c_enum<e_gamepad_button, unsigned char, 0, 25> c_profile_data_component_base::get_actual_button(long action_index) const
{
    return get_profile()->get_actual_button(static_cast<e_button_action>(action_index));
}

c_enum<e_gamepad_button, unsigned char, 0, 25> c_profile_data_component_base::get_actual_button_action_jump(void) const
{
    return get_actual_button(0);
}

c_enum<e_gamepad_button, unsigned char, 0, 25> c_profile_data_component_base::get_actual_button_action_switch_grenade(void) const
{
    return get_actual_button(1);
}

c_enum<e_gamepad_button, unsigned char, 0, 25> c_profile_data_component_base::get_actual_button_action_switch_weapon(void) const
{
    return get_actual_button(2);
}

c_enum<e_gamepad_button, unsigned char, 0, 25> c_profile_data_component_base::get_actual_button_action_context_primary(void) const
{
    return get_actual_button(3);
}

c_enum<e_gamepad_button, unsigned char, 0, 25> c_profile_data_component_base::get_actual_button_action_melee_attack(void) const
{
    return get_actual_button(4);
}

c_enum<e_gamepad_button, unsigned char, 0, 25> c_profile_data_component_base::get_actual_button_action_equipment(void) const
{
    return get_actual_button(5);
}

c_enum<e_gamepad_button, unsigned char, 0, 25> c_profile_data_component_base::get_actual_button_action_throw_grenade(void) const
{
    return get_actual_button(6);
}

c_enum<e_gamepad_button, unsigned char, 0, 25> c_profile_data_component_base::get_actual_button_action_fire_primary(void) const
{
    return get_actual_button(7);
}

c_enum<e_gamepad_button, unsigned char, 0, 25> c_profile_data_component_base::get_actual_button_action_crouch(void) const
{
    return get_actual_button(8);
}

c_enum<e_gamepad_button, unsigned char, 0, 25> c_profile_data_component_base::get_actual_button_action_scope_zoom(void) const
{
    return get_actual_button(9);
}

bool c_profile_data_component_base::is_button_remapping_failure_reason_multiple_actions_mapped_to_the_same_button(void) const
{
    return get_profile()->is_button_remapping_failure_reason_multiple_actions_mapped_to_the_same_button();
}

bool c_profile_data_component_base::is_button_remapping_failure_reason_fire_weapon_not_on_trigger(void) const
{
    return get_profile()->is_button_remapping_failure_reason_fire_weapon_not_on_trigger();
}

bool c_profile_data_component_base::is_button_remapping_failure_reason_reload_on_trigger(void) const
{
    return get_profile()->is_button_remapping_failure_reason_reload_on_trigger();
}

bool c_profile_data_component_base::is_button_remapping_failure_reason_action_outside_remappable_button_range(void) const
{
    return get_profile()->is_button_remapping_failure_reason_action_outside_remappable_button_range();
}

c_enum<e_button_action, char, 0, 10> c_profile_data_component_base::get_custom_remappable_button_left_trigger(void) const
{
    return get_custom_action(0);
}

c_enum<e_button_action, char, 0, 10> c_profile_data_component_base::get_custom_action(long button_index) const
{
    return get_profile()->get_custom_action(static_cast<e_remappable_button>(button_index));
}

c_enum<e_button_action, char, 0, 10> c_profile_data_component_base::get_custom_remappable_button_right_trigger(void) const
{
    return get_custom_action(1);
}

c_enum<e_button_action, char, 0, 10> c_profile_data_component_base::get_custom_remappable_button_left_thumb(void) const
{
    return get_custom_action(2);
}

c_enum<e_button_action, char, 0, 10> c_profile_data_component_base::get_custom_remappable_button_right_thumb(void) const
{
    return get_custom_action(3);
}

c_enum<e_button_action, char, 0, 10> c_profile_data_component_base::get_custom_remappable_button_a(void) const
{
    return get_custom_action(4);
}

c_enum<e_button_action, char, 0, 10> c_profile_data_component_base::get_custom_remappable_button_b(void) const
{
    return get_custom_action(5);
}

c_enum<e_button_action, char, 0, 10> c_profile_data_component_base::get_custom_remappable_button_x(void) const
{
    return get_custom_action(6);
}

c_enum<e_button_action, char, 0, 10> c_profile_data_component_base::get_custom_remappable_button_y(void) const
{
    return get_custom_action(7);
}

c_enum<e_button_action, char, 0, 10> c_profile_data_component_base::get_custom_remappable_button_left_bumper(void) const
{
    return get_custom_action(8);
}

c_enum<e_button_action, char, 0, 10> c_profile_data_component_base::get_custom_remappable_button_right_bumper(void) const
{
    return get_custom_action(9);
}

long c_profile_data_component_base::get_actual_action_count(void) const
{
    return 16;
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_action(long button_index) const
{
    return get_profile()->get_first_actual_action(static_cast<e_gamepad_button>(button_index));
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_analog_button_left_trigger(void) const
{
    return get_first_actual_action(0);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_analog_button_right_trigger(void) const
{
    return get_first_actual_action(1);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_up(void) const
{
    return get_first_actual_action(2);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_down(void) const
{
    return get_first_actual_action(3);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_left(void) const
{
    return get_first_actual_action(4);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_dpad_right(void) const
{
    return get_first_actual_action(5);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_start(void) const
{
    return get_first_actual_action(6);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_back(void) const
{
    return get_first_actual_action(7);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_left_thumb(void) const
{
    return get_first_actual_action(8);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_right_thumb(void) const
{
    return get_first_actual_action(9);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_a(void) const
{
    return get_first_actual_action(10);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_b(void) const
{
    return get_first_actual_action(11);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_x(void) const
{
    return get_first_actual_action(12);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_y(void) const
{
    return get_first_actual_action(13);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_left_bumper(void) const
{
    return get_first_actual_action(14);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_binary_button_right_bumper(void) const
{
    return get_first_actual_action(15);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_left(void) const
{
    return get_first_actual_action(16);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_right(void) const
{
    return get_first_actual_action(17);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_up(void) const
{
    return get_first_actual_action(18);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_stick_direction_left_stick_down(void) const
{
    return get_first_actual_action(19);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_left(void) const
{
    return get_first_actual_action(20);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_right(void) const
{
    return get_first_actual_action(21);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_up(void) const
{
    return get_first_actual_action(22);
}

c_enum<e_button_action, char, 0, 36> c_profile_data_component_base::get_first_actual_gamepad_stick_direction_right_stick_down(void) const
{
    return get_first_actual_action(23);
}

/* ---------- private code */

c_player_profile_interface const * c_profile_data_component_base::get_profile(void) const
{
    assert_decomp(VALID_CONTROLLER(m_controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/profile_data_component_base.h", 34);
    assert_decomp(controller_get(m_controller_index)->in_use(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/profile_data_component_base.h", 35);
    return controller_get(m_controller_index)->get_player_profile_interface();
}

c_player_profile_interface * c_profile_data_component_base::get_profile_writable(void) const
{
    assert_decomp(VALID_CONTROLLER(m_controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/profile_data_component_base.h", 42);
    assert_decomp(controller_get(m_controller_index)->in_use(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/profile_data_component_base.h", 43);
    return controller_get(m_controller_index)->get_player_profile_interface_writable();
}

void c_profile_data_component_base::update_player_configuration(void)
{
    memset(&m_player_configuration, 0, sizeof(s_player_configuration));
    get_profile()->get_player_appearance(&m_player_configuration.client.appearance);
    m_player_configuration.client.player_xuid = controller_get(m_controller_index)->get_player_xuid();
}

argb_color c_profile_data_component_base::index_to_emblem_color(long color_index) const
{
    rgb_color rgb = player_emblem_get_rgb_color(color_index);
    argb_color color;
    color.alpha = 1.0f;
    color.rgb.red = rgb.red;
    color.rgb.green = rgb.green;
    color.rgb.blue = rgb.blue;
    return color;
}

c_controller_interface * c_profile_data_component_base::get_controller_interface(void) const
{
    assert_decomp(VALID_CONTROLLER(m_controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/profile_data_component_base.h", 50);
    assert_decomp(controller_get(m_controller_index)->in_use(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/profile_data_component_base.h", 51);
    return controller_get(m_controller_index);
}

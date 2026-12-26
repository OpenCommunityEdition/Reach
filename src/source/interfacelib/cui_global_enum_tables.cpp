/* ---------- headers */

#include "interfacelib\cui_global_enum_tables.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\interface\c_player_profile.h"

/* ---------- constants */

static c_cui_long_property_enum_table::s_entry const k_active_roster_player_detail_level_enum_table_entries[] =
{
    { 0, 0x0008006A },
    { 1, 0x0008006B },
    { 2, 0x0008006C },
    { 3, 0x0008006D },
};

static c_cui_long_property_enum_table::s_entry const k_campaign_difficulty_level_enum_table_entries[] =
{
    { 0, 0x0008005B },
    { 1, 0x0008005C },
    { 2, 0x0008005D },
    { 3, 0x0008005E },
    { -1, 0x0002012D },
};

static c_cui_long_property_enum_table::s_entry const k_campaign_metagame_scoring_enum_table_entries[] =
{
    { 0, 0x0008005F },
    { 1, 0x00080061 },
    { 2, 0x00080060 },
};

static c_cui_long_property_enum_table::s_entry const k_campaign_progress_enum_table_entries[] =
{
    { 0, 0x000800CB },
    { 1, 0x000800CC },
    { 2, 0x000800CD },
    { 3, 0x000800CE },
    { 4, 0x000800CF },
    { 5, 0x000800D0 },
    { 6, 0x000800D1 },
    { 7, 0x000800D2 },
    { 8, 0x000800D3 },
};

static c_cui_long_property_enum_table::s_entry const k_controller_component_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
    { 8, -1 },
    { 9, -1 },
    { 10, -1 },
    { 11, -1 },
    { 12, -1 },
    { 13, -1 },
    { 14, -1 },
    { 15, -1 },
    { 16, -1 },
    { 17, -1 },
    { 18, -1 },
    { 19, -1 },
    { 20, -1 },
    { 21, -1 },
    { 22, -1 },
    { 23, -1 },
    { 24, -1 },
    { 25, -1 },
    { 26, -1 },
    { 27, -1 },
    { 28, -1 },
    { 29, -1 },
    { 4, -1 },
    { 5, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_controller_index_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { -1, -1 },
    { 255, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_event_type_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
    { 8, -1 },
    { 9, -1 },
    { 10, -1 },
    { 11, -1 },
    { 12, -1 },
    { 13, -1 },
    { 14, -1 },
    { 15, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_font_id_enum_table_entries[] =
{
    { -2, -1 },
    { -1, -1 },
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
    { 8, -1 },
    { 9, -1 },
    { 10, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_network_active_roster_mode_enum_table_entries[] =
{
    { 0, 0x0008006E },
    { 1, 0x0008006F },
    { 2, 0x00080070 },
};

static c_cui_long_property_enum_table::s_entry const k_network_session_class_enum_table_entries[] =
{
    { 0, 0x00080086 },
    { 1, 0x00080087 },
    { 2, 0x00080088 },
    { 3, 0x00080089 },
};

static c_cui_long_property_enum_table::s_entry const k_network_session_privacy_enum_table_entries[] =
{
    { 0, 0 },
    { 1, 0x00080075 },
    { 2, 0x00080076 },
    { 3, 0x00080077 },
};

static c_cui_long_property_enum_table::s_entry const k_network_session_advertisement_mode_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_property_type_enum_table_entries[] =
{
    { -1, -1 },
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_text_drop_shadow_style_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_text_justification_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_look_sensitivity_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
    { 8, -1 },
    { 9, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_button_presets_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_remappable_buttons_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
    { 8, -1 },
    { 9, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_gamepad_buttons_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
    { 8, -1 },
    { 9, -1 },
    { 10, -1 },
    { 11, -1 },
    { 12, -1 },
    { 13, -1 },
    { 14, -1 },
    { 15, -1 },
    { 16, -1 },
    { 17, -1 },
    { 18, -1 },
    { 19, -1 },
    { 20, -1 },
    { 21, -1 },
    { 22, -1 },
    { 23, -1 },
    { 24, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_button_actions_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
    { 8, -1 },
    { 9, -1 },
    { 10, -1 },
    { 11, -1 },
    { 12, -1 },
    { 13, -1 },
    { 14, -1 },
    { 15, -1 },
    { 16, -1 },
    { 17, -1 },
    { 18, -1 },
    { 19, -1 },
    { 20, -1 },
    { 21, -1 },
    { 22, -1 },
    { 23, -1 },
    { 24, -1 },
    { 25, -1 },
    { 26, -1 },
    { 27, -1 },
    { 28, -1 },
    { 29, -1 },
    { 30, -1 },
    { 31, -1 },
    { 32, -1 },
    { 33, -1 },
    { 34, -1 },
    { 35, -1 },
    { 37, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_button_remapping_failure_reason_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { -1, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_joystick_presets_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_camera_panning_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_camera_flying_movement_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_camera_look_sensitivity_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_camera_flying_thrust_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_voice_mute_setting_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_voice_output_setting_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_voice_matchmaking_setting_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_subtitle_setting_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_display_brightness_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_team_index_campaign_enum_table_entries[] =
{
    { -1, -1 },
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_team_index_multiplayer_enum_table_entries[] =
{
    { -1, -1 },
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_user_interface_voice_state_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_player_model_choice_enum_table_entries[] =
{
    { 0, 0x000000F8 },
    { 1, 0x000000F9 },
};

static c_cui_long_property_enum_table::s_entry const k_purchase_category_enum_table_entries[] =
{
    { -1, 0 },
    { 0, 0x0002015D },
    { 1, 0x0002015E },
    { 2, 0x0002015F },
    { 3, 0x000000C1 },
    { 4, 0x0002018D },
    { 5, 0x0002018E },
    { 6, 0x0002018F },
    { 7, 0x00020190 },
    { 8, 0x00020192 },
    { 9, 0x00020193 },
    { 10, 0x00020614 },
    { 11, 0x00020615 },
    { 12, 0x00020194 },
};

static c_cui_long_property_enum_table::s_entry const k_network_game_privacy_enum_table_entries[] =
{
    { 0, 0x00080071 },
    { 1, 0x00080072 },
    { 2, 0x00080073 },
    { 3, 0x00080074 },
};

static c_cui_long_property_enum_table::s_entry const k_game_mode_enum_table_entries[] =
{
    { 0, 0 },
    { 1, 0x00020083 },
    { 2, 0x00020084 },
    { 3, 0x00000329 },
};

static c_cui_long_property_enum_table::s_entry const k_game_playback_type_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_gui_error_category_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_gui_error_icon_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_gui_game_mode_enum_table_entries[] =
{
    { 0, 0x00020081 },
    { 1, 0x00020083 },
    { 2, 0x00020082 },
    { 3, 0x00000329 },
    { 4, 0x00020087 },
    { 5, 0x00020088 },
    { 6, 0x00020084 },
};

static c_cui_long_property_enum_table::s_entry const k_session_game_mode_enum_table_entries[] =
{
    { 0, 0x00080078 },
    { 1, 0x00080079 },
    { 2, 0x0008007A },
    { 3, 0x0008007B },
    { 4, 0x0008007C },
};

static c_cui_long_property_enum_table::s_entry const k_game_type_enum_table_entries[] =
{
    { 0, 0x00020083 },
    { 1, 0x00020084 },
    { 2, 0x00000329 },
};

static c_cui_long_property_enum_table::s_entry const k_game_activity_type_enum_table_entries[] =
{
    { 1, 0x00020082 },
    { 0, 0x00020086 },
};

static c_cui_long_property_enum_table::s_entry const k_network_game_type_enum_table_entries[] =
{
    { 0, 0x0008007D },
    { 1, 0x0008007E },
    { 2, 0x0008007F },
    { 3, 0x00080080 },
};

static c_cui_long_property_enum_table::s_entry const k_network_session_quality_enum_table_entries[] =
{
    { 0, 0x00080081 },
    { 1, 0x00080082 },
    { 2, 0x00080083 },
    { 3, 0x00080084 },
    { 4, 0x00080085 },
};

static c_cui_long_property_enum_table::s_entry const k_online_file_transfer_status_enum_table_entries[] =
{
    { 0, 0x000800C0 },
    { 1, 0x000800C1 },
    { 2, 0x000800C2 },
    { 3, 0x000800C3 },
    { 4, 0x000800C4 },
    { 5, 0x000800C5 },
    { 6, 0x000800C6 },
    { -1, 0x000800C7 },
};

static c_cui_long_property_enum_table::s_entry const k_online_file_transfer_type_enum_table_entries[] =
{
    { 0, 0x000800C8 },
    { 1, 0x000800C9 },
    { -1, 0x000800CA },
};

static c_cui_long_property_enum_table::s_entry const k_game_engine_team_options_model_override_type_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_game_engine_team_options_designator_switch_type_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_game_engine_timer_type_enum_table_entries[] =
{
    { 0, 0x0008008F },
    { 1, 0x00080090 },
    { 2, 0x00080091 },
};

static c_cui_long_property_enum_table::s_entry const k_game_engine_type_enum_table_entries[] =
{
    { 0, -1 },
    { 1, 0x0000012A },
    { 2, 0x0000012B },
    { 3, 0x00020083 },
    { 4, 0x00020084 },
};

static c_cui_long_property_enum_table::s_entry const k_content_item_type_enum_table_entries[] =
{
    { 0, 0 },
    { 1, 0 },
    { 2, 0x000800B7 },
    { 3, 0x000800B8 },
    { 4, 0x000800B9 },
    { 5, 0x000800BA },
    { 6, 0x000800BB },
    { 0, 0x00000007 },
    { 524470, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_content_controller_state_enum_table_entries[] =
{
    { 0, 0x000800B3 },
    { 1, 0x000800B4 },
    { 2, 0x000800B5 },
};

static c_cui_long_property_enum_table::s_entry const k_content_item_category_enum_table_entries[] =
{
    { 0, 0x000800BC },
    { 1, 0x000800BD },
    { 2, 0x000800BE },
    { 3, 0x000800BF },
    { -1, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_commendation_progression_level_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { -1, -1 },
};

static c_cui_string_id_property_enum_table::s_entry const k_campaign_difficulty_level_string_enum_table_entries[] =
{
    { 0x0008005B },
    { 0x0008005C },
    { 0x0008005D },
    { 0x0008005E },
};

static c_cui_string_id_property_enum_table::s_entry const k_campaign_metagame_scoring_string_enum_table_entries[] =
{
    { 0x0008005F },
    { 0x00080060 },
    { 0x00080061 },
};

static c_cui_long_property_enum_table::s_entry const k_game_skull_enum_table_entries[] =
{
    { 0, 0x00020486 },
    { 1, 0x00020487 },
    { 2, 0x00020488 },
    { 3, 0x00020489 },
    { 4, 0x0002048A },
    { 5, 0x0002048B },
    { 6, 0x0002048C },
    { 7, 0x0002048D },
    { 8, 0x0002048E },
    { 9, 0x0002048F },
    { 10, 0x00020490 },
    { 11, 0x00020491 },
    { 12, 0x00020492 },
    { 13, 0x00020493 },
    { 11, 0x00020494 },
    { 11, 0x00020495 },
    { 11, 0x00020496 },
    { -1, 0x00020485 },
};

static c_cui_long_property_enum_table::s_entry const k_challenge_category_enum_table_entries[] =
{
    { 0, 0x00020239 },
    { 1, 0x0002064D },
    { 2, 0x00020083 },
    { 3, 0x00020084 },
    { 4, 0x00000329 },
};

static c_cui_string_id_property_enum_table::s_entry const k_input_event_name_enum_table_entries[] =
{
    { 0x00080000 },
    { 0x00080001 },
    { 0x00080002 },
    { 0x00080003 },
    { 0x00080004 },
    { 0x00080005 },
    { 0x00080006 },
    { 0x00080007 },
    { 0x00080008 },
    { 0x00080009 },
    { 0x0008000A },
    { 0x0008000B },
    { 0x0008000C },
    { 0x0008000D },
    { 0x0008000E },
    { 0x0008000F },
    { 0x00080010 },
    { 0x00080011 },
    { 0x00080012 },
    { 0x00080013 },
    { 0x00080014 },
    { 0x00080015 },
    { 0x00080016 },
    { 0x00080017 },
    { 0x00080018 },
    { 0x00080019 },
    { 0x0008001A },
    { 0x0008001B },
    { 0x0008001C },
    { 0x0008001D },
    { 0x0008001E },
    { 0x0008001F },
    { 0x00080020 },
    { 0x00080021 },
    { 0x00080022 },
    { 0x00080023 },
    { 0x00080024 },
    { 0x00080025 },
    { 0x0008002A },
    { 0x0008002B },
    { 0x0008002C },
    { 0x0008002D },
    { 0x0008002E },
    { 0x0008002F },
    { 0x00080030 },
    { 0x00080031 },
    { 0x00080032 },
    { 0x00080033 },
    { 0x00080034 },
    { 0x00080035 },
    { 0x00080036 },
    { 0x00080037 },
    { 0x00080038 },
    { 0x00080039 },
    { 0x0008003A },
    { 0x0008003B },
    { 0x0008003C },
    { 0x0008003D },
    { 0x0008003E },
    { 0x0008003F },
    { 0x00080040 },
    { 0x00080041 },
    { 0x00080042 },
    { 0x00080043 },
    { 0x00080049 },
    { 0x0008004A },
};

static c_cui_long_property_enum_table::s_entry const k_saved_film_category_enum_table_entries[] =
{
    { 0, 0x00080097 },
    { 1, 0x00080098 },
    { 2, 0x00080099 },
    { 3, 0x0008009A },
    { 4, 0x0008009B },
    { 5, 0x0008009C },
    { 6, 0x0008009D },
};

static c_cui_long_property_enum_table::s_entry const k_player_grade_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
    { 8, -1 },
    { 9, -1 },
    { 10, -1 },
    { 11, -1 },
    { 12, -1 },
    { 13, -1 },
    { 14, -1 },
    { 15, -1 },
    { 16, -1 },
    { 17, -1 },
    { 18, -1 },
    { 19, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_player_sub_grade_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_hopper_player_investment_category_enum_table_entries[] =
{
    { 0, 0x000800D4 },
    { 1, 0x000800D5 },
    { 2, 0x000800D6 },
};

static c_cui_long_property_enum_table::s_entry const k_ringspeak_bitmap_frame_enum_table_entries[] =
{
    { -1, -1 },
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
    { 8, -1 },
    { 9, -1 },
    { 10, -1 },
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_cui_long_property_enum_table g_active_roster_player_detail_level_enum_table(
    k_active_roster_player_detail_level_enum_table_entries, NUMBEROF(k_active_roster_player_detail_level_enum_table_entries));

c_cui_long_property_enum_table g_campaign_difficulty_level_enum_table(
    k_campaign_difficulty_level_enum_table_entries, NUMBEROF(k_campaign_difficulty_level_enum_table_entries));

c_cui_long_property_enum_table g_campaign_metagame_scoring_enum_table(
    k_campaign_metagame_scoring_enum_table_entries, NUMBEROF(k_campaign_metagame_scoring_enum_table_entries));

c_cui_long_property_enum_table g_campaign_progress_enum_table(
    k_campaign_progress_enum_table_entries, NUMBEROF(k_campaign_progress_enum_table_entries));

c_cui_long_property_enum_table g_controller_component_enum_table(
    k_controller_component_enum_table_entries, NUMBEROF(k_controller_component_enum_table_entries));

c_cui_long_property_enum_table g_controller_index_enum_table(
    k_controller_index_enum_table_entries, NUMBEROF(k_controller_index_enum_table_entries));

c_cui_long_property_enum_table g_event_type_enum_table(
    k_event_type_enum_table_entries, NUMBEROF(k_event_type_enum_table_entries));

c_cui_long_property_enum_table g_font_id_enum_table(
    k_font_id_enum_table_entries, NUMBEROF(k_font_id_enum_table_entries));

c_cui_long_property_enum_table g_network_active_roster_mode_enum_table(
    k_network_active_roster_mode_enum_table_entries, NUMBEROF(k_network_active_roster_mode_enum_table_entries));

c_cui_long_property_enum_table g_network_session_class_enum_table(
    k_network_session_class_enum_table_entries, NUMBEROF(k_network_session_class_enum_table_entries));

c_cui_long_property_enum_table g_network_session_privacy_enum_table(
    k_network_session_privacy_enum_table_entries, NUMBEROF(k_network_session_privacy_enum_table_entries));

c_cui_long_property_enum_table g_network_session_advertisement_mode_enum_table(
    k_network_session_advertisement_mode_enum_table_entries, NUMBEROF(k_network_session_advertisement_mode_enum_table_entries));

c_cui_long_property_enum_table g_property_type_enum_table(
    k_property_type_enum_table_entries, NUMBEROF(k_property_type_enum_table_entries));

c_cui_long_property_enum_table g_text_drop_shadow_style_enum_table(
    k_text_drop_shadow_style_enum_table_entries, NUMBEROF(k_text_drop_shadow_style_enum_table_entries));

c_cui_long_property_enum_table g_text_justification_enum_table(
    k_text_justification_enum_table_entries, NUMBEROF(k_text_justification_enum_table_entries));

c_cui_long_property_enum_table g_look_sensitivity_enum_table(
    k_look_sensitivity_enum_table_entries, NUMBEROF(k_look_sensitivity_enum_table_entries));

c_cui_long_property_enum_table g_button_presets_enum_table(
    k_button_presets_enum_table_entries, NUMBEROF(k_button_presets_enum_table_entries));

c_cui_long_property_enum_table g_remappable_buttons_enum_table(
    k_remappable_buttons_enum_table_entries, NUMBEROF(k_remappable_buttons_enum_table_entries));

c_cui_long_property_enum_table g_gamepad_buttons_enum_table(
    k_gamepad_buttons_enum_table_entries, NUMBEROF(k_gamepad_buttons_enum_table_entries));

c_cui_long_property_enum_table g_button_actions_enum_table(
    k_button_actions_enum_table_entries, NUMBEROF(k_button_actions_enum_table_entries));

c_cui_long_property_enum_table g_button_remapping_failure_reason_enum_table(
    k_button_remapping_failure_reason_enum_table_entries, NUMBEROF(k_button_remapping_failure_reason_enum_table_entries));

c_cui_long_property_enum_table g_joystick_presets_enum_table(
    k_joystick_presets_enum_table_entries, NUMBEROF(k_joystick_presets_enum_table_entries));

c_cui_long_property_enum_table g_camera_panning_enum_table(
    k_camera_panning_enum_table_entries, NUMBEROF(k_camera_panning_enum_table_entries));

c_cui_long_property_enum_table g_camera_flying_movement_enum_table(
    k_camera_flying_movement_enum_table_entries, NUMBEROF(k_camera_flying_movement_enum_table_entries));

c_cui_long_property_enum_table g_camera_look_sensitivity_enum_table(
    k_camera_look_sensitivity_enum_table_entries, NUMBEROF(k_camera_look_sensitivity_enum_table_entries));

c_cui_long_property_enum_table g_camera_flying_thrust_enum_table(
    k_camera_flying_thrust_enum_table_entries, NUMBEROF(k_camera_flying_thrust_enum_table_entries));

c_cui_long_property_enum_table g_voice_mute_setting_enum_table(
    k_voice_mute_setting_enum_table_entries, NUMBEROF(k_voice_mute_setting_enum_table_entries));

c_cui_long_property_enum_table g_voice_output_setting_enum_table(
    k_voice_output_setting_enum_table_entries, NUMBEROF(k_voice_output_setting_enum_table_entries));

c_cui_long_property_enum_table g_voice_matchmaking_setting_enum_table(
    k_voice_matchmaking_setting_enum_table_entries, NUMBEROF(k_voice_matchmaking_setting_enum_table_entries));

c_cui_long_property_enum_table g_subtitle_setting_enum_table(
    k_subtitle_setting_enum_table_entries, NUMBEROF(k_subtitle_setting_enum_table_entries));

c_cui_long_property_enum_table g_display_brightness_enum_table(
    k_display_brightness_enum_table_entries, NUMBEROF(k_display_brightness_enum_table_entries));

c_cui_long_property_enum_table g_team_index_campaign_enum_table(
    k_team_index_campaign_enum_table_entries, NUMBEROF(k_team_index_campaign_enum_table_entries));

c_cui_long_property_enum_table g_team_index_multiplayer_enum_table(
    k_team_index_multiplayer_enum_table_entries, NUMBEROF(k_team_index_multiplayer_enum_table_entries));

c_cui_long_property_enum_table g_user_interface_voice_state_enum_table(
    k_user_interface_voice_state_enum_table_entries, NUMBEROF(k_user_interface_voice_state_enum_table_entries));

c_cui_long_property_enum_table g_player_model_choice_enum_table(
    k_player_model_choice_enum_table_entries, NUMBEROF(k_player_model_choice_enum_table_entries));

c_cui_long_property_enum_table g_purchase_category_enum_table(
    k_purchase_category_enum_table_entries, NUMBEROF(k_purchase_category_enum_table_entries));

c_cui_long_property_enum_table g_network_game_privacy_enum_table(
    k_network_game_privacy_enum_table_entries, NUMBEROF(k_network_game_privacy_enum_table_entries));

c_cui_long_property_enum_table g_game_mode_enum_table(
    k_game_mode_enum_table_entries, NUMBEROF(k_game_mode_enum_table_entries));

c_cui_long_property_enum_table g_game_playback_type_enum_table(
    k_game_playback_type_enum_table_entries, NUMBEROF(k_game_playback_type_enum_table_entries));

c_cui_long_property_enum_table g_gui_error_category_enum_table(
    k_gui_error_category_enum_table_entries, NUMBEROF(k_gui_error_category_enum_table_entries));

c_cui_long_property_enum_table g_gui_error_icon_enum_table(
    k_gui_error_icon_enum_table_entries, NUMBEROF(k_gui_error_icon_enum_table_entries));

c_cui_long_property_enum_table g_gui_game_mode_enum_table(
    k_gui_game_mode_enum_table_entries, NUMBEROF(k_gui_game_mode_enum_table_entries));

c_cui_long_property_enum_table g_session_game_mode_enum_table(
    k_session_game_mode_enum_table_entries, NUMBEROF(k_session_game_mode_enum_table_entries));

c_cui_long_property_enum_table g_game_type_enum_table(
    k_game_type_enum_table_entries, NUMBEROF(k_game_type_enum_table_entries));

c_cui_long_property_enum_table g_game_activity_type_enum_table(
    k_game_activity_type_enum_table_entries, NUMBEROF(k_game_activity_type_enum_table_entries));

c_cui_long_property_enum_table g_network_game_type_enum_table(
    k_network_game_type_enum_table_entries, NUMBEROF(k_network_game_type_enum_table_entries));

c_cui_long_property_enum_table g_network_session_quality_enum_table(
    k_network_session_quality_enum_table_entries, NUMBEROF(k_network_session_quality_enum_table_entries));

c_cui_long_property_enum_table g_online_file_transfer_status_enum_table(
    k_online_file_transfer_status_enum_table_entries, NUMBEROF(k_online_file_transfer_status_enum_table_entries));

c_cui_long_property_enum_table g_online_file_transfer_type_enum_table(
    k_online_file_transfer_type_enum_table_entries, NUMBEROF(k_online_file_transfer_type_enum_table_entries));

c_cui_long_property_enum_table g_game_engine_team_options_model_override_type_enum_table(
    k_game_engine_team_options_model_override_type_enum_table_entries, NUMBEROF(k_game_engine_team_options_model_override_type_enum_table_entries));

c_cui_long_property_enum_table g_game_engine_team_options_designator_switch_type_enum_table(
    k_game_engine_team_options_designator_switch_type_enum_table_entries, NUMBEROF(k_game_engine_team_options_designator_switch_type_enum_table_entries));

c_cui_long_property_enum_table g_game_engine_timer_type_enum_table(
    k_game_engine_timer_type_enum_table_entries, NUMBEROF(k_game_engine_timer_type_enum_table_entries));

c_cui_long_property_enum_table g_game_engine_type_enum_table(
    k_game_engine_type_enum_table_entries, NUMBEROF(k_game_engine_type_enum_table_entries));

c_cui_long_property_enum_table g_content_item_type_enum_table(
    k_content_item_type_enum_table_entries, NUMBEROF(k_content_item_type_enum_table_entries));

c_cui_long_property_enum_table g_content_controller_state_enum_table(
    k_content_controller_state_enum_table_entries, NUMBEROF(k_content_controller_state_enum_table_entries));

c_cui_long_property_enum_table g_content_item_category_enum_table(
    k_content_item_category_enum_table_entries, NUMBEROF(k_content_item_category_enum_table_entries));

c_cui_long_property_enum_table g_commendation_progression_level_enum_table(
    k_commendation_progression_level_enum_table_entries, NUMBEROF(k_commendation_progression_level_enum_table_entries));

c_cui_string_id_property_enum_table g_campaign_difficulty_level_string_enum_table(
    k_campaign_difficulty_level_string_enum_table_entries, NUMBEROF(k_campaign_difficulty_level_string_enum_table_entries));

c_cui_string_id_property_enum_table g_campaign_metagame_scoring_string_enum_table(
    k_campaign_metagame_scoring_string_enum_table_entries, NUMBEROF(k_campaign_metagame_scoring_string_enum_table_entries));

c_cui_long_property_enum_table g_game_skull_enum_table(
    k_game_skull_enum_table_entries, NUMBEROF(k_game_skull_enum_table_entries));

c_cui_long_property_enum_table g_challenge_category_enum_table(
    k_challenge_category_enum_table_entries, NUMBEROF(k_challenge_category_enum_table_entries));

c_cui_string_id_property_enum_table g_input_event_name_enum_table(
    k_input_event_name_enum_table_entries, NUMBEROF(k_input_event_name_enum_table_entries));

c_cui_long_property_enum_table g_saved_film_category_enum_table(
    k_saved_film_category_enum_table_entries, NUMBEROF(k_saved_film_category_enum_table_entries));

c_cui_long_property_enum_table g_player_grade_enum_table(
    k_player_grade_enum_table_entries, NUMBEROF(k_player_grade_enum_table_entries));

c_cui_long_property_enum_table g_player_sub_grade_enum_table(
    k_player_sub_grade_enum_table_entries, NUMBEROF(k_player_sub_grade_enum_table_entries));

c_cui_long_property_enum_table g_hopper_player_investment_category_enum_table(
    k_hopper_player_investment_category_enum_table_entries, NUMBEROF(k_hopper_player_investment_category_enum_table_entries));

c_cui_long_property_enum_table g_ringspeak_bitmap_frame_enum_table(
    k_ringspeak_bitmap_frame_enum_table_entries, NUMBEROF(k_ringspeak_bitmap_frame_enum_table_entries));

/* ---------- public code */

/* ---------- private code */

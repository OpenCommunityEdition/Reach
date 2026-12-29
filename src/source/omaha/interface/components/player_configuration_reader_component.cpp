/* ---------- headers */

#include "omaha\interface\components\player_configuration_reader_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\player_control.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_player_configuration_reader_component_type_name = 0x001000F0,
    k_player_configuration_reader_component_category = 9,

    k_player_model_choice_string_spartan = 0x000000F8,
    k_player_model_choice_string_elite = 0x000000F9,

    k_player_configuration_property_configuration = 0x000E049D,
    k_player_configuration_property_emblem_info = 0x000E01FC,
    k_player_configuration_property_player_xuid = 0x000E0504,
    k_player_configuration_property_player_team = 0x000E04F5,
    k_player_configuration_property_player_base_text_tint_color = 0x000E0494,
    k_player_configuration_property_player_base_bitmap_tint_color = 0x000E0493,
    k_player_configuration_property_player_team_text_tint_color = 0x000E04F8,
    k_player_configuration_property_player_team_bitmap_tint_color = 0x000E04F6,
    k_player_configuration_property_player_text_tint_color = 0x000E04FA,
    k_player_configuration_property_player_bitmap_tint_color = 0x000E0495,
    k_player_configuration_property_player_grade = 0x000E04B1,
    k_player_configuration_property_player_sub_grade = 0x000E04F2,
    k_player_configuration_property_player_experience = 0x000E04AA,
    k_player_configuration_property_player_skill = 0x000E04E7,
    k_player_configuration_property_player_skill_to_display = 0x000E04E8,
    k_player_configuration_property_player_skill_update_weight = 0x000E04E9,
    k_player_configuration_property_player_registered_bungienet_user = 0x000E04DD,
    k_player_configuration_property_player_bungie_pro_member = 0x000E0496,
    k_player_configuration_property_player_bungie_staff = 0x000E0497,
    k_player_configuration_property_player_background_bitmap_frame = 0x000E048F,
    k_player_configuration_property_player_bungienet_user_community0 = 0x000E0498,
    k_player_configuration_property_player_bungienet_user_community1 = 0x000E0499,
    k_player_configuration_property_player_bungienet_user_community2 = 0x000E049A,
    k_player_configuration_property_guest_profile = 0x000E028F,
    k_player_configuration_property_live_account = 0x000E03B9,
    k_player_configuration_property_live_enabled = 0x000E03BA,
    k_player_configuration_property_can_have_file_shares = 0x000E00A0,
    k_player_configuration_property_player_model_flag_female = 0x000E04C1,
    k_player_configuration_property_player_model_choice = 0x000E04BE,
    k_player_configuration_property_player_model_choice_string = 0x000E04BF,
    k_player_configuration_property_player_model_spartan_helmet = 0x000E04C6,
    k_player_configuration_property_player_model_spartan_left_shoulder = 0x000E04C7,
    k_player_configuration_property_player_model_spartan_right_shoulder = 0x000E04C9,
    k_player_configuration_property_player_model_spartan_chest = 0x000E04C5,
    k_player_configuration_property_player_model_spartan_wrist = 0x000E04CB,
    k_player_configuration_property_player_model_spartan_utility = 0x000E04CA,
    k_player_configuration_property_player_model_elite = 0x000E04C0,
    k_player_configuration_property_player_model_spartan_paint_scheme = 0x000E04C8,
    k_player_configuration_property_player_model_spartan_armor_effect = 0x000E04C4,
    k_player_configuration_property_player_model_elite_armor_effect = 0x000E033D,
    k_player_configuration_property_player_model_spartan_firefight_voice = 0x000E068E,
    k_player_configuration_property_player_model_primary_color_index = 0x000E04C2,
    k_player_configuration_property_player_model_secondary_color_index = 0x000E04C3,
    k_player_configuration_property_player_model_tertiary_color_index = 0x000E04CC,
    k_player_configuration_property_player_name = 0x000E04CF,
    k_player_configuration_property_player_service_tag = 0x000E04E4,
    k_player_configuration_property_mu = 0x000E04EC,
    k_player_configuration_property_sigma = 0x000E04ED,
    k_player_configuration_property_campaign_progress = 0x000E008D,
    k_player_configuration_property_supply_depot_unlock_percentage = 0x000E0612,
    k_player_configuration_property_commendation_completion_percentage = 0x000E0106,
    k_player_configuration_property_challenge_stats_valid = 0x000E00E2,
    k_player_configuration_property_daily_challenges_num_completed = 0x000E01C9,
    k_player_configuration_property_daily_challenges_num_available = 0x000E01CA,
    k_player_configuration_property_weekly_challenges_num_completed = 0x000E06B3,
    k_player_configuration_property_weekly_challenges_num_available = 0x000E06B4,
    k_player_configuration_property_global_stats_valid = 0x000E0289,
    k_player_configuration_property_matchmade_games_played = 0x000E03D6,
    k_player_configuration_property_matchmade_games_won = 0x000E03D7,
    k_player_configuration_property_matchmade_campaign_games_played = 0x000E03D2,
    k_player_configuration_property_matchmade_firefight_games_played = 0x000E03D4,
    k_player_configuration_property_matchmade_multiplayer_games_played = 0x000E03D8,
    k_player_configuration_property_matchmade_campaign_kills = 0x000E03D3,
    k_player_configuration_property_matchmade_firefight_kills = 0x000E03D5,
    k_player_configuration_property_matchmade_multiplayer_kills = 0x000E03D9
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_string_id_property_enum_table::s_entry const k_player_model_choice_string_enum_entries[] =
{
    { k_player_model_choice_string_spartan },
    { k_player_model_choice_string_elite }
};

static c_cui_string_id_property_enum_table g_player_model_choice_string_enum_table(
    k_player_model_choice_string_enum_entries,
    sizeof(k_player_model_choice_string_enum_entries) / sizeof(k_player_model_choice_string_enum_entries[0]));

static s_cui_object_property_table_entry g_player_configuration_reader_component_properties[] =
{
    {
        { k_player_configuration_property_configuration, _cui_property_type_player_configuration_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, s_player_configuration const *, &c_player_configuration_component_base::get_player_configuration>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, s_player_configuration const *, &c_player_configuration_component_base::set_player_configuration>
    },
    {
        { k_player_configuration_property_emblem_info, _cui_property_type_emblem_info, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, s_emblem_info, &c_player_configuration_component_base::get_emblem_info>,
        cui_set_scalar_property_by_const_reference<c_player_configuration_component_base, s_emblem_info, &c_player_configuration_component_base::set_emblem_info>
    },
    {
        { k_player_configuration_property_player_xuid, _cui_property_type_qword, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, unsigned __int64, &c_player_configuration_component_base::get_player_xuid>,
        NULL
    },
    {
        { k_player_configuration_property_player_team, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum>, &c_player_configuration_component_base::get_player_team>,
        NULL
    },
    {
        { k_player_configuration_property_player_base_text_tint_color, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_player_configuration_reader_component, argb_color, &c_player_configuration_reader_component::get_player_base_text_tint_color>,
        NULL
    },
    {
        { k_player_configuration_property_player_base_bitmap_tint_color, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_player_configuration_reader_component, argb_color, &c_player_configuration_reader_component::get_player_base_bitmap_tint_color>,
        NULL
    },
    {
        { k_player_configuration_property_player_team_text_tint_color, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_player_configuration_reader_component, argb_color, &c_player_configuration_reader_component::get_player_team_text_tint_color>,
        NULL
    },
    {
        { k_player_configuration_property_player_team_bitmap_tint_color, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_player_configuration_reader_component, argb_color, &c_player_configuration_reader_component::get_player_team_bitmap_tint_color>,
        NULL
    },
    {
        { k_player_configuration_property_player_text_tint_color, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_player_configuration_reader_component, argb_color, &c_player_configuration_reader_component::get_player_text_tint_color>,
        NULL
    },
    {
        { k_player_configuration_property_player_bitmap_tint_color, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_player_configuration_reader_component, argb_color, &c_player_configuration_reader_component::get_player_bitmap_tint_color>,
        NULL
    },
    {
        { k_player_configuration_property_player_grade, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum<e_player_grade, char, k_player_grade_none, 21>, &c_player_configuration_component_base::get_player_grade>,
        NULL
    },
    {
        { k_player_configuration_property_player_sub_grade, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum<e_player_sub_grade, char, -1, k_player_sub_grade_count>, &c_player_configuration_component_base::get_player_sub_grade>,
        NULL
    },
    {
        { k_player_configuration_property_player_experience, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_experience>,
        NULL
    },
    {
        { k_player_configuration_property_player_skill, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_skill>,
        NULL
    },
    {
        { k_player_configuration_property_player_skill_to_display, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_skill_to_display>,
        NULL
    },
    {
        { k_player_configuration_property_player_skill_update_weight, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_skill_update_weight>,
        NULL
    },
    {
        { k_player_configuration_property_player_registered_bungienet_user, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::is_player_registered_bungienet_user>,
        NULL
    },
    {
        { k_player_configuration_property_player_bungie_pro_member, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::is_player_bungie_pro_member>,
        NULL
    },
    {
        { k_player_configuration_property_player_bungie_staff, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::is_player_bungie_staff>,
        NULL
    },
    {
        { k_player_configuration_property_player_background_bitmap_frame, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_background_bitmap_frame>,
        NULL
    },
    {
        { k_player_configuration_property_player_bungienet_user_community0, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::get_player_bungienet_user_community0>,
        NULL
    },
    {
        { k_player_configuration_property_player_bungienet_user_community1, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::get_player_bungienet_user_community1>,
        NULL
    },
    {
        { k_player_configuration_property_player_bungienet_user_community2, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::get_player_bungienet_user_community2>,
        NULL
    },
    {
        { k_player_configuration_property_guest_profile, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::is_guest_profile>,
        NULL
    },
    {
        { k_player_configuration_property_live_account, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::is_live_account>,
        NULL
    },
    {
        { k_player_configuration_property_live_enabled, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::is_live_enabled>,
        NULL
    },
    {
        { k_player_configuration_property_can_have_file_shares, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::can_have_file_shares>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_flag_female, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::get_player_model_flag_female>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_choice, _cui_property_type_long, 2, &g_player_model_choice_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count>, &c_player_configuration_component_base::get_player_model_choice>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_choice_string, _cui_property_type_string_id, 2, &g_player_model_choice_string_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_cui_string_id, &c_player_configuration_component_base::get_player_model_choice_string>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_spartan_helmet, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_helmet>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_spartan_left_shoulder, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_left_shoulder>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_spartan_right_shoulder, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_right_shoulder>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_spartan_chest, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_chest>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_spartan_wrist, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_wrist>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_spartan_utility, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_utility>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_elite, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_elite>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_spartan_paint_scheme, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_paint_scheme>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_spartan_armor_effect, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_armor_effect>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_elite_armor_effect, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_elite_armor_effect>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_spartan_firefight_voice, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_firefight_voice>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_primary_color_index, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count>, &c_player_configuration_component_base::get_player_model_primary_color_index>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_secondary_color_index, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count>, &c_player_configuration_component_base::get_player_model_secondary_color_index>,
        NULL
    },
    {
        { k_player_configuration_property_player_model_tertiary_color_index, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count>, &c_player_configuration_component_base::get_player_model_tertiary_color_index>,
        NULL
    },
    {
        { k_player_configuration_property_player_name, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, wchar_t const *, &c_player_configuration_component_base::get_player_name>,
        NULL
    },
    {
        { k_player_configuration_property_player_service_tag, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, wchar_t const *, &c_player_configuration_component_base::get_player_service_tag>,
        NULL
    },
    {
        { k_player_configuration_property_mu, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_mu>,
        NULL
    },
    {
        { k_player_configuration_property_sigma, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_sigma>,
        NULL
    },
    {
        { k_player_configuration_property_campaign_progress, _cui_property_type_long, 2, &g_campaign_progress_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum<e_campaign_progress, char, _campaign_progress_none, k_campaign_progress_count>, &c_player_configuration_component_base::get_campaign_progress>,
        NULL
    },
    {
        { k_player_configuration_property_supply_depot_unlock_percentage, _cui_property_type_real, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, float, &c_player_configuration_component_base::get_supply_depot_unlock_percentage>,
        NULL
    },
    {
        { k_player_configuration_property_commendation_completion_percentage, _cui_property_type_real, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, float, &c_player_configuration_component_base::get_commendation_completion_percentage>,
        NULL
    },
    {
        { k_player_configuration_property_challenge_stats_valid, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::get_challenge_stats_valid>,
        NULL
    },
    {
        { k_player_configuration_property_daily_challenges_num_completed, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_daily_challenges_num_completed>,
        NULL
    },
    {
        { k_player_configuration_property_daily_challenges_num_available, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_daily_challenges_num_available>,
        NULL
    },
    {
        { k_player_configuration_property_weekly_challenges_num_completed, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_weekly_challenges_num_completed>,
        NULL
    },
    {
        { k_player_configuration_property_weekly_challenges_num_available, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_weekly_challenges_num_available>,
        NULL
    },
    {
        { k_player_configuration_property_global_stats_valid, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::get_global_stats_valid>,
        NULL
    },
    {
        { k_player_configuration_property_matchmade_games_played, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_matchmade_games_played>,
        NULL
    },
    {
        { k_player_configuration_property_matchmade_games_won, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_matchmade_games_won>,
        NULL
    },
    {
        { k_player_configuration_property_matchmade_campaign_games_played, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_matchmade_campaign_games_played>,
        NULL
    },
    {
        { k_player_configuration_property_matchmade_firefight_games_played, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_matchmade_firefight_games_played>,
        NULL
    },
    {
        { k_player_configuration_property_matchmade_multiplayer_games_played, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_matchmade_multiplayer_games_played>,
        NULL
    },
    {
        { k_player_configuration_property_matchmade_campaign_kills, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_matchmade_campaign_kills>,
        NULL
    },
    {
        { k_player_configuration_property_matchmade_firefight_kills, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_matchmade_firefight_kills>,
        NULL
    },
    {
        { k_player_configuration_property_matchmade_multiplayer_kills, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_matchmade_multiplayer_kills>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_player_configuration_reader_component>::g_instance =
{
    NULL,
    k_player_configuration_reader_component_type_name,
    k_player_configuration_reader_component_category,
    cui_component_create<c_player_configuration_reader_component>,
    cui_component_clone<c_player_configuration_reader_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_player_configuration_reader_component>::g_instance(
    g_player_configuration_reader_component_properties,
    sizeof(g_player_configuration_reader_component_properties) / sizeof(g_player_configuration_reader_component_properties[0]));

/* ---------- public code */

c_player_configuration_reader_component::c_player_configuration_reader_component(void) :
    c_player_configuration_component_base(
        c_cui_class_component_description<c_player_configuration_reader_component>::get(),
        c_cui_class_property_table<c_player_configuration_reader_component>::get_instance())
{
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

void c_player_configuration_reader_component::get_player_base_text_tint_color(argb_color * out_tint_color) const
{
    assert_decomp(out_tint_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\player_configuration_reader_component.cpp", 953);
    *out_tint_color = m_player_base_text_tint_color;
}

void c_player_configuration_reader_component::get_player_base_bitmap_tint_color(argb_color * out_tint_color) const
{
    assert_decomp(out_tint_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\player_configuration_reader_component.cpp", 961);
    *out_tint_color = m_player_base_bitmap_tint_color;
}

void c_player_configuration_reader_component::get_player_team_text_tint_color(argb_color * out_tint_color) const
{
    assert_decomp(out_tint_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\player_configuration_reader_component.cpp", 969);
    *out_tint_color = m_player_team_text_tint_color;
}

void c_player_configuration_reader_component::get_player_team_bitmap_tint_color(argb_color * out_tint_color) const
{
    assert_decomp(out_tint_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\player_configuration_reader_component.cpp", 977);
    *out_tint_color = m_player_team_bitmap_tint_color;
}

void c_player_configuration_reader_component::get_player_text_tint_color(argb_color * out_tint_color) const
{
    if (get_mode() == _cui_component_mode_running && game_engine_has_teams())
    {
        get_player_team_text_tint_color(out_tint_color);
    }
    else
    {
        get_player_base_text_tint_color(out_tint_color);
    }
}

void c_player_configuration_reader_component::get_player_bitmap_tint_color(argb_color * out_tint_color) const
{
    if (get_mode() == _cui_component_mode_running && game_engine_has_teams())
    {
        get_player_team_bitmap_tint_color(out_tint_color);
    }
    else
    {
        get_player_base_bitmap_tint_color(out_tint_color);
    }
}

/* ---------- private code */

void c_player_configuration_reader_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
    }
}

void c_player_configuration_reader_component::update_items(c_cui_update_context * update_context)
{
    cui_color_preset_get_player_text_tint(
        m_player_configuration.client.change_color_index[0],
        &m_player_base_text_tint_color);
    cui_color_preset_get_player_bitmap_tint(
        m_player_configuration.client.change_color_index[0],
        &m_player_base_bitmap_tint_color);

    e_multiplayer_team team = m_player_configuration.host.team_index;
    if (team != _multiplayer_team_none)
    {
        c_game_variant const * game_variant = game_is_ui_shell()
            ? user_interface_squad_get_game_variant()
            : current_game_variant();
        cui_color_preset_get_team_text_tint(game_variant, team, &m_player_team_text_tint_color);
        cui_color_preset_get_team_bitmap_tint(game_variant, team, &m_player_team_bitmap_tint_color);
    }
    else
    {
        m_player_team_text_tint_color = m_player_base_text_tint_color;
        m_player_team_bitmap_tint_color = m_player_base_bitmap_tint_color;
    }
}

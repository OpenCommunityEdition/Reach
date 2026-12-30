/* ---------- headers */

#include "interfacelib\active_challenges_list_data_component.h"

#include "blamlib\player_rewards.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_cui_component_type_active_challenges_list_data = 0x00100001,
    k_cui_component_category_data = 9,

    k_cui_property_driving_controller_index = 0x000E01F0,
    k_cui_property_item_count = 0x000E032F,
    k_cui_property_challenge_name = 0x000E00E0,
    k_cui_property_challenge_display_string = 0x000E00AA,
    k_cui_property_challenge_display_name = 0x000E00B8,
    k_cui_property_challenge_display_description = 0x000E00A8,
    k_cui_property_challenge_is_active = 0x000E00BC,
    k_cui_property_challenge_category = 0x000E00B3,
    k_cui_property_challenge_required_progress = 0x000E00E3,
    k_cui_property_challenge_current_progress = 0x000E00B7,
    k_cui_property_challenge_cookie_reward = 0x000E00B5,
    k_cui_property_challenge_completion_percent = 0x000E00B4,
    k_cui_property_challenge_is_completed = 0x000E00BD,
    k_cui_property_challenge_level_name = 0x000E00DB,
    k_cui_property_challenge_minimum_score = 0x000E00DC,
    k_cui_property_challenge_maximum_level_completion_seconds = 0x000E00DD,
    k_cui_property_challenge_maximum_player_death_count = 0x000E00DE,
    k_cui_property_challenge_is_daily = 0x000E00BE,
    k_cui_property_challenge_is_weekly = 0x000E00DA,
    k_cui_property_challenge_is_game_type_campaign = 0x000E00C9,
    k_cui_property_challenge_is_game_type_firefight = 0x000E00CA,
    k_cui_property_challenge_is_game_type_multiplayer = 0x000E00CB,
    k_cui_property_challenge_is_game_activity_type_matchmaking = 0x000E00C4,
    k_cui_property_challenge_is_game_activity_type_custom = 0x000E00C3,
    k_cui_property_challenge_is_game_player_count_any = 0x000E00C7,
    k_cui_property_challenge_is_game_player_count_1 = 0x000E00C5,
    k_cui_property_challenge_is_game_player_count_4 = 0x000E00C6,
    k_cui_property_challenge_is_game_player_count_greater_than_1 = 0x000E00C8,
    k_cui_property_challenge_is_difficulty_easy = 0x000E00BF,
    k_cui_property_challenge_is_difficulty_normal = 0x000E00C2,
    k_cui_property_challenge_is_difficulty_heroic = 0x000E00C0,
    k_cui_property_challenge_is_difficulty_legendary = 0x000E00C1,
    k_cui_property_challenge_is_skull_iron = 0x000E00D4,
    k_cui_property_challenge_is_skull_black_eye = 0x000E00CD,
    k_cui_property_challenge_is_skull_tough_luck = 0x000E00D9,
    k_cui_property_challenge_is_skull_catch = 0x000E00CF,
    k_cui_property_challenge_is_skull_fog = 0x000E00D2,
    k_cui_property_challenge_is_skull_famine = 0x000E00D1,
    k_cui_property_challenge_is_skull_thunderstorm = 0x000E00D7,
    k_cui_property_challenge_is_skull_tilt = 0x000E00D8,
    k_cui_property_challenge_is_skull_mythic = 0x000E00D5,
    k_cui_property_challenge_is_skull_assasin = 0x000E00CC,
    k_cui_property_challenge_is_skull_blind = 0x000E00CE,
    k_cui_property_challenge_is_skull_superman = 0x000E00D6,
    k_cui_property_challenge_is_skull_grunt_birthday_party = 0x000E00D3,
    k_cui_property_challenge_is_skull_daddy = 0x000E00D0,

    k_cui_property_flag_read_only = 2,
    k_cui_property_flag_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_active_challenges_list_data_properties[] =
{
    {
        { k_cui_property_driving_controller_index, _cui_property_type_long, k_cui_property_flag_read_write, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_challenges_list_data_component, c_active_challenges_list_data_component::t_controller_index_enum, &c_active_challenges_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_active_challenges_list_data_component, c_active_challenges_list_data_component::t_controller_index_enum, &c_active_challenges_list_data_component::set_driving_controller_index>,
    },
    {
        { k_cui_property_item_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_challenges_list_data_component, long, &c_active_challenges_list_data_component::get_item_count>,
        NULL,
    },
    {
        { k_cui_property_challenge_name, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, c_cui_string_id, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_challenge_name>,
        NULL,
    },
    {
        { k_cui_property_challenge_display_string, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, c_cui_string_id, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_challenge_display_string>,
        NULL,
    },
    {
        { k_cui_property_challenge_display_name, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, c_cui_string_id, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_challenge_display_name>,
        NULL,
    },
    {
        { k_cui_property_challenge_display_description, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, c_cui_string_id, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_challenge_display_description>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_active, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_challenge_active>,
        NULL,
    },
    {
        { k_cui_property_challenge_category, _cui_property_type_long, k_cui_property_flag_read_only, &g_challenge_category_enum_table },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, c_active_challenges_list_data_component::t_challenge_category_enum, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_challenge_category>,
        NULL,
    },
    {
        { k_cui_property_challenge_required_progress, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, long, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_required_progress>,
        NULL,
    },
    {
        { k_cui_property_challenge_current_progress, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, long, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_current_progress>,
        NULL,
    },
    {
        { k_cui_property_challenge_cookie_reward, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, long, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_cookie_reward>,
        NULL,
    },
    {
        { k_cui_property_challenge_completion_percent, _cui_property_type_real, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, float, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_completion_percent>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_completed, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_challenge_completed>,
        NULL,
    },
    {
        { k_cui_property_challenge_level_name, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, c_cui_string_id, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_level_name>,
        NULL,
    },
    {
        { k_cui_property_challenge_minimum_score, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, long, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_minimum_score>,
        NULL,
    },
    {
        { k_cui_property_challenge_maximum_level_completion_seconds, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, long, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_maximum_level_completion_seconds>,
        NULL,
    },
    {
        { k_cui_property_challenge_maximum_player_death_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, long, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_maximum_player_death_count>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_daily, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_daily_challenge>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_weekly, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_weekly_challenge>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_game_type_campaign, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_game_type_campaign>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_game_type_firefight, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_game_type_firefight>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_game_type_multiplayer, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_game_type_multiplayer>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_game_activity_type_matchmaking, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_game_activity_type_matchmaking>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_game_activity_type_custom, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_game_activity_type_custom>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_game_player_count_any, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_game_player_count_any>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_game_player_count_1, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_game_player_count_1>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_game_player_count_4, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_game_player_count_4>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_game_player_count_greater_than_1, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_game_player_count_greater_than_1>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_difficulty_easy, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_difficulty_easy>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_difficulty_normal, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_difficulty_normal>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_difficulty_heroic, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_difficulty_heroic>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_difficulty_legendary, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_difficulty_legendary>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_iron, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_iron>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_black_eye, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_black_eye>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_tough_luck, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_tough_luck>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_catch, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_catch>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_fog, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_fog>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_famine, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_famine>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_thunderstorm, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_thunderstorm>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_tilt, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_tilt>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_mythic, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_mythic>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_assasin, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_assasin>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_blind, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_blind>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_superman, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_superman>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_grunt_birthday_party, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_grunt_birthday_party>,
        NULL,
    },
    {
        { k_cui_property_challenge_is_skull_daddy, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_challenges_list_data_component, &c_active_challenges_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_challenges_list_data_component, bool, &c_active_challenges_list_data_component::get_item_count, &c_active_challenges_list_data_component::get_is_skull_daddy>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_active_challenges_list_data_component>::g_instance(
    g_active_challenges_list_data_properties,
    NUMBEROF(g_active_challenges_list_data_properties));

s_cui_component_description const c_cui_class_component_description<c_active_challenges_list_data_component>::g_instance =
{
    NULL,
    k_cui_component_type_active_challenges_list_data,
    k_cui_component_category_data,
    &cui_component_create<c_active_challenges_list_data_component>,
    &cui_component_clone<c_active_challenges_list_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_active_challenges_list_data_component::c_active_challenges_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_active_challenges_list_data_component>::get(),
        c_cui_class_property_table<c_active_challenges_list_data_component>::get_instance()),
    m_active_challenge_count(0),
    m_driving_controller_index(k_no_controller)
{
    memset(&m_active_challenges, 0, sizeof(m_active_challenges));
}

void c_active_challenges_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        m_active_challenge_count = 0;
        if (player_rewards_reward_state_is_online(m_driving_controller_index))
        {
            c_active_challenge_iterator iterator;
            while (iterator.next() && m_active_challenge_count < k_maximum_active_challenges)
            {
                if (iterator.get(&m_active_challenges[m_active_challenge_count]))
                {
                    m_active_challenge_count++;
                }
                else
                {
                    static long x_event_count = 0;
                    if (x_event_count++ < 100)
                    {
                        generate_event(_event_error, "ui:challenges: Failed a get on an active challenge iterator.");
                    }
                }
            }
        }
    }
}

c_cui_string_id c_active_challenges_list_data_component::get_challenge_name(long index) const
{
    long result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->challenge_name
        : 0;
    return c_cui_string_id(result);
}

c_cui_string_id c_active_challenges_list_data_component::get_challenge_display_string(long index) const
{
    long result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->display_string
        : 0;
    return c_cui_string_id(result);
}

c_cui_string_id c_active_challenges_list_data_component::get_challenge_display_name(long index) const
{
    long result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->display_name
        : 0;
    return c_cui_string_id(result);
}

c_cui_string_id c_active_challenges_list_data_component::get_challenge_display_description(long index) const
{
    long result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->display_description
        : 0;
    return c_cui_string_id(result);
}

c_active_challenges_list_data_component::t_challenge_category_enum c_active_challenges_list_data_component::get_challenge_category(long index) const
{
    e_challenge_category result = (index >= 0 && index < m_active_challenge_count)
        ? *reinterpret_cast<t_challenge_category_enum const *>(&m_active_challenges[index].category_definition->challenge_category)
        : t_challenge_category_enum(k_challenge_category_count);
    return t_challenge_category_enum(result);
}

long c_active_challenges_list_data_component::get_required_progress(long index) const
{
    long result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->required_progress_count
        : 0;
    return result;
}

long c_active_challenges_list_data_component::get_current_progress(long index) const
{
    long result = (index >= 0 && index < m_active_challenge_count && VALID_CONTROLLER(m_driving_controller_index))
        ? challenge_get_current_progress(m_driving_controller_index, m_active_challenges[index].definition->challenge_name)
        : 0;
    return result;
}

long c_active_challenges_list_data_component::get_cookie_reward(long index) const
{
    long result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->cookie_reward
        : 0;
    return result;
}

float c_active_challenges_list_data_component::get_completion_percent(long index) const
{
    float result = (index >= 0 && index < m_active_challenge_count && get_required_progress(index) > 0)
        ? static_cast<float>(get_current_progress(index) / get_required_progress(index))
        : 0.0f;
    return result;
}

bool c_active_challenges_list_data_component::get_is_challenge_completed(long index) const
{
    bool result = (index >= 0 && index < m_active_challenge_count)
        ? (get_current_progress(index) >= get_required_progress(index))
        : false;
    return result;
}

bool c_active_challenges_list_data_component::get_is_challenge_active(long index) const
{
    bool result = (index >= 0 && index < m_active_challenge_count && m_driving_controller_index >= 0 && m_driving_controller_index < k_number_of_controllers)
        ? challenge_can_be_progressed_this_game(m_driving_controller_index, m_active_challenges[index].definition->challenge_name)
        : 0;
    return result;
}

c_cui_string_id c_active_challenges_list_data_component::get_level_name(long index) const
{
    long result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->level_name
        : 0;
    return c_cui_string_id(result);
}

long c_active_challenges_list_data_component::get_minimum_score(long index) const
{
    long result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->minimum_score
        : 0;
    return result;
}

long c_active_challenges_list_data_component::get_maximum_level_completion_seconds(long index) const
{
    long result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->maximum_level_completion_seconds
        : 0;
    return result;
}

long c_active_challenges_list_data_component::get_maximum_player_death_count(long index) const
{
    long result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->maximum_player_death_count
        : 0;
    return result;
}

s_active_challenge * c_active_challenges_list_data_component::get_challenge_info(long index)
{
    return (index >= 0 && index < m_active_challenge_count)
        ? &m_active_challenges[index]
        : NULL;
}

/* ---------- private code */

bool c_active_challenges_list_data_component::test_challenge_set(long index, e_challenge_set challenge_set) const
{
    bool result = (index >= 0 && index < m_active_challenge_count)
        ? (m_active_challenges[index].challenge_set == challenge_set)
        : false;
    return result;
}

bool c_active_challenges_list_data_component::test_game_type(long index, e_game_type game_type) const
{
    bool result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->permitted_game_types.game_types.test(game_type)
        : false;
    return result;
}

bool c_active_challenges_list_data_component::test_game_activity_type(long index, e_game_activity_type activity_type) const
{
    bool result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->permitted_game_types.activity_types.test(activity_type)
        : false;
    return result;
}

bool c_active_challenges_list_data_component::test_game_player_count(long index, e_game_type_player_count player_count) const
{
    bool result = (index >= 0 && index < m_active_challenge_count)
        ? test_game_player_count(m_active_challenges[index].definition->permitted_game_types.player_count, player_count)
        : false;
    return result;
}

bool c_active_challenges_list_data_component::test_difficulty(long index, e_campaign_difficulty_level difficulty) const
{
    bool result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->permitted_game_types.difficulty_levels.test(difficulty)
        : false;
    return result;
}

bool c_active_challenges_list_data_component::test_skull(long index, e_game_skulls skull) const
{
    bool result = (index >= 0 && index < m_active_challenge_count)
        ? m_active_challenges[index].definition->skulls.test(skull)
        : false;
    return result;
}

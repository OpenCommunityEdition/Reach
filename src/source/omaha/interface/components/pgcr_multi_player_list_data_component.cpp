/* ---------- headers */

#include <math.h>
#include <string.h>

#include "omaha\interface\components\pgcr_multi_player_list_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\language.h"
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_results.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_voice.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\pgcr_multi_player_list_data_component.cpp"

/* ---------- constants */

enum
{
    k_pgcr_multi_player_list_data_component_type_name = 0x001000E7,
    k_pgcr_multi_player_list_data_component_category = 9,
};

enum e_game_results_damage_statistic
{
    _game_results_damage_statistic_kills = 0,
    _game_results_damage_statistic_headshots = 4,
};

/* ---------- prototypes */

extern void game_results_post_game_sort_player_indices_for_game_results(
    long * const player_indices,
    long player_count,
    c_game_results const * game_results);

extern long game_results_count_damage_statistic(
    long player_index,
    e_game_results_damage_statistic statistic,
    e_damage_reporting_breakdown_type breakdown_type);

extern bool user_interface_interactive_session_get_player_index(
    s_player_identifier const * player_identifier,
    s_user_interface_session_player_index * out_player_index);

extern bool user_interface_interactive_session_is_local_player(
    s_user_interface_session_player_index const * player_index);

extern e_controller_index user_interface_interactive_session_get_controller_index(
    s_user_interface_session_player_index const * player_index);

extern long get_bungienet_user_background_bitmap_frame(
    c_flags<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> flags);

extern argb_color real_rgb_to_real_argb(rgb_color color);

static c_game_results const * get_game_results(void);
static s_game_results_player_data const * get_player_data(c_game_results const * game_results, long player_index);
static s_game_results_player_data const * get_player_data(long player_index);
static s_game_results_player_statistics const * get_player_statistics(c_game_results const * game_results, long player_index);
static s_game_results_player_statistics const * get_player_statistics(long player_index);

/* ---------- definitions */

struct s_game_results_player_vs_player_statistic
{
    s_integer_statistic kills;
    s_integer_statistic deaths;
};

/* ---------- globals */

static s_cui_object_property_table_entry g_pgcr_multi_player_list_data_component_properties[] =
{
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count>,
        NULL,
    },
    {
        { 0x000E04D1, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_results_place>,
        NULL,
    },
    {
        { 0x000E04E0, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_results_score>,
        NULL,
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, s_player_configuration const *, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_configuration>,
        NULL,
    },
    {
        { 0x000E01FC, _cui_property_type_emblem_info, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, s_emblem_info, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_emblem_info>,
        NULL,
    },
    {
        { 0x000E04B4, _cui_property_type_player_identifier, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, s_player_identifier, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_identifier>,
        NULL,
    },
    {
        { 0x000E04BD, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, bool, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_left_game>,
        NULL,
    },
    {
        { 0x000E054A, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_ringspeak_bitmap_frame>,
        NULL,
    },
    {
        { 0x000E048F, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_background_bitmap_frame>,
        NULL,
    },
    {
        { 0x000E05F1, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_kill_stats_kills>,
        NULL,
    },
    {
        { 0x000E05ED, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_kill_stats_assists>,
        NULL,
    },
    {
        { 0x000E05EE, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_kill_stats_deaths>,
        NULL,
    },
    {
        { 0x000E05F0, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_kill_stats_kdspread>,
        NULL,
    },
    {
        { 0x000E05F4, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_kill_stats_weapon>,
        NULL,
    },
    {
        { 0x000E05EF, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_kill_stats_grenade>,
        NULL,
    },
    {
        { 0x000E05F2, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_kill_stats_melee>,
        NULL,
    },
    {
        { 0x000E05F3, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_kill_stats_other>,
        NULL,
    },
    {
        { 0x000E05EB, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_field_stats_headshots>,
        NULL,
    },
    {
        { 0x000E05EA, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_field_stats_best_spree>,
        NULL,
    },
    {
        { 0x000E05E9, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_field_stats_average_life>,
        NULL,
    },
    {
        { 0x000E05EC, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_field_stats_medals>,
        NULL,
    },
    {
        { 0x000E05FB, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_ctf_scores>,
        NULL,
    },
    {
        { 0x000E05F9, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_ctf_flag_grabs>,
        NULL,
    },
    {
        { 0x000E05FA, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_ctf_flag_returns>,
        NULL,
    },
    {
        { 0x000E05F8, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_ctf_flag_carrier_kills>,
        NULL,
    },
    {
        { 0x000E0603, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_slayer_kills>,
        NULL,
    },
    {
        { 0x000E0604, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_slayer_suicides>,
        NULL,
    },
    {
        { 0x000E0602, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_slayer_betrayals>,
        NULL,
    },
    {
        { 0x000E0601, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_oddball_kills_with_ball>,
        NULL,
    },
    {
        { 0x000E0600, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_oddball_ball_carrier_kills>,
        NULL,
    },
    {
        { 0x000E0608, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_vip_takedowns>,
        NULL,
    },
    {
        { 0x000E0607, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_vip_kills_as_vip>,
        NULL,
    },
    {
        { 0x000E05FE, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_juggernaut_juggernaut_kills>,
        NULL,
    },
    {
        { 0x000E05FF, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_juggernaut_kills_as_juggernaut>,
        NULL,
    },
    {
        { 0x000E0605, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_territories_captured>,
        NULL,
    },
    {
        { 0x000E0606, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_territories_ousts>,
        NULL,
    },
    {
        { 0x000E05F6, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_assault_bomb_detonations>,
        NULL,
    },
    {
        { 0x000E05F5, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_assault_bomb_arms>,
        NULL,
    },
    {
        { 0x000E05F7, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_assault_bomb_disarms>,
        NULL,
    },
    {
        { 0x000E05FD, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_infection_zombie_kills>,
        NULL,
    },
    {
        { 0x000E05FC, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_mode_stats_infection_infections>,
        NULL,
    },
    {
        { 0x000E0447, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_most_killed_player_index>,
        NULL,
    },
    {
        { 0x000E0448, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_most_killed_player_kills>,
        NULL,
    },
    {
        { 0x000E0445, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_most_killed_by_player_index>,
        NULL,
    },
    {
        { 0x000E0446, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_most_killed_by_player_kills>,
        NULL,
    },
    {
        { 0x000E05E0, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_multi_player_list_data_component, long, &c_pgcr_multi_player_list_data_component::get_custom_stats_count>,
        NULL,
    },
    {
        { 0x000E05E5, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, wchar_t const *, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_custom_stats_value_1>,
        NULL,
    },
    {
        { 0x000E05E6, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, wchar_t const *, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_custom_stats_value_2>,
        NULL,
    },
    {
        { 0x000E05E7, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, wchar_t const *, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_custom_stats_value_3>,
        NULL,
    },
    {
        { 0x000E05E8, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_list_data_component, wchar_t const *, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_custom_stats_value_4>,
        NULL,
    },
    {
        { 0x000E05E1, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_multi_player_list_data_component, wchar_t const *, &c_pgcr_multi_player_list_data_component::get_custom_stats_name_1>,
        NULL,
    },
    {
        { 0x000E05E2, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_multi_player_list_data_component, wchar_t const *, &c_pgcr_multi_player_list_data_component::get_custom_stats_name_2>,
        NULL,
    },
    {
        { 0x000E05E3, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_multi_player_list_data_component, wchar_t const *, &c_pgcr_multi_player_list_data_component::get_custom_stats_name_3>,
        NULL,
    },
    {
        { 0x000E05E4, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_multi_player_list_data_component, wchar_t const *, &c_pgcr_multi_player_list_data_component::get_custom_stats_name_4>,
        NULL,
    },
    {
        { 0x000E0494, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, argb_color, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_base_text_tint_color>,
        NULL,
    },
    {
        { 0x000E0493, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, argb_color, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_base_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E04F8, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, argb_color, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_team_text_tint_color>,
        NULL,
    },
    {
        { 0x000E04F6, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, argb_color, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_team_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E04FA, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, argb_color, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_text_tint_color>,
        NULL,
    },
    {
        { 0x000E0495, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, argb_color, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E04D6, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, argb_color, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_primary_model_tint_color>,
        NULL,
    },
    {
        { 0x000E04E3, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, argb_color, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_secondary_model_tint_color>,
        NULL,
    },
    {
        { 0x000E04F9, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, argb_color, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_tertiary_model_tint_color>,
        NULL,
    },
    {
        { 0x000E04D7, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_list_data_component, &c_pgcr_multi_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_player_list_data_component, argb_color, &c_pgcr_multi_player_list_data_component::get_item_count, &c_pgcr_multi_player_list_data_component::get_player_quaternary_model_tint_color>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_pgcr_multi_player_list_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_object_component>::get()),
    k_pgcr_multi_player_list_data_component_type_name,
    k_pgcr_multi_player_list_data_component_category,
    cui_component_create<c_pgcr_multi_player_list_data_component>,
    cui_component_clone<c_pgcr_multi_player_list_data_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_pgcr_multi_player_list_data_component>::g_instance(
    g_pgcr_multi_player_list_data_component_properties,
    NUMBEROF(g_pgcr_multi_player_list_data_component_properties));

/* ---------- public code */

c_pgcr_multi_player_list_data_component::s_player_info::s_player_info(void)
{
}

c_pgcr_multi_player_list_data_component::c_pgcr_multi_player_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_pgcr_multi_player_list_data_component>::get(),
        c_cui_class_property_table<c_pgcr_multi_player_list_data_component>::get_instance()),
    m_item_count(0),
    m_custom_stats_count(0)
{
    memset(&m_player_indices, 0, sizeof(m_player_indices));
    memset(&m_player_infos, 0, sizeof(m_player_infos));
    memset(&m_custom_stats_names, 0, sizeof(m_custom_stats_names));
}

long c_pgcr_multi_player_list_data_component::get_results_place(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    s_game_results_player_data const * player_data = get_player_data(m_player_indices[item_index]);
    return *reinterpret_cast<char const *>(reinterpret_cast<unsigned char const *>(player_data) + 248) + 1;
}

long c_pgcr_multi_player_list_data_component::get_results_score(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    s_game_results_player_data const * player_data = get_player_data(m_player_indices[item_index]);
    return *reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(player_data) + 290);
}

long c_pgcr_multi_player_list_data_component::get_kill_stats_kills(long item_index) const
{
    return get_player_stat(item_index, static_cast<e_game_results_statistic>(8));
}

long c_pgcr_multi_player_list_data_component::get_kill_stats_assists(long item_index) const
{
    return get_player_stat(item_index, static_cast<e_game_results_statistic>(9));
}

long c_pgcr_multi_player_list_data_component::get_kill_stats_deaths(long item_index) const
{
    return get_player_stat(item_index, _game_results_statistic_deaths);
}

long c_pgcr_multi_player_list_data_component::get_kill_stats_kdspread(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    long spread = 0;
    {
        c_game_results const * game_results = get_game_results();
        if (game_results != NULL && item_index >= 0 && item_index < m_item_count)
        {
            s_game_results_player_statistics const * player_statistics = get_player_statistics(game_results, m_player_indices[item_index]);
            s_game_results_player_data const * player_data = get_player_data(m_player_indices[item_index]);
            bool const use_normalized = false;
            if (use_normalized)
            {
                long team_player_count = 1;
                if (*reinterpret_cast<bool const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xD0))
                {
                    for (long player_index = 0; player_index < NUMBEROF(game_results->players); player_index++)
                    {
                        if (game_results->players[player_index].exists &&
                            player_index != m_player_indices[item_index] &&
                            reinterpret_cast<s_player_configuration const *>(game_results->players[player_index].configuration_data)->host.team_index ==
                                reinterpret_cast<s_player_configuration const *>(player_data->configuration_data)->host.team_index)
                        {
                            team_player_count++;
                        }
                    }
                }
                float normalized_spread = static_cast<float>(team_player_count) * ((static_cast<float>(player_statistics->statistics[8].value) - (static_cast<float>(player_statistics->statistics[10].value) * 0.33f)) / static_cast<float>(reinterpret_cast<c_game_variant const *>(game_results->game_variant_data)->get_active_variant()->get_score_to_win_round()));
                spread = static_cast<long>(1000.0f + (2000.0f / k_pi) * atan(1.0f * normalized_spread));
            }
            else
            {
                spread = player_statistics->statistics[8].value - player_statistics->statistics[10].value;
            }
        }
    }
    return spread;
}

long c_pgcr_multi_player_list_data_component::get_kill_stats_weapon(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return game_results_count_damage_statistic(
        m_player_indices[item_index],
        _game_results_damage_statistic_kills,
        _damage_reporting_breakdown_type_weapon);
}

long c_pgcr_multi_player_list_data_component::get_kill_stats_grenade(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return game_results_count_damage_statistic(
        m_player_indices[item_index],
        _game_results_damage_statistic_kills,
        _damage_reporting_breakdown_type_grenade);
}

long c_pgcr_multi_player_list_data_component::get_kill_stats_melee(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return game_results_count_damage_statistic(
        m_player_indices[item_index],
        _game_results_damage_statistic_kills,
        _damage_reporting_breakdown_type_melee);
}

long c_pgcr_multi_player_list_data_component::get_kill_stats_other(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return game_results_count_damage_statistic(m_player_indices[item_index], _game_results_damage_statistic_kills, static_cast<e_damage_reporting_breakdown_type>(1))
        - game_results_count_damage_statistic(m_player_indices[item_index], _game_results_damage_statistic_kills, _damage_reporting_breakdown_type_weapon)
        - game_results_count_damage_statistic(m_player_indices[item_index], _game_results_damage_statistic_kills, _damage_reporting_breakdown_type_melee)
        - game_results_count_damage_statistic(m_player_indices[item_index], _game_results_damage_statistic_kills, _damage_reporting_breakdown_type_grenade);
}

long c_pgcr_multi_player_list_data_component::get_field_stats_headshots(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return game_results_count_damage_statistic(
        m_player_indices[item_index],
        _game_results_damage_statistic_headshots,
        static_cast<e_damage_reporting_breakdown_type>(1));
}

long c_pgcr_multi_player_list_data_component::get_field_stats_best_spree(long item_index) const
{
    return get_player_stat(item_index, static_cast<e_game_results_statistic>(13));
}

long c_pgcr_multi_player_list_data_component::get_field_stats_average_life(long item_index) const
{
    long total_time = get_player_stat(item_index, static_cast<e_game_results_statistic>(14));
    long deaths = get_player_stat(item_index, _game_results_statistic_deaths);
    return total_time / (deaths + 1);
}

long c_pgcr_multi_player_list_data_component::get_field_stats_medals(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    s_game_results_player_statistics const * player_statistics = get_player_statistics(m_player_indices[item_index]);
    long total_medals = 0;
    for (long medal_index = 0; medal_index < 128; medal_index++)
    {
        total_medals += (&player_statistics->statistics[161])[medal_index].value;
    }
    return total_medals;
}

long c_pgcr_multi_player_list_data_component::get_mode_stats_ctf_scores(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_slayer_kills(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_vip_takedowns(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_territories_captured(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_assault_bomb_detonations(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_juggernaut_juggernaut_kills(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_ctf_flag_grabs(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_slayer_suicides(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_oddball_kills_with_ball(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_vip_kills_as_vip(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_territories_ousts(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_assault_bomb_arms(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_infection_zombie_kills(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_juggernaut_kills_as_juggernaut(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_ctf_flag_returns(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_slayer_betrayals(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_oddball_ball_carrier_kills(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_assault_bomb_disarms(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_infection_infections(long item_index) const { return 0; }
long c_pgcr_multi_player_list_data_component::get_mode_stats_ctf_flag_carrier_kills(long item_index) const { return 0; }

long c_pgcr_multi_player_list_data_component::get_most_killed_player_index(long item_index) const
{
    long result = NONE;
    if (item_index >= 0 && item_index < m_item_count)
    {
        result = m_player_infos[item_index].most_killed_player_index;
    }
    return result;
}

long c_pgcr_multi_player_list_data_component::get_most_killed_player_kills(long item_index) const
{
    long kills = 0;
    c_game_results const * game_results = get_game_results();
    if (game_results != NULL &&
        item_index >= 0 &&
        item_index < m_item_count &&
        m_player_infos[item_index].most_killed_player_index >= 0 &&
        m_player_infos[item_index].most_killed_player_index < m_item_count)
    {
        long player_index = m_player_indices[item_index];
        long other_player_index = m_player_indices[m_player_infos[item_index].most_killed_player_index];
        s_game_results_player_vs_player_statistic const * pvp_stat =
            &reinterpret_cast<s_game_results_player_vs_player_statistic const (*)[k_maximum_players]>(
                reinterpret_cast<unsigned char const *>(game_results) + 0x17C48)[player_index][other_player_index];
        kills = pvp_stat->kills.value;
    }
    return kills;
}

long c_pgcr_multi_player_list_data_component::get_most_killed_by_player_index(long item_index) const
{
    long result = NONE;
    if (item_index >= 0 && item_index < m_item_count)
    {
        result = m_player_infos[item_index].most_killed_by_player_index;
    }
    return result;
}

long c_pgcr_multi_player_list_data_component::get_most_killed_by_player_kills(long item_index) const
{
    long kills = 0;
    c_game_results const * game_results = get_game_results();
    if (game_results != NULL &&
        item_index >= 0 &&
        item_index < m_item_count &&
        m_player_infos[item_index].most_killed_by_player_index >= 0 &&
        m_player_infos[item_index].most_killed_by_player_index < m_item_count)
    {
        long player_index = m_player_indices[item_index];
        long other_player_index = m_player_indices[m_player_infos[item_index].most_killed_by_player_index];
        s_game_results_player_vs_player_statistic const * pvp_stat =
            &reinterpret_cast<s_game_results_player_vs_player_statistic const (*)[k_maximum_players]>(
                reinterpret_cast<unsigned char const *>(game_results) + 0x17C48)[player_index][other_player_index];
        kills = pvp_stat->deaths.value;
    }
    return kills;
}

wchar_t const * c_pgcr_multi_player_list_data_component::get_custom_stats_value_1(long item_index) const
{
    wchar_t const * result = (item_index >= 0 && item_index < m_item_count) ? m_player_infos[item_index].custom_stats_values[0] : NULL;
    return result;
}

wchar_t const * c_pgcr_multi_player_list_data_component::get_custom_stats_value_2(long item_index) const
{
    wchar_t const * result = (item_index >= 0 && item_index < m_item_count) ? m_player_infos[item_index].custom_stats_values[1] : NULL;
    return result;
}

wchar_t const * c_pgcr_multi_player_list_data_component::get_custom_stats_value_3(long item_index) const
{
    wchar_t const * result = (item_index >= 0 && item_index < m_item_count) ? m_player_infos[item_index].custom_stats_values[2] : NULL;
    return result;
}

wchar_t const * c_pgcr_multi_player_list_data_component::get_custom_stats_value_4(long item_index) const
{
    wchar_t const * result = (item_index >= 0 && item_index < m_item_count) ? m_player_infos[item_index].custom_stats_values[3] : NULL;
    return result;
}

s_player_configuration const * c_pgcr_multi_player_list_data_component::get_player_configuration(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NULL;
    }
    return &m_player_infos[item_index].player_configuration;
}

bool c_pgcr_multi_player_list_data_component::get_emblem_info(long item_index, s_emblem_info * out_emblem_info) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return false;
    }
    memcpy(out_emblem_info, reinterpret_cast<unsigned char const *>(&m_player_infos[item_index].player_configuration) + 0x30, sizeof(s_emblem_info));
    return true;
}

bool c_pgcr_multi_player_list_data_component::get_player_identifier(long item_index, s_player_identifier * out_player_identifier) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return false;
    }
    s_game_results_player_data const * player_data = get_player_data(m_player_indices[item_index]);
    memcpy(out_player_identifier, reinterpret_cast<unsigned char const *>(player_data) + 0x07, 8);
    return true;
}

bool c_pgcr_multi_player_list_data_component::get_player_left_game(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return false;
    }
    return m_player_infos[item_index].left_game;
}

long c_pgcr_multi_player_list_data_component::get_player_ringspeak_bitmap_frame(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return m_player_infos[item_index].ringspeak_bitmap_frame;
}

long c_pgcr_multi_player_list_data_component::get_player_background_bitmap_frame(long item_index) const
{
    long frame = NONE;
    if (item_index >= 0 && item_index < m_item_count)
    {
        frame = get_bungienet_user_background_bitmap_frame(
            *reinterpret_cast<c_flags<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> const *>(&get_player_configuration(item_index)->client.bungienet_user_flags));
    }
    return frame;
}

void c_pgcr_multi_player_list_data_component::get_player_base_text_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1715, out_tint_color);
    *out_tint_color = m_player_infos[item_index].base_text_tint_color;
}

void c_pgcr_multi_player_list_data_component::get_player_base_bitmap_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1724, out_tint_color);
    *out_tint_color = m_player_infos[item_index].base_bitmap_tint_color;
}

void c_pgcr_multi_player_list_data_component::get_player_team_text_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1733, out_tint_color);
    *out_tint_color = m_player_infos[item_index].team_text_tint_color;
}

void c_pgcr_multi_player_list_data_component::get_player_team_bitmap_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1742, out_tint_color);
    *out_tint_color = m_player_infos[item_index].team_bitmap_tint_color;
}

void c_pgcr_multi_player_list_data_component::get_player_text_tint_color(long item_index, argb_color * out_tint_color) const
{
    c_game_results const * game_results = get_game_results();
    if (game_results != NULL && *reinterpret_cast<bool const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xD0))
    {
        get_player_team_text_tint_color(item_index, out_tint_color);
    }
    else
    {
        get_player_base_text_tint_color(item_index, out_tint_color);
    }
}

void c_pgcr_multi_player_list_data_component::get_player_bitmap_tint_color(long item_index, argb_color * out_tint_color) const
{
    c_game_results const * game_results = get_game_results();
    if (game_results != NULL && *reinterpret_cast<bool const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xD0))
    {
        get_player_team_bitmap_tint_color(item_index, out_tint_color);
    }
    else
    {
        get_player_base_bitmap_tint_color(item_index, out_tint_color);
    }
}

void c_pgcr_multi_player_list_data_component::get_player_primary_model_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1785, out_tint_color);
    *out_tint_color = real_rgb_to_real_argb(m_player_infos[item_index].model_tint_colors[0]);
}

void c_pgcr_multi_player_list_data_component::get_player_secondary_model_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1794, out_tint_color);
    *out_tint_color = real_rgb_to_real_argb(m_player_infos[item_index].model_tint_colors[1]);
}

void c_pgcr_multi_player_list_data_component::get_player_tertiary_model_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1803, out_tint_color);
    *out_tint_color = real_rgb_to_real_argb(m_player_infos[item_index].model_tint_colors[2]);
}

void c_pgcr_multi_player_list_data_component::get_player_quaternary_model_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1812, out_tint_color);
    *out_tint_color = real_rgb_to_real_argb(m_player_infos[item_index].model_tint_colors[3]);
}

/* ---------- protected code */

void c_pgcr_multi_player_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
    }
}

long c_pgcr_multi_player_list_data_component::get_player_stat(long item_index, e_game_results_statistic statistic) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    s_game_results_player_statistics const * player_statistics = get_player_statistics(m_player_indices[item_index]);
    return player_statistics->statistics[statistic].value;
}

/* ---------- private code */

void c_pgcr_multi_player_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

void c_pgcr_multi_player_list_data_component::add_item(long player_index)
{
    if (m_item_count >= 0 && m_item_count < m_player_indices.get_count())
    {
        m_player_indices[m_item_count] = player_index;
        m_item_count++;
    }
}

void c_pgcr_multi_player_list_data_component::update_items(c_cui_update_context * update_context)
{
    e_language language;
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    clear_items();
    if (game_results != NULL)
    {
        for (long player_index = 0; player_index < NUMBEROF(game_results->players); player_index++)
        {
            if (game_results->players[player_index].exists)
            {
                add_item(player_index);
            }
        }

        if (m_item_count > 0)
        {
            game_results_post_game_sort_player_indices_for_game_results(&m_player_indices[0], m_item_count, game_results);
        }

        language = get_current_language();
        c_game_engine_base_variant const * base_variant = reinterpret_cast<c_game_variant const *>(game_results->game_variant_data)->get_active_variant();
        m_custom_stats_count = base_variant->game_statistics_count() > 4 ? 4 : base_variant->game_statistics_count();
        for (long stat_index = 0; stat_index < m_custom_stats_count; stat_index++)
        {
            utf8 const * stat_name = base_variant->get_game_statistic_name_string(language, stat_index);
            utf8_string_to_wchar_string(stat_name, m_custom_stats_names[stat_index], 16, NULL);
        }

        for (long item_index = 0; item_index < m_item_count; item_index++)
        {
            long player_index = m_player_indices[item_index];
            s_game_results_player_statistics const * player_stats = get_player_statistics(player_index);
            s_game_results_player_data const * player_data = get_player_data(player_index);

            for (long stat_index = 0; stat_index < m_custom_stats_count; stat_index++)
            {
                c_static_wchar_string<1024> value_string;
                wchar_t * destination;
                long stat_value;
                {
                    e_game_results_statistic statistic;
                    switch (stat_index)
                    {
                    case 0:
                        destination = m_player_infos[item_index].custom_stats_values[0];
                        statistic = static_cast<e_game_results_statistic>(15);
                        break;
                    case 1:
                        destination = m_player_infos[item_index].custom_stats_values[1];
                        statistic = static_cast<e_game_results_statistic>(16);
                        break;
                    case 2:
                        destination = m_player_infos[item_index].custom_stats_values[2];
                        statistic = static_cast<e_game_results_statistic>(17);
                        break;
                    case 3:
                        destination = m_player_infos[item_index].custom_stats_values[3];
                        statistic = static_cast<e_game_results_statistic>(18);
                        break;
                    }
                    stat_value = player_stats->statistics[statistic].value;
                }
                base_variant->format_game_statistic_value_for_display(stat_index, stat_value, &value_string);
                value_string.copy_to(destination, 10);
            }

            m_player_infos[item_index].most_killed_player_index = NONE;
            m_player_infos[item_index].most_killed_by_player_index = NONE;
            {
                short most_kills = 0;
                long other_player_index;
                short most_deaths = 0;
                if (game_results != NULL)
                {
                    if (player_index != NONE)
                    {
                        for (long other_item_index = 0; other_item_index < m_item_count; other_item_index++)
                        {
                            other_player_index = m_player_indices[other_item_index];
                            if (other_player_index != player_index)
                            {
                                vassert_tag_debug_untracked_jul_11_2011(1136, VALID_INDEX(player_index, NUMBEROF(game_results->players)), "VALID_INDEX(player_index, NUMBEROF(game_results->statistics.player_vs_player))");
                                s_game_results_player_vs_player_statistic const * pvp_stat =
                                    &reinterpret_cast<s_game_results_player_vs_player_statistic const (*)[k_maximum_players]>(
                                        reinterpret_cast<unsigned char const *>(game_results) + 0x17C48)[player_index][other_player_index];
                                short kills = pvp_stat->kills.value;
                                short deaths = pvp_stat->deaths.value;
                                if (kills > most_kills)
                                {
                                    bool is_enemy = *reinterpret_cast<bool const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xD0)
                                        ? (reinterpret_cast<s_player_configuration const *>(game_results->players[player_index].configuration_data)->host.team_index !=
                                            reinterpret_cast<s_player_configuration const *>(game_results->players[other_player_index].configuration_data)->host.team_index)
                                        : true;
                                    if (is_enemy)
                                    {
                                        most_kills = kills;
                                        m_player_infos[item_index].most_killed_player_index = other_item_index;
                                    }
                                }
                                if (deaths > most_deaths)
                                {
                                    bool is_enemy = *reinterpret_cast<bool const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xD0)
                                        ? (reinterpret_cast<s_player_configuration const *>(game_results->players[player_index].configuration_data)->host.team_index !=
                                            reinterpret_cast<s_player_configuration const *>(game_results->players[other_player_index].configuration_data)->host.team_index)
                                        : true;
                                    if (is_enemy)
                                    {
                                        most_deaths = deaths;
                                        m_player_infos[item_index].most_killed_by_player_index = other_item_index;
                                    }
                                }
                            }
                        }
                    }
                }
            }

            m_player_infos[item_index].left_game = true;
            m_player_infos[item_index].ringspeak_bitmap_frame = NONE;
            s_user_interface_session_player_index session_player_index;
            if (user_interface_interactive_session_get_player_index(
                    reinterpret_cast<s_player_identifier const *>(reinterpret_cast<unsigned char const *>(player_data) + 0x07),
                    &session_player_index))
            {
                e_controller_index controller_index = user_interface_interactive_session_is_local_player(&session_player_index)
                    ? user_interface_interactive_session_get_controller_index(&session_player_index)
                    : k_no_controller;
                e_user_interface_voice_state voice_state = user_interface_voice_get_player_state(k_any_controller, &session_player_index);
                m_player_infos[item_index].left_game = false;
                m_player_infos[item_index].ringspeak_bitmap_frame = user_interface_get_ringspeak_bitmap_frame(controller_index, voice_state);
            }

            cui_color_preset_get_player_text_tint(
                reinterpret_cast<s_player_configuration const *>(player_data->configuration_data)->client.change_color_index[0],
                &m_player_infos[item_index].base_text_tint_color);
            cui_color_preset_get_player_bitmap_tint(
                reinterpret_cast<s_player_configuration const *>(player_data->configuration_data)->client.change_color_index[0],
                &m_player_infos[item_index].base_bitmap_tint_color);
            e_multiplayer_team team = reinterpret_cast<s_player_configuration const *>(player_data->configuration_data)->host.team_index;
            c_game_variant const * game_variant = reinterpret_cast<c_game_variant const *>(game_results->game_variant_data);
            if (team != _multiplayer_team_none)
            {
                cui_color_preset_get_team_text_tint(game_variant, team, &m_player_infos[item_index].team_text_tint_color);
                cui_color_preset_get_team_bitmap_tint(game_variant, team, &m_player_infos[item_index].team_bitmap_tint_color);
            }
            else
            {
                m_player_infos[item_index].team_text_tint_color = m_player_infos[item_index].base_text_tint_color;
                m_player_infos[item_index].team_bitmap_tint_color = m_player_infos[item_index].base_bitmap_tint_color;
            }

            memcpy(&m_player_infos[item_index].player_configuration, player_data->configuration_data, sizeof(s_player_configuration));
            game_results_get_visible_model_and_team(
                game_results,
                m_player_infos[item_index].player_configuration.host.team_index,
                m_player_infos[item_index].player_configuration.client.appearance.player_model_choice,
                &team,
                &m_player_infos[item_index].player_configuration.client.appearance.player_model_choice);
            game_engine_variant_get_player_and_team_colors(
                game_variant,
                m_player_infos[item_index].player_configuration.client.appearance.player_model_choice,
                team,
                false,
                m_player_infos[item_index].player_configuration.client.change_color_index,
                m_player_infos[item_index].model_tint_colors);
        }
    }
}

static c_game_results const * get_game_results(void)
{
    return user_interface_networking_get_final_game_results();
}

static s_game_results_player_data const * get_player_data(c_game_results const * game_results, long player_index)
{
    s_game_results_player_data const * player_data = &game_results->players[player_index];
    assert_tag_debug_untracked_jul_11_2011(997, VALID_INDEX(player_index, k_maximum_players));
    assert_tag_debug_untracked_jul_11_2011(998, game_results->players[player_index].exists);
    return player_data;
}

static s_game_results_player_data const * get_player_data(long player_index)
{
    return get_player_data(get_game_results(), player_index);
}

static s_game_results_player_statistics const * get_player_statistics(c_game_results const * game_results, long player_index)
{
    s_game_results_player_statistics const * player_statistics = &game_results->player_statistics[player_index];
    assert_tag_debug_untracked_jul_11_2011(1014, VALID_INDEX(player_index, k_maximum_players));
    assert_tag_debug_untracked_jul_11_2011(1015, game_results->players[player_index].exists);
    return player_statistics;
}

static s_game_results_player_statistics const * get_player_statistics(long player_index)
{
    return get_player_statistics(get_game_results(), player_index);
}

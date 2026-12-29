/* ---------- headers */

#include "omaha\interface\components\matchmaking_progress_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface.h"
#include "omaha\networking\session\network_session_parameters.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\matchmaking_progress_data_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_filter_mode_enum_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
};

static c_cui_long_property_enum_table g_filter_mode_enum_table(
    g_filter_mode_enum_entries,
    NUMBEROF(g_filter_mode_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_life_cycle_matchmaking_progress_type_enum_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
};

static c_cui_long_property_enum_table g_life_cycle_matchmaking_progress_type_enum_table(
    g_life_cycle_matchmaking_progress_type_enum_entries,
    NUMBEROF(g_life_cycle_matchmaking_progress_type_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_matchmaking_search_stage_enum_entries[] =
{
    { 0, -1 },
    { 1, -1 },
};

static c_cui_long_property_enum_table g_matchmaking_search_stage_enum_table(
    g_matchmaking_search_stage_enum_entries,
    NUMBEROF(g_matchmaking_search_stage_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_matchmaking_post_match_posse_formation_enum_entries[] =
{
    { 0, 0x000800AF },
    { 1, 0x000800B0 },
    { 2, 0x000800B1 },
    { 3, 0x000800B2 },
};

static c_cui_long_property_enum_table g_matchmaking_post_match_posse_formation_enum_table(
    g_matchmaking_post_match_posse_formation_enum_entries,
    NUMBEROF(g_matchmaking_post_match_posse_formation_enum_entries));

static c_cui_string_id_property_enum_table::s_entry const g_matchmaking_search_stage_string_enum_entries[] =
{
    { 0x0008004B },
    { 0x0008004C },
    { 0x0008004D },
};

static c_cui_string_id_property_enum_table g_matchmaking_search_stage_string_enum_table(
    g_matchmaking_search_stage_string_enum_entries,
    NUMBEROF(g_matchmaking_search_stage_string_enum_entries));

static c_cui_string_id_property_enum_table::s_entry const g_assembling_status_string_enum_entries[] =
{
    { 0x00080053 },
    { 0x00080054 },
    { 0x00080055 },
    { 0x00080056 },
    { 0x00080057 },
};

static c_cui_string_id_property_enum_table g_assembling_status_string_enum_table(
    g_assembling_status_string_enum_entries,
    NUMBEROF(g_assembling_status_string_enum_entries));

static c_cui_string_id_property_enum_table::s_entry const g_searching_status_string_enum_entries[] =
{
    { 0x0008004E },
    { 0x0008004F },
    { 0x00080050 },
    { 0x00080051 },
    { 0x00080052 },
};

static c_cui_string_id_property_enum_table g_searching_status_string_enum_table(
    g_searching_status_string_enum_entries,
    NUMBEROF(g_searching_status_string_enum_entries));

static c_cui_string_id_property_enum_table::s_entry const g_status_string_enum_entries[] =
{
    { 0x00080053 },
    { 0x00080054 },
    { 0x00080055 },
    { 0x00080056 },
    { 0x00080057 },
    { 0x0008004E },
    { 0x0008004F },
    { 0x00080050 },
    { 0x00080051 },
    { 0x00080052 },
};

static c_cui_string_id_property_enum_table g_status_string_enum_table(
    g_status_string_enum_entries,
    NUMBEROF(g_status_string_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_configuring_state_enum_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
};

static c_cui_long_property_enum_table g_configuring_state_enum_table(
    g_configuring_state_enum_entries,
    NUMBEROF(g_configuring_state_enum_entries));

static s_cui_object_property_table_entry g_matchmaking_progress_data_component_properties[] =
{
    // 0
    {
        { 0x000E002A, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_assembling_give_up_timer_max_seconds>,
        0
    },
    // 1
    {
        { 0x000E002B, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_assembling_give_up_timer_minutes>,
        0
    },
    // 2
    {
        { 0x000E002C, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_assembling_give_up_timer_seconds>,
        0
    },
    // 3
    {
        { 0x000E002D, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_assembling_give_up_timer_total_seconds>,
        0
    },
    // 4
    {
        { 0x000E002E, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_assembling_optional_additional_player_count>,
        0
    },
    // 5
    {
        { 0x000E002F, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_assembling_required_additional_player_count>,
        0
    },
    // 6
    {
        { 0x000E0030, _cui_property_type_string_id, 2, &g_assembling_status_string_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, c_cui_string_id, &c_matchmaking_progress_data_component::get_assembling_status_string>,
        0
    },
    // 7
    {
        { 0x000E0112, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::get_configuring_allow_vote_changing> >,
        0
    },
    // 8
    {
        { 0x000E0113, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, long, &c_matchmaking_progress_data_component::get_configuring_countdown_timer_minutes> >,
        0
    },
    // 9
    {
        { 0x000E0114, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, long, &c_matchmaking_progress_data_component::get_configuring_countdown_timer_seconds> >,
        0
    },
    // 10
    {
        { 0x000E0115, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, long, &c_matchmaking_progress_data_component::get_configuring_countdown_timer_total_seconds> >,
        0
    },
    // 11
    {
        { 0x000E0116, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, long, &c_matchmaking_progress_data_component::get_configuring_map_load_progress> >,
        0
    },
    // 12
    {
        { 0x000E0117, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, long, &c_matchmaking_progress_data_component::get_configuring_max_allowed_vote_count> >,
        0
    },
    // 13
    {
        { 0x000E0118, _cui_property_type_long, 2, &g_configuring_state_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, c_matchmaking_progress_data_component::t_configuring_state, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, c_matchmaking_progress_data_component::t_configuring_state, &c_matchmaking_progress_data_component::get_configuring_state> >,
        0
    },
    // 14
    {
        { 0x000E0119, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::is_configuring_state_countdown> >,
        0
    },
    // 15
    {
        { 0x000E011A, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::is_configuring_state_game_start_countdown> >,
        0
    },
    // 16
    {
        { 0x000E011B, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::is_configuring_state_load_failure_countdown> >,
        0
    },
    // 17
    {
        { 0x000E011C, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::is_configuring_state_loading> >,
        0
    },
    // 18
    {
        { 0x000E011D, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::is_configuring_state_loading_majority> >,
        0
    },
    // 19
    {
        { 0x000E011E, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::is_configuring_state_loading_no_majority> >,
        0
    },
    // 20
    {
        { 0x000E011F, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::is_configuring_state_none> >,
        0
    },
    // 21
    {
        { 0x000E0120, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::is_configuring_state_not_voting> >,
        0
    },
    // 22
    {
        { 0x000E0121, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::is_configuring_state_veto_countdown> >,
        0
    },
    // 23
    {
        { 0x000E0122, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::is_configuring_state_voting> >,
        0
    },
    // 24
    {
        { 0x000E0123, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, bool, &c_matchmaking_progress_data_component::is_configuring_state_voting_round_countdown> >,
        0
    },
    // 25
    {
        { 0x000E0124, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, long, &c_matchmaking_progress_data_component::get_configuring_voted_option_index> >,
        0
    },
    // 26
    {
        { 0x000E0125, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::try_get_progress_type_scalar_property<_life_cycle_matchmaking_progress_configuring_match, long, &c_matchmaking_progress_data_component::get_configuring_voting_round_index> >,
        0
    },
    // 27
    {
        { 0x000E01A0, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_current_group_player_count>,
        0
    },
    // 28
    {
        { 0x000E01B9, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_current_squad_player_count>,
        0
    },
    // 29
    {
        { 0x000E0226, _cui_property_type_long, 3, &g_filter_mode_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, c_matchmaking_progress_data_component::t_filter_mode, &c_matchmaking_progress_data_component::get_filter_mode>,
        cui_set_scalar_property_by_value<c_matchmaking_progress_data_component, c_matchmaking_progress_data_component::t_filter_mode, &c_matchmaking_progress_data_component::set_filter_mode>
    },
    // 30
    {
        { 0x000E02CE, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::get_hopper_name>,
        0
    },
    // 31
    {
        { 0x000E02D3, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_hopper_skill_not_visible>,
        0
    },
    // 32
    {
        { 0x000E02D0, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_hopper_not_team_based>,
        0
    },
    // 33
    {
        { 0x000E02D4, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_hopper_skill_visible>,
        0
    },
    // 34
    {
        { 0x000E02D5, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_hopper_team_based>,
        0
    },
    // 35
    {
        { 0x000E0505, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_post_match_countdown>,
        0
    },
    // 36
    {
        { 0x000E0506, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_post_match_countdown_timer_minutes>,
        0
    },
    // 37
    {
        { 0x000E0507, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_post_match_countdown_timer_seconds>,
        0
    },
    // 38
    {
        { 0x000E0508, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_post_match_countdown_timer_total_seconds>,
        0
    },
    // 39
    {
        { 0x000E0509, _cui_property_type_long, 2, &g_matchmaking_post_match_posse_formation_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, c_matchmaking_progress_data_component::t_posse_formation, &c_matchmaking_progress_data_component::get_post_match_posse_formation>,
        0
    },
    // 40
    {
        { 0x000E0573, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_searching_contacted_session_count>,
        0
    },
    // 41
    {
        { 0x000E0575, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_searching_max_party_size>,
        0
    },
    // 42
    {
        { 0x000E0577, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_searching_min_party_size>,
        0
    },
    // 43
    {
        { 0x000E0579, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::get_searching_party_big_and_mixed>,
        0
    },
    // 44
    {
        { 0x000E057A, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_searching_potential_session_count>,
        0
    },
    // 45
    {
        { 0x000E057B, _cui_property_type_long, 2, &g_matchmaking_search_stage_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, c_matchmaking_progress_data_component::t_search_stage, &c_matchmaking_progress_data_component::get_searching_stage>,
        0
    },
    // 46
    {
        { 0x000E057C, _cui_property_type_string_id, 2, &g_matchmaking_search_stage_string_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, c_cui_string_id, &c_matchmaking_progress_data_component::get_searching_stage_string>,
        0
    },
    // 47
    {
        { 0x000E057D, _cui_property_type_string_id, 2, &g_searching_status_string_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, c_cui_string_id, &c_matchmaking_progress_data_component::get_searching_status_string>,
        0
    },
    // 48
    {
        { 0x000E060A, _cui_property_type_string_id, 2, &g_status_string_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, c_cui_string_id, &c_matchmaking_progress_data_component::get_status_string>,
        0
    },
    // 49
    {
        { 0x000E065D, _cui_property_type_long, 2, &g_life_cycle_matchmaking_progress_type_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, c_matchmaking_progress_data_component::t_progress_type, &c_matchmaking_progress_data_component::get_type>,
        0
    },
    // 50
    {
        { 0x000E065E, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_assembling_match>,
        0
    },
    // 51
    {
        { 0x000E065F, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_configuring_match>,
        0
    },
    // 52
    {
        { 0x000E0663, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_not_none>,
        0
    },
    // 53
    {
        { 0x000E0660, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_none>,
        0
    },
    // 54
    {
        { 0x000E0661, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_not_assembling_match>,
        0
    },
    // 55
    {
        { 0x000E0662, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_not_configuring_match>,
        0
    },
    // 56
    {
        { 0x000E0663, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_not_none>,
        0
    },
    // 57
    {
        { 0x000E0664, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_not_post_match>,
        0
    },
    // 58
    {
        { 0x000E0665, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_not_searching_for_match>,
        0
    },
    // 59
    {
        { 0x000E0667, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_post_match>,
        0
    },
    // 60
    {
        { 0x000E0666, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_not_setting_up_match>,
        0
    },
    // 61
    {
        { 0x000E0668, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_searching_for_match>,
        0
    },
    // 62
    {
        { 0x000E0669, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::is_type_setting_up_match>,
        0
    },
    // 63
    {
        { 0x000E068F, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::try_get_voting_description_scalar_property<wchar_t const *, &c_matchmaking_progress_data_component::get_voted_game_variant_author> >,
        0
    },
    // 64
    {
        { 0x000E0690, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::try_get_voting_description_scalar_property<wchar_t const *, &c_matchmaking_progress_data_component::get_voted_game_variant_description> >,
        0
    },
    // 65
    {
        { 0x000E0691, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::try_get_voting_description_scalar_property<wchar_t const *, &c_matchmaking_progress_data_component::get_voted_game_variant_display_name> >,
        0
    },
    // 66
    {
        { 0x000E0692, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::try_get_voting_description_scalar_property<long, &c_matchmaking_progress_data_component::get_voted_map_id> >,
        0
    },
    // 67
    {
        { 0x000E0693, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::try_get_voting_description_scalar_property<wchar_t const *, &c_matchmaking_progress_data_component::get_voted_map_variant_author> >,
        0
    },
    // 68
    {
        { 0x000E0694, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::try_get_voting_description_scalar_property<wchar_t const *, &c_matchmaking_progress_data_component::get_voted_map_variant_description> >,
        0
    },
    // 69
    {
        { 0x000E0695, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::try_get_voting_description_scalar_property<wchar_t const *, &c_matchmaking_progress_data_component::get_voted_map_variant_display_name> >,
        0
    },
    // 70
    {
        { 0x000E0697, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::try_get_voting_result_scalar_property<long, &c_matchmaking_progress_data_component::get_voting_local_vote_count> >,
        0
    },
    // 71
    {
        { 0x000E0698, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, unsigned char, &c_matchmaking_progress_data_component::try_get_voting_result_scalar_property<unsigned char, &c_matchmaking_progress_data_component::get_voting_local_votes> >,
        0
    },
    // 72
    {
        { 0x000E0699, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<bool, &c_matchmaking_progress_data_component::is_voting_option_chosen_loading> >,
        0
    },
    // 73
    {
        { 0x000E069A, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_voting_option_count>,
        0
    },
    // 74
    {
        { 0x000E069D, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_game_variant_display_name> >,
        0
    },
    // 75
    {
        { 0x000E069C, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_game_variant_description> >,
        0
    },
    // 76
    {
        { 0x000E069B, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_game_variant_author> >,
        0
    },
    // 77
    {
        { 0x000E069E, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_result_array_property_element<bool, &c_matchmaking_progress_data_component::get_voting_option_locally_voted> >,
        0
    },
    // 78
    {
        { 0x000E06A2, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_map_variant_display_name> >,
        0
    },
    // 79
    {
        { 0x000E06A1, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_map_variant_description> >,
        0
    },
    // 80
    {
        { 0x000E06A0, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<wchar_t const *, &c_matchmaking_progress_data_component::get_voting_option_map_variant_author> >,
        0
    },
    // 81
    {
        { 0x000E069F, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<long, &c_matchmaking_progress_data_component::get_voting_option_map_id> >,
        0
    },
    // 82
    {
        { 0x000E06A3, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<bool, &c_matchmaking_progress_data_component::is_voting_option_not_chosen_loading> >,
        0
    },
    // 83
    {
        { 0x000E06A4, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<bool, &c_matchmaking_progress_data_component::is_voting_option_not_veto> >,
        0
    },
    // 84
    {
        { 0x000E06A5, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<bool, &c_matchmaking_progress_data_component::is_voting_option_not_veto_in_veto_countdown> >,
        0
    },
    // 85
    {
        { 0x000E06A6, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<bool, &c_matchmaking_progress_data_component::is_voting_option_veto> >,
        0
    },
    // 86
    {
        { 0x000E06A7, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<bool, &c_matchmaking_progress_data_component::is_voting_option_veto_in_veto_countdown> >,
        0
    },
    // 87
    {
        { 0x000E06A8, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_result_array_property_element<long, &c_matchmaking_progress_data_component::get_voting_option_vote_count> >,
        0
    },
    // 88
    {
        { 0x000E06A9, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_progress_data_component, &c_matchmaking_progress_data_component::get_voting_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::get_voting_option_count, &c_matchmaking_progress_data_component::try_get_voting_description_array_property_element<bool, &c_matchmaking_progress_data_component::is_voting_option_winning> >,
        0
    },
    // 89
    {
        { 0x000E06AA, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::try_get_voting_result_scalar_property<long, &c_matchmaking_progress_data_component::get_voting_remaining_local_vote_count> >,
        0
    },
    // 90
    {
        { 0x000E06AB, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_matchmaking_progress_data_component, bool, &c_matchmaking_progress_data_component::try_get_voting_description_scalar_property<bool, &c_matchmaking_progress_data_component::is_voting_veto_enabled> >,
        0
    },
    // 91
    {
        { 0x000E0696, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_voting_countdown_warn_sound_seconds>,
        cui_set_scalar_property_by_value<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::set_voting_countdown_warn_sound_seconds>
    },
    // 92
    {
        { 0x000E0268, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::get_game_start_countdown_warn_sound_seconds>,
        cui_set_scalar_property_by_value<c_matchmaking_progress_data_component, long, &c_matchmaking_progress_data_component::set_game_start_countdown_warn_sound_seconds>
    },
};

s_cui_component_description const c_cui_class_component_description<c_matchmaking_progress_data_component>::g_instance =
{
    0,
    0x001000BB,
    9,
    &cui_component_create<c_matchmaking_progress_data_component>,
    &cui_component_clone<c_matchmaking_progress_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_matchmaking_progress_data_component>::g_instance(
    g_matchmaking_progress_data_component_properties,
    NUMBEROF(g_matchmaking_progress_data_component_properties));

/* ---------- public code */

c_matchmaking_progress_data_component::c_matchmaking_progress_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_matchmaking_progress_data_component>::get(),
        c_cui_class_property_table<c_matchmaking_progress_data_component>::get_instance()),
    m_progress(),
    m_filter_mode(_filter_mode_all),
    m_winning_voting_option_index(NONE),
    m_voting_countdown_warn_sound_seconds(3),
    m_game_start_countdown_warn_sound_seconds(3),
    m_last_warned_countdown_seconds(NONE)
{
    memset(&m_progress, 0, sizeof(m_progress));
}

c_matchmaking_progress_data_component::c_matchmaking_progress_data_component(c_matchmaking_progress_data_component const & other) :
    c_cui_object_component(other),
    m_progress(other.m_progress),
    m_previous_progress_type(other.m_previous_progress_type),
    m_filter_mode(other.m_filter_mode),
    m_winning_voting_option_index(other.m_winning_voting_option_index),
    m_voting_countdown_warn_sound_seconds(other.m_voting_countdown_warn_sound_seconds),
    m_game_start_countdown_warn_sound_seconds(other.m_game_start_countdown_warn_sound_seconds),
    m_last_warned_countdown_seconds(other.m_last_warned_countdown_seconds)
{
}

bool c_matchmaking_progress_data_component::get_searching_stage_string(c_cui_string_id * out_searching_stage_string) const
{
    assert_tag_debug_untracked_jul_11_2011(20, out_searching_stage_string);
    bool result = false;
    if (m_progress.progress_type == _life_cycle_matchmaking_progress_searching_for_match)
    {
        switch (m_progress.searching.search_stage)
        {
        case _matchmaking_search_stage_best:
            *out_searching_stage_string = 0x0008004B;
            break;
        case _matchmaking_search_stage_acceptible:
            *out_searching_stage_string = 0x0008004C;
            break;
        default:
            *out_searching_stage_string = 0;
            break;
        }
        result = true;
    }
    return result;
}

bool c_matchmaking_progress_data_component::get_searching_status_string(c_cui_string_id * out_searching_status_string) const
{
    assert_tag_debug_untracked_jul_11_2011(48, out_searching_status_string);
    bool result = false;
    if (m_progress.progress_type == _life_cycle_matchmaking_progress_searching_for_match)
    {
        s_replicated_life_cycle_matchmaking_progress_search_criteria const * search_criteria =
            user_interface_matchmaking_get_search_criteria(&m_progress);
        if (m_progress.common.hopper_is_ranked)
        {
            if (search_criteria->search_party_big_and_mixed)
            {
                *out_searching_status_string = 0x0008004E;
            }
            else if (search_criteria->searching_party_size_min == 1)
            {
                *out_searching_status_string = 0x0008004F;
            }
            else
            {
                *out_searching_status_string = 0x00080050;
            }
        }
        else if (search_criteria->searching_party_size_min == 1)
        {
            *out_searching_status_string = 0x00080051;
        }
        else
        {
            *out_searching_status_string = 0x00080052;
        }
        result = true;
    }
    return result;
}

bool c_matchmaking_progress_data_component::get_assembling_status_string(c_cui_string_id * out_assembling_status_string) const
{
    assert_tag_debug_untracked_jul_11_2011(93, out_assembling_status_string);
    bool result = false;
    if (m_progress.progress_type == _life_cycle_matchmaking_progress_assembling_match)
    {
        s_replicated_life_cycle_matchmaking_progress_search_criteria const * search_criteria =
            user_interface_matchmaking_get_search_criteria(&m_progress);
        if (m_progress.common.hopper_is_ranked)
        {
            if (search_criteria->search_party_big_and_mixed)
            {
                *out_assembling_status_string = 0x00080053;
            }
            else if (search_criteria->searching_party_size_min == 1)
            {
                *out_assembling_status_string = 0x00080054;
            }
            else
            {
                *out_assembling_status_string = 0x00080055;
            }
        }
        else if (search_criteria->searching_party_size_min == 1)
        {
            *out_assembling_status_string = 0x00080056;
        }
        else
        {
            *out_assembling_status_string = 0x00080057;
        }
        result = true;
    }
    return result;
}

void c_matchmaking_progress_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    bool should_update;
    if (get_mode() == _cui_component_mode_running)
    {
        s_life_cycle_matchmaking_progress progress;
        should_update = false;
        user_interface_matchmaking_get_matchmaking_progress(&progress);
        switch (progress.progress_type)
        {
        case _life_cycle_matchmaking_progress_searching_for_match:
        case _life_cycle_matchmaking_progress_assembling_match:
        case _life_cycle_matchmaking_progress_setting_up_match:
            should_update = (m_filter_mode == _filter_mode_all);
            break;
        case _life_cycle_matchmaking_progress_configuring_match:
            should_update = (m_filter_mode == _filter_mode_configuring_match);
            break;
        case _life_cycle_matchmaking_progress_post_match:
            should_update = (m_filter_mode == _filter_mode_post_match);
            break;
        }
        if (should_update)
        {
            m_progress = progress;
            if (m_progress.progress_type == _life_cycle_matchmaking_progress_configuring_match)
            {
                update_winning_voting_option_index();
                if (m_previous_progress_type != _life_cycle_matchmaking_progress_configuring_match)
                {
                    update_context->play_sound(static_cast<e_user_interface_sound>(71));
                }
            }
            m_previous_progress_type = m_progress.progress_type;
        }
        if (m_progress.progress_type == _life_cycle_matchmaking_progress_configuring_match &&
            (m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_voting ||
             m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_countdown))
        {
            long warning_seconds =
                m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_voting
                    ? m_voting_countdown_warn_sound_seconds
                    : m_game_start_countdown_warn_sound_seconds;
            long countdown_seconds = int_max<long>(m_progress.configuring_match.configuring_progress.countdown_timer - 1, 0);
            if (countdown_seconds < warning_seconds + 1 && countdown_seconds < m_last_warned_countdown_seconds)
            {
                e_user_interface_sound sound = _ui_global_sound_effect_failure;
                if (m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_voting)
                {
                    sound = static_cast<e_user_interface_sound>(countdown_seconds == 0 ? 70 : 69);
                }
                else
                {
                    sound = static_cast<e_user_interface_sound>(countdown_seconds == 0 ? 68 : 67);
                }
                update_context->play_sound(sound);
            }
            m_last_warned_countdown_seconds = countdown_seconds;
        }
        else
        {
            m_last_warned_countdown_seconds = NONE;
        }
    }
}

/* ---------- private code */

void c_matchmaking_progress_data_component::update_winning_voting_option_index(void)
{
    m_winning_voting_option_index = NONE;
    if (get_voting_descriptions_valid() && get_voting_results_valid())
    {
        long option_count = get_voting_option_count();
        long highest_votes = NONE;
        for (long index = 0; index < option_count; index++)
        {
            long vote_count = get_voting_option_vote_count(index);
            if (vote_count > highest_votes)
            {
                highest_votes = vote_count;
                m_winning_voting_option_index = index;
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

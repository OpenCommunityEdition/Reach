#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\roster_list_data_component.cpp"

/* ---------- headers */

#include "omaha\interface\components\roster_list_data_component.h"

#include <string.h>

#include "foundation\baselib\algorithms\qsort.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\player_configuration_component_base.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\player_control.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\emblems.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\text\unicode.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_default_team_switch_duration_milliseconds = 1500,
    k_session_game_start_status_configuring_match = 7,

    k_string_item_type_searching_for_player = 0x000203B4,
    k_string_item_type_player_found = 0x000203B1,
    k_string_item_type_locally_joinable = 0x00000154,
    k_string_player_model_choice_spartan = 0x000000F8,
    k_string_player_model_choice_elite = 0x000000F9,
};

enum e_queried_player_hopper_lsp_statistics_flags
{
    _arena_stats_flag_requested = 0,
    _arena_stats_flag_available = 1,
    _arena_stats_flag_day_rating_available = 2,
    _arena_stats_flag_tier_available = 3,
    k_arena_stats_flag_count = 4,
};

struct s_player_arena_stats
{
    c_flags_no_init<e_queried_player_hopper_lsp_statistics_flags, unsigned char, k_arena_stats_flag_count> flags; // 0x00 (client + 0x80, item + 152)
    unsigned char m_pad_01[7];
    long day_rating_progress; // 0x08 (item + 160)
    unsigned long m_pad_0C;
    long day_rating_progress_max; // 0x10 (item + 168)
    unsigned long m_pad_14;
    short tier; // 0x18 (item + 176)
    unsigned short m_pad_1A;
    long day_rating; // 0x1C (item + 180)
};

static inline s_player_arena_stats const * get_player_arena_stats(s_player_configuration const * configuration)
{
    return reinterpret_cast<s_player_arena_stats const *>(configuration->client.m_data + 0x80);
}

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_item_type_enum_entries[] =
{
    { 0, k_string_id_invalid },
    { 1, k_string_id_invalid },
    { 2, k_string_id_invalid },
    { 3, k_string_id_invalid },
    { 4, k_string_id_invalid },
};

static c_cui_string_id_property_enum_table::s_entry const g_item_type_string_enum_entries[] =
{
    { k_string_item_type_searching_for_player },
    { k_string_item_type_player_found },
    { k_string_item_type_locally_joinable },
};

static c_cui_long_property_enum_table::s_entry const g_player_status_enum_entries[] =
{
    { 0, k_string_id_invalid },
    { 1, k_string_id_invalid },
};

static c_cui_long_property_enum_table::s_entry const g_player_model_choice_enum_entries[] =
{
    { 0, k_string_id_invalid },
    { 1, k_string_id_invalid },
};

static c_cui_string_id_property_enum_table::s_entry const g_player_model_choice_string_enum_entries[] =
{
    { k_string_player_model_choice_spartan },
    { k_string_player_model_choice_elite },
};

static c_cui_long_property_enum_table g_item_type_enum_table(g_item_type_enum_entries, NUMBEROF(g_item_type_enum_entries));
static c_cui_string_id_property_enum_table g_item_type_string_enum_table(g_item_type_string_enum_entries, NUMBEROF(g_item_type_string_enum_entries));
static c_cui_long_property_enum_table g_player_status_enum_table(g_player_status_enum_entries, NUMBEROF(g_player_status_enum_entries));
static c_cui_long_property_enum_table g_player_model_choice_enum_table(g_player_model_choice_enum_entries, NUMBEROF(g_player_model_choice_enum_entries));
static c_cui_string_id_property_enum_table g_player_model_choice_string_enum_table(g_player_model_choice_string_enum_entries, NUMBEROF(g_player_model_choice_string_enum_entries));

static s_cui_object_property_table_entry g_roster_list_data_component_properties[] =
{
    {
        { 0x000E0629, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_team_switch_duration>,
        cui_set_scalar_property_by_value<c_roster_list_data_component, long, &c_roster_list_data_component::set_team_switch_duration>,
    },
    {
        { 0x000E05B4, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_show_skill>,
        cui_set_scalar_property_by_value<c_roster_list_data_component, bool, &c_roster_list_data_component::set_show_skill>,
    },
    {
        { 0x000E04A2, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_player_count>,
        NULL,
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_item_count>,
        NULL,
    },
    {
        { 0x000E03A1, _cui_property_type_long, 2, &g_item_type_enum_table },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_enum<c_roster_list_data_component::e_item_type, unsigned char, c_roster_list_data_component::_item_type_player, c_roster_list_data_component::k_item_type_count>, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_item_type>,
        NULL,
    },
    {
        { 0x000E03A2, _cui_property_type_string_id, 2, &g_item_type_string_enum_table },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_cui_string_id, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_item_type_string>,
        NULL,
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, s_player_configuration const *, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_configuration>,
        NULL,
    },
    {
        { 0x000E01FC, _cui_property_type_emblem_info, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_roster_list_data_component, s_emblem_info, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_emblem_info>,
        NULL,
    },
    {
        { 0x000E04B4, _cui_property_type_player_identifier, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_roster_list_data_component, s_player_identifier, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_identifier>,
        NULL,
    },
    {
        { 0x000E04B8, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_item>,
        NULL,
    },
    {
        { 0x000E0574, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_searching_for_player_item>,
        NULL,
    },
    {
        { 0x000E04AF, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_found_item>,
        NULL,
    },
    {
        { 0x000E03C5, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_locally_joinable_item>,
        NULL,
    },
    {
        { 0x000E04F5, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum>, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_team>,
        NULL,
    },
    {
        { 0x000E04F3, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_switching_teams>,
        NULL,
    },
    {
        { 0x000E04A5, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum>, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_desired_team>,
        NULL,
    },
    {
        { 0x000E0494, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_roster_list_data_component, argb_color, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_base_text_tint_color>,
        NULL,
    },
    {
        { 0x000E0493, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_roster_list_data_component, argb_color, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_base_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E04F8, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_roster_list_data_component, argb_color, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_team_text_tint_color>,
        NULL,
    },
    {
        { 0x000E04F6, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_roster_list_data_component, argb_color, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_team_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E04FA, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_roster_list_data_component, argb_color, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_text_tint_color>,
        NULL,
    },
    {
        { 0x000E0495, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_roster_list_data_component, argb_color, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E04A7, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count>, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_emblem_flags>,
        NULL,
    },
    {
        { 0x000E04AD, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_foreground_emblem_index>,
        NULL,
    },
    {
        { 0x000E0492, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_background_emblem_index>,
        NULL,
    },
    {
        { 0x000E04D4, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_roster_list_data_component, argb_color, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_primary_emblem_color>,
        NULL,
    },
    {
        { 0x000E04E1, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_roster_list_data_component, argb_color, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_secondary_emblem_color>,
        NULL,
    },
    {
        { 0x000E0490, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_roster_list_data_component, argb_color, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_background_emblem_color>,
        NULL,
    },
    {
        { 0x000E04A1, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_enum<e_controller_index, short, k_no_controller, k_any_controller>, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_controller_index>,
        NULL,
    },
    {
        { 0x000E0501, _cui_property_type_long, 2, &g_user_interface_voice_state_enum_table },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_enum<e_user_interface_voice_state, char, _user_interface_voice_state_none, k_user_interface_voice_state_count>, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_voice_state>,
        NULL,
    },
    {
        { 0x000E04FE, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_voice_present>,
        NULL,
    },
    {
        { 0x000E04FC, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_voice_absent>,
        NULL,
    },
    {
        { 0x000E04FF, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_voice_quiet>,
        NULL,
    },
    {
        { 0x000E0500, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_voice_speaking>,
        NULL,
    },
    {
        { 0x000E04FD, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_voice_in_private_chat>,
        NULL,
    },
    {
        { 0x000E04EE, _cui_property_type_long, 2, &g_player_status_enum_table },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_enum<c_roster_list_data_component::e_status, unsigned char, c_roster_list_data_component::_status_normal, c_roster_list_data_component::k_status_count>, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_status>,
        NULL,
    },
    {
        { 0x000E04F0, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_status_error>,
        NULL,
    },
    {
        { 0x000E04AA, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_experience>,
        NULL,
    },
    {
        { 0x000E04E7, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_skill>,
        NULL,
    },
    {
        { 0x000E04DD, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_registered_bungienet_user>,
        NULL,
    },
    {
        { 0x000E0496, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_bungie_pro_member>,
        NULL,
    },
    {
        { 0x000E0497, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_bungie_staff>,
        NULL,
    },
    {
        { 0x000E048F, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_background_bitmap_frame>,
        NULL,
    },
    {
        { 0x000E0498, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_bungienet_user_community0>,
        NULL,
    },
    {
        { 0x000E0499, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_bungienet_user_community1>,
        NULL,
    },
    {
        { 0x000E049A, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_bungienet_user_community2>,
        NULL,
    },
    {
        { 0x000E04BE, _cui_property_type_long, 2, &g_player_model_choice_enum_table },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count>, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_model_choice>,
        NULL,
    },
    {
        { 0x000E04BF, _cui_property_type_string_id, 2, &g_player_model_choice_string_enum_table },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_cui_string_id, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_model_choice_string>,
        NULL,
    },
    {
        { 0x000E04CF, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, wchar_t const *, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_name>,
        NULL,
    },
    {
        { 0x000E04E4, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, wchar_t const *, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_service_tag>,
        NULL,
    },
    {
        { 0x000E0504, _cui_property_type_qword, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, unsigned __int64, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_xuid>,
        NULL,
    },
    {
        { 0x000E054A, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_ringspeak_bitmap_frame>,
        NULL,
    },
    {
        { 0x000E054B, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_ringspeak_bitmap_visible>,
        NULL,
    },
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_roster_list_data_component, c_enum<e_controller_index, short, k_no_controller, k_any_controller>, &c_roster_list_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<c_roster_list_data_component, c_enum<e_controller_index, short, k_no_controller, k_any_controller>, &c_roster_list_data_component::set_controller_index>,
    },
    {
        { 0x000E048E, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_arena_unavailable>,
        NULL,
    },
    {
        { 0x000E048B, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_arena_statistics_available>,
        NULL,
    },
    {
        { 0x000E048D, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_arena_tier_available>,
        NULL,
    },
    {
        { 0x000E0489, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_arena_day_rating_progress_available>,
        NULL,
    },
    {
        { 0x000E0487, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::is_player_arena_day_rating_available>,
        NULL,
    },
    {
        { 0x000E048C, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_arena_tier>,
        NULL,
    },
    {
        { 0x000E0488, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_arena_day_rating_progress>,
        NULL,
    },
    {
        { 0x000E048A, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_arena_day_rating_progress_max>,
        NULL,
    },
    {
        { 0x000E0486, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, long, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_arena_day_rating>,
        NULL,
    },
    {
        { 0x000E04B1, _cui_property_type_long, 2, &g_player_grade_enum_table },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_enum<e_player_grade, char, -1, 21>, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_grade>,
        NULL,
    },
    {
        { 0x000E04F2, _cui_property_type_long, 2, &g_player_sub_grade_enum_table },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, c_enum<e_player_sub_grade, char, -1, 5>, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_player_sub_grade>,
        NULL,
    },
    {
        { 0x000E04DB, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_recent_grade_advancement>,
        NULL,
    },
    {
        { 0x000E04DC, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_list_data_component, &c_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_list_data_component, bool, &c_roster_list_data_component::get_item_count, &c_roster_list_data_component::get_recent_sub_grade_advancement>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_roster_list_data_component>::g_instance =
{
    NULL,
    0x00100115,
    9,
    &cui_component_create<c_roster_list_data_component>,
    &cui_component_clone<c_roster_list_data_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_roster_list_data_component>::g_instance(
    g_roster_list_data_component_properties,
    NUMBEROF(g_roster_list_data_component_properties));

/* ---------- public code */

c_roster_list_data_component::c_roster_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_roster_list_data_component>::get(),
        c_cui_class_property_table<c_roster_list_data_component>::get_instance()),
    m_sort_by_team(false),
    m_show_team_tint_colors(false),
    m_show_skill(false),
    m_item_count(0),
    m_player_count(0),
    m_matchmaking_found_count(0),
    m_matchmaking_searching_count(0),
    m_team_switch_requestor(k_default_team_switch_duration_milliseconds),
    m_controller_index(k_any_controller)
{
    memset(&m_items, 0, sizeof(m_items));
}

c_roster_list_data_component::c_roster_list_data_component(c_roster_list_data_component const & other) :
    c_cui_object_component(other),
    m_sort_by_team(other.m_sort_by_team),
    m_show_team_tint_colors(other.m_show_team_tint_colors),
    m_show_skill(other.m_show_skill),
    m_items(other.m_items),
    m_item_count(other.m_item_count),
    m_player_count(other.m_player_count),
    m_matchmaking_found_count(other.m_matchmaking_found_count),
    m_matchmaking_searching_count(other.m_matchmaking_searching_count),
    m_team_switch_requestor(other.m_team_switch_requestor),
    m_controller_index(other.m_controller_index)
{
}

e_multiplayer_team c_roster_list_data_component::get_controller_desired_team(e_controller_index controller_index) const
{
    assert_tag_debug_untracked_jul_11_2011(1371, VALID_CONTROLLER(controller_index));
    e_multiplayer_team desired_team = _multiplayer_team_none;
    if (m_team_switch_requestor.is_request_valid(controller_index))
    {
        desired_team = m_team_switch_requestor.get_requested_team(controller_index);
    }
    else
    {
        for (long item_index = 0; item_index < 16; ++item_index)
        {
            s_item const & item = m_items[item_index];
            if (item.type == _item_type_player && item.player.controller_index == controller_index)
            {
                desired_team = item.player.configuration.host.team_index;
                break;
            }
        }
    }
    return desired_team;
}

long c_roster_list_data_component::get_player_experience(long item_index) const
{
    return m_items[item_index].player.experience;
}

long c_roster_list_data_component::get_player_skill(long item_index) const
{
    return m_items[item_index].player.skill;
}

void c_roster_list_data_component::get_player_primary_emblem_color(long item_index, argb_color * out_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1764, out_color);
    *out_color = player_emblem_get_argb_color(m_items[item_index].player.configuration.client.appearance.emblem_info.primary_color_index);
}

void c_roster_list_data_component::get_player_secondary_emblem_color(long item_index, argb_color * out_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1774, out_color);
    *out_color = player_emblem_get_argb_color(m_items[item_index].player.configuration.client.appearance.emblem_info.secondary_color_index);
}

void c_roster_list_data_component::get_player_background_emblem_color(long item_index, argb_color * out_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1784, out_color);
    *out_color = player_emblem_get_argb_color(m_items[item_index].player.configuration.client.appearance.emblem_info.background_color_index);
}

s_player_configuration const * c_roster_list_data_component::get_player_configuration(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NULL;
    }
    return &m_items[item_index].player.configuration;
}

bool c_roster_list_data_component::get_emblem_info(long item_index, s_emblem_info * out_emblem_info) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return false;
    }
    memcpy(out_emblem_info, &m_items[item_index].player.configuration.client.appearance.emblem_info, sizeof(*out_emblem_info));
    return true;
}

bool c_roster_list_data_component::get_player_identifier(long item_index, s_player_identifier * out_player_identifier) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return false;
    }
    memcpy(out_player_identifier, &m_items[item_index].player.identifier, sizeof(*out_player_identifier));
    return true;
}

long c_roster_list_data_component::get_player_ringspeak_bitmap_frame(long item_index) const
{
    s_item const & item = m_items[item_index];
    e_ringspeak_bitmap_frame frame = _ringspeak_bitmap_frame_none;
    if (item.type == _item_type_player || item.type == _item_type_locally_joinable)
    {
        frame = user_interface_get_ringspeak_bitmap_frame(item.player.controller_index, item.player.voice_state);
    }
    return frame;
}

c_cui_string_id c_roster_list_data_component::get_item_type_string(long item_index) const
{
    long string_id = k_string_id_invalid;
    switch (m_items[item_index].type)
    {
    case _item_type_player:
        string_id = 0;
        break;
    case _item_type_searching_for_player:
        string_id = k_string_item_type_searching_for_player;
        break;
    case _item_type_player_found:
        string_id = k_string_item_type_player_found;
        break;
    case _item_type_locally_joinable:
        string_id = k_string_item_type_locally_joinable;
        break;
    }
    return c_cui_string_id(string_id);
}

bool c_roster_list_data_component::is_player_switching_teams(long item_index) const
{
    s_item const & item = m_items[item_index];
    return item.type == _item_type_player
        && item.player.controller_index != k_no_controller
        && m_team_switch_requestor.is_request_valid(item.player.controller_index)
        && m_team_switch_requestor.get_requested_team(item.player.controller_index) != item.player.configuration.host.team_index;
}

c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> c_roster_list_data_component::get_player_desired_team(long item_index) const
{
    s_item const & item = m_items[item_index];
    return (item.type == _item_type_player
        && item.player.controller_index != k_no_controller
        && m_team_switch_requestor.is_request_valid(item.player.controller_index))
        ? m_team_switch_requestor.get_requested_team(item.player.controller_index)
        : item.player.configuration.host.team_index;
}

bool c_roster_list_data_component::is_player_registered_bungienet_user(long item_index) const
{
    return m_items[item_index].player.configuration.client.bungienet_user_flags.test(static_cast<e_bungienet_user_flags>(0));
}

bool c_roster_list_data_component::is_player_bungie_pro_member(long item_index) const
{
    return m_items[item_index].player.configuration.client.bungienet_user_flags.test(static_cast<e_bungienet_user_flags>(1));
}

bool c_roster_list_data_component::is_player_bungie_staff(long item_index) const
{
    return m_items[item_index].player.configuration.client.bungienet_user_flags.test(static_cast<e_bungienet_user_flags>(2));
}

long c_roster_list_data_component::get_player_background_bitmap_frame(long item_index) const
{
    return get_bungienet_user_background_bitmap_frame(
        *reinterpret_cast<c_flags<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> const *>(
            &m_items[item_index].player.configuration.client.bungienet_user_flags));
}

bool c_roster_list_data_component::get_player_bungienet_user_community0(long item_index) const
{
    return m_items[item_index].player.configuration.client.bungienet_user_flags.test(static_cast<e_bungienet_user_flags>(3));
}

bool c_roster_list_data_component::get_player_bungienet_user_community1(long item_index) const
{
    return m_items[item_index].player.configuration.client.bungienet_user_flags.test(static_cast<e_bungienet_user_flags>(4));
}

bool c_roster_list_data_component::get_player_bungienet_user_community2(long item_index) const
{
    return m_items[item_index].player.configuration.client.bungienet_user_flags.test(static_cast<e_bungienet_user_flags>(5));
}

c_cui_string_id c_roster_list_data_component::get_player_model_choice_string(long item_index) const
{
    long string_id = 0;
    switch (m_items[item_index].player.configuration.client.appearance.player_model_choice)
    {
    case _player_model_choice_spartan:
        string_id = k_string_player_model_choice_spartan;
        break;
    case _player_model_choice_elite:
        string_id = k_string_player_model_choice_elite;
        break;
    }
    return c_cui_string_id(string_id);
}

bool c_roster_list_data_component::is_player_arena_unavailable(long item_index) const
{
    s_player_configuration const * configuration = &m_items[item_index].player.configuration;
    bool result = false;
    if (reinterpret_cast<s_player_arena_stats const *>(configuration->client.m_data + 0x80)->flags.test(_arena_stats_flag_requested)
        && !is_player_arena_statistics_available(item_index))
    {
        result = true;
    }
    return result;
}

bool c_roster_list_data_component::is_player_arena_statistics_available(long item_index) const
{
    s_player_configuration const * configuration = &m_items[item_index].player.configuration;
    bool result = false;
    if (reinterpret_cast<s_player_arena_stats const *>(configuration->client.m_data + 0x80)->flags.test(_arena_stats_flag_requested)
        && reinterpret_cast<s_player_arena_stats const *>(configuration->client.m_data + 0x80)->flags.test(_arena_stats_flag_available))
    {
        result = true;
    }
    return result;
}

bool c_roster_list_data_component::is_player_arena_tier_available(long item_index) const
{
    bool result = false;
    if (is_player_arena_statistics_available(item_index))
    {
        s_player_configuration const * configuration = &m_items[item_index].player.configuration;
        if (reinterpret_cast<s_player_arena_stats const *>(configuration->client.m_data + 0x80)->flags.test(_arena_stats_flag_tier_available))
        {
            result = true;
        }
    }
    return result;
}

bool c_roster_list_data_component::is_player_arena_day_rating_progress_available(long item_index) const
{
    bool result = false;
    if (is_player_arena_statistics_available(item_index) && !is_player_arena_day_rating_available(item_index))
    {
        result = true;
    }
    return result;
}

bool c_roster_list_data_component::is_player_arena_day_rating_available(long item_index) const
{
    bool result = false;
    if (is_player_arena_statistics_available(item_index))
    {
        s_player_configuration const * configuration = &m_items[item_index].player.configuration;
        if (reinterpret_cast<s_player_arena_stats const *>(configuration->client.m_data + 0x80)->flags.test(_arena_stats_flag_day_rating_available))
        {
            result = true;
        }
    }
    return result;
}

long c_roster_list_data_component::get_player_arena_tier(long item_index) const
{
    long result = NONE;
    if (is_player_arena_tier_available(item_index))
    {
        s_player_configuration const * configuration = &m_items[item_index].player.configuration;
        result = reinterpret_cast<s_player_arena_stats const *>(configuration->client.m_data + 0x80)->tier;
    }
    return result;
}

long c_roster_list_data_component::get_player_arena_day_rating_progress(long item_index) const
{
    long result = NONE;
    if (is_player_arena_day_rating_progress_available(item_index))
    {
        s_player_configuration const * configuration = &m_items[item_index].player.configuration;
        result = reinterpret_cast<s_player_arena_stats const *>(configuration->client.m_data + 0x80)->day_rating_progress;
    }
    return result;
}

long c_roster_list_data_component::get_player_arena_day_rating_progress_max(long item_index) const
{
    long result = NONE;
    if (is_player_arena_day_rating_progress_available(item_index))
    {
        s_player_configuration const * configuration = &m_items[item_index].player.configuration;
        result = reinterpret_cast<s_player_arena_stats const *>(configuration->client.m_data + 0x80)->day_rating_progress_max;
    }
    return result;
}

long c_roster_list_data_component::get_player_arena_day_rating(long item_index) const
{
    long result = NONE;
    if (is_player_arena_day_rating_available(item_index))
    {
        s_player_configuration const * configuration = &m_items[item_index].player.configuration;
        result = reinterpret_cast<s_player_arena_stats const *>(configuration->client.m_data + 0x80)->day_rating;
    }
    return result;
}

/* ---------- private code */

void c_roster_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
    }
}

void c_roster_list_data_component::update_items_for_configuring_match_anonymous_opponents(c_cui_update_context * update_context)
{
    s_user_interface_session_player_index player_index;
    long local_team_count = 0;
    unsigned long error_mask = 0;
    e_session_game_start_status start_status = user_interface_squad_get_game_start_status(NULL, NULL, NULL, &error_mask);
    s_static_array<e_multiplayer_team, 16> local_player_teams;

    for (s_user_interface_session_player_index * current = user_interface_interactive_get_first_valid_player(&player_index);
        current != NULL;
        current = user_interface_interactive_get_next_valid_player(&player_index))
    {
        if (user_interface_interactive_session_is_local_player(current))
        {
            s_player_configuration const * player_data = user_interface_interactive_session_get_player_data(current);
            if (player_data != NULL)
            {
                local_player_teams[local_team_count] = player_data->host.team_index;
                local_team_count++;
            }
        }
    }

    for (s_user_interface_session_player_index * current = user_interface_interactive_get_first_valid_player(&player_index);
        current != NULL;
        current = user_interface_interactive_get_next_valid_player(&player_index))
    {
        bool is_anonymous = false;
        s_item * item = NULL;
        e_status status = _status_normal;
        e_controller_index controller_index = k_no_controller;

        if ((user_interface_interactive_session_is_squad() || user_interface_interactive_session_is_posse())
            && start_status == k_session_game_start_status_configuring_match
            && (error_mask & (1 << current->absolute_player_index)) != 0)
        {
            status = _status_error;
        }

        if (user_interface_interactive_session_is_local_player(current))
        {
            controller_index = user_interface_interactive_session_get_controller_index(current);
        }
        else
        {
            s_player_configuration const * player_data = user_interface_interactive_session_get_player_data(current);
            if (player_data != NULL)
            {
                bool on_local_team = false;
                for (long i = 0; i < local_team_count; ++i)
                {
                    if (player_data->host.team_index == local_player_teams[i])
                    {
                        on_local_team = true;
                        break;
                    }
                }
                if (!on_local_team)
                {
                    is_anonymous = true;
                }
            }
            else
            {
                is_anonymous = true;
            }
        }

        item = add_item(
            update_context,
            is_anonymous ? _item_type_anonymous_opponent : _item_type_player,
            user_interface_interactive_session_get_player_identifier(current),
            user_interface_interactive_session_get_player_data(current),
            controller_index,
            user_interface_voice_get_player_state(m_controller_index, current),
            status);
        if (item != NULL)
        {
            if (user_interface_interactive_session_is_squad() || user_interface_interactive_session_is_posse())
            {
                update_item_with_interactive_session_state(item);
            }
            else if (user_interface_interactive_session_is_group())
            {
                update_item_with_group_session_state(item);
            }
        }
    }
}

void c_roster_list_data_component::update_items(c_cui_update_context * update_context)
{
    c_game_variant const * world = user_interface_interactive_session_get_game_variant();
    s_life_cycle_matchmaking_progress out_value;
    bool skip_update = false;
    m_sort_by_team = world != NULL && game_engine_variant_has_teams(world);
    m_show_team_tint_colors = m_sort_by_team;
    if (user_interface_squad_in_matchmaking())
    {
        user_interface_matchmaking_get_matchmaking_progress(&out_value);
    }
    skip_update |= !(user_interface_interactive_session_is_squad()
        || user_interface_interactive_session_is_posse()
        || user_interface_interactive_session_is_group());
    skip_update |= (user_interface_squad_in_matchmaking()
        && out_value.progress_type == _life_cycle_matchmaking_progress_none);
    if (!skip_update)
    {
        unsigned long error_player_mask = 0;
        m_team_switch_requestor.update();
        clear_items();

        e_session_game_start_status start_status = user_interface_squad_get_game_start_status(NULL, NULL, NULL, &error_player_mask);
        if (out_value.progress_type == _life_cycle_matchmaking_progress_configuring_match
            && out_value.configuring_match.flags.test(_life_cycle_matchmaking_progress_configuring_match_voting_visible_bit))
        {
            update_items_for_configuring_match_anonymous_opponents(update_context);
        }
        else
        {
            s_user_interface_session_player_index volume;
            for (s_user_interface_session_player_index * current = user_interface_interactive_get_first_valid_player(&volume);
                current != NULL;
                current = user_interface_interactive_get_next_valid_player(&volume))
            {
                s_item * item = NULL;
                e_status status = _status_normal;
                e_controller_index end = k_no_controller;
                if ((user_interface_interactive_session_is_squad() || user_interface_interactive_session_is_posse())
                    && start_status == k_session_game_start_status_configuring_match
                    && (error_player_mask & (1 << current->absolute_player_index)) != 0)
                {
                    status = _status_error;
                }
                if (user_interface_interactive_session_is_local_player(current))
                {
                    end = user_interface_interactive_session_get_controller_index(current);
                }
                item = add_item(
                    update_context,
                    _item_type_player,
                    user_interface_interactive_session_get_player_identifier(current),
                    user_interface_interactive_session_get_player_data(current),
                    end,
                    user_interface_voice_get_player_state(m_controller_index, current),
                    status);
                if (item != NULL)
                {
                    if (user_interface_interactive_session_is_squad() || user_interface_interactive_session_is_posse())
                    {
                        update_item_with_interactive_session_state(item);
                    }
                    else if (user_interface_interactive_session_is_group())
                    {
                        update_item_with_group_session_state(item);
                    }
                }
            }
        }

        assert_tag_debug_untracked_jul_11_2011(1344, !user_interface_interactive_session_is_squad() || m_item_count == user_interface_squad_get_player_count());
        assert_tag_debug_untracked_jul_11_2011(1345, !user_interface_interactive_session_is_posse() || m_item_count == user_interface_posse_get_player_count());
        assert_tag_debug_untracked_jul_11_2011(1346, !user_interface_interactive_session_is_group() || m_item_count == user_interface_group_get_player_count());

        update_locally_joinable_items();
        update_matchmaking_items();

        if (user_interface_interactive_session_is_squad())
        {
            qsort_elements(&m_items, m_item_count, sizeof(s_item), squad_item_compare_sort, this);
        }
        else
        {
            update_sort_grouping();
            qsort_elements(&m_items, m_item_count, sizeof(s_item), group_item_compare_sort, this);
        }
    }
}

void c_roster_list_data_component::clear_items(void)
{
    m_item_count = 0;
    m_player_count = 0;
}

bool c_roster_list_data_component::squad_item_compare_sort(void const * first, void const * second, void const * context)
{
    s_item const * first_item = static_cast<s_item const *>(first);
    s_item const * start = static_cast<s_item const *>(second);
    c_roster_list_data_component const * self = static_cast<c_roster_list_data_component const *>(context);

    long result = first_item->type - start->type;
    if (result == 0)
    {
        if (first_item->type == _item_type_player)
        {
            if (first_item->player.is_party_leader && !start->player.is_party_leader)
            {
                result = -1;
            }
            else if (!first_item->player.is_party_leader && start->player.is_party_leader)
            {
                result = 1;
            }
            if (result == 0 && self->m_sort_by_team)
            {
                if (first_item->player.configuration.host.team_index == first_item->player.host_team
                    && start->player.configuration.host.team_index != start->player.host_team)
                {
                    result = -1;
                }
                else if (first_item->player.configuration.host.team_index != first_item->player.host_team
                    && start->player.configuration.host.team_index == start->player.host_team)
                {
                    result = 1;
                }
                if (result == 0)
                {
                    result = first_item->player.host_team - start->player.configuration.host.team_index;
                }
            }
            if (result == 0)
            {
                result = first_item->player.join_sequence_number - start->player.join_sequence_number;
            }
            if (result == 0)
            {
                result = first_item->player.machine_index - start->player.machine_index;
            }
            if (result == 0)
            {
                result = ustrnicmp(first_item->player.configuration.host.name, start->player.configuration.host.name, 16);
            }
        }
        else if (first_item->type == _item_type_locally_joinable)
        {
            result = first_item->player.controller_index - start->player.controller_index;
        }
    }
    return result > 0;
}

bool c_roster_list_data_component::group_item_compare_sort(void const * first, void const * second, void const * context)
{
    s_item const * first_item = static_cast<s_item const *>(first);
    s_item const * stream = static_cast<s_item const *>(second);
    c_roster_list_data_component const * min_val = static_cast<c_roster_list_data_component const *>(context);

    long result = first_item->type - stream->type;
    if (result == 0)
    {
        if (first_item->type == _item_type_player || first_item->type == _item_type_anonymous_opponent)
        {
            if (result == 0 && min_val->m_sort_by_team)
            {
                result = first_item->player.configuration.host.team_index - stream->player.configuration.host.team_index;
            }
            if (result == 0)
            {
                result = ustrnicmp(first_item->player.configuration.host.name, stream->player.configuration.host.name, 16);
            }
        }
        else if (first_item->type == _item_type_locally_joinable)
        {
            result = first_item->player.controller_index - stream->player.controller_index;
        }
    }
    return result > 0;
}

c_roster_list_data_component::s_item * c_roster_list_data_component::add_item(
    c_cui_update_context * update_context,
    e_item_type item_type,
    s_player_identifier const * player_identifier,
    s_player_configuration const * player_configuration,
    e_controller_index controller_index,
    e_user_interface_voice_state voice_state,
    e_status status)
{
    s_item * item = NULL;
    if (m_item_count >= 0 && m_item_count < 16)
    {
        item = &m_items[m_item_count++];
        memset(item, 0, sizeof(*item));
        item->type = item_type;
        if (item_type == _item_type_player)
        {
            m_player_count++;
        }
        if (player_identifier != NULL)
        {
            item->player.identifier = *player_identifier;
            item->player.identifier_valid = true;
        }
        if (player_configuration != NULL)
        {
            c_game_variant const * game_variant = user_interface_interactive_session_get_game_variant();
            e_multiplayer_team team = (controller_index != k_no_controller && m_team_switch_requestor.is_request_valid(controller_index))
                ? m_team_switch_requestor.get_requested_team(controller_index)
                : player_configuration->host.team_index;
            item->player.configuration = *player_configuration;
            item->player.configuration_valid = true;
            if (game_variant != NULL && team != _multiplayer_team_none)
            {
                game_engine_variant_team_get_model_for_initial_designator(
                    game_variant,
                    team,
                    item->player.configuration.client.appearance.player_model_choice,
                    &item->player.configuration.client.appearance.player_model_choice);
            }
            cui_color_preset_get_player_text_tint(player_configuration->client.appearance.change_color_index[0], &item->player.base_text_tint_color);
            cui_color_preset_get_player_bitmap_tint(player_configuration->client.appearance.change_color_index[0], &item->player.base_bitmap_tint_color);
            if (team != _multiplayer_team_none)
            {
                cui_color_preset_get_team_text_tint(game_variant, team, &item->player.team_text_tint_color);
                cui_color_preset_get_team_bitmap_tint(game_variant, team, &item->player.team_bitmap_tint_color);
            }
            else
            {
                item->player.team_text_tint_color = item->player.base_text_tint_color;
                item->player.team_bitmap_tint_color = item->player.base_bitmap_tint_color;
            }
            if (m_show_skill)
            {
                struct s_player_configuration_host_skill
                {
                    bool valid;
                    unsigned char m_pad_01[3];
                    long skill_level;
                };
                s_player_configuration_host_skill const * host_skill =
                    reinterpret_cast<s_player_configuration_host_skill const *>(player_configuration->host.m_data + 2);
                item->player.skill = host_skill->valid ? host_skill->skill_level : NONE;
                item->player.experience = 1;
            }
            if (controller_index != k_no_controller)
            {
                m_team_switch_requestor.update_request(
                    controller_index,
                    update_context->get_milliseconds(),
                    player_configuration->host.team_index);
            }
        }
        item->player.controller_index = controller_index;
        item->player.voice_state = voice_state;
        item->player.status = status;
    }
    return item;
}

void c_roster_list_data_component::update_item_with_interactive_session_state(s_item * item)
{
    assert_tag_debug_untracked_jul_11_2011(1607, item);
    s_user_interface_session_player_index player_index;
    if (user_interface_interactive_session_get_player_index(&item->player.identifier, &player_index))
    {
        s_user_interface_session_player_index leader_index;
        item->player.machine_index = user_interface_interactive_session_get_machine_index(&player_index);
        item->player.join_sequence_number = user_interface_interactive_session_get_player_join_sequence_number(&player_index);
        item->player.host_team = _multiplayer_team_none;
        item->player.is_party_leader = false;
        if (user_interface_interactive_session_get_leader_player_index(&leader_index))
        {
            s_player_configuration const * leader_data = user_interface_interactive_session_get_player_data(&leader_index);
            item->player.host_team = leader_data != NULL ? leader_data->host.team_index : _multiplayer_team_none;
            item->player.is_party_leader = player_index.absolute_player_index == leader_index.absolute_player_index;
        }
    }
}

void c_roster_list_data_component::update_item_with_group_session_state(s_item * item)
{
    assert_tag_debug_untracked_jul_11_2011(1634, item);
    assert_tag_debug_untracked_jul_11_2011(1635, user_interface_interactive_session_is_group());
    s_user_interface_session_player_index player_index;
    if (user_interface_interactive_session_get_player_index(&item->player.identifier, &player_index))
    {
        item->player.party_nonce = user_interface_interactive_session_get_player_party_nonce(&player_index);
    }
}

void c_roster_list_data_component::update_locally_joinable_items(void)
{
    if (user_interface_interactive_session_is_squad() && user_interface_squad_is_joinable() == 0)
    {
        for (e_controller_index controller_index = first_controller(); controller_index < k_number_of_controllers; controller_index++)
        {
            c_controller_interface const * controller = controller_get(controller_index);
            if (controller->is_attached() && user_interface_squad_can_new_user_join(controller->get_output_user_index()))
            {
                if (m_item_count < 16)
                {
                    add_item(NULL, _item_type_locally_joinable, NULL, NULL, controller_index, _user_interface_voice_state_none, _status_normal);
                }
            }
        }
    }
}

void c_roster_list_data_component::update_matchmaking_items(void)
{
    if (user_interface_squad_in_matchmaking())
    {
        s_life_cycle_matchmaking_progress progress;
        user_interface_matchmaking_get_matchmaking_progress(&progress);
        long squad_count = progress.common.current_squad_player_count;
        long group_count = progress.common.current_group_player_count > progress.common.current_squad_player_count
            ? progress.common.current_group_player_count
            : progress.common.current_squad_player_count;
        long found_count = 0;
        long searching_count = 0;
        switch (progress.progress_type)
        {
        case _life_cycle_matchmaking_progress_none:
            found_count = m_matchmaking_found_count;
            searching_count = m_matchmaking_searching_count;
            break;
        case _life_cycle_matchmaking_progress_searching_for_match:
        {
            long preferred_player_count = progress.searching.search_criteria.hopper_preferred_player_count;
            found_count = preferred_player_count - squad_count;
            searching_count = 0;
            break;
        }
        case _life_cycle_matchmaking_progress_assembling_match:
        {
            long preferred_player_count = progress.assembling.search_criteria.hopper_preferred_player_count;
            found_count = preferred_player_count - group_count;
            searching_count = group_count - squad_count;
            break;
        }
        case _life_cycle_matchmaking_progress_setting_up_match:
            found_count = 0;
            searching_count = group_count - squad_count;
            break;
        }
        m_matchmaking_found_count = found_count;
        m_matchmaking_searching_count = searching_count;
        for (long i = 0; i < searching_count; ++i)
        {
            add_item(NULL, _item_type_searching_for_player, NULL, NULL, k_no_controller, _user_interface_voice_state_none, _status_normal);
        }
        for (long i = 0; i < found_count; ++i)
        {
            add_item(NULL, _item_type_player_found, NULL, NULL, k_no_controller, _user_interface_voice_state_none, _status_normal);
        }
    }
}

void c_roster_list_data_component::update_sort_grouping(void)
{
    for (long i = 0; i < m_item_count; ++i)
    {
        m_items[i].player.sort_grouping_skill = 0;
        if (m_items[i].type == _item_type_player)
        {
            for (long j = 0; j < m_item_count; ++j)
            {
                if (m_items[j].type == _item_type_player && players_in_same_party_and_team(&m_items[j], &m_items[i]))
                {
                    m_items[i].player.sort_grouping_skill = m_items[i].player.sort_grouping_skill > get_player_skill(j)
                        ? m_items[i].player.sort_grouping_skill
                        : get_player_skill(j);
                    m_items[i].player.sort_grouping_experience = m_items[i].player.sort_grouping_experience > get_player_experience(j)
                        ? m_items[i].player.sort_grouping_experience
                        : get_player_experience(j);
                }
            }
        }
    }
}

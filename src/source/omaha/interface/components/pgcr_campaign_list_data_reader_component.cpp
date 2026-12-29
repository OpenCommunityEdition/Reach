/* ---------- headers */

#include "omaha\interface\components\pgcr_campaign_list_data_reader_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\player_control.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\pgcr_campaign_list_data_reader_component.cpp"

/* ---------- constants */

enum
{
    k_pgcr_campaign_list_data_reader_component_type_name = 0x001000E3,
    k_pgcr_campaign_list_data_reader_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

extern argb_color real_rgb_to_real_argb(rgb_color color);

/* ---------- globals */

static argb_color const k_default_tint_color = { 1.0f, 1.0f, 1.0f, 1.0f };

static c_cui_long_property_enum_table::s_entry const g_pgcr_award_type_enum_entries[] =
{
    { c_pgcr_campaign_data_component::_pgcr_award_type_commendation, -1 },
    { c_pgcr_campaign_data_component::_pgcr_award_type_medal, -1 },
};

static c_cui_long_property_enum_table g_pgcr_award_type_enum_table(
    g_pgcr_award_type_enum_entries,
    NUMBEROF(g_pgcr_award_type_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_pgcr_row_type_enum_entries[] =
{
    { c_pgcr_campaign_data_component::_pgcr_row_type_team, -1 },
    { c_pgcr_campaign_data_component::_pgcr_row_type_player, -1 },
    { c_pgcr_campaign_data_component::_pgcr_row_type_empty, -1 },
};

static c_cui_long_property_enum_table g_pgcr_row_type_enum_table(
    g_pgcr_row_type_enum_entries,
    NUMBEROF(g_pgcr_row_type_enum_entries));

static s_cui_object_property_table_entry g_pgcr_campaign_list_data_reader_component_properties[] =
{
    {
        { 0x000E01CB, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_cui_component *,
            &c_pgcr_campaign_list_data_reader_component::get_data_component>,
        cui_set_scalar_property_by_value<
            c_pgcr_campaign_list_data_reader_component,
            c_cui_component *,
            &c_pgcr_campaign_list_data_reader_component::set_data_component>,
    },
    {
        { 0x000E047D, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_page_index>,
        cui_set_scalar_property_by_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::set_page_index>,
    },
    {
        { 0x000E01ED, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_display_page_index>,
        0,
    },
    {
        { 0x000E0550, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_row_index>,
        cui_set_scalar_property_by_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::set_row_index>,
    },
    {
        { 0x000E0262, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_game_score>,
        0,
    },
    {
        { 0x000E025F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_game_par_score>,
        0,
    },
    {
        { 0x000E025D, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_game_map_id>,
        0,
    },
    {
        { 0x000E03D0, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            wchar_t const *,
            &c_pgcr_campaign_list_data_reader_component::get_game_map_variant_name>,
        0,
    },
    {
        { 0x000E0284, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            wchar_t const *,
            &c_pgcr_campaign_list_data_reader_component::get_game_game_variant_name>,
        0,
    },
    {
        { 0x000E027D, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            wchar_t const *,
            &c_pgcr_campaign_list_data_reader_component::get_game_game_variant_description>,
        0,
    },
    {
        { 0x000E0273, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_game_time>,
        0,
    },
    {
        { 0x000E0258, _cui_property_type_long, 2, &g_campaign_difficulty_level_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_enum<e_campaign_difficulty_level, char, -1, 4>,
            &c_pgcr_campaign_list_data_reader_component::get_game_difficulty>,
        0,
    },
    {
        { 0x000E025C, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            bool,
            &c_pgcr_campaign_list_data_reader_component::get_game_is_team_game>,
        0,
    },
    {
        { 0x000E0261, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_game_round>,
        0,
    },
    {
        { 0x000E0263, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_game_set>,
        0,
    },
    {
        { 0x000E0286, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_game_wave>,
        0,
    },
    {
        { 0x000E0259, _cui_property_type_real, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            float,
            &c_pgcr_campaign_list_data_reader_component::get_game_difficulty_multiplier>,
        0,
    },
    {
        { 0x000E0274, _cui_property_type_real, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            float,
            &c_pgcr_campaign_list_data_reader_component::get_game_time_multiplier>,
        0,
    },
    {
        { 0x000E0264, _cui_property_type_real, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            float,
            &c_pgcr_campaign_list_data_reader_component::get_game_skull_multiplier>,
        0,
    },
    {
        { 0x000E05BA, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_skull_count>,
        0,
    },
    {
        { 0x000E05BF, _cui_property_type_long, 2, &g_game_skull_enum_table },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_skull_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_enum<e_game_skulls, char, -1, 17>,
            &c_pgcr_campaign_list_data_reader_component::get_skull_count,
            &c_pgcr_campaign_list_data_reader_component::get_skull_type>,
        0,
    },
    {
        { 0x000E05BC, _cui_property_type_real, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_skull_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            float,
            &c_pgcr_campaign_list_data_reader_component::get_skull_count,
            &c_pgcr_campaign_list_data_reader_component::get_skull_multiplier>,
        0,
    },
    {
        { 0x000E054F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_row_count>,
        0,
    },
    {
        { 0x000E0554, _cui_property_type_long, 2, &g_pgcr_row_type_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_enum<c_pgcr_campaign_data_component::e_pgcr_row_type, unsigned char, c_pgcr_campaign_data_component::_pgcr_row_type_team, c_pgcr_campaign_data_component::k_pgcr_row_type_count>,
            &c_pgcr_campaign_list_data_reader_component::get_row_type>,
        0,
    },
    {
        { 0x000E0553, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            bool,
            &c_pgcr_campaign_list_data_reader_component::get_row_is_team>,
        0,
    },
    {
        { 0x000E0552, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            bool,
            &c_pgcr_campaign_list_data_reader_component::get_row_is_player>,
        0,
    },
    {
        { 0x000E0551, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            bool,
            &c_pgcr_campaign_list_data_reader_component::get_row_is_empty>,
        0,
    },
    {
        { 0x000E0620, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_team_count>,
        0,
    },
    {
        { 0x000E0622, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_team_index>,
        0,
    },
    {
        { 0x000E0624, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            wchar_t const *,
            &c_pgcr_campaign_list_data_reader_component::get_team_name>,
        0,
    },
    {
        { 0x000E0627, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_team_score>,
        0,
    },
    {
        { 0x000E0623, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_team_deaths>,
        0,
    },
    {
        { 0x000E0621, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_team_deaths>,
        0,
    },
    {
        { 0x000E04A2, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_player_count>,
        0,
    },
    {
        { 0x000E04B6, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_player_index>,
        0,
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            s_player_configuration const *,
            &c_pgcr_campaign_list_data_reader_component::get_player_configuration>,
        0,
    },
    {
        { 0x000E054A, _cui_property_type_long, 2, &g_ringspeak_bitmap_frame_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_enum<e_ringspeak_bitmap_frame, char, -1, 11>,
            &c_pgcr_campaign_list_data_reader_component::get_player_ringspeak_bitmap_frame>,
        0,
    },
    {
        { 0x000E048F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_player_background_bitmap_frame>,
        0,
    },
    {
        { 0x000E04B4, _cui_property_type_player_identifier, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            s_player_identifier,
            &c_pgcr_campaign_list_data_reader_component::get_player_identifier>,
        0,
    },
    {
        { 0x000E04BD, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            bool,
            &c_pgcr_campaign_list_data_reader_component::get_player_left_game>,
        0,
    },
    {
        { 0x000E04E0, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_player_score>,
        0,
    },
    {
        { 0x000E04BC, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_player_kills>,
        0,
    },
    {
        { 0x000E04A4, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_player_deaths>,
        0,
    },
    {
        { 0x000E04BB, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_player_kill_death_spread>,
        0,
    },
    {
        { 0x000E04EB, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_player_spree>,
        0,
    },
    {
        { 0x000E04B3, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_player_headshots>,
        0,
    },
    {
        { 0x000E04D2, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_player_points_gained>,
        0,
    },
    {
        { 0x000E04D3, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_player_points_lost>,
        0,
    },
    {
        { 0x000E0494, _cui_property_type_argb_color, 2, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<
            c_pgcr_campaign_list_data_reader_component,
            argb_color,
            &c_pgcr_campaign_list_data_reader_component::get_player_base_text_tint_color>,
        0,
    },
    {
        { 0x000E0493, _cui_property_type_argb_color, 2, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<
            c_pgcr_campaign_list_data_reader_component,
            argb_color,
            &c_pgcr_campaign_list_data_reader_component::get_player_base_bitmap_tint_color>,
        0,
    },
    {
        { 0x000E04F8, _cui_property_type_argb_color, 2, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<
            c_pgcr_campaign_list_data_reader_component,
            argb_color,
            &c_pgcr_campaign_list_data_reader_component::get_player_team_text_tint_color>,
        0,
    },
    {
        { 0x000E04F6, _cui_property_type_argb_color, 2, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<
            c_pgcr_campaign_list_data_reader_component,
            argb_color,
            &c_pgcr_campaign_list_data_reader_component::get_player_team_bitmap_tint_color>,
        0,
    },
    {
        { 0x000E04FA, _cui_property_type_argb_color, 2, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<
            c_pgcr_campaign_list_data_reader_component,
            argb_color,
            &c_pgcr_campaign_list_data_reader_component::get_player_text_tint_color>,
        0,
    },
    {
        { 0x000E0495, _cui_property_type_argb_color, 2, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<
            c_pgcr_campaign_list_data_reader_component,
            argb_color,
            &c_pgcr_campaign_list_data_reader_component::get_player_bitmap_tint_color>,
        0,
    },
    {
        { 0x000E04D6, _cui_property_type_argb_color, 2, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<
            c_pgcr_campaign_list_data_reader_component,
            argb_color,
            &c_pgcr_campaign_list_data_reader_component::get_player_primary_model_tint_color>,
        0,
    },
    {
        { 0x000E04E3, _cui_property_type_argb_color, 2, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<
            c_pgcr_campaign_list_data_reader_component,
            argb_color,
            &c_pgcr_campaign_list_data_reader_component::get_player_secondary_model_tint_color>,
        0,
    },
    {
        { 0x000E04F9, _cui_property_type_argb_color, 2, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<
            c_pgcr_campaign_list_data_reader_component,
            argb_color,
            &c_pgcr_campaign_list_data_reader_component::get_player_tertiary_model_tint_color>,
        0,
    },
    {
        { 0x000E04D7, _cui_property_type_argb_color, 2, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<
            c_pgcr_campaign_list_data_reader_component,
            argb_color,
            &c_pgcr_campaign_list_data_reader_component::get_player_quaternary_model_tint_color>,
        0,
    },
    {
        { 0x000E0042, _cui_property_type_string_id, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_cui_string_id,
            &c_pgcr_campaign_list_data_reader_component::get_best_kill_name>,
        0,
    },
    {
        { 0x000E0044, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_best_kill_sprite_index>,
        0,
    },
    {
        { 0x000E0043, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_best_kill_points>,
        0,
    },
    {
        { 0x000E0046, _cui_property_type_string_id, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_cui_string_id,
            &c_pgcr_campaign_list_data_reader_component::get_best_weapon_name>,
        0,
    },
    {
        { 0x000E0047, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_best_weapon_sprite_index>,
        0,
    },
    {
        { 0x000E0045, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_best_weapon_kills>,
        0,
    },
    {
        { 0x000E042A, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count>,
        0,
    },
    {
        { 0x000E0431, _cui_property_type_long, 2, &g_pgcr_award_type_enum_table },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_enum<c_pgcr_campaign_data_component::e_pgcr_award_type, unsigned char, c_pgcr_campaign_data_component::_pgcr_award_type_commendation, c_pgcr_campaign_data_component::k_pgcr_award_type_count>,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count,
            &c_pgcr_campaign_list_data_reader_component::get_medal_type>,
        0,
    },
    {
        { 0x000E042D, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            bool,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count,
            &c_pgcr_campaign_list_data_reader_component::get_medal_is_commendation>,
        0,
    },
    {
        { 0x000E042E, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            bool,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count,
            &c_pgcr_campaign_list_data_reader_component::get_medal_is_medal>,
        0,
    },
    {
        { 0x000E042F, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_cui_string_id,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count,
            &c_pgcr_campaign_list_data_reader_component::get_medal_name>,
        0,
    },
    {
        { 0x000E042B, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_cui_string_id,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count,
            &c_pgcr_campaign_list_data_reader_component::get_medal_description>,
        0,
    },
    {
        { 0x000E0426, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count,
            &c_pgcr_campaign_list_data_reader_component::get_medal_awarded_count>,
        0,
    },
    {
        { 0x000E0428, _cui_property_type_long, 2, &g_commendation_progression_level_enum_table },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_enum<e_commendation_progression_level, char, -1, 7>,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count,
            &c_pgcr_campaign_list_data_reader_component::get_medal_commendation_level>,
        0,
    },
    {
        { 0x000E0429, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            short,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count,
            &c_pgcr_campaign_list_data_reader_component::get_medal_commendation_medal_sprite_index>,
        0,
    },
    {
        { 0x000E0427, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            short,
            &c_pgcr_campaign_list_data_reader_component::get_medal_count,
            &c_pgcr_campaign_list_data_reader_component::get_medal_commendation_game_type_sprite_index>,
        0,
    },
    {
        { 0x000E047C, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_page_count>,
        0,
    },
    {
        { 0x000E047E, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_page_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_cui_string_id,
            &c_pgcr_campaign_list_data_reader_component::get_page_count,
            &c_pgcr_campaign_list_data_reader_component::get_page_name>,
        0,
    },
    {
        { 0x000E00F8, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_column_count>,
        0,
    },
    {
        { 0x000E00FA, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_column_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            c_cui_string_id,
            &c_pgcr_campaign_list_data_reader_component::get_column_count,
            &c_pgcr_campaign_list_data_reader_component::get_column_name>,
        0,
    },
    {
        { 0x000E00FB, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_column_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_column_count,
            &c_pgcr_campaign_list_data_reader_component::get_column_sprite_index>,
        0,
    },
    {
        { 0x000E00F9, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_column_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            bool,
            &c_pgcr_campaign_list_data_reader_component::get_column_count,
            &c_pgcr_campaign_list_data_reader_component::get_column_is_player_column>,
        0,
    },
    {
        { 0x000E00FC, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_list_data_reader_component,
            &c_pgcr_campaign_list_data_reader_component::get_column_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_list_data_reader_component,
            long,
            &c_pgcr_campaign_list_data_reader_component::get_column_count,
            &c_pgcr_campaign_list_data_reader_component::get_column_stat>,
        0,
    },
};

s_cui_component_description const c_cui_class_component_description<c_pgcr_campaign_list_data_reader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_mixed_grid_list_data_base>::get()),
    k_pgcr_campaign_list_data_reader_component_type_name,
    k_pgcr_campaign_list_data_reader_component_category,
    &cui_component_create<c_pgcr_campaign_list_data_reader_component>,
    &cui_component_clone<c_pgcr_campaign_list_data_reader_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_pgcr_campaign_list_data_reader_component>::g_instance(
    g_pgcr_campaign_list_data_reader_component_properties,
    NUMBEROF(g_pgcr_campaign_list_data_reader_component_properties));

/* ---------- public code */

c_pgcr_campaign_list_data_reader_component::c_pgcr_campaign_list_data_reader_component(void) :
    c_mixed_grid_list_data_base(
        c_cui_class_component_description<c_pgcr_campaign_list_data_reader_component>::get(),
        c_cui_class_property_table<c_pgcr_campaign_list_data_reader_component>::get_instance()),
    m_data_component(0),
    m_page_index(NONE),
    m_row_index(NONE)
{
}

c_pgcr_campaign_list_data_reader_component::c_pgcr_campaign_list_data_reader_component(
    c_pgcr_campaign_list_data_reader_component const & other) :
    c_mixed_grid_list_data_base(other),
    m_data_component(other.m_data_component),
    m_page_index(other.m_page_index),
    m_row_index(other.m_row_index)
{
}

long c_pgcr_campaign_list_data_reader_component::get_element_selectable(long element_index) const
{
    return get_player_index(element_index) != NONE;
}

long c_pgcr_campaign_list_data_reader_component::get_element_width_units(long element_index) const
{
    return get_medal_is_commendation(element_index) ? 2 : 1;
}

c_cui_component * c_pgcr_campaign_list_data_reader_component::get_data_component(void) const
{
    return m_data_component;
}

void c_pgcr_campaign_list_data_reader_component::set_data_component(c_cui_component * component)
{
    m_data_component = cui_dynamic_cast<c_pgcr_campaign_data_component *>(component);
}

long c_pgcr_campaign_list_data_reader_component::get_page_index(void) const
{
    return m_page_index;
}

void c_pgcr_campaign_list_data_reader_component::set_page_index(long page_index)
{
    m_page_index = page_index;
}

long c_pgcr_campaign_list_data_reader_component::get_display_page_index(void) const
{
    return m_page_index + 1;
}

long c_pgcr_campaign_list_data_reader_component::get_row_index(void) const
{
    return m_row_index;
}

void c_pgcr_campaign_list_data_reader_component::set_row_index(long row_index)
{
    m_row_index = row_index;
}

long c_pgcr_campaign_list_data_reader_component::get_game_score(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->score : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_game_par_score(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->par_score : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_game_map_id(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->map_id : NONE;
}

wchar_t const * c_pgcr_campaign_list_data_reader_component::get_game_map_variant_name(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->map_variant_name : 0;
}

wchar_t const * c_pgcr_campaign_list_data_reader_component::get_game_game_variant_name(void) const
{
    wchar_t const * variant_name = 0;
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    if (game_results != 0)
    {
        variant_name = reinterpret_cast<c_game_variant const *>(game_results->game_variant_data)->get_active_variant()->get_name();
    }
    return variant_name;
}

wchar_t const * c_pgcr_campaign_list_data_reader_component::get_game_game_variant_description(void) const
{
    wchar_t const * variant_description = 0;
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    if (game_results != 0)
    {
        variant_description = reinterpret_cast<c_game_variant const *>(game_results->game_variant_data)->get_active_variant()->get_description();
    }
    return variant_description;
}

long c_pgcr_campaign_list_data_reader_component::get_game_time(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->time : 0;
}

c_enum<e_campaign_difficulty_level, char, -1, 4> c_pgcr_campaign_list_data_reader_component::get_game_difficulty(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->difficulty : static_cast<e_campaign_difficulty_level>(NONE);
}

bool c_pgcr_campaign_list_data_reader_component::get_game_is_team_game(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->is_team_game : false;
}

long c_pgcr_campaign_list_data_reader_component::get_game_round(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->round : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_game_set(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->set : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_game_wave(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->wave : 0;
}

float c_pgcr_campaign_list_data_reader_component::get_game_difficulty_multiplier(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->difficulty_multiplier : 1.0f;
}

float c_pgcr_campaign_list_data_reader_component::get_game_time_multiplier(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->time_multiplier : 1.0f;
}

float c_pgcr_campaign_list_data_reader_component::get_game_skull_multiplier(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->skull_multiplier : 1.0f;
}

long c_pgcr_campaign_list_data_reader_component::get_skull_count(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->skull_count : 0;
}

c_enum<e_game_skulls, char, -1, 17> c_pgcr_campaign_list_data_reader_component::get_skull_type(long skull_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->skulls[skull_index].skull : static_cast<e_game_skulls>(NONE);
}

float c_pgcr_campaign_list_data_reader_component::get_skull_multiplier(long skull_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    return details ? details->skulls[skull_index].multiplier : 0.0f;
}

long c_pgcr_campaign_list_data_reader_component::get_row_count(void) const
{
    long result;
    if (m_data_component != 0 && get_mode() == _cui_component_mode_running)
    {
        result = m_data_component->get_row_count();
    }
    else
    {
        result = 0;
    }
    return result;
}

c_enum<c_pgcr_campaign_data_component::e_pgcr_row_type, unsigned char, c_pgcr_campaign_data_component::_pgcr_row_type_team, c_pgcr_campaign_data_component::k_pgcr_row_type_count> c_pgcr_campaign_list_data_reader_component::get_row_type(void) const
{
    c_pgcr_campaign_data_component::e_pgcr_row_type row_type;
    if (get_row_is_team())
    {
        row_type = c_pgcr_campaign_data_component::_pgcr_row_type_team;
    }
    else
    {
        row_type = get_row_is_empty()
            ? c_pgcr_campaign_data_component::_pgcr_row_type_empty
            : c_pgcr_campaign_data_component::_pgcr_row_type_player;
    }
    return row_type;
}

bool c_pgcr_campaign_list_data_reader_component::get_row_is_team(void) const
{
    return get_player_index() == NONE;
}

bool c_pgcr_campaign_list_data_reader_component::get_row_is_player(void) const
{
    return get_player_index() != NONE && get_row_has_stats();
}

bool c_pgcr_campaign_list_data_reader_component::get_row_is_empty(void) const
{
    return get_player_index() != NONE && !get_row_has_stats();
}

bool c_pgcr_campaign_list_data_reader_component::get_row_has_stats(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_page const * current_page = get_page_data();
    long player_index = get_player_index();
    return (current_page != 0 && player_index != NONE) ? current_page->has_stat[player_index] : false;
}

long c_pgcr_campaign_list_data_reader_component::get_team_count(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_data const * data = get_pgcr_data();
    return data ? data->team_count : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_team_index(void) const
{
    return get_team_index(m_row_index);
}

long c_pgcr_campaign_list_data_reader_component::get_team_index(long row_index) const
{
    long result;
    if (m_data_component != 0 && get_mode() == _cui_component_mode_running)
    {
        result = m_data_component->get_team_index(row_index);
    }
    else
    {
        result = NONE;
    }
    return result;
}

wchar_t const * c_pgcr_campaign_list_data_reader_component::get_team_name(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_team const * team = get_team_data();
    return team ? team->name.get_string() : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_team_score(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_team const * team = get_team_data();
    return team ? team->score : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_team_deaths(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_team const * team = get_team_data();
    return team ? team->deaths : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_player_count(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_data const * data = get_pgcr_data();
    return data ? data->player_count : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_player_index(void) const
{
    return get_player_index(m_row_index);
}

long c_pgcr_campaign_list_data_reader_component::get_player_index(long row_index) const
{
    long result;
    if (m_data_component != 0 && get_mode() == _cui_component_mode_running)
    {
        result = m_data_component->get_player_index(row_index);
    }
    else
    {
        result = NONE;
    }
    return result;
}

s_player_configuration const * c_pgcr_campaign_list_data_reader_component::get_player_configuration(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->configuration_ptr : 0;
}

c_enum<e_ringspeak_bitmap_frame, char, -1, 11> c_pgcr_campaign_list_data_reader_component::get_player_ringspeak_bitmap_frame(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->ringspeak_frame : _ringspeak_bitmap_frame_none;
}

long c_pgcr_campaign_list_data_reader_component::get_player_background_bitmap_frame(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->background_bitmap_frame : NONE;
}

s_player_identifier c_pgcr_campaign_list_data_reader_component::get_player_identifier(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->identifier : s_player_identifier();
}

bool c_pgcr_campaign_list_data_reader_component::get_player_left_game(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->left_game : false;
}

long c_pgcr_campaign_list_data_reader_component::get_player_score(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->score : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_player_kills(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->kills : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_player_deaths(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->deaths : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_player_kill_death_spread(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->kill_death_spread : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_player_spree(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->spree : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_player_headshots(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->headshots : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_player_points_gained(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->points_gained : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_player_points_lost(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->points_lost : 0;
}

void c_pgcr_campaign_list_data_reader_component::get_player_base_text_tint_color(argb_color * out_tint_color) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    assert_tag_debug_untracked_jul_11_2011(1210, out_tint_color);
    *out_tint_color = player ? player->base_text_tint_color : k_default_tint_color;
}

void c_pgcr_campaign_list_data_reader_component::get_player_base_bitmap_tint_color(argb_color * out_tint_color) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    assert_tag_debug_untracked_jul_11_2011(1219, out_tint_color);
    *out_tint_color = player ? player->base_bitmap_tint_color : k_default_tint_color;
}

void c_pgcr_campaign_list_data_reader_component::get_player_team_text_tint_color(argb_color * out_tint_color) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    assert_tag_debug_untracked_jul_11_2011(1228, out_tint_color);
    *out_tint_color = player ? player->team_text_tint_color : k_default_tint_color;
}

void c_pgcr_campaign_list_data_reader_component::get_player_team_bitmap_tint_color(argb_color * out_tint_color) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    assert_tag_debug_untracked_jul_11_2011(1237, out_tint_color);
    *out_tint_color = player ? player->team_bitmap_tint_color : k_default_tint_color;
}

void c_pgcr_campaign_list_data_reader_component::get_player_text_tint_color(argb_color * out_tint_color) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    if (details != 0 && details->is_team_game)
    {
        get_player_team_text_tint_color(out_tint_color);
    }
    else
    {
        get_player_base_text_tint_color(out_tint_color);
    }
}

void c_pgcr_campaign_list_data_reader_component::get_player_bitmap_tint_color(argb_color * out_tint_color) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * details = get_game_details_data();
    if (details != 0 && details->is_team_game)
    {
        get_player_team_bitmap_tint_color(out_tint_color);
    }
    else
    {
        get_player_base_bitmap_tint_color(out_tint_color);
    }
}

void c_pgcr_campaign_list_data_reader_component::get_player_primary_model_tint_color(argb_color * out_tint_color) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    assert_tag_debug_untracked_jul_11_2011(1278, out_tint_color);
    *out_tint_color = player ? real_rgb_to_real_argb(player->model_tint_colors[0]) : k_default_tint_color;
}

void c_pgcr_campaign_list_data_reader_component::get_player_secondary_model_tint_color(argb_color * out_tint_color) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    assert_tag_debug_untracked_jul_11_2011(1287, out_tint_color);
    *out_tint_color = player ? real_rgb_to_real_argb(player->model_tint_colors[1]) : k_default_tint_color;
}

void c_pgcr_campaign_list_data_reader_component::get_player_tertiary_model_tint_color(argb_color * out_tint_color) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    assert_tag_debug_untracked_jul_11_2011(1296, out_tint_color);
    *out_tint_color = player ? real_rgb_to_real_argb(player->model_tint_colors[2]) : k_default_tint_color;
}

void c_pgcr_campaign_list_data_reader_component::get_player_quaternary_model_tint_color(argb_color * out_tint_color) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    assert_tag_debug_untracked_jul_11_2011(1305, out_tint_color);
    *out_tint_color = player ? real_rgb_to_real_argb(player->model_tint_colors[3]) : k_default_tint_color;
}

c_cui_string_id c_pgcr_campaign_list_data_reader_component::get_best_kill_name(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->best_kill_name : NONE;
}

long c_pgcr_campaign_list_data_reader_component::get_best_kill_sprite_index(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->best_kill_sprite_index : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_best_kill_points(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->best_kill_points : 0;
}

c_cui_string_id c_pgcr_campaign_list_data_reader_component::get_best_weapon_name(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->best_weapon_name : NONE;
}

long c_pgcr_campaign_list_data_reader_component::get_best_weapon_sprite_index(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->best_weapon_sprite_index : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_best_weapon_kills(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->best_weapon_kills : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_medal_count(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->medal_count : 0;
}

c_enum<c_pgcr_campaign_data_component::e_pgcr_award_type, unsigned char, c_pgcr_campaign_data_component::_pgcr_award_type_commendation, c_pgcr_campaign_data_component::k_pgcr_award_type_count> c_pgcr_campaign_list_data_reader_component::get_medal_type(long medal_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->medals[medal_index].type : c_pgcr_campaign_data_component::_pgcr_award_type_medal;
}

bool c_pgcr_campaign_list_data_reader_component::get_medal_is_commendation(long medal_index) const
{
    return get_medal_type(medal_index) == c_pgcr_campaign_data_component::_pgcr_award_type_commendation;
}

bool c_pgcr_campaign_list_data_reader_component::get_medal_is_medal(long medal_index) const
{
    return get_medal_type(medal_index) == c_pgcr_campaign_data_component::_pgcr_award_type_medal;
}

c_cui_string_id c_pgcr_campaign_list_data_reader_component::get_medal_name(long medal_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->medals[medal_index].name : NONE;
}

c_cui_string_id c_pgcr_campaign_list_data_reader_component::get_medal_description(long medal_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->medals[medal_index].description : NONE;
}

long c_pgcr_campaign_list_data_reader_component::get_medal_awarded_count(long medal_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->medals[medal_index].awarded_count : 0;
}

c_enum<e_commendation_progression_level, char, -1, 7> c_pgcr_campaign_list_data_reader_component::get_medal_commendation_level(long medal_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->medals[medal_index].commendation_level : k_commendation_progression_level_none;
}

short c_pgcr_campaign_list_data_reader_component::get_medal_commendation_medal_sprite_index(long medal_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->medals[medal_index].commendation_medal_sprite_index : 0;
}

short c_pgcr_campaign_list_data_reader_component::get_medal_commendation_game_type_sprite_index(long medal_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * player = get_player_data();
    return player ? player->medals[medal_index].commendation_game_type_sprite_index : 0;
}

long c_pgcr_campaign_list_data_reader_component::get_page_count(void) const
{
    long result;
    if (m_data_component != 0 && get_mode() == _cui_component_mode_running)
    {
        result = m_data_component->get_page_count();
    }
    else
    {
        result = 0;
    }
    return result;
}

c_cui_string_id c_pgcr_campaign_list_data_reader_component::get_page_name(long page_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_page const * page = get_page_data();
    return page ? page->name : NONE;
}

long c_pgcr_campaign_list_data_reader_component::get_column_count(void) const
{
    long result;
    if (m_data_component != 0 && get_mode() == _cui_component_mode_running)
    {
        result = m_data_component->get_column_count(m_page_index);
    }
    else
    {
        result = 0;
    }
    return result;
}

c_cui_string_id c_pgcr_campaign_list_data_reader_component::get_column_name(long column_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_column const * column = get_column_data(column_index);
    return column ? column->name : NONE;
}

long c_pgcr_campaign_list_data_reader_component::get_column_sprite_index(long column_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_column const * column = get_column_data(column_index);
    return column ? column->sprite_index : 0;
}

bool c_pgcr_campaign_list_data_reader_component::get_column_is_player_column(long column_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_column const * column = get_column_data(column_index);
    return column ? column->is_player_column : false;
}

long c_pgcr_campaign_list_data_reader_component::get_column_stat(long column_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_column const * column = get_column_data(column_index);
    long player = get_player_index();
    return (column != 0 && player != NONE) ? column->stats[player] : 0;
}

/* ---------- private code */

c_pgcr_campaign_data_component::s_pgcr_data const * c_pgcr_campaign_list_data_reader_component::get_pgcr_data(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_data const * result = 0;
    if (m_data_component != 0 && get_mode() == _cui_component_mode_running)
    {
        result = m_data_component->get_pgcr_data();
    }
    return result;
}

c_pgcr_campaign_data_component::s_pgcr_game_details const * c_pgcr_campaign_list_data_reader_component::get_game_details_data(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_game_details const * result = 0;
    if (m_data_component != 0 && get_mode() == _cui_component_mode_running)
    {
        result = m_data_component->get_game_details();
    }
    return result;
}

c_pgcr_campaign_data_component::s_pgcr_player const * c_pgcr_campaign_list_data_reader_component::get_player_data(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_player const * result = 0;
    if (m_data_component != 0 && get_mode() == _cui_component_mode_running)
    {
        result = m_data_component->get_player_row(m_row_index);
    }
    return result;
}

c_pgcr_campaign_data_component::s_pgcr_team const * c_pgcr_campaign_list_data_reader_component::get_team_data(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_team const * result = 0;
    if (m_data_component != 0 && get_mode() == _cui_component_mode_running)
    {
        result = m_data_component->get_team_row(m_row_index);
    }
    return result;
}

c_pgcr_campaign_data_component::s_pgcr_page const * c_pgcr_campaign_list_data_reader_component::get_page_data(void) const
{
    c_pgcr_campaign_data_component::s_pgcr_page const * result = 0;
    if (m_data_component != 0 && get_mode() == _cui_component_mode_running)
    {
        result = m_data_component->get_page(m_page_index);
    }
    return result;
}

c_pgcr_campaign_data_component::s_pgcr_column const * c_pgcr_campaign_list_data_reader_component::get_column_data(long column_index) const
{
    c_pgcr_campaign_data_component::s_pgcr_column const * result = 0;
    if (m_data_component != 0 && get_mode() == _cui_component_mode_running)
    {
        result = m_data_component->get_column(m_page_index, column_index);
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

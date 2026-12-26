#pragma once
#ifndef __USER_INTERFACE_MULTIPLAYER_GAME_SETTINGS_GROUP_H__
#define __USER_INTERFACE_MULTIPLAYER_GAME_SETTINGS_GROUP_H__

/* ---------- headers */

#include "blamlib\game_variant_macro_hell.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    MULTIPLAYER_VARIANT_SETTINGS_INTERFACE_DEFINITION_TAG = 'goof',
    SANDBOX_OBJECT_PROPERTIES_DEFINITION_TAG = 'jmrq',
    TEXT_VALUE_PAIR_DEFINITION_TAG = 'sily',
};

enum e_text_value_pair_flags
{
    _default_setting_bit = 0,
    k_number_of_text_value_pair_flags,
};

enum e_game_engine_category
{
    k_invalid_category = -1,

    _base_player_traits = 4,
    _base_player_traits_appearance = 9,
    _respawn_traits = 11,
    _respawn_traits_appearance = 16,
    _red_powerup_traits = 18,
    _red_powerup_traits_appearance = 23,
    _blue_powerup_traits = 25,
    _blue_powerup_traits_appearance = 30,
    _yellow_powerup_traits = 32,
    _yellow_powerup_traits_appearance = 37,

    _slayer_leader_traits = 40,
    _slayer_leader_traits_appearance = 45,
    _oddball_carrier_traits = 47,
    _assault_carrier_traits = 54,
    _ctf_carrier_traits = 61,
    _juggernaut_traits = 68,
    _king_hill_traits = 75,
    _zombie_traits = 82,
    _first_zombie_traits = 89,
    _safe_haven_traits = 96,
    _last_human_traits = 103,
    _territory_defender_traits = 117,
    _territory_attacker_traits = 124,
    _vip_team_traits = 131,
    _vip_influence_traits = 138,
    _vip_traits = 145,

    _sandbox_editor_traits = 152,
    _sandbox_editor_traits_appearance = 157,
    _megalo_custom_1_traits = 159,
    _megalo_custom_1_traits_appearance = 164,
    _megalo_custom_2_traits = 166,
    _megalo_custom_2_traits_appearance = 171,
    _megalo_custom_3_traits = 173,
    _megalo_custom_3_traits_appearance = 178,
    _megalo_custom_4_traits = 180,
    _megalo_custom_4_traits_appearance = 185,

    _player_template_traits = 234,
    _player_template_traits_appearance = 239,
    _player_alternate_template_traits = 240,
    _player_alternate_template_traits_appearance = 245,

    _survival_round_0_category_options = 254,
    _survival_round_1_category_options = 259,
    _survival_round_2_category_options = 264,
    _survival_bonus_wave_options = 275,

    _spartan_player_traits = 278,
    _spartan_player_traits_appearance = 283,
    _elite_player_traits = 285,
    _elite_player_traits_appearance = 290,
    _elite_respawn_traits = 292,
    _elite_respawn_traits_appearance = 297,
    _survival_ai_traits = 299,

    _red_skull_spartan_player_traits = 308,
    _red_skull_spartan_player_traits_appearance = 313,
    _red_skull_elite_player_traits = 315,
    _red_skull_elite_player_traits_appearance = 320,
    _red_skull_ai_traits = 322,
    _yellow_skull_spartan_player_traits = 324,
    _yellow_skull_spartan_player_traits_appearance = 329,
    _yellow_skull_elite_player_traits = 331,
    _yellow_skull_elite_player_traits_appearance = 336,
    _yellow_skull_ai_traits = 338,
    _blue_skull_spartan_player_traits = 340,
    _blue_skull_spartan_player_traits_appearance = 345,
    _blue_skull_elite_player_traits = 347,
    _blue_skull_elite_player_traits_appearance = 352,
    _blue_skull_ai_traits = 354,

    k_number_of_editable_game_engine_category_groups = 394,
};

enum e_text_value_pair_parameter_type;

/* ---------- definitions */

class c_game_variant;

struct s_text_value_pair
{
    c_flags<e_text_value_pair_flags, unsigned char, k_number_of_text_value_pair_flags, s_default_enum_string_resolver> flags;
    c_enum<e_text_value_pair_parameter_type, char, 0, 3, s_default_enum_string_resolver> type;
    unsigned char pad[2];
    long integer_value;
    long string_id_value;
    long text_label;
    long description_text;
};

struct s_text_value_pair_definition
{
    e_game_variant_parameter parameter;
    long name;
    long description;
    s_tag_block text_value_pair_block;
};

struct s_game_variant_category_block
{
    s_tag_reference subcategory_tag;             // 0x00, index @ 0x0C
    s_tag_reference player_trait_template_tag;   // 0x10, index @ 0x1C
    e_game_engine_category player_trait_category; // 0x20
    long category_name;                          // 0x24
    long category_description;                   // 0x28
    s_tag_reference value_pair_tag;              // 0x2C, index @ 0x38
};

struct s_variant_setting_edit_reference
{
    long name;                          // 0x00
    e_game_engine_category category;    // 0x04
    s_tag_block editing_options_block;  // 0x08 (count @ 0x08, address @ 0x0C)
};

struct s_multiplayer_variant_settings_interface_definition
{
    long name_unused;                       // 0x00
    s_tag_block game_engine_setting_blocks; // 0x04 (count @ 0x04, address @ 0x08)
};

/* ---------- prototypes */

extern s_text_value_pair_definition const * text_value_pair_definition_try_and_get(e_game_variant_parameter parameter);
extern s_variant_setting_edit_reference const * variant_setting_edit_reference_try_and_get_by_setting(e_game_engine_category setting);
extern s_variant_setting_edit_reference const * variant_setting_edit_reference_try_and_get_by_name(long name);
extern s_multiplayer_variant_settings_interface_definition const * multiplayer_variant_settings_interface_definition_try_and_get_master(void);
extern s_text_value_pair const * text_value_pair_try_and_get_by_index(s_text_value_pair_definition const * definition, short index);
extern s_text_value_pair const * text_value_pair_try_and_get_by_value(s_text_value_pair_definition const * definition, s_text_value_pair const * value);
extern s_text_value_pair const * text_value_pair_try_and_get_default(s_text_value_pair_definition const * definition);
extern bool set_variant_parameter_value_from_text_value_pair_value(c_game_variant * variant, e_game_variant_parameter parameter, s_text_value_pair const * value);
extern bool get_text_value_pair_value_from_variant_parameter_value(c_game_variant const * variant, e_game_variant_parameter parameter, s_text_value_pair_definition const * value_pair_definition, s_text_value_pair * out_value, short * out_value_tag_block_index);
extern e_game_engine_category get_player_trait_category_from_template_category(e_game_engine_category base_category, e_game_engine_category template_category);
extern e_game_variant_parameter get_player_trait_parameter_from_template_parameter(e_game_engine_category trait_category, e_game_variant_parameter template_parameter);
extern char const * get_game_variant_parameter_string(e_game_variant_parameter parameter);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_MULTIPLAYER_GAME_SETTINGS_GROUP_H__


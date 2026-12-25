#pragma once
#ifndef __PLAYER_COMMENDATION_DEFINITIONS_H__
#define __PLAYER_COMMENDATION_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_commendation_progression_level
{
    k_commendation_progression_level_none = -1,
    _commendation_progression_level_clear = 0,
    _commendation_progression_level_steel = 1,
    _commendation_progression_level_bronze = 2,
    _commendation_progression_level_silver = 3,
    _commendation_progression_level_gold = 4,
    _commendation_progression_level_onyx = 5,
    _commendation_progression_level_max = 6,
    k_commendation_progression_level_count = 7
};

enum e_commendation_reward_level_cap_override
{
    _commendation_reward_level_cap_override_default = 0,
    _commendation_reward_level_cap_override_clear = 1,
    k_commendation_reward_level_cap_override_count = 8
};

/* ---------- definitions */

struct s_commendation_definition
{
    static long const k_maximum_commendation_definitions = 500;

    long name; // 0x0
    long description_text; // 0x4
    long reward_value; // 0x8
    long post_cap_reward_value; // 0xC
    short progression_display_interval; // 0x10
    char sequence_index; // 0x12
    char override_reward_level_cap; // 0x13
    short progression_level_goals[k_commendation_progression_level_count - 1]; // 0x14, steel to max
    unsigned char m_pad_20[0x22 - 0x20];
    short progression_level_reward_values[k_commendation_progression_level_count]; // 0x22
    short medal_sprite_index; // 0x30
    short game_type_sprite_index; // 0x32
}; // 0x34

struct s_commendation_globals_definition
{
    s_tag_reference commendation_text; // 0x0
    c_enum_no_init<e_commendation_progression_level, char, k_commendation_progression_level_none, k_commendation_progression_level_count> reward_level_cap; // 0x10
    unsigned char m_pad_11[0x14 - 0x11];
    short callout_display_time; // 0x14, seconds
    short progression_display_time; // 0x16, seconds
    argb_color campaign_color; // 0x18
    argb_color firefight_color; // 0x28
    argb_color multiplayer_color; // 0x38
    argb_color level_colors[k_commendation_progression_level_count]; // 0x48
    s_tag_block commendations; // 0xB8, s_commendation_definition
}; // 0xC4

/* ---------- prototypes */

extern long commendation_globals_get_commendation_definition_index_by_name(s_commendation_globals_definition const * commendation_globals, long name);
extern s_commendation_definition const * commendation_globals_get_commendation_definition_by_name(s_commendation_globals_definition const * commendation_globals, long name);
extern s_commendation_definition const * commendation_globals_try_and_get_commendation_definition_by_name(s_commendation_globals_definition const * commendation_globals, long name);
extern e_commendation_progression_level commendation_definition_get_progress_level(s_commendation_definition const * commendation, long progress);
extern e_commendation_progression_level commendation_definition_get_next_progress_level(s_commendation_definition const * commendation, long progress);
extern long commendation_definition_get_progress_level_minimum(s_commendation_definition const * commendation, e_commendation_progression_level level);
extern unsigned long commendation_globals_generate_checksum(void);
extern s_commendation_globals_definition const * commendation_globals_try_and_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_COMMENDATION_DEFINITIONS_H__

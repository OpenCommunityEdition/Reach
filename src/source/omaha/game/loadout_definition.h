#pragma once
#ifndef __LOADOUT_DEFINITION_H__
#define __LOADOUT_DEFINITION_H__

/* ---------- headers */

#include "omaha\game\game_engine_loadout_traits.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

enum e_grenade_count_setting;

struct s_loadout_tag_definition
{
    long name; // 0x0
    long initial_primary_weapon; // 0x4
    long initial_secondary_weapon; // 0x8
    long initial_equipment; // 0xC
    c_enum<e_grenade_count_setting, unsigned char, 0, 15, s_default_enum_string_resolver> initial_grenade_count; // 0x10
    unsigned char m_pad_11[3];
};

struct s_loadout_tag_reference
{
    short loadout_index; // 0x0
    unsigned char padding0[2];
};

struct s_loadout_name_tag_definition
{
    long display_name; // 0x0
};

struct s_loadout_palette_tag_definition
{
    long name; // 0x0
    s_tag_block loadouts; // 0x4, s_loadout_tag_reference
};

struct s_loadout_globals_tag_definition
{
    s_tag_block loadouts; // 0x0, s_loadout_tag_definition
    s_tag_block loadout_palettes; // 0xC, s_loadout_palette_tag_definition
    s_tag_block loadout_names; // 0x18, s_loadout_name_tag_definition
};

/* ---------- prototypes */

extern s_loadout_globals_tag_definition const * try_and_get_loadout_globals(void);
extern long loadout_tag_get_loadout_name(long loadout_name_index);
extern long loadout_tag_find_loadout_name_absolute_index(long loadout_name);
extern bool loadout_is_enabled(e_loadout_palette_type loadout_palette_type, long loadout_index);

/* ---------- globals */

/* ---------- public code */


enum e_respawn_weapon_slot
{
    _respawn_weapon_slot_primary = 0,
    _respawn_weapon_slot_secondary,
    _respawn_weapon_slot_tertiary,
    k_respawn_weapon_slot_count
};

struct s_player_loadout_weapon
{
    long definition_index;
    long rounds_loaded;
    long rounds_total;
};

struct s_player_loadout_weapon_definition
{
    long absolute_index;
    long rounds_loaded;
    long rounds_total;
};

struct s_player_loadout
{
    void clear(void);

    unsigned char unknown_00[8];
    s_static_array<s_player_loadout_weapon, k_respawn_weapon_slot_count> weapons;
    long equipment_definition_index;
    long unknown_30;
    s_static_array<unsigned char, 2> grenades;
};

struct s_player_loadout_definition
{
    s_player_loadout_definition(void);
    void clear(void);

    long name;
    unsigned char unknown_04[8];
    s_static_array<s_player_loadout_weapon_definition, k_respawn_weapon_slot_count> weapons;
    long equipment_absolute_index;
    long unknown_34;
    c_enum<e_grenade_count_setting, unsigned char, 0, 15, s_default_enum_string_resolver> grenade_count;
};

extern long loadout_tag_get_loadout_count(void);
extern long loadout_tag_get_loadout_palette_count(void);
extern bool loadout_tag_resolve_loadout(long loadout_index, s_player_loadout * out_loadout);
extern bool loadout_resolve_definition(e_loadout_palette_type loadout_palette_type, long loadout_index, s_player_loadout_definition * out_loadout_definition);
extern long loadout_tag_get_loadout_definition_name(long loadout_index);
extern long loadout_tag_get_loadout_count_for_palette(long palette_index);
extern long loadout_tag_get_loadout_index_from_palette(long palette_index, long loadout_index);

#endif // __LOADOUT_DEFINITION_H__

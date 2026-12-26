#pragma once
#ifndef __GAME_ENGINE_LOADOUT_TRAITS_STRUCTURES_H__
#define __GAME_ENGINE_LOADOUT_TRAITS_STRUCTURES_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_grenade_count_setting
{
    _grenade_count_unchanged = 0,
    _grenade_count_map_default = 1,
    _grenade_count_none = 2,
    k_number_of_grenade_count_settings = 15,
};

enum
{
    k_loadout_palette_loadout_count = 5,
    k_game_engine_loadout_palette_count = 6,
    k_maximum_multiplayer_weapon_set_count = 64,
    k_maximum_multiplayer_equipment_set_count = 16,
    k_maximum_loadout_name_count = 128,
};

const char k_default_weapon_absolute_index = -1;
const char k_unchanged_weapon_absolute_index = -2;
const char k_random_weapon_absolute_index = -3;
const char k_map_default_weapon_absolute_index = -4;

const char k_default_equipment_absolute_index = -1;
const char k_unchanged_equipment_absolute_index = -2;
const char k_random_equipment_absolute_index = -3;
const char k_map_default_equipment_absolute_index = -4;

/* ---------- definitions */

struct s_game_engine_loadout_definition
{
    enum e_flags
    {
        k_flag_count = 2,
    };
};

class c_loadout_traits
{
public:
    enum e_flags
    {
        k_flag_count = 1,
    };

    void initialize(void);
    void set(c_loadout_traits const * other);
    void encode(c_bitstream * bitstream) const;
    void decode(c_bitstream * bitstream);
    void set_name_absolute_index(char index);
    void set_initial_primary_weapon_absolute_index(char index);
    void set_initial_secondary_weapon_absolute_index(char index);
    void set_initial_equipment_absolute_index(char index);
    void set_initial_grenade_count_setting(e_grenade_count_setting setting);

private:
    c_flags_no_init<e_flags, unsigned char, k_flag_count> m_flags;
    char m_name_absolute_index;
    char m_initial_primary_weapon_absolute_index;
    char m_initial_secondary_weapon_absolute_index;
    char m_initial_equipment_absolute_index;
    c_enum<e_grenade_count_setting, unsigned char, _grenade_count_unchanged, k_number_of_grenade_count_settings> m_initial_grenade_count_setting;
};

class c_loadout_palette_traits
{
public:
    void initialize(void);
    void set(c_loadout_palette_traits const * other);
    void encode(c_bitstream * bitstream) const;
    void decode(c_bitstream * bitstream);

private:
    s_static_array<c_loadout_traits, k_loadout_palette_loadout_count> m_loadouts;
};

class c_game_engine_loadout_traits
{
public:
    void initialize(void);
    void set(c_game_engine_loadout_traits const * other);
    void encode(c_bitstream * bitstream) const;
    void decode(c_bitstream * bitstream);

private:
    c_flags_no_init<s_game_engine_loadout_definition::e_flags, unsigned char, s_game_engine_loadout_definition::k_flag_count> m_flags;
    s_static_array<c_loadout_palette_traits, k_game_engine_loadout_palette_count> m_palettes;
};

/* ---------- prototypes */

bool multiplayer_weapon_index_is_valid(char index);
bool multiplayer_equipment_index_is_valid(char index);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_LOADOUT_TRAITS_STRUCTURES_H__

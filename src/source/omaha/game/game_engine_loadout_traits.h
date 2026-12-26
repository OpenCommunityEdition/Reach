#pragma once
#ifndef __GAME_ENGINE_LOADOUT_TRAITS_H__
#define __GAME_ENGINE_LOADOUT_TRAITS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_loadout_palette_type
{
    _loadout_palette_type_none = -1,
    _loadout_palette_type_spartan_tier_1 = 0,
    _loadout_palette_type_elite_tier_1,
    _loadout_palette_type_spartan_tier_2,
    _loadout_palette_type_elite_tier_2,
    _loadout_palette_type_spartan_tier_3,
    _loadout_palette_type_elite_tier_3,
    k_loadout_palette_type_count
};

enum
{
    k_maximum_loadouts_per_palette = 5,
    k_maximum_game_engine_loadout_palettes = k_loadout_palette_type_count,
};

/* ---------- definitions */

class c_bitstream;
enum e_grenade_count_setting;
struct s_loadout_palette_tag_definition;
struct s_loadout_tag_definition;

struct s_loadout_palette_entry_definition
{
    long palette_name;
};

struct s_game_engine_loadout_definition
{
    enum e_flags
    {
        _spartan_loadouts_enabled_bit = 0,
        _elite_loadouts_enabled_bit,
        k_number_of_flags
    };

    c_flags_no_init<e_flags, unsigned char, k_number_of_flags, s_default_enum_string_resolver> flags;
    s_tag_block loadout_palettes; // s_loadout_palette_entry_definition
};

class c_loadout_traits
{
public:
    enum e_flags
    {
        _enabled_bit = 0,
        k_number_of_flags
    };

    void initialize(void);
    void set(s_loadout_tag_definition const * definition);
    void set(c_loadout_traits const * traits);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    bool get_enabled(void) const
    {
        return m_flags.test(_enabled_bit);
    }

    void set_enabled(bool enabled)
    {
        m_flags.set(_enabled_bit, enabled);
    }

    long get_name(void) const;
    char get_name_absolute_index(void) const;
    void set_name(long name);
    void set_name_absolute_index(char name_absolute_index);
    long get_initial_primary_weapon(void) const;

    char get_initial_primary_weapon_absolute_index(void) const
    {
        return m_initial_primary_weapon_absolute_index;
    }

    void set_initial_primary_weapon(long weapon);
    void set_initial_primary_weapon_absolute_index(char weapon_absolute_index);
    long get_initial_secondary_weapon(void) const;

    char get_initial_secondary_weapon_absolute_index(void) const
    {
        return m_initial_secondary_weapon_absolute_index;
    }

    void set_initial_secondary_weapon(long weapon);
    void set_initial_secondary_weapon_absolute_index(char weapon_absolute_index);
    long get_initial_equipment(void) const;

    char get_initial_equipment_absolute_index(void) const
    {
        return m_initial_equipment_absolute_index;
    }

    void set_initial_equipment(long equipment);
    void set_initial_equipment_absolute_index(char equipment_absolute_index);

    e_grenade_count_setting get_initial_grenade_count_setting(void) const
    {
        return m_initial_grenade_count_setting;
    }

    void set_initial_grenade_count_setting(e_grenade_count_setting setting);

private:
    c_flags_no_init<e_flags, unsigned char, k_number_of_flags, s_default_enum_string_resolver> m_flags; // 0x0
    char m_name_absolute_index; // 0x1
    char m_initial_primary_weapon_absolute_index; // 0x2
    char m_initial_secondary_weapon_absolute_index; // 0x3
    char m_initial_equipment_absolute_index; // 0x4
    c_enum<e_grenade_count_setting, unsigned char, 0, 15, s_default_enum_string_resolver> m_initial_grenade_count_setting; // 0x5
};

class c_loadout_palette_traits
{
public:
    void initialize(void);
    void set(s_loadout_palette_tag_definition const * loadout_palette_definition);
    void set(c_loadout_palette_traits const * traits);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    c_loadout_traits const * get_loadout(long loadout_index) const
    {
        return &m_loadouts[loadout_index];
    }

    c_loadout_traits * get_loadout_writeable(long loadout_index)
    {
        return &m_loadouts[loadout_index];
    }

private:
    s_static_array<c_loadout_traits, k_maximum_loadouts_per_palette> m_loadouts;
};

class c_game_engine_loadout_traits
{
public:
    void initialize(void);
    void set(s_game_engine_loadout_definition const * loadout_traits_definition);
    void set(c_game_engine_loadout_traits const * traits);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    bool get_spartan_loadouts_enabled(void) const
    {
        return m_flags.test(s_game_engine_loadout_definition::_spartan_loadouts_enabled_bit);
    }

    void set_spartan_loadouts_enabled(bool enabled)
    {
        m_flags.set(s_game_engine_loadout_definition::_spartan_loadouts_enabled_bit, enabled);
    }

    bool get_elite_loadouts_enabled(void) const
    {
        return m_flags.test(s_game_engine_loadout_definition::_elite_loadouts_enabled_bit);
    }

    void set_elite_loadouts_enabled(bool enabled)
    {
        m_flags.set(s_game_engine_loadout_definition::_elite_loadouts_enabled_bit, enabled);
    }

    c_loadout_palette_traits const * get_loadout_palette(e_loadout_palette_type palette_type) const
    {
        return &m_loadout_palettes[palette_type];
    }

    c_loadout_palette_traits * get_loadout_palette_writeable(e_loadout_palette_type palette_type)
    {
        return &m_loadout_palettes[palette_type];
    }

private:
    c_flags_no_init<s_game_engine_loadout_definition::e_flags, unsigned char, s_game_engine_loadout_definition::k_number_of_flags, s_default_enum_string_resolver> m_flags; // 0x0
    s_static_array<c_loadout_palette_traits, k_maximum_game_engine_loadout_palettes> m_loadout_palettes; // 0x1
};

/* ---------- prototypes */

extern s_loadout_palette_tag_definition const * loadout_palette_get_by_name(long name);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_LOADOUT_TRAITS_H__

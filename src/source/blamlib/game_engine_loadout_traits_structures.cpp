/* ---------- headers */

#include "blamlib\game_engine_loadout_traits_structures.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_loadout_traits::initialize(void)
{
    m_flags.clear();
    m_name_absolute_index = -1;
    m_initial_primary_weapon_absolute_index = k_random_weapon_absolute_index;
    m_initial_secondary_weapon_absolute_index = k_random_weapon_absolute_index;
    m_initial_equipment_absolute_index = k_random_equipment_absolute_index;
    m_initial_grenade_count_setting = _grenade_count_unchanged;
}

void c_loadout_traits::set(c_loadout_traits const * other)
{
    m_flags = other->m_flags;
    m_name_absolute_index = other->m_name_absolute_index;
    m_initial_primary_weapon_absolute_index = other->m_initial_primary_weapon_absolute_index;
    m_initial_secondary_weapon_absolute_index = other->m_initial_secondary_weapon_absolute_index;
    m_initial_equipment_absolute_index = other->m_initial_equipment_absolute_index;
    m_initial_grenade_count_setting = other->m_initial_grenade_count_setting;
}

void c_loadout_traits::encode(c_bitstream * bitstream) const
{
    bitstream->write_flags("flags", m_flags);
    bitstream->write_index<k_maximum_loadout_name_count>("name", m_name_absolute_index);
    bitstream->write_signed_integer("initial-primary-weapon", m_initial_primary_weapon_absolute_index, 8);
    bitstream->write_signed_integer("initial-secondary-weapon", m_initial_secondary_weapon_absolute_index, 8);
    bitstream->write_signed_integer("initial-equipment", m_initial_equipment_absolute_index, 8);
    bitstream->write_enum("initial-grenade-count", m_initial_grenade_count_setting);
}

void c_loadout_traits::decode(c_bitstream * bitstream)
{
    bitstream->read_flags("flags", &m_flags);
    m_name_absolute_index = static_cast<char>(bitstream->read_index<k_maximum_loadout_name_count>("name"));
    m_initial_primary_weapon_absolute_index = static_cast<char>(bitstream->read_signed_integer("initial-primary-weapon", 8));
    m_initial_secondary_weapon_absolute_index = static_cast<char>(bitstream->read_signed_integer("initial-secondary-weapon", 8));
    m_initial_equipment_absolute_index = static_cast<char>(bitstream->read_signed_integer("initial-equipment", 8));
    bitstream->read_enum("initial-grenade-count", &m_initial_grenade_count_setting);
}

void c_loadout_traits::set_name_absolute_index(char index)
{
    m_name_absolute_index = index;
}

void c_loadout_traits::set_initial_primary_weapon_absolute_index(char index)
{
    bool valid = multiplayer_weapon_index_is_valid(index);
    if (valid)
    {
        m_initial_primary_weapon_absolute_index = index;
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid initial primary weapon '%d'", index);
    }
}

bool multiplayer_weapon_index_is_valid(char index)
{
    return index == k_default_weapon_absolute_index
        || index == k_unchanged_weapon_absolute_index
        || index == k_random_weapon_absolute_index
        || index == k_map_default_weapon_absolute_index
        || (index >= 0 && index < k_maximum_multiplayer_weapon_set_count);
}

void c_loadout_traits::set_initial_secondary_weapon_absolute_index(char index)
{
    bool valid = multiplayer_weapon_index_is_valid(index);
    if (valid)
    {
        m_initial_secondary_weapon_absolute_index = index;
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid initial secondary weapon '%d'", index);
    }
}

void c_loadout_traits::set_initial_equipment_absolute_index(char index)
{
    if (multiplayer_equipment_index_is_valid(index))
    {
        m_initial_equipment_absolute_index = index;
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid initial equipment %d", index);
    }
}

bool multiplayer_equipment_index_is_valid(char index)
{
    return index == k_default_equipment_absolute_index
        || index == k_unchanged_equipment_absolute_index
        || index == k_random_equipment_absolute_index
        || index == k_map_default_equipment_absolute_index
        || (index >= 0 && index < k_maximum_multiplayer_equipment_set_count);
}

void c_loadout_traits::set_initial_grenade_count_setting(e_grenade_count_setting setting)
{
    if (setting >= _grenade_count_unchanged && setting < k_number_of_grenade_count_settings)
    {
        m_initial_grenade_count_setting = setting;
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid initial grenade count '%d'", setting);
        m_initial_grenade_count_setting = _grenade_count_unchanged;
    }
}

void c_loadout_palette_traits::initialize(void)
{
    for (long index = 0; index < NUMBEROF(m_loadouts.m_elements); index++)
    {
        m_loadouts[index].initialize();
    }
}

void c_loadout_palette_traits::set(c_loadout_palette_traits const * other)
{
    for (long index = 0; index < NUMBEROF(m_loadouts.m_elements); index++)
    {
        m_loadouts[index].set(&other->m_loadouts[index]);
    }
}

void c_loadout_palette_traits::encode(c_bitstream * bitstream) const
{
    for (long index = 0; index < NUMBEROF(m_loadouts.m_elements); index++)
    {
        m_loadouts[index].encode(bitstream);
    }
}

void c_loadout_palette_traits::decode(c_bitstream * bitstream)
{
    for (long index = 0; index < NUMBEROF(m_loadouts.m_elements); index++)
    {
        m_loadouts[index].decode(bitstream);
    }
}

void c_game_engine_loadout_traits::initialize(void)
{
    m_flags.clear();
    for (long index = 0; index < NUMBEROF(m_palettes.m_elements); index++)
    {
        m_palettes[index].initialize();
    }
}

void c_game_engine_loadout_traits::set(c_game_engine_loadout_traits const * other)
{
    m_flags = other->m_flags;
    for (long index = 0; index < NUMBEROF(m_palettes.m_elements); index++)
    {
        m_palettes[index].set(&other->m_palettes[index]);
    }
}

void c_game_engine_loadout_traits::encode(c_bitstream * bitstream) const
{
    bitstream->write_flags("flags", m_flags);
    for (long index = 0; index < NUMBEROF(m_palettes.m_elements); index++)
    {
        m_palettes[index].encode(bitstream);
    }
}

void c_game_engine_loadout_traits::decode(c_bitstream * bitstream)
{
    bitstream->read_flags("flags", &m_flags);
    for (long index = 0; index < NUMBEROF(m_palettes.m_elements); index++)
    {
        m_palettes[index].decode(bitstream);
    }
}

/* ---------- private code */

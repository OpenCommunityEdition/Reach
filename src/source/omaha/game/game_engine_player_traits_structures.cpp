/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_player_traits_structures.cpp"

#include "omaha\game\game_engine_player_traits_structures.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_util.h"
#include "omaha\memory\bitstream.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_player_trait_shield_vitality::clear(void)
{
    m_damage_resistance.set_value_direct(_damage_resistance_unchanged);
    m_body_recharge_rate.set_value_direct(_shield_recharge_rate_unchanged);
    m_shield_recharge_rate.set_value_direct(_shield_recharge_rate_unchanged);
    m_overshield_recharge_rate.set_value_direct(_shield_recharge_rate_unchanged);
    m_vampirism.set_value_direct(_vampirism_unchanged);
    m_headshot_immunity_setting = _boolean_trait_unchanged;
    m_body_multiplier.set_value_direct(_shield_multiplier_unchanged);
    m_shield_multiplier.set_value_direct(_shield_multiplier_unchanged);
    m_assassination_immunity_setting = _boolean_trait_unchanged;
    m_deathless_setting = _boolean_trait_unchanged;
    memset(m_pad, 0, sizeof(m_pad));
}

void c_player_trait_shield_vitality::set_defaults(void)
{
    m_damage_resistance.initialize();
    m_body_recharge_rate.initialize();
    m_shield_recharge_rate.initialize();
    m_overshield_recharge_rate.initialize();
    m_vampirism.initialize();
    m_headshot_immunity_setting = _boolean_trait_off;
    m_body_multiplier.initialize();
    m_shield_multiplier.initialize();
    m_assassination_immunity_setting = _boolean_trait_off;
    m_deathless_setting = _boolean_trait_off;
    memset(m_pad, 0, sizeof(m_pad));
}

void c_player_trait_shield_vitality::set(c_player_trait_shield_vitality const * traits, bool force)
{
    assert_tag_debug_untracked_jul_11_2011(192, traits!=NULL);
    set(static_cast<s_player_trait_shield_vitality const *>(traits), force);
}

void c_player_trait_shield_vitality::set(s_player_trait_shield_vitality const * traits, bool force)
{
    assert_tag_debug_untracked_jul_11_2011(201, traits!=NULL);
    set_damage_resistance_percentage_setting(traits->m_damage_resistance.get_value_direct(), force);
    set_body_recharge_rate_percentage_setting(traits->m_body_recharge_rate.get_value_direct(), force);
    set_shield_recharge_rate_percentage_setting(traits->m_shield_recharge_rate.get_value_direct(), force);
    set_overshield_recharge_rate_percentage_setting(traits->m_overshield_recharge_rate.get_value_direct(), force);
    set_vampirism_percentage_setting(traits->m_vampirism.get_value_direct(), force);
    set_body_multiplier_setting(traits->m_body_multiplier.get_value_direct(), force);
    set_shield_multiplier_setting(traits->m_shield_multiplier.get_value_direct(), force);
    set_headshot_immunity_setting(traits->m_headshot_immunity_setting, force);
    set_assassination_immunity_setting(traits->m_assassination_immunity_setting, force);
    set_deathless_setting(traits->m_deathless_setting, force);
    memset(m_pad, 0, sizeof(m_pad));
}

void c_player_trait_shield_vitality::encode(c_bitstream * packet) const
{
    assert_tag_debug_untracked_jul_11_2011(220, packet!=NULL);
    s_encoding_visitor visitor(packet);
    player_trait_shield_vitality_accept_visitor(this, &visitor);
}

void c_player_trait_shield_vitality::decode(c_bitstream * packet)
{
    assert_tag_debug_untracked_jul_11_2011(230, packet!=NULL);
    s_decoding_visitor visitor(packet);
    player_trait_shield_vitality_accept_visitor(this, &visitor);
    memset(m_pad, 0, sizeof(m_pad));
}

float c_player_trait_shield_vitality::get_damage_resistance_percentage(void) const
{
    return get_nullable_enumerated_real(&m_damage_resistance, _damage_resistance_unchanged);
}

void c_player_trait_shield_vitality::set_damage_resistance_percentage_setting(e_damage_resistance_percentage_setting setting, bool force)
{
    set_nullable_real_option(&m_damage_resistance, setting, force, _damage_resistance_unchanged);
}

void c_player_trait_shield_vitality::set_damage_resistance_percentage(float value, bool force)
{
    m_damage_resistance.set_value(value);
}

float c_player_trait_shield_vitality::get_body_recharge_rate_percentage(void) const
{
    return get_nullable_enumerated_real(&m_body_recharge_rate, _shield_recharge_rate_unchanged);
}

void c_player_trait_shield_vitality::set_body_recharge_rate_percentage_setting(e_shield_recharge_rate_percentage_setting setting, bool force)
{
    set_nullable_real_option(&m_body_recharge_rate, setting, force, _shield_recharge_rate_unchanged);
}

void c_player_trait_shield_vitality::set_body_recharge_rate_percentage(float value, bool force)
{
    m_body_recharge_rate.set_value(value);
}

float c_player_trait_shield_vitality::get_shield_recharge_rate_percentage(void) const
{
    return get_nullable_enumerated_real(&m_shield_recharge_rate, _shield_recharge_rate_unchanged);
}

void c_player_trait_shield_vitality::set_shield_recharge_rate_percentage_setting(e_shield_recharge_rate_percentage_setting setting, bool force)
{
    set_nullable_real_option(&m_shield_recharge_rate, setting, force, _shield_recharge_rate_unchanged);
}

void c_player_trait_shield_vitality::set_shield_recharge_rate_percentage(float value, bool force)
{
    m_shield_recharge_rate.set_value(value);
}

float c_player_trait_shield_vitality::get_overshield_recharge_rate_percentage(void) const
{
    return get_nullable_enumerated_real(&m_overshield_recharge_rate, _shield_recharge_rate_unchanged);
}

void c_player_trait_shield_vitality::set_overshield_recharge_rate_percentage_setting(e_shield_recharge_rate_percentage_setting setting, bool force)
{
    set_nullable_real_option(&m_overshield_recharge_rate, setting, force, _shield_recharge_rate_unchanged);
}

void c_player_trait_shield_vitality::set_overshield_recharge_rate_percentage(float value, bool force)
{
    m_overshield_recharge_rate.set_value(value);
}

float c_player_trait_shield_vitality::get_vampirism_percentage(void) const
{
    return get_nullable_enumerated_real(&m_vampirism, _vampirism_unchanged);
}

void c_player_trait_shield_vitality::set_vampirism_percentage_setting(e_vampirism_percentage_setting setting, bool force)
{
    set_nullable_real_option(&m_vampirism, setting, force, _vampirism_unchanged);
}

void c_player_trait_shield_vitality::set_vampirism_percentage(float value, bool force)
{
    m_vampirism.set_value(value);
}

bool c_player_trait_shield_vitality::get_headshot_immunity(void) const
{
    bool result = false;
    e_boolean_trait setting = get_headshot_immunity_setting();
    if (setting == _boolean_trait_unchanged)
    {
        setting = _boolean_trait_off;
    }
    switch (setting)
    {
    case _boolean_trait_on:
        result = true;
        break;
    case _boolean_trait_off:
        result = false;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(356, "unreachable");
    }
    return result;
}

void c_player_trait_shield_vitality::set_headshot_immunity_setting(e_boolean_trait setting, bool force)
{
    if (setting >= _boolean_trait_unchanged && setting < k_boolean_trait_count)
    {
        if (setting != _boolean_trait_unchanged || force)
        {
            m_headshot_immunity_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:shield_vitality: invalid headshot immunity value '%ld'!", setting);
        if (force)
        {
            m_headshot_immunity_setting = _boolean_trait_unchanged;
        }
    }
}

void c_player_trait_shield_vitality::set_headshot_immunity(bool value, bool force)
{
    e_boolean_trait setting = value == true ? _boolean_trait_on : _boolean_trait_off;
    set_headshot_immunity_setting(setting, force);
}

bool c_player_trait_shield_vitality::get_assassination_immunity(void) const
{
    bool result;
    switch (get_assassination_immunity_setting())
    {
    case _boolean_trait_on:
        result = true;
        break;
    case _boolean_trait_off:
        result = false;
        break;
    default:
        result = false;
        break;
    }
    return result;
}

void c_player_trait_shield_vitality::set_assassination_immunity_setting(e_boolean_trait setting, bool force)
{
    if (setting >= _boolean_trait_unchanged && setting < k_boolean_trait_count)
    {
        if (setting != _boolean_trait_unchanged || force)
        {
            m_assassination_immunity_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:shield_vitality: invalid assassination immunity value %ld", setting);
        if (force)
        {
            m_assassination_immunity_setting = _boolean_trait_unchanged;
        }
    }
}

void c_player_trait_shield_vitality::set_assassination_immunity(bool value, bool force)
{
    e_boolean_trait setting = value ? _boolean_trait_on : _boolean_trait_off;
    set_assassination_immunity_setting(setting, force);
}

bool c_player_trait_shield_vitality::get_deathless(void) const
{
    bool result;
    switch (get_deathless_setting())
    {
    case _boolean_trait_on:
        result = true;
        break;
    case _boolean_trait_off:
        result = false;
        break;
    default:
        result = false;
        break;
    }
    return result;
}

void c_player_trait_shield_vitality::set_deathless_setting(e_boolean_trait setting, bool force)
{
    if (setting >= _boolean_trait_unchanged && setting < k_boolean_trait_count)
    {
        if (setting != _boolean_trait_unchanged || force)
        {
            m_deathless_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:shield_vitality: invalid assassination immunity value %ld", setting);
        if (force)
        {
            m_deathless_setting = _boolean_trait_unchanged;
        }
    }
}

void c_player_trait_shield_vitality::set_deathless(bool value, bool force)
{
    e_boolean_trait setting = value ? _boolean_trait_on : _boolean_trait_off;
    set_deathless_setting(setting, force);
}

float c_player_trait_shield_vitality::get_maximum_shield_vitality_multiplier(void) const
{
    return get_nullable_enumerated_real(&m_shield_multiplier, _shield_multiplier_unchanged);
}

void c_player_trait_shield_vitality::set_shield_multiplier_setting(e_shield_multiplier_setting setting, bool force)
{
    set_nullable_real_option(&m_shield_multiplier, setting, force, _shield_multiplier_unchanged);
}

void c_player_trait_shield_vitality::set_shield_multiplier(float value, bool force)
{
    m_shield_multiplier.set_value(value);
}

float c_player_trait_shield_vitality::get_maximum_body_vitality_multiplier(void) const
{
    return get_nullable_enumerated_real(&m_body_multiplier, _shield_multiplier_unchanged);
}

void c_player_trait_shield_vitality::set_body_multiplier_setting(e_shield_multiplier_setting setting, bool force)
{
    set_nullable_real_option(&m_body_multiplier, setting, force, _shield_multiplier_unchanged);
}

void c_player_trait_shield_vitality::set_body_multiplier(float value, bool force)
{
    m_body_multiplier.set_value(value);
}

void c_player_trait_weapons::clear(void)
{
    m_damage_modifier.set_value_direct(_damage_modifier_unchanged);
    m_melee_damage_modifier.set_value_direct(_damage_modifier_unchanged);
    m_initial_grenade_count_setting = _grenade_count_unchanged;
    m_recharging_grenades_setting = _boolean_trait_unchanged;
    m_infinite_ammo_setting = _infinite_ammo_unchanged;
    m_weapon_pickup_setting = _boolean_trait_unchanged;
    m_equipment_usage_setting = _equipment_usage_unchanged;
    m_equipment_drop_setting = _boolean_trait_unchanged;
    m_infinite_equipment_setting = _boolean_trait_unchanged;
    m_initial_primary_weapon_absolute_index = _multiplayer_object_selection_unchanged;
    m_initial_secondary_weapon_absolute_index = _multiplayer_object_selection_unchanged;
    m_initial_equipment_absolute_index = _multiplayer_object_selection_unchanged;
}

void c_player_trait_weapons::set_defaults(void)
{
    m_damage_modifier.initialize();
    m_melee_damage_modifier.initialize();
    m_initial_grenade_count_setting = k_default_grenade_count_setting;
    m_recharging_grenades_setting = _boolean_trait_off;
    m_infinite_ammo_setting = k_default_infinite_ammo_setting;
    m_weapon_pickup_setting = _boolean_trait_on;
    m_equipment_usage_setting = k_default_equipment_usage_setting;
    m_equipment_drop_setting = _boolean_trait_off;
    m_infinite_equipment_setting = _boolean_trait_off;
    m_initial_primary_weapon_absolute_index = _multiplayer_object_selection_default;
    m_initial_secondary_weapon_absolute_index = _multiplayer_object_selection_default;
    m_initial_equipment_absolute_index = _multiplayer_object_selection_default;
}

void c_player_trait_weapons::set(c_player_trait_weapons const * traits, bool force)
{
    assert_tag_debug_untracked_jul_11_2011(581, traits!=NULL);
    set_damage_modifier_percentage_setting(traits->m_damage_modifier.get_value_direct(), force);
    set_melee_damage_modifier_percentage_setting(traits->m_melee_damage_modifier.get_value_direct(), force);
    set_initial_primary_weapon_absolute_index(traits->get_initial_primary_weapon_absolute_index(), force);
    set_initial_secondary_weapon_absolute_index(traits->get_initial_secondary_weapon_absolute_index(), force);
    set_initial_grenade_count_setting(traits->m_initial_grenade_count_setting, force);
    set_infinite_ammo_setting(traits->m_infinite_ammo_setting, force);
    set_recharging_grenades_setting(traits->m_recharging_grenades_setting, force);
    set_weapon_pickup_allowed_setting(traits->m_weapon_pickup_setting, force);
    set_equipment_drop_setting(traits->m_equipment_drop_setting, force);
    set_equipment_usage_setting(traits->m_equipment_usage_setting, force);
    set_infinite_equipment_setting(traits->m_infinite_equipment_setting, force);
    set_initial_equipment_absolute_index(traits->get_initial_equipment_absolute_index(), force);
}

void c_player_trait_weapons::encode(c_bitstream * packet) const
{
    assert_tag_debug_untracked_jul_11_2011(601, packet!=NULL);
    m_damage_modifier.encode(packet);
    m_melee_damage_modifier.encode(packet);
    packet->write_signed_integer("player-trait-initial-primary-weapon", get_initial_primary_weapon_absolute_index(), k_multiplayer_object_absolute_index_bit_count);
    packet->write_signed_integer("player-trait-initial-secondary-weapon", get_initial_secondary_weapon_absolute_index(), k_multiplayer_object_absolute_index_bit_count);
    packet->write_enum("player-trait-initial-grenade-count", m_initial_grenade_count_setting);
    packet->write_enum("player-traits-infinite-ammo-setting", m_infinite_ammo_setting);
    packet->write_enum("player-traits-recharging-grenades", m_recharging_grenades_setting);
    packet->write_enum("player-traits-weapon-pickup-allowed", m_weapon_pickup_setting);
    packet->write_enum("player-traits-equipment-usage", m_equipment_usage_setting);
    packet->write_enum("player-traits-equipment-drop", m_equipment_drop_setting);
    packet->write_enum("player-traits-infinite-equipment", m_infinite_equipment_setting);
    packet->write_signed_integer("player-trait-initial-equipment", get_initial_equipment_absolute_index(), k_multiplayer_object_absolute_index_bit_count);
}

void c_player_trait_weapons::decode(c_bitstream * packet)
{
    assert_tag_debug_untracked_jul_11_2011(622, packet!=NULL);
    bool const force = true;
    m_damage_modifier.decode(packet);
    m_melee_damage_modifier.decode(packet);
    set_initial_primary_weapon_absolute_index(static_cast<char>(packet->read_signed_integer("player-trait-initial-primary-weapon", k_multiplayer_object_absolute_index_bit_count)), force);
    set_initial_secondary_weapon_absolute_index(static_cast<char>(packet->read_signed_integer("player-trait-initial-secondary-weapon", k_multiplayer_object_absolute_index_bit_count)), force);
    packet->read_enum_with_default("player-trait-initial-grenade-count", &m_initial_grenade_count_setting, k_default_grenade_count_setting);
    packet->read_enum_with_default("player-traits-infinite-ammo-setting", &m_infinite_ammo_setting, k_default_infinite_ammo_setting);
    packet->read_enum_with_default("player-traits-recharging-grenades", &m_recharging_grenades_setting, _boolean_trait_off);
    packet->read_enum_with_default("player-traits-weapon-pickup-allowed", &m_weapon_pickup_setting, _boolean_trait_on);
    packet->read_enum_with_default("player-traits-equipment-usage", &m_equipment_usage_setting, k_default_equipment_usage_setting);
    packet->read_enum_with_default("player-traits-equipment-drop", &m_equipment_drop_setting, _boolean_trait_off);
    packet->read_enum_with_default("player-traits-infinite-equipment", &m_infinite_equipment_setting, _boolean_trait_off);
    set_initial_equipment_absolute_index(static_cast<char>(packet->read_signed_integer("player-trait-initial-equipment", k_multiplayer_object_absolute_index_bit_count)), force);
}

float c_player_trait_weapons::get_damage_modifier_percentage(void) const
{
    return get_nullable_enumerated_real(&m_damage_modifier, _damage_modifier_unchanged);
}

void c_player_trait_weapons::set_damage_modifier_percentage_setting(e_damage_modifier_percentage_setting setting, bool force)
{
    set_nullable_real_option(&m_damage_modifier, setting, force, _damage_modifier_unchanged);
}

void c_player_trait_weapons::set_damage_modifier_percentage(float value, bool force)
{
    m_damage_modifier.set_value(value);
}

float c_player_trait_weapons::get_melee_damage_modifier_percentage(void) const
{
    return get_nullable_enumerated_real(&m_melee_damage_modifier, _damage_modifier_unchanged);
}

void c_player_trait_weapons::set_melee_damage_modifier_percentage_setting(e_damage_modifier_percentage_setting setting, bool force)
{
    set_nullable_real_option(&m_melee_damage_modifier, setting, force, _damage_modifier_unchanged);
}

void c_player_trait_weapons::set_melee_damage_modifier_percentage(float value, bool force)
{
    m_melee_damage_modifier.set_value(value);
}

void c_player_trait_weapons::set_initial_primary_weapon_absolute_index(char absolute_index, bool force)
{
    bool index_is_valid = multiplayer_weapon_index_is_valid(absolute_index);
    if (index_is_valid)
    {
        if (force || absolute_index != _multiplayer_object_selection_unchanged)
        {
            m_initial_primary_weapon_absolute_index = absolute_index;
        }
        else
        {
            generate_event(_event_status, "game_engine:player_trait:weapons: ignoring initial primary weapon '%d'", absolute_index);
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid initial primary weapon '%d'", absolute_index);
        if (force)
        {
            m_initial_primary_weapon_absolute_index = _multiplayer_object_selection_unchanged;
        }
    }
}

bool multiplayer_weapon_index_is_valid(char absolute_index)
{
    return absolute_index == _multiplayer_object_selection_none ||
        absolute_index == _multiplayer_object_selection_default ||
        absolute_index == _multiplayer_object_selection_unchanged ||
        absolute_index == _multiplayer_object_selection_random ||
        VALID_INDEX(absolute_index, k_maximum_multiplayer_weapon_absolute_index_count);
}

void c_player_trait_weapons::set_initial_secondary_weapon_absolute_index(char absolute_index, bool force)
{
    bool index_is_valid = multiplayer_weapon_index_is_valid(absolute_index);
    if (index_is_valid)
    {
        if (force || absolute_index != _multiplayer_object_selection_unchanged)
        {
            m_initial_secondary_weapon_absolute_index = absolute_index;
        }
        else
        {
            generate_event(_event_verbose, "game_engine:player_trait:weapons: ignoring initial secondary weapon '%d'", absolute_index);
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid initial secondary weapon '%d'", absolute_index);
        if (force)
        {
            m_initial_secondary_weapon_absolute_index = _multiplayer_object_selection_unchanged;
        }
    }
}

void c_player_trait_weapons::set_initial_equipment_absolute_index(char absolute_index, bool force)
{
    if (multiplayer_equipment_index_is_valid(absolute_index))
    {
        if (force || absolute_index != _multiplayer_object_selection_unchanged)
        {
            m_initial_equipment_absolute_index = absolute_index;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid initial equipment %d", absolute_index);
        if (force)
        {
            m_initial_equipment_absolute_index = _multiplayer_object_selection_unchanged;
        }
    }
}

bool multiplayer_equipment_index_is_valid(char absolute_index)
{
    return absolute_index == _multiplayer_object_selection_none ||
        absolute_index == _multiplayer_object_selection_default ||
        absolute_index == _multiplayer_object_selection_unchanged ||
        absolute_index == _multiplayer_object_selection_random ||
        VALID_INDEX(absolute_index, k_maximum_multiplayer_equipment_absolute_index_count);
}

void c_player_trait_weapons::set_initial_grenade_count_setting(e_grenade_count_setting setting, bool force)
{
    if (setting >= _grenade_count_unchanged && setting < k_number_of_grenade_count_settings)
    {
        if (setting != _grenade_count_unchanged || force)
        {
            m_initial_grenade_count_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid initial grenade count '%d'", setting);
        if (force)
        {
            m_initial_grenade_count_setting = _grenade_count_unchanged;
        }
    }
}

void c_player_trait_weapons::set_recharging_grenades_setting(e_boolean_trait setting, bool force)
{
    if (setting >= _boolean_trait_unchanged && setting < k_boolean_trait_count)
    {
        if (setting != _boolean_trait_unchanged || force)
        {
            m_recharging_grenades_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid recharging grenade setting '%d'", setting);
        if (force)
        {
            m_recharging_grenades_setting = _boolean_trait_unchanged;
        }
    }
}

void c_player_trait_weapons::set_recharging_grenades(bool value, bool force)
{
    e_boolean_trait setting = value == true ? _boolean_trait_on : _boolean_trait_off;
    set_recharging_grenades_setting(setting, force);
}

bool c_player_trait_weapons::get_recharging_grenades(void) const
{
    bool result;
    switch (get_recharging_grenades_setting())
    {
    case _boolean_trait_on:
        result = true;
        break;
    default:
        result = false;
        break;
    }
    return result;
}

void c_player_trait_weapons::set_infinite_ammo_setting(e_infinite_ammo_setting setting, bool force)
{
    if (setting >= _infinite_ammo_unchanged && setting < k_number_of_infinite_ammo_settings)
    {
        if (setting != _infinite_ammo_unchanged || force)
        {
            m_infinite_ammo_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid infinite ammo setting '%d'", setting);
        if (force)
        {
            m_infinite_ammo_setting = _infinite_ammo_unchanged;
        }
    }
}

bool c_player_trait_weapons::infinite_ammo_enabled(void) const
{
    bool result;
    switch (get_infinite_ammo_setting())
    {
    case _infinite_ammo_enabled:
    case _infinite_ammo_bottomless_clip:
        result = true;
        break;
    default:
        result = false;
        break;
    }
    return result;
}

bool c_player_trait_weapons::get_weapon_pickup_allowed(void) const
{
    bool result;
    switch (get_weapon_pickup_setting())
    {
    case _boolean_trait_off:
        result = false;
        break;
    case _boolean_trait_on:
        result = true;
        break;
    default:
        result = true;
        break;
    }
    return result;
}

void c_player_trait_weapons::set_weapon_pickup_allowed_setting(e_boolean_trait setting, bool force)
{
    if (setting >= _boolean_trait_unchanged && setting < k_boolean_trait_count)
    {
        if (setting != _boolean_trait_unchanged || force)
        {
            m_weapon_pickup_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid weapon pickup setting '%d'", setting);
        if (force)
        {
            m_weapon_pickup_setting = _boolean_trait_unchanged;
        }
    }
}

void c_player_trait_weapons::set_weapon_pickup_allowed(bool value, bool force)
{
    e_boolean_trait setting = value ? _boolean_trait_on : _boolean_trait_off;
    set_weapon_pickup_allowed_setting(setting, force);
}

bool c_player_trait_weapons::get_equipment_drop(void) const
{
    e_boolean_trait setting = _boolean_trait_off;
    if (m_equipment_drop_setting != _boolean_trait_unchanged)
    {
        setting = m_equipment_drop_setting;
    }
    return setting == _boolean_trait_on;
}

void c_player_trait_weapons::set_equipment_drop_setting(e_boolean_trait setting, bool force)
{
    if (setting >= _boolean_trait_unchanged && setting < k_boolean_trait_count)
    {
        if (setting != _boolean_trait_unchanged || force)
        {
            m_equipment_drop_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid equipment drop setting '%d'", setting);
        if (force)
        {
            m_equipment_drop_setting = _boolean_trait_unchanged;
        }
    }
}

void c_player_trait_weapons::set_equipment_drop(bool value, bool force)
{
    e_boolean_trait setting = value ? _boolean_trait_on : _boolean_trait_off;
    set_equipment_drop_setting(setting, force);
}

bool c_player_trait_weapons::get_infinite_equipment(void) const
{
    e_boolean_trait setting = _boolean_trait_off;
    if (m_infinite_equipment_setting != _boolean_trait_unchanged)
    {
        setting = m_infinite_equipment_setting;
    }
    return setting == _boolean_trait_on;
}

void c_player_trait_weapons::set_infinite_equipment_setting(e_boolean_trait setting, bool force)
{
    if (setting >= _boolean_trait_unchanged && setting < k_boolean_trait_count)
    {
        if (setting != _boolean_trait_unchanged || force)
        {
            m_infinite_equipment_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:weapons: invalid equipment drop setting '%d'", setting);
        if (force)
        {
            m_infinite_equipment_setting = _boolean_trait_unchanged;
        }
    }
}

void c_player_trait_weapons::set_infinite_equipment(bool value, bool force)
{
    e_boolean_trait setting = value ? _boolean_trait_on : _boolean_trait_off;
    set_infinite_equipment_setting(setting, force);
}

void c_player_trait_weapons::set_equipment_usage_setting(e_equipment_usage_setting setting, bool force)
{
    if (setting >= _equipment_usage_unchanged && setting < k_number_of_equipment_usage_settings)
    {
        if (setting != _equipment_usage_unchanged || force)
        {
            m_equipment_usage_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:movement: invalid equipment usage setting '%d'", setting);
        if (force)
        {
            m_equipment_usage_setting = _equipment_usage_unchanged;
        }
    }
}

bool c_player_trait_weapons::is_equipment_available(void) const
{
    e_equipment_usage_setting setting = k_default_equipment_usage_setting;
    if (m_equipment_usage_setting != _equipment_usage_unchanged)
    {
        setting = m_equipment_usage_setting;
    }
    return setting != _equipment_usage_off;
}

void c_player_trait_movement::clear(void)
{
    m_speed.set_value_direct(_player_speed_unchanged);
    m_gravity.set_value_direct(_player_gravity_unchanged);
    m_vehicle_usage_setting = _vehicle_usage_unchanged;
    m_double_jump_setting = _double_jump_unchanged;
    m_jump_modifier = k_unchanged_jump_modifier;
}

void c_player_trait_movement::set_defaults(void)
{
    m_speed.initialize();
    m_gravity.initialize();
    m_vehicle_usage_setting = k_default_vehicle_usage_setting;
    m_double_jump_setting = k_default_double_jump_setting;
    m_jump_modifier = k_default_jump_modifier;
}

void c_player_trait_movement::set(c_player_trait_movement const * traits, bool force)
{
    assert_tag_debug_untracked_jul_11_2011(1113, traits!=NULL);
    set(static_cast<s_player_trait_movement const *>(traits), force);
}

void c_player_trait_movement::set(s_player_trait_movement const * traits, bool force)
{
    assert_tag_debug_untracked_jul_11_2011(1123, traits!=NULL);
    set_speed_setting(traits->m_speed.get_value_direct(), force);
    set_gravity_setting(traits->m_gravity.get_value_direct(), force);
    set_vehicle_usage_setting(traits->m_vehicle_usage_setting, force);
    set_double_jump_setting(traits->m_double_jump_setting, force);
    set_jump_modifier(traits->m_jump_modifier, force);
}

void c_player_trait_movement::encode(c_bitstream * packet) const
{
    assert_tag_debug_untracked_jul_11_2011(1136, packet!=NULL);
    m_speed.encode(packet);
    m_gravity.encode(packet);
    packet->write_enum("player-traits-movement-vehicle-usage", m_vehicle_usage_setting);
    packet->write_enum("player-traits-movement-double-jump", m_double_jump_setting);
    bool modifier_changed = m_jump_modifier != k_unchanged_jump_modifier;
    packet->write_bool("player-traits-movement-jump-modifier-changed", modifier_changed);
    if (modifier_changed)
    {
        packet->write_integer("player-traits-movement-jump-modifier", get_jump_modifier_setting(), k_jump_modifier_bit_count);
    }
}

void c_player_trait_movement::decode(c_bitstream * packet)
{
    assert_tag_debug_untracked_jul_11_2011(1160, packet!=NULL);
    bool const force = true;
    m_speed.decode(packet);
    m_gravity.decode(packet);
    packet->read_enum_with_default("player-traits-movement-vehicle-usage", &m_vehicle_usage_setting, c_vehicle_usage_setting(k_default_vehicle_usage_setting));
    packet->read_enum_with_default("player-traits-movement-double-jump", &m_double_jump_setting, c_double_jump_setting(k_default_double_jump_setting));
    bool modifier_changed = packet->read_bool("player-traits-movement-jump-modifier-changed");
    set_jump_modifier(modifier_changed ? packet->read_integer("player-traits-movement-jump-modifier", k_jump_modifier_bit_count) : k_unchanged_jump_modifier, force);
}

float c_player_trait_movement::get_speed(void) const
{
    return get_nullable_enumerated_real(&m_speed, _player_speed_unchanged);
}

void c_player_trait_movement::set_speed_setting(e_player_speed_setting setting, bool force)
{
    set_nullable_real_option(&m_speed, setting, force, _player_speed_unchanged);
}

void c_player_trait_movement::set_speed(float value, bool force)
{
    m_speed.set_value(value);
}

float c_player_trait_movement::get_gravity(void) const
{
    return get_nullable_enumerated_real(&m_gravity, _player_gravity_unchanged);
}

void c_player_trait_movement::set_gravity_setting(e_player_gravity_setting setting, bool force)
{
    set_nullable_real_option(&m_gravity, setting, force, _player_gravity_unchanged);
}

void c_player_trait_movement::set_gravity(float value, bool force)
{
    m_gravity.set_value(value);
}

void c_player_trait_movement::set_vehicle_usage_setting(e_vehicle_usage_setting setting, bool force)
{
    if (setting >= _vehicle_usage_unchanged && setting < k_number_of_vehicle_usage_settings)
    {
        if (setting != _vehicle_usage_unchanged || force)
        {
            m_vehicle_usage_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:movement: invalid vehicle usage '%ld'", setting);
        if (force)
        {
            m_vehicle_usage_setting = _vehicle_usage_unchanged;
        }
    }
}

void c_player_trait_movement::set_double_jump_setting(e_double_jump_settings setting, bool force)
{
    if (setting >= _double_jump_unchanged && setting < k_number_of_double_jump_settings)
    {
        if (setting != _double_jump_unchanged || force)
        {
            m_double_jump_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:movement: invalid double jump setting '%ld'", setting);
        if (force)
        {
            m_double_jump_setting = _double_jump_unchanged;
        }
    }
}

void c_player_trait_movement::set_jump_modifier(long jump_modifier, bool force)
{
    if ((jump_modifier >= k_minimum_jump_modifier && jump_modifier <= k_maximum_jump_modifier) || jump_modifier == k_unchanged_jump_modifier)
    {
        if (jump_modifier != k_unchanged_jump_modifier || force)
        {
            m_jump_modifier = jump_modifier;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:movement: invalid jump modifier %f", jump_modifier);
        if (force)
        {
            m_jump_modifier = k_unchanged_jump_modifier;
        }
    }
}

void c_player_trait_appearance::clear(void)
{
    m_active_camo_setting = _active_camo_unchanged;
    m_waypoint_setting = _waypoint_unchanged;
    m_gamertag_setting = _waypoint_unchanged;
    m_aura_setting = _aura_unchanged;
    m_forced_change_color_setting = _forced_change_color_unchanged;
}

void c_player_trait_appearance::set_defaults(void)
{
    m_active_camo_setting = k_default_active_camo_setting;
    m_waypoint_setting = k_default_waypoint_setting;
    m_gamertag_setting = k_default_gamertag_setting;
    m_aura_setting = k_default_aura_setting;
    m_forced_change_color_setting = k_default_forced_change_color_setting;
}

void c_player_trait_appearance::set(c_player_trait_appearance const * traits, bool force)
{
    assert_tag_debug_untracked_jul_11_2011(1321, traits!=NULL);
    set(static_cast<s_player_trait_appearance const *>(traits), force);
}

void c_player_trait_appearance::set(s_player_trait_appearance const * traits, bool force)
{
    set_active_camo_setting(traits->m_active_camo_setting, force);
    set_waypoint_setting(traits->m_waypoint_setting, force);
    set_gamertag_setting(traits->m_gamertag_setting, force);
    set_aura_setting(traits->m_aura_setting, force);
    set_forced_change_color_setting(traits->m_forced_change_color_setting, force);
}

void c_player_trait_appearance::encode(c_bitstream * packet) const
{
    assert_tag_debug_untracked_jul_11_2011(1342, packet!=NULL);
    packet->write_enum("player-traits-appearance-active-camo", m_active_camo_setting);
    packet->write_enum("player-traits-appearance-waypoint", m_waypoint_setting);
    packet->write_enum("player-traits-appearance-gamertag", m_gamertag_setting);
    packet->write_enum("player-traits-appearance-aura", m_aura_setting);
    packet->write_enum("player-traits-appearance-forced-change-color", m_forced_change_color_setting);
}

void c_player_trait_appearance::decode(c_bitstream * packet)
{
    assert_tag_debug_untracked_jul_11_2011(1356, packet!=NULL);
    packet->read_enum_with_default("player-traits-appearance-active-camo", &m_active_camo_setting, c_active_camo_setting(_active_camo_unchanged));
    packet->read_enum_with_default("player-traits-appearance-waypoint", &m_waypoint_setting, c_waypoint_setting(_waypoint_unchanged));
    packet->read_enum_with_default("player-traits-appearance-gamertag", &m_gamertag_setting, c_waypoint_setting(_waypoint_unchanged));
    packet->read_enum_with_default("player-traits-appearance-aura", &m_aura_setting, c_aura_setting(_aura_unchanged));
    packet->read_enum_with_default("player-traits-appearance-forced-change-color", &m_forced_change_color_setting, c_forced_change_color_setting(_forced_change_color_unchanged));
}

void c_player_trait_appearance::set_active_camo_setting(e_active_camo_setting setting, bool force)
{
    if (setting >= _active_camo_unchanged && setting < k_number_of_active_camo_settings)
    {
        if (setting != _active_camo_unchanged || force)
        {
            m_active_camo_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:appearance: invalid active camo setting '%ld'", setting);
        if (force)
        {
            m_active_camo_setting = _active_camo_unchanged;
        }
    }
}

void c_player_trait_appearance::set_waypoint_setting(e_waypoint_setting setting, bool force)
{
    if (setting >= _waypoint_unchanged && setting < k_number_of_waypoint_settings)
    {
        if (setting != _waypoint_unchanged || force)
        {
            m_waypoint_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:appearance: invalid waypoint setting '%ld'", setting);
        if (force)
        {
            m_waypoint_setting = _waypoint_unchanged;
        }
    }
}

void c_player_trait_appearance::set_gamertag_setting(e_waypoint_setting setting, bool force)
{
    if (setting >= _waypoint_unchanged && setting < k_number_of_waypoint_settings)
    {
        if (setting != _waypoint_unchanged || force)
        {
            m_gamertag_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:appearance: invalid gamertag setting '%ld'", setting);
        if (force)
        {
            m_gamertag_setting = _waypoint_unchanged;
        }
    }
}

void c_player_trait_appearance::set_aura_setting(e_aura_setting setting, bool force)
{
    if (setting >= _aura_unchanged && setting < k_number_of_aura_settings)
    {
        if (setting != _aura_unchanged || force)
        {
            m_aura_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:appearance: invalid aura setting '%ld'", setting);
        if (force)
        {
            m_aura_setting = _aura_unchanged;
        }
    }
}

void c_player_trait_appearance::set_forced_change_color_setting(e_forced_change_color_setting setting, bool force)
{
    if (setting >= _forced_change_color_unchanged && setting < k_number_of_forced_change_color_settings)
    {
        if (setting != _forced_change_color_unchanged || force)
        {
            m_forced_change_color_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:appearance: invalid forced_change_color setting '%ld'", setting);
        if (force)
        {
            m_forced_change_color_setting = _forced_change_color_unchanged;
        }
    }
}

void c_player_trait_sensors::clear(void)
{
    m_motion_tracker_setting = _motion_tracker_unchanged;
    m_motion_tracker_range.set_value_direct(_motion_tracker_range_unchanged);
    m_directional_damage_setting = _boolean_trait_unchanged;
    memset(m_pad, 0, sizeof(m_pad));
}

void c_player_trait_sensors::set_defaults(void)
{
    m_motion_tracker_setting = k_default_motion_tracker_setting;
    m_motion_tracker_range.initialize();
    m_directional_damage_setting = _boolean_trait_on;
    memset(m_pad, 0, sizeof(m_pad));
}

void c_player_trait_sensors::set(c_player_trait_sensors const * traits, bool force)
{
    assert_tag_debug_untracked_jul_11_2011(1510, traits!=NULL);
    set(static_cast<s_player_trait_sensors const *>(traits), force);
}

void c_player_trait_sensors::set(s_player_trait_sensors const * traits, bool force)
{
    set_motion_tracker_setting(traits->m_motion_tracker_setting, force);
    set_motion_tracker_range_setting(traits->m_motion_tracker_range.get_value_direct(), force);
    set_directional_damage_setting(traits->m_directional_damage_setting, force);
    memset(m_pad, 0, sizeof(m_pad));
}

void c_player_trait_sensors::encode(c_bitstream * packet) const
{
    assert_tag_debug_untracked_jul_11_2011(1531, packet!=NULL);
    packet->write_enum("player-traits-sensors-motion-tracker", m_motion_tracker_setting);
    m_motion_tracker_range.encode(packet);
    packet->write_enum("player-traits-sensors-directional-damage", m_directional_damage_setting);
}

void c_player_trait_sensors::decode(c_bitstream * packet)
{
    assert_tag_debug_untracked_jul_11_2011(1543, packet!=NULL);
    packet->read_enum_with_default("player-traits-sensors-motion-tracker", &m_motion_tracker_setting, k_default_motion_tracker_setting);
    m_motion_tracker_range.decode(packet);
    packet->read_enum_with_default("player-traits-sensors-directional-damage", &m_directional_damage_setting, c_boolean_trait(_boolean_trait_on));
    memset(m_pad, 0, sizeof(m_pad));
}

void c_player_trait_sensors::set_motion_tracker_setting(e_motion_tracker_setting setting, bool force)
{
    if (setting >= _motion_tracker_unchanged && setting < k_number_of_motion_tracker_settings)
    {
        if (setting != _motion_tracker_unchanged || force)
        {
            m_motion_tracker_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:sensors: invalid motion_tracker setting '%ld'", setting);
        if (force)
        {
            m_motion_tracker_setting = _motion_tracker_unchanged;
        }
    }
}

float c_player_trait_sensors::get_motion_tracker_range_meters(void) const
{
    return get_nullable_enumerated_real(&m_motion_tracker_range, _motion_tracker_range_unchanged);
}

void c_player_trait_sensors::set_motion_tracker_range_setting(e_motion_tracker_range_setting setting, bool force)
{
    set_nullable_real_option(&m_motion_tracker_range, setting, force, _motion_tracker_range_unchanged);
}

void c_player_trait_sensors::set_motion_tracker_range(float value, bool force)
{
    m_motion_tracker_range.set_value(value);
}

void c_player_trait_sensors::set_directional_damage_setting(e_boolean_trait setting, bool force)
{
    if (setting >= _boolean_trait_unchanged && setting < k_boolean_trait_count)
    {
        if (setting != _boolean_trait_unchanged || force)
        {
            m_directional_damage_setting = setting;
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:player_trait:sensors: invalid directional_damage setting '%ld'", setting);
        if (force)
        {
            m_directional_damage_setting = _boolean_trait_unchanged;
        }
    }
}

void c_player_traits::clear(void)
{
    m_shield_vitality_traits.clear();
    m_weapons_traits.clear();
    m_movement_traits.clear();
    m_appearance_traits.clear();
    m_sensor_traits.clear();
}

void c_player_traits::set_defaults(void)
{
    m_shield_vitality_traits.set_defaults();
    m_weapons_traits.set_defaults();
    m_movement_traits.set_defaults();
    m_appearance_traits.set_defaults();
    m_sensor_traits.set_defaults();
}

void c_player_traits::set(c_player_traits const * traits, bool force)
{
    if (traits)
    {
        m_shield_vitality_traits.set(traits->get_shield_vitality_traits(), force);
        m_weapons_traits.set(traits->get_weapons_traits(), force);
        m_movement_traits.set(traits->get_movement_traits(), force);
        m_appearance_traits.set(traits->get_appearance_traits(), force);
        m_sensor_traits.set(traits->get_sensor_traits(), force);
    }
    else if (force)
    {
        clear();
    }
}

void c_player_traits::set(s_game_engine_player_traits const * traits, bool force)
{
    if (traits && traits->shield_vitality_traits.count == 1)
    {
        set_shield_vitality_traits(static_cast<s_player_trait_shield_vitality const *>(traits->shield_vitality_traits.address), force);
    }
    else if (force)
    {
        m_shield_vitality_traits.clear();
    }

    if (traits && traits->weapons_traits.count == 1)
    {
        set_weapons_traits(static_cast<s_player_trait_weapons const *>(traits->weapons_traits.address), force);
    }
    else if (force)
    {
        m_weapons_traits.clear();
    }

    if (traits && traits->movement_traits.count == 1)
    {
        set_movement_traits(static_cast<s_player_trait_movement const *>(traits->movement_traits.address), force);
    }
    else if (force)
    {
        m_movement_traits.clear();
    }

    if (traits && traits->appearance_traits.count == 1)
    {
        set_appearance_traits(static_cast<s_player_trait_appearance const *>(traits->appearance_traits.address), force);
    }
    else if (force)
    {
        m_appearance_traits.clear();
    }

    if (traits && traits->sensor_traits.count == 1)
    {
        set_sensor_traits(static_cast<s_player_trait_sensors const *>(traits->sensor_traits.address), force);
    }
    else if (force)
    {
        m_sensor_traits.clear();
    }
}

void c_player_traits::encode(c_bitstream * packet) const
{
    m_shield_vitality_traits.encode(packet);
    m_weapons_traits.encode(packet);
    m_movement_traits.encode(packet);
    m_appearance_traits.encode(packet);
    m_sensor_traits.encode(packet);
}

void c_player_traits::decode(c_bitstream * packet)
{
    m_shield_vitality_traits.decode(packet);
    m_weapons_traits.decode(packet);
    m_movement_traits.decode(packet);
    m_appearance_traits.decode(packet);
    m_sensor_traits.decode(packet);
}

void c_player_traits::set_shield_vitality_traits(s_player_trait_shield_vitality const * traits, bool force)
{
    c_player_trait_shield_vitality shield_vitality_traits;
    assert_tag_debug_untracked_jul_11_2011(1747, traits);
    shield_vitality_traits.set(traits, true);
    set_shield_vitality_traits(&shield_vitality_traits, force);
}

void c_player_traits::set_shield_vitality_traits(c_player_trait_shield_vitality const * traits, bool force)
{
    m_shield_vitality_traits.set(traits, force);
}

void c_player_traits::set_weapons_traits(s_player_trait_weapons const * traits, bool force)
{
    c_player_trait_weapons weapons_traits;
    assert_tag_debug_untracked_jul_11_2011(1761, traits);
    weapons_traits.set(traits, true);
    set_weapons_traits(&weapons_traits, force);
}

void c_player_traits::set_weapons_traits(c_player_trait_weapons const * traits, bool force)
{
    m_weapons_traits.set(traits, force);
}

void c_player_traits::set_movement_traits(s_player_trait_movement const * traits, bool force)
{
    c_player_trait_movement movement_traits;
    assert_tag_debug_untracked_jul_11_2011(1775, traits);
    movement_traits.set(traits, true);
    set_movement_traits(&movement_traits, force);
}

void c_player_traits::set_movement_traits(c_player_trait_movement const * traits, bool force)
{
    m_movement_traits.set(traits, force);
}

void c_player_traits::set_appearance_traits(s_player_trait_appearance const * traits, bool force)
{
    c_player_trait_appearance appearance_traits;
    assert_tag_debug_untracked_jul_11_2011(1789, traits);
    appearance_traits.set(traits, true);
    set_appearance_traits(&appearance_traits, force);
}

void c_player_traits::set_appearance_traits(c_player_trait_appearance const * traits, bool force)
{
    m_appearance_traits.set(traits, force);
}

void c_player_traits::set_sensor_traits(s_player_trait_sensors const * traits, bool force)
{
    c_player_trait_sensors sensor_traits;
    assert_tag_debug_untracked_jul_11_2011(1803, traits);
    sensor_traits.set(traits, true);
    set_sensor_traits(&sensor_traits, force);
}

void c_player_traits::set_sensor_traits(c_player_trait_sensors const * traits, bool force)
{
    m_sensor_traits.set(traits, force);
}

long grenade_count_setting_get_frag_count(c_grenade_count_setting setting)
{
    long count = 0;
    switch (setting)
    {
    case _grenade_count_1_frag:
    case _grenade_count_1_each:
        count = 1;
        break;
    case _grenade_count_2_frag:
    case _grenade_count_2_each:
        count = 2;
        break;
    case _grenade_count_3_frag:
    case _grenade_count_3_each:
        count = 3;
        break;
    case _grenade_count_4_frag:
    case _grenade_count_4_each:
        count = 4;
        break;
    }
    return count;
}

long grenade_count_setting_get_plasma_count(c_grenade_count_setting setting)
{
    long count = 0;
    switch (setting)
    {
    case _grenade_count_1_plasma:
    case _grenade_count_1_each:
        count = 1;
        break;
    case _grenade_count_2_plasma:
    case _grenade_count_2_each:
        count = 2;
        break;
    case _grenade_count_3_plasma:
    case _grenade_count_3_each:
        count = 3;
        break;
    case _grenade_count_4_plasma:
    case _grenade_count_4_each:
        count = 4;
        break;
    }
    return count;
}

e_grenade_count_setting grenades_get_grenade_count_setting(long frag_count, long plasma_count)
{
    e_grenade_count_setting setting = _grenade_count_map_default;
    if (frag_count == 0 && plasma_count == 0)
    {
        setting = _grenade_count_0;
    }
    else if (frag_count == 0 && plasma_count >= 1 && plasma_count <= 4)
    {
        setting = static_cast<e_grenade_count_setting>(_grenade_count_1_plasma + (plasma_count - 1));
    }
    else if (plasma_count == 0 && frag_count >= 1 && frag_count <= 4)
    {
        setting = static_cast<e_grenade_count_setting>(_grenade_count_1_frag + (frag_count - 1));
    }
    else if (frag_count == plasma_count && frag_count >= 1 && frag_count <= 4 && plasma_count >= 1 && plasma_count <= 4)
    {
        setting = static_cast<e_grenade_count_setting>(_grenade_count_1_each + (frag_count - 1));
    }
    if (setting == _grenade_count_map_default)
    {
        generate_event(_event_error, "player_traits: attempted to convert invalid grenade count setting");
    }
    return setting;
}

/* ---------- private code */

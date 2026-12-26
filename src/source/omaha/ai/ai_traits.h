#pragma once
#ifndef __AI_TRAITS_H__
#define __AI_TRAITS_H__

/* ---------- headers */

#include "omaha\game\game_engine_option.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_ai_trait_vision
{
    _ai_trait_vision_unchanged = 0,
    _ai_trait_vision_normal,
    _ai_trait_vision_blind,
    _ai_trait_vision_near_sighted,
    _ai_trait_vision_eagle_eye,
    k_ai_trait_vision_count
};

enum e_ai_trait_sound
{
    _ai_trait_sound_unchanged = 0,
    _ai_trait_sound_normal,
    _ai_trait_sound_deaf,
    _ai_trait_sound_sharp,
    k_ai_trait_sound_count
};

enum e_ai_trait_luck
{
    _ai_trait_luck_unchanged = 0,
    _ai_trait_luck_normal,
    _ai_trait_luck_unlucky,
    _ai_trait_luck_lucky,
    _ai_trait_luck_leprechaun,
    k_ai_trait_luck_count
};

enum e_ai_trait_weapon
{
    _ai_trait_weapon_unchanged = 0,
    _ai_trait_weapon_normal,
    _ai_trait_weapon_marksman,
    _ai_trait_weapon_trigger_happy,
    k_ai_trait_weapon_count
};

enum e_ai_trait_grenade
{
    _ai_trait_grenade_unchanged = 0,
    _ai_trait_grenade_normal,
    _ai_trait_grenade_none,
    _ai_trait_grenade_catch,
    k_ai_trait_grenade_count
};

/* ---------- definitions */

class c_ai_traits
{
public:
    void set(c_ai_traits const * traits, bool force);

    c_enum<e_ai_trait_vision, unsigned char, _ai_trait_vision_unchanged, k_ai_trait_vision_count> const get_vision_traits_setting(void) const
    {
        return m_vision_traits;
    }

    c_enum<e_ai_trait_sound, unsigned char, _ai_trait_sound_unchanged, k_ai_trait_sound_count> const get_sound_traits_setting(void) const
    {
        return m_sound_traits;
    }

    c_enum<e_ai_trait_luck, unsigned char, _ai_trait_luck_unchanged, k_ai_trait_luck_count> const get_luck_traits_setting(void) const
    {
        return m_luck_traits;
    }

    c_enum<e_ai_trait_weapon, unsigned char, _ai_trait_weapon_unchanged, k_ai_trait_weapon_count> const get_weapon_traits_setting(void) const
    {
        return m_weapon_traits;
    }

    c_enum<e_ai_trait_grenade, unsigned char, _ai_trait_grenade_unchanged, k_ai_trait_grenade_count> const get_grenade_traits_setting(void) const
    {
        return m_grenade_traits;
    }

    c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count> const get_equipment_drop_setting(void) const
    {
        return m_equipment_drop;
    }

    c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count> const get_assassination_immunity_setting(void) const
    {
        return m_assassination_immunity;
    }

    c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count> const get_headshot_immunity_setting(void) const
    {
        return m_headshot_immunity;
    }

    e_damage_resistance_percentage_setting const get_damage_resistance_percentage_setting(void) const
    {
        return m_damage_resistance_percentage.get_value_direct();
    }

    e_damage_modifier_percentage_setting get_damage_modifier_percentage_setting(void) const
    {
        return m_damage_modifier_percentage.get_value_direct();
    }

    void set_vision_traits_setting(c_enum<e_ai_trait_vision, unsigned char, _ai_trait_vision_unchanged, k_ai_trait_vision_count> setting)
    {
        m_vision_traits = setting;
    }

    void set_sound_traits_setting(c_enum<e_ai_trait_sound, unsigned char, _ai_trait_sound_unchanged, k_ai_trait_sound_count> setting)
    {
        m_sound_traits = setting;
    }

    void set_luck_traits_setting(c_enum<e_ai_trait_luck, unsigned char, _ai_trait_luck_unchanged, k_ai_trait_luck_count> setting)
    {
        m_luck_traits = setting;
    }

    void set_weapon_traits_setting(c_enum<e_ai_trait_weapon, unsigned char, _ai_trait_weapon_unchanged, k_ai_trait_weapon_count> setting)
    {
        m_weapon_traits = setting;
    }

    void set_grenade_traits_setting(c_enum<e_ai_trait_grenade, unsigned char, _ai_trait_grenade_unchanged, k_ai_trait_grenade_count> setting)
    {
        m_grenade_traits = setting;
    }

    void set_equipment_drop_setting(c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count> setting)
    {
        m_equipment_drop = setting;
    }

    void set_assassination_immunity_setting(c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count> setting)
    {
        m_assassination_immunity = setting;
    }

    void set_headshot_immunity_setting(c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count> setting)
    {
        m_headshot_immunity = setting;
    }

    void set_damage_resistance_percentage_setting(e_damage_resistance_percentage_setting setting)
    {
        m_damage_resistance_percentage.set_value_direct(setting);
    }

    void set_damage_modifier_percentage_setting(e_damage_modifier_percentage_setting setting)
    {
        m_damage_modifier_percentage.set_value_direct(setting);
    }

private:
    c_enum<e_ai_trait_vision, unsigned char, _ai_trait_vision_unchanged, k_ai_trait_vision_count> m_vision_traits; // 0x0
    c_enum<e_ai_trait_sound, unsigned char, _ai_trait_sound_unchanged, k_ai_trait_sound_count> m_sound_traits; // 0x1
    c_enum<e_ai_trait_luck, unsigned char, _ai_trait_luck_unchanged, k_ai_trait_luck_count> m_luck_traits; // 0x2
    c_enum<e_ai_trait_weapon, unsigned char, _ai_trait_weapon_unchanged, k_ai_trait_weapon_count> m_weapon_traits; // 0x3
    c_enum<e_ai_trait_grenade, unsigned char, _ai_trait_grenade_unchanged, k_ai_trait_grenade_count> m_grenade_traits; // 0x4
    c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count> m_equipment_drop; // 0x5
    c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count> m_assassination_immunity; // 0x6
    c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count> m_headshot_immunity; // 0x7
    c_game_engine_option_real<s_damage_resistance_option_metadata> m_damage_resistance_percentage; // 0x8
    c_game_engine_option_real<s_damage_modifier_option_metadata> m_damage_modifier_percentage; // 0x9
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __AI_TRAITS_H__


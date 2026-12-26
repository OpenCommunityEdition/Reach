/* ---------- headers */

#include "omaha\ai\ai_traits.h"
#include "omaha\ai\ai_globals.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\game_globals.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\crc.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_traits.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_ai_traits::clear(void)
{
    m_vision_traits = _ai_trait_vision_unchanged;
    m_sound_traits = _ai_trait_sound_unchanged;
    m_luck_traits = _ai_trait_luck_unchanged;
    m_weapon_traits = _ai_trait_weapon_unchanged;
    m_grenade_traits = _ai_trait_grenade_unchanged;
    m_equipment_drop = _boolean_trait_unchanged;
    m_assassination_immunity = _boolean_trait_unchanged;
    m_headshot_immunity = _boolean_trait_unchanged;
    m_damage_resistance_percentage.set_value_direct(_damage_resistance_unchanged);
    m_damage_modifier_percentage.set_value_direct(_damage_modifier_unchanged);
}

long c_ai_traits::checksum(long seed) const
{
    long hash = seed;
    long ai_vision = m_vision_traits;
    hash = fast_checksum(hash, &ai_vision);
    long sound_traits = m_sound_traits;
    hash = fast_checksum(hash, &sound_traits);
    long luck_trait = m_luck_traits;
    hash = fast_checksum(hash, &luck_trait);
    long weapon_value = m_weapon_traits;
    hash = fast_checksum(hash, &weapon_value);
    long grenade_traits = m_grenade_traits;
    hash = fast_checksum(hash, &grenade_traits);
    long equipment_drop_setting = m_equipment_drop;
    hash = fast_checksum(hash, &equipment_drop_setting);
    long assassination_immunity_setting = m_assassination_immunity;
    hash = fast_checksum(hash, &assassination_immunity_setting);
    long headshot_immunity_bool = m_headshot_immunity;
    hash = fast_checksum(hash, &headshot_immunity_bool);
    float damage_resistance_percentage = get_damage_resistance_percentage();
    hash = fast_checksum(hash, reinterpret_cast<long const *>(&damage_resistance_percentage));
    float damage_mod = get_damage_modifier_percentage();
    hash = fast_checksum(hash, reinterpret_cast<long const *>(&damage_mod));
    return hash;
}

void c_ai_traits::set_defaults(void)
{
    clear();
}

void c_ai_traits::set(s_game_engine_ai_traits const * traits, bool force)
{
    if (traits != NULL)
    {
        if (traits->vision > m_vision_traits || force)
        {
            m_vision_traits = traits->vision;
        }
        if (traits->sound > m_sound_traits || force)
        {
            m_sound_traits = traits->sound;
        }
        if (traits->luck > m_luck_traits || m_sound_traits != _ai_trait_sound_unchanged)
        {
            m_luck_traits = traits->luck;
        }
        if (traits->weapon > m_weapon_traits || force)
        {
            m_weapon_traits = traits->weapon;
        }
        if (traits->grenade > m_grenade_traits || force)
        {
            m_grenade_traits = traits->grenade;
        }
        if (traits->equipment_drop > m_equipment_drop || force)
        {
            m_equipment_drop = traits->equipment_drop;
        }
        if (traits->assassination_immunity > m_assassination_immunity || force)
        {
            m_assassination_immunity = traits->assassination_immunity;
        }
        if (traits->headshot_immunity > m_headshot_immunity || force)
        {
            m_headshot_immunity = traits->headshot_immunity;
        }
        if (traits->damage_resistance > m_damage_resistance_percentage.get_value_direct() || force)
        {
            m_damage_resistance_percentage.set_value_direct(traits->damage_resistance);
        }
        if (traits->damage_modifier > m_damage_modifier_percentage.get_value_direct() || force)
        {
            m_damage_modifier_percentage.set_value_direct(traits->damage_modifier);
        }
    }
    else if (force)
    {
        clear();
    }
}

void c_ai_traits::set(c_ai_traits const * traits, bool force)
{
    if (traits != NULL)
    {
        if (traits->m_vision_traits > m_vision_traits || force)
        {
            m_vision_traits = traits->m_vision_traits;
        }
        if (traits->m_sound_traits > m_sound_traits || force)
        {
            m_sound_traits = traits->m_sound_traits;
        }
        if (traits->m_luck_traits > m_luck_traits || force)
        {
            m_luck_traits = traits->m_luck_traits;
        }
        if (traits->m_weapon_traits > m_weapon_traits || force)
        {
            m_weapon_traits = traits->m_weapon_traits;
        }
        if (traits->m_grenade_traits > m_grenade_traits || force)
        {
            m_grenade_traits = traits->m_grenade_traits;
        }
        if (traits->m_equipment_drop > m_equipment_drop || force)
        {
            m_equipment_drop = traits->m_equipment_drop;
        }
        if (traits->m_assassination_immunity > m_assassination_immunity || force)
        {
            m_assassination_immunity = traits->m_assassination_immunity;
        }
        if (traits->m_headshot_immunity > m_headshot_immunity || force)
        {
            m_headshot_immunity = traits->m_headshot_immunity;
        }
        if (traits->m_damage_resistance_percentage.get_value_direct() > m_damage_resistance_percentage.get_value_direct() || force)
        {
            m_damage_resistance_percentage.set_value_direct(traits->m_damage_resistance_percentage.get_value_direct());
        }
        if (traits->m_damage_modifier_percentage.get_value_direct() > m_damage_modifier_percentage.get_value_direct() || force)
        {
            m_damage_modifier_percentage.set_value_direct(traits->m_damage_modifier_percentage.get_value_direct());
        }
    }
    else if (force)
    {
        clear();
    }
}

void c_ai_traits::encode(c_bitstream * packet) const
{
    packet->write_enum("ai-traits-vision", m_vision_traits);
    packet->write_enum("ai-traits-sound", m_sound_traits);
    packet->write_enum("ai-traits-luck", m_luck_traits);
    packet->write_enum("ai-traits-weapon", m_weapon_traits);
    packet->write_enum("ai-traits-grenade", m_grenade_traits);
    packet->write_enum("ai-traits-equipment-drop-setting", m_equipment_drop);
    packet->write_enum("ai-traits-assassination-immunity-setting", m_assassination_immunity);
    packet->write_enum("ai-traits-headshot-immunity-setting", m_headshot_immunity);
    m_damage_resistance_percentage.encode(packet);
    m_damage_modifier_percentage.encode(packet);
}

void c_ai_traits::decode(c_bitstream * packet)
{
    assert_tag_debug_untracked_jul_11_2011(241, packet);

    packet->read_enum_with_default("ai-traits-vision", &m_vision_traits, c_enum<e_ai_trait_vision, unsigned char, _ai_trait_vision_unchanged, k_ai_trait_vision_count>(_ai_trait_vision_unchanged));
    packet->read_enum_with_default("ai-traits-sound", &m_sound_traits, c_enum<e_ai_trait_sound, unsigned char, _ai_trait_sound_unchanged, k_ai_trait_sound_count>(_ai_trait_sound_unchanged));
    packet->read_enum_with_default("ai-traits-luck", &m_luck_traits, c_enum<e_ai_trait_luck, unsigned char, _ai_trait_luck_unchanged, k_ai_trait_luck_count>(_ai_trait_luck_unchanged));
    packet->read_enum_with_default("ai-traits-weapon", &m_weapon_traits, c_enum<e_ai_trait_weapon, unsigned char, _ai_trait_weapon_unchanged, k_ai_trait_weapon_count>(_ai_trait_weapon_unchanged));
    packet->read_enum_with_default("ai-traits-grenade", &m_grenade_traits, c_enum<e_ai_trait_grenade, unsigned char, _ai_trait_grenade_unchanged, k_ai_trait_grenade_count>(_ai_trait_grenade_unchanged));
    packet->read_enum_with_default("ai-traits-equipment-drop-setting", &m_equipment_drop, c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count>(_boolean_trait_unchanged));
    packet->read_enum_with_default("ai-traits-assassination-immunity-setting", &m_assassination_immunity, c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count>(_boolean_trait_unchanged));
    packet->read_enum_with_default("ai-traits-headshot-immunity-setting", &m_headshot_immunity, c_enum<e_boolean_trait, unsigned char, _boolean_trait_unchanged, k_boolean_trait_count>(_boolean_trait_unchanged));
    m_damage_resistance_percentage.decode(packet);
    m_damage_modifier_percentage.decode(packet);
}

s_ai_globals_trait_vision_definition const * c_ai_traits::get_vision_traits(void)
{
    s_ai_globals_trait_vision_definition const * vision_traits = NULL;
    short vision_traits_block_index = get_vision_traits_block_index();
    if (vision_traits_block_index != NONE)
    {
        s_ai_globals_data * ai_globals_data = scenario_get_game_globals() != NULL
            ? ai_globals_try_and_get_data(
                scenario_get_game_globals()->ai_globals.index == NONE
                ? NULL
                : static_cast<s_ai_globals_definition const *>(tag_get('aigl', scenario_get_game_globals()->ai_globals.index)))
            : NULL;
        assert_tag_debug_untracked_jul_11_2011(267, ai_globals_data);
        if (ai_globals_data != NULL)
        {
            if (VALID_INDEX(vision_traits_block_index, ai_globals_data->vision_traits.count))
            {
                vision_traits = static_cast<s_ai_globals_trait_vision_definition const *>(
                    tag_block_get_element_with_size(&ai_globals_data->vision_traits, vision_traits_block_index, sizeof(s_ai_globals_trait_vision_definition)));
            }
            else
            {
                generate_event(_event_error, "ai: no traits block defined for vision %d", vision_traits_block_index);
            }
        }
        else
        {
            generate_event(_event_error, "ai: no AI globals, this is bad!");
        }
    }
    return vision_traits;
}

short c_ai_traits::get_vision_traits_block_index(void) const
{
    short result = NONE;
    if (m_vision_traits != _ai_trait_vision_normal && m_vision_traits != _ai_trait_vision_unchanged)
    {
        result = static_cast<short>(m_vision_traits - 2);
    }
    return result;
}

s_ai_globals_trait_sound_definition const * c_ai_traits::get_sound_traits(void)
{
    s_ai_globals_trait_sound_definition const * sound_traits = NULL;
    short sound_traits_block_index = get_sound_traits_block_index();
    if (sound_traits_block_index != NONE)
    {
        s_ai_globals_data * ai_globals_data = scenario_get_game_globals() != NULL
            ? ai_globals_try_and_get_data(
                scenario_get_game_globals()->ai_globals.index == NONE
                ? NULL
                : static_cast<s_ai_globals_definition const *>(tag_get('aigl', scenario_get_game_globals()->ai_globals.index)))
            : NULL;
        assert_tag_debug_untracked_jul_11_2011(299, ai_globals_data);
        if (ai_globals_data != NULL)
        {
            if (VALID_INDEX(sound_traits_block_index, ai_globals_data->sound_traits.count))
            {
                sound_traits = static_cast<s_ai_globals_trait_sound_definition const *>(
                    tag_block_get_element_with_size(&ai_globals_data->sound_traits, sound_traits_block_index, sizeof(s_ai_globals_trait_sound_definition)));
            }
            else
            {
                generate_event(_event_error, "ai: no traits block defined for sound %d", sound_traits_block_index);
            }
        }
        else
        {
            generate_event(_event_error, "ai: no AI globals, this is bad!");
        }
    }
    return sound_traits;
}

short c_ai_traits::get_sound_traits_block_index(void) const
{
    short result = NONE;
    if (m_sound_traits != _ai_trait_sound_normal && m_sound_traits != _ai_trait_sound_unchanged)
    {
        result = static_cast<short>(m_sound_traits - 2);
    }
    return result;
}

s_ai_globals_trait_luck_definition const * c_ai_traits::get_luck_traits(void)
{
    s_ai_globals_trait_luck_definition const * luck_traits = NULL;
    short block_index = get_luck_traits_block_index();
    if (block_index != NONE)
    {
        s_ai_globals_data * ai_globals_data = scenario_get_game_globals() != NULL
            ? ai_globals_try_and_get_data(
                scenario_get_game_globals()->ai_globals.index == NONE
                ? NULL
                : static_cast<s_ai_globals_definition const *>(tag_get('aigl', scenario_get_game_globals()->ai_globals.index)))
            : NULL;
        assert_tag_debug_untracked_jul_11_2011(331, ai_globals_data);
        if (ai_globals_data != NULL)
        {
            if (VALID_INDEX(block_index, ai_globals_data->luck_traits.count))
            {
                luck_traits = static_cast<s_ai_globals_trait_luck_definition const *>(
                    tag_block_get_element_with_size(&ai_globals_data->luck_traits, block_index, sizeof(s_ai_globals_trait_luck_definition)));
            }
            else
            {
                generate_event(_event_error, "ai: no traits block defined for luck %d", block_index);
            }
        }
        else
        {
            generate_event(_event_error, "ai: no AI globals, this is bad!");
        }
    }
    return luck_traits;
}

short c_ai_traits::get_luck_traits_block_index(void) const
{
    short result = NONE;
    if (m_luck_traits != _ai_trait_luck_normal && m_luck_traits != _ai_trait_luck_unchanged)
    {
        result = static_cast<short>(m_luck_traits - 2);
    }
    return result;
}

c_enum<e_ai_trait_weapon, unsigned char, _ai_trait_weapon_unchanged, k_ai_trait_weapon_count> c_ai_traits::get_weapon_traits(void) const
{
    return m_weapon_traits;
}

s_ai_globals_trait_grenade_definition const * c_ai_traits::get_grenade_traits(void)
{
    s_ai_globals_trait_grenade_definition const * grenade_traits = NULL;
    short grenade_traits_block_index = get_grenade_traits_block_index();
    if (grenade_traits_block_index != NONE)
    {
        s_ai_globals_data * ai_globals_data = scenario_get_game_globals() != NULL
            ? ai_globals_try_and_get_data(
                scenario_get_game_globals()->ai_globals.index == NONE
                ? NULL
                : static_cast<s_ai_globals_definition const *>(tag_get('aigl', scenario_get_game_globals()->ai_globals.index)))
            : NULL;
        assert_tag_debug_untracked_jul_11_2011(369, ai_globals_data);
        if (ai_globals_data != NULL)
        {
            if (VALID_INDEX(grenade_traits_block_index, ai_globals_data->grenade_traits.count))
            {
                grenade_traits = static_cast<s_ai_globals_trait_grenade_definition const *>(
                    tag_block_get_element_with_size(&ai_globals_data->grenade_traits, grenade_traits_block_index, sizeof(s_ai_globals_trait_grenade_definition)));
            }
            else
            {
                generate_event(_event_error, "ai: no traits block defined for grenade %d", grenade_traits_block_index);
            }
        }
        else
        {
            generate_event(_event_error, "ai: no AI globals, this is bad!");
        }
    }
    return grenade_traits;
}

short c_ai_traits::get_grenade_traits_block_index(void) const
{
    short result = NONE;
    if (m_grenade_traits != _ai_trait_grenade_normal && m_grenade_traits != _ai_trait_grenade_unchanged)
    {
        result = static_cast<short>(m_grenade_traits - 2);
    }
    return result;
}

bool c_ai_traits::get_equipment_drop(void) const
{
    e_boolean_trait result = _boolean_trait_off;
    if (m_equipment_drop != _boolean_trait_unchanged)
    {
        result = m_equipment_drop;
    }
    return result == _boolean_trait_on;
}

bool c_ai_traits::get_assassination_immunity(void) const
{
    e_boolean_trait result = _boolean_trait_off;
    if (m_assassination_immunity != _boolean_trait_unchanged)
    {
        result = m_assassination_immunity;
    }
    return result == _boolean_trait_on;
}

bool c_ai_traits::get_headshot_immunity(void) const
{
    e_boolean_trait result = _boolean_trait_off;
    if (m_headshot_immunity != _boolean_trait_unchanged)
    {
        result = m_headshot_immunity;
    }
    return result == _boolean_trait_on;
}

float c_ai_traits::get_damage_resistance_percentage(void) const
{
    float result;
    if (m_damage_resistance_percentage.get_value_direct() == _damage_resistance_unchanged)
    {
        c_game_engine_option_real<s_damage_resistance_option_metadata> default_option;
        default_option.initialize();
        result = default_option.get_value();
    }
    else
    {
        result = m_damage_resistance_percentage.get_value();
    }
    return result;
}

float c_ai_traits::get_damage_modifier_percentage(void) const
{
    float result;
    if (m_damage_modifier_percentage.get_value_direct() == _damage_modifier_unchanged)
    {
        c_game_engine_option_real<s_damage_modifier_option_metadata> default_option;
        default_option.initialize();
        result = default_option.get_value();
    }
    else
    {
        result = m_damage_modifier_percentage.get_value();
    }
    return result;
}

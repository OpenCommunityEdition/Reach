#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_loadout_traits.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_loadout_traits.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_util.h"
#include "omaha\game\loadout_definition.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

s_loadout_palette_tag_definition const * loadout_palette_get_by_name(long name)
{
    s_loadout_palette_tag_definition const * loadout_palette = NULL;
    s_loadout_globals_tag_definition const * loadout_globals = try_and_get_loadout_globals();
    if (loadout_globals != NULL)
    {
        for (long palette_index = 0; loadout_palette == NULL && palette_index < loadout_globals->loadout_palettes.count; palette_index++)
        {
            s_loadout_palette_tag_definition const * palette = static_cast<s_loadout_palette_tag_definition const *>(
                tag_block_get_element_with_size(&loadout_globals->loadout_palettes, palette_index, sizeof(s_loadout_palette_tag_definition)));
            if (palette->name == name)
            {
                loadout_palette = palette;
            }
        }
        if (loadout_palette == NULL)
        {
            generate_event(_event_error, "player_loadouts: get_player_loadout_palette_by_name: loadout palette '%s' not found among the %i loadout palettes in tags",
                string_id_get_string_const(name),
                loadout_globals->loadout_palettes.count);
        }
    }
    else
    {
        generate_event(_event_error, "player_loadouts: get_player_loadout_palette_by_name: no loadout globals tag found");
    }
    return loadout_palette;
}

void c_loadout_traits::set(s_loadout_tag_definition const * definition)
{
    m_flags.set(_enabled_bit, true);
    set_name(definition->name);
    m_initial_primary_weapon_absolute_index = static_cast<char>(game_engine_get_multiplayer_weapon_selection_absolute_index(definition->initial_primary_weapon));
    m_initial_secondary_weapon_absolute_index = static_cast<char>(game_engine_get_multiplayer_weapon_selection_absolute_index(definition->initial_secondary_weapon));
    m_initial_equipment_absolute_index = static_cast<char>(game_engine_get_multiplayer_equipment_selection_absolute_index(definition->initial_equipment));
    m_initial_grenade_count_setting = definition->initial_grenade_count;
}

long c_loadout_traits::get_name(void) const
{
    return loadout_tag_get_loadout_name(get_name_absolute_index());
}

char c_loadout_traits::get_name_absolute_index(void) const
{
    return m_name_absolute_index;
}

void c_loadout_traits::set_name(long name)
{
    long absolute_index = loadout_tag_find_loadout_name_absolute_index(name);
    set_name_absolute_index(static_cast<char>(absolute_index));
}

long c_loadout_traits::get_initial_primary_weapon(void) const
{
    return game_engine_get_multiplayer_weapon_selection_name(get_initial_primary_weapon_absolute_index());
}

void c_loadout_traits::set_initial_primary_weapon(long weapon)
{
    short absolute_index = static_cast<short>(game_engine_get_multiplayer_weapon_selection_absolute_index(weapon));
    set_initial_primary_weapon_absolute_index(static_cast<char>(absolute_index));
}

long c_loadout_traits::get_initial_secondary_weapon(void) const
{
    return game_engine_get_multiplayer_weapon_selection_name(get_initial_secondary_weapon_absolute_index());
}

void c_loadout_traits::set_initial_secondary_weapon(long weapon)
{
    long absolute_index = game_engine_get_multiplayer_weapon_selection_absolute_index(weapon);
    set_initial_secondary_weapon_absolute_index(static_cast<char>(absolute_index));
}

long c_loadout_traits::get_initial_equipment(void) const
{
    return game_engine_get_multiplayer_equipment_selection_name(get_initial_equipment_absolute_index());
}

void c_loadout_traits::set_initial_equipment(long equipment)
{
    long absolute_index = game_engine_get_multiplayer_equipment_selection_absolute_index(equipment);
    set_initial_equipment_absolute_index(static_cast<char>(absolute_index));
}

void c_loadout_palette_traits::set(s_loadout_palette_tag_definition const * loadout_palette_definition)
{
#line 134
    assert_tag_debug_untracked_jul_11_2011(134, loadout_palette_definition->loadouts.count<=NUMBEROF(m_loadouts));
    for (long loadout_index = 0; loadout_index < loadout_palette_definition->loadouts.count; loadout_index++)
    {
        s_loadout_tag_reference const * loadout_reference = static_cast<s_loadout_tag_reference const *>(
            tag_block_get_element_with_size(&loadout_palette_definition->loadouts, loadout_index, sizeof(s_loadout_tag_reference)));
        if (loadout_reference->loadout_index != NONE)
        {
            s_loadout_globals_tag_definition const * loadout_globals = try_and_get_loadout_globals();
            if (loadout_globals != NULL)
            {
                s_loadout_tag_definition const * loadout_definition = static_cast<s_loadout_tag_definition const *>(
                    tag_block_get_element_with_size(&loadout_globals->loadouts, loadout_reference->loadout_index, sizeof(s_loadout_tag_definition)));
                m_loadouts[loadout_index].set(loadout_definition);
            }
        }
    }
}

void c_game_engine_loadout_traits::set(s_game_engine_loadout_definition const * loadout_traits_definition)
{
#line 159
    assert_tag_debug_untracked_jul_11_2011(159, loadout_traits_definition->loadout_palettes.count<=NUMBEROF(m_loadout_palettes));
    m_flags = loadout_traits_definition->flags;
    for (long palette_index = 0; palette_index < loadout_traits_definition->loadout_palettes.count; palette_index++)
    {
        s_loadout_palette_entry_definition const * palette_entry = static_cast<s_loadout_palette_entry_definition const *>(
            tag_block_get_element_with_size(&loadout_traits_definition->loadout_palettes, palette_index, sizeof(s_loadout_palette_entry_definition)));
        if (palette_entry->palette_name != k_string_id_invalid)
        {
            s_loadout_palette_tag_definition const * loadout_palette = loadout_palette_get_by_name(palette_entry->palette_name);
            if (loadout_palette != NULL)
            {
                m_loadout_palettes[palette_index].set(loadout_palette);
            }
        }
    }
}

/* ---------- private code */

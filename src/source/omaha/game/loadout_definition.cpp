#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\loadout_definition.cpp"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\game_engine_util.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\units\units.h"
#include <string.h>
#include "omaha\game\loadout_definition.h"
#include "omaha\tag_files\tag_group_definitions.h"

char * format_loadout_palette_block(long, __int64, s_tag_block *, long, char *, long);
bool postprocess_loadout_definition_block(long, void *, bool);
char * format_game_engine_loadout_palette_block(long, __int64, s_tag_block *, long, char *, long);

static s_tag_struct_legacy_vtable const loadout_definition_block_struct_definition_vtable = { 0, postprocess_loadout_definition_block };
static s_tag_struct_manual_fixup_definition const loadout_definition_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim loadout_definition_block_struct_definition_vtable_shim(
    &loadout_definition_block_struct_definition_vtable, &loadout_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const loadout_index_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const loadout_index_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim loadout_index_block_struct_definition_vtable_shim(
    &loadout_index_block_struct_definition_vtable, &loadout_index_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const loadout_name_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const loadout_name_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim loadout_name_block_struct_definition_vtable_shim(
    &loadout_name_block_struct_definition_vtable, &loadout_name_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const loadout_palette_definition_block_struct_definition_vtable = { 0, 0, 0, 0, 0, format_loadout_palette_block };
static s_tag_struct_manual_fixup_definition const loadout_palette_definition_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim loadout_palette_definition_block_struct_definition_vtable_shim(
    &loadout_palette_definition_block_struct_definition_vtable, &loadout_palette_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const loadout_globals_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const loadout_globals_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim loadout_globals_definition_struct_definition_vtable_shim(
    &loadout_globals_definition_struct_definition_vtable, &loadout_globals_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_loadout_globals_definition_vtable = {};
s_tag_group_stream_definition legacy_loadout_globals_definition_stream_definition = {};
s_tag_group_sync_definition legacy_loadout_globals_definition_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_loadout_globals_definition_vtable_shim(
    &legacy_loadout_globals_definition_vtable, &legacy_loadout_globals_definition_stream_definition,
    &legacy_loadout_globals_definition_xsync_declaration);

static s_tag_struct_legacy_vtable const game_engine_loadout_palette_entry_block_struct_definition_vtable = { 0, 0, 0, 0, 0, format_game_engine_loadout_palette_block };
static s_tag_struct_manual_fixup_definition const game_engine_loadout_palette_entry_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_engine_loadout_palette_entry_block_struct_definition_vtable_shim(
    &game_engine_loadout_palette_entry_block_struct_definition_vtable, &game_engine_loadout_palette_entry_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const game_engine_loadout_options_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const game_engine_loadout_options_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_engine_loadout_options_block_struct_definition_vtable_shim(
    &game_engine_loadout_options_block_struct_definition_vtable, &game_engine_loadout_options_block_struct_definition_manual_fixup);


char * format_loadout_palette_block(long tag_index, __int64 block_address, s_tag_block * block,
    long element_index, char * buffer, long buffer_length)
{
    s_loadout_palette_tag_definition const * palette = static_cast<s_loadout_palette_tag_definition const *>(
        tag_block_get_element_with_size(block, element_index, sizeof(s_loadout_palette_tag_definition)));
    csnzprintf(buffer, buffer_length, "%s (%i choices)", string_id_get_string_const(palette->name), palette->loadouts.count);
    return buffer;
}

bool postprocess_loadout_definition_block(long tag_index, void * element, bool for_cache_file)
{
    s_loadout_tag_definition const * loadout = static_cast<s_loadout_tag_definition const *>(element);
    if (!for_cache_file)
    {
        long primary_weapon_absolute_index = game_engine_get_multiplayer_weapon_selection_absolute_index(loadout->initial_primary_weapon);
        long secondary_weapon_absolute_index = game_engine_get_multiplayer_weapon_selection_absolute_index(loadout->initial_secondary_weapon);
        long equipment_absolute_index = game_engine_get_multiplayer_equipment_selection_absolute_index(loadout->initial_equipment);
        if (primary_weapon_absolute_index == NONE && loadout->initial_primary_weapon != _multiplayer_object_selection_string_id_none)
        {
            generate_event(_event_warning, "multiplayer:failed to find initial primary weapon %s in the global multiplayer weapon list",
                string_id_get_string_const(loadout->initial_primary_weapon));
        }
        if (secondary_weapon_absolute_index == NONE && loadout->initial_secondary_weapon != _multiplayer_object_selection_string_id_none)
        {
            generate_event(_event_warning, "multiplayer:failed to find initial secondary weapon %s in the global multiplayer weapon list",
                string_id_get_string_const(loadout->initial_secondary_weapon));
        }
        if (equipment_absolute_index == NONE && loadout->initial_equipment != _multiplayer_object_selection_string_id_none)
        {
            generate_event(_event_warning, "multiplayer:failed to find initial equipment %s in the global multiplayer equipment list",
                string_id_get_string_const(loadout->initial_equipment));
        }
    }
    return true;
}

char * format_game_engine_loadout_palette_block(long tag_index, __int64 block_address, s_tag_block * block,
    long element_index, char * buffer, long buffer_length)
{
    char const * loadout_palette_names[] =
    {
        "Spartan Tier 1", "Elite Tier 1", "Spartan Tier 2", "Elite Tier 2", "Spartan Tier 3", "Elite Tier 3"
    };
    assert_tag_debug_untracked_jul_11_2011(182, VALID_INDEX(element_index, NUMBEROF(loadout_palette_names)));
    csstrnzcpy(buffer, loadout_palette_names[element_index], buffer_length);
    return buffer;
}

void s_player_loadout::clear(void)
{
    memset(this, 0, sizeof(*this));
    for (long index = 0; index < NUMBEROF(weapons); index++)
    {
        weapons[index].definition_index = NONE;
        weapons[index].rounds_loaded = NONE;
        weapons[index].rounds_total = NONE;
    }
    equipment_definition_index = NONE;
}

void s_player_loadout_definition::clear(void)
{
    memset(this, 0, sizeof(*this));
    for (long index = 0; index < NUMBEROF(weapons); index++)
    {
        weapons[index].absolute_index = _multiplayer_object_selection_default;
        weapons[index].rounds_loaded = NONE;
        weapons[index].rounds_total = NONE;
    }
    equipment_absolute_index = _multiplayer_object_selection_default;
    unknown_34 = _multiplayer_object_selection_default;
    grenade_count = _grenade_count_map_default;
}

long loadout_tag_get_loadout_count(void)
{
    s_loadout_globals_tag_definition const * loadout_globals = try_and_get_loadout_globals();
    long count = 0;
    if (loadout_globals)
        count = loadout_globals->loadouts.count;
    return count;
}

long loadout_tag_get_loadout_palette_count(void)
{
    s_loadout_globals_tag_definition const * loadout_globals = try_and_get_loadout_globals();
    long count = 0;
    if (loadout_globals)
        count = loadout_globals->loadout_palettes.count;
    return count;
}

void loadout_resolve_loadout_internal(long primary_weapon_index, long secondary_weapon_index, long equipment_index,
    c_grenade_count_setting grenade_count, s_player_loadout * loadout)
{
    if (primary_weapon_index != _multiplayer_object_selection_unchanged)
    {
        loadout->weapons[_respawn_weapon_slot_primary].definition_index =
            game_engine_weapon_item_definition_index_from_absolute_weapons_selection_block_index(primary_weapon_index, static_cast<e_weapon_set>(_unit_weapon_set_primary));
    }
    if (secondary_weapon_index != _multiplayer_object_selection_unchanged)
    {
        loadout->weapons[_respawn_weapon_slot_secondary].definition_index =
            game_engine_weapon_item_definition_index_from_absolute_weapons_selection_block_index(secondary_weapon_index, static_cast<e_weapon_set>(_unit_weapon_set_secondary));
    }
    if (equipment_index != _multiplayer_object_selection_unchanged)
        loadout->equipment_definition_index = game_engine_get_multiplayer_equipment_definition_index(equipment_index);

    if (grenade_count == _grenade_count_map_default)
        return;
    if (grenade_count == _grenade_count_unchanged)
    {
        loadout->grenades[_grenade_type_human_fragmentation] = static_cast<unsigned char>(grenade_count_setting_get_frag_count(grenade_count));
        loadout->grenades[_grenade_type_covenant_plasma] = static_cast<unsigned char>(grenade_count_setting_get_plasma_count(grenade_count));
    }
}

bool loadout_tag_resolve_loadout(long loadout_index, s_player_loadout * out_loadout)
{
    bool success = false;
    s_loadout_globals_tag_definition const * loadout_globals = try_and_get_loadout_globals();
    if (loadout_globals)
    {
        if (VALID_INDEX(loadout_index, loadout_globals->loadouts.count))
            success = true;
        if (success && out_loadout)
        {
            s_loadout_tag_definition const * definition = static_cast<s_loadout_tag_definition const *>(
                tag_block_get_element_with_size(&loadout_globals->loadouts, loadout_index, sizeof(s_loadout_tag_definition)));
            loadout_resolve_loadout_internal(
                game_engine_get_multiplayer_weapon_selection_absolute_index(definition->initial_primary_weapon),
                game_engine_get_multiplayer_weapon_selection_absolute_index(definition->initial_secondary_weapon),
                game_engine_get_multiplayer_equipment_selection_absolute_index(definition->initial_equipment),
                definition->initial_grenade_count, out_loadout);
        }
    }
    return success;
}

bool loadout_is_enabled(e_loadout_palette_type loadout_palette_type, long loadout_index)
{
    bool enabled = false;
    if (loadout_palette_type != _loadout_palette_type_none && loadout_index != NONE)
    {
        c_loadout_traits const * traits = current_game_variant()->get_active_variant()->get_loadout_traits()->
            get_loadout_palette(loadout_palette_type)->get_loadout(loadout_index);
        if (traits->get_enabled())
            enabled = true;
    }
    return enabled;
}

bool loadout_resolve_definition(e_loadout_palette_type loadout_palette_type, long loadout_index,
    s_player_loadout_definition * out_loadout_definition)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(392, out_loadout_definition);
    if (loadout_palette_type != _loadout_palette_type_none && loadout_index != NONE)
    {
        c_loadout_traits const * traits = current_game_variant()->get_active_variant()->get_loadout_traits()->
            get_loadout_palette(loadout_palette_type)->get_loadout(loadout_index);
        if (traits->get_enabled())
        {
            long const k_loadout_name[] = { 0x12000C, 0x12000D, 0x12000E, 0x12000F, 0x120010 };
            assert_tag_debug_untracked_jul_11_2011(410, VALID_INDEX(loadout_index, NUMBEROF(k_loadout_name)));

            out_loadout_definition->name = traits->get_name();
            if (out_loadout_definition->name == 0 || out_loadout_definition->name == k_string_id_invalid)
                out_loadout_definition->name = k_loadout_name[loadout_index];

            if (traits->get_initial_primary_weapon_absolute_index() != _multiplayer_object_selection_unchanged)
            {
                out_loadout_definition->weapons[_respawn_weapon_slot_primary].absolute_index = traits->get_initial_primary_weapon_absolute_index();
                out_loadout_definition->weapons[_respawn_weapon_slot_primary].rounds_loaded = NONE;
                out_loadout_definition->weapons[_respawn_weapon_slot_primary].rounds_total = NONE;
            }
            if (traits->get_initial_secondary_weapon_absolute_index() != _multiplayer_object_selection_unchanged)
            {
                out_loadout_definition->weapons[_respawn_weapon_slot_secondary].absolute_index = traits->get_initial_secondary_weapon_absolute_index();
                out_loadout_definition->weapons[_respawn_weapon_slot_secondary].rounds_loaded = NONE;
                out_loadout_definition->weapons[_respawn_weapon_slot_secondary].rounds_total = NONE;
            }
            if (traits->get_initial_equipment_absolute_index() != _multiplayer_object_selection_unchanged)
                out_loadout_definition->equipment_absolute_index = traits->get_initial_equipment_absolute_index();
            if (traits->get_initial_grenade_count_setting() != _grenade_count_unchanged)
                out_loadout_definition->grenade_count = traits->get_initial_grenade_count_setting();
            success = true;
        }
    }
    return success;
}

long loadout_tag_get_loadout_definition_name(long loadout_index)
{
    s_loadout_globals_tag_definition const * loadout_globals = try_and_get_loadout_globals();
    long name = -1;
    if (loadout_globals && VALID_INDEX(loadout_index, loadout_globals->loadouts.count))
    {
        s_loadout_tag_definition const * definition = static_cast<s_loadout_tag_definition const *>(
            tag_block_get_element_with_size(&loadout_globals->loadouts, loadout_index, sizeof(s_loadout_tag_definition)));
        name = definition->name;
    }
    return name;
}

long loadout_tag_get_loadout_count_for_palette(long palette_index)
{
    long count = NONE;
    s_loadout_globals_tag_definition const * loadout_globals = try_and_get_loadout_globals();
    if (loadout_globals)
    {
        if (VALID_INDEX(palette_index, loadout_globals->loadout_palettes.count))
        {
            s_loadout_palette_tag_definition const * palette = static_cast<s_loadout_palette_tag_definition const *>(
                tag_block_get_element_with_size(&loadout_globals->loadout_palettes, palette_index, sizeof(s_loadout_palette_tag_definition)));
            count = palette->loadouts.count;
        }
    }
    else
    {
        generate_event(_event_error, "player_loadouts: no loadout globals tag found");
    }
    return count;
}

long loadout_tag_get_loadout_index_from_palette(long palette_index, long loadout_index)
{
    s_loadout_globals_tag_definition const * loadout_globals = try_and_get_loadout_globals();
    long result = NONE;
    if (loadout_globals)
    {
        if (VALID_INDEX(palette_index, loadout_globals->loadout_palettes.count))
        {
            s_loadout_palette_tag_definition const * palette = static_cast<s_loadout_palette_tag_definition const *>(
                tag_block_get_element_with_size(&loadout_globals->loadout_palettes, palette_index, sizeof(s_loadout_palette_tag_definition)));
            if (VALID_INDEX(loadout_index, palette->loadouts.count))
            {
                result = static_cast<s_loadout_tag_reference const *>(
                    tag_block_get_element_with_size(&palette->loadouts, loadout_index, sizeof(s_loadout_tag_reference)))->loadout_index;
            }
        }
    }
    else
    {
        generate_event(_event_error, "player_loadouts: no loadout globals tag found");
    }
    return result;
}

long loadout_tag_get_loadout_name(long loadout_name_index)
{
    s_loadout_globals_tag_definition const * loadout_globals = try_and_get_loadout_globals();
    long result = 0;
    if (loadout_globals && VALID_INDEX(loadout_name_index, loadout_globals->loadout_names.count))
    {
        s_loadout_name_tag_definition const * entry = static_cast<s_loadout_name_tag_definition const *>(
            tag_block_get_element_with_size(&loadout_globals->loadout_names, loadout_name_index, sizeof(s_loadout_name_tag_definition)));
        result = entry->display_name;
    }
    return result;
}

long loadout_tag_find_loadout_name_absolute_index(long loadout_name)
{
    s_loadout_globals_tag_definition const * loadout_globals = try_and_get_loadout_globals();
    long absolute_index = NONE;
    if (loadout_globals)
    {
        for (long index = 0; index < loadout_globals->loadout_names.count; index++)
        {
            s_loadout_name_tag_definition const * entry = static_cast<s_loadout_name_tag_definition const *>(
                tag_block_get_element_with_size(&loadout_globals->loadout_names, index, sizeof(s_loadout_name_tag_definition)));
            if (entry->display_name == loadout_name)
                absolute_index = index;
        }
    }
    return absolute_index;
}

s_loadout_globals_tag_definition const * try_and_get_loadout_globals(void)
{
    s_game_globals const * game_globals = static_cast<s_game_globals const *>(
        tag_get(GAME_GLOBALS_DEFINITION_TAG, global_scenario_game_globals_index_get()));
    long index = game_globals ? game_globals->loadout_globals.index : NONE;
    return index == NONE ? NULL :
        static_cast<s_loadout_globals_tag_definition const *>(tag_get('lgtd', index));
}


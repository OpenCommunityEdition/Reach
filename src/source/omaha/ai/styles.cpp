#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\styles.cpp"

/* ---------- headers */

#include "omaha\ai\styles.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\behavior.h"
#include "omaha\ai\character_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\runtime_platform.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable const behavior_names_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const behavior_names_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim behavior_names_block_struct_definition_vtable_shim(
    &behavior_names_block_struct_definition_legacy_vtable,
    &behavior_names_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const style_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const style_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim style_struct_definition_vtable_shim(
    &style_struct_definition_legacy_vtable,
    &style_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_style_vtable = { style_postprocess };
s_tag_group_stream_definition legacy_style_stream_definition;
s_tag_group_sync_definition legacy_style_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_style_vtable_shim(
    &legacy_style_vtable,
    &legacy_style_stream_definition,
    &legacy_style_xsync_declaration);

static s_tag_struct_legacy_vtable const style_palette_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const style_palette_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim style_palette_block_struct_definition_vtable_shim(
    &style_palette_block_struct_definition_legacy_vtable,
    &style_palette_block_struct_definition_manual_fixup);

/* ---------- public code */

bool style_postprocess(long tag_index, bool for_editor)
{
    short index;
    style_definition * definition = static_cast<style_definition *>(tag_get(STYLE_DEFINITION_TAG, tag_index));
    c_big_flags<256> matched_behaviors;

    if (definition->behavior_names.count > 0)
    {
        c_big_flags<256> new_behaviors;
        for (index = 0; index < definition->behavior_names.count; index++)
        {
            style_behavior_name * behavior_name = static_cast<style_behavior_name *>(tag_block_get_element_with_size(&definition->behavior_names, index, sizeof(style_behavior_name)));
            for (short behavior_index = 0; behavior_index < k_behavior_count; behavior_index++)
            {
                if (ascii_stricmp(behavior_name->name, behavior_names[behavior_index]) == 0)
                {
                    if (definition->behaviors.test(index))
                    {
                        new_behaviors.set(behavior_index, true);
                    }
                    matched_behaviors.set(behavior_index, true);
                    break;
                }
            }
        }

        for (index = 0; index < k_behavior_count; index++)
        {
            if (!matched_behaviors.test(index))
            {
                bool enabled = (definition->control_flags & (1 << _style_new_behaviors_default_to_on_bit)) != 0 || global_behavior_info[index].default_enabled;
                new_behaviors.set(index, enabled);
            }
        }

        for (index = 0; index < definition->behavior_names.count; index++)
        {
            style_behavior_name * behavior_name = static_cast<style_behavior_name *>(tag_block_get_element_with_size(&definition->behavior_names, index, sizeof(style_behavior_name)));
            if (!matched_behaviors.test(_enter_vehicle_behavior) && ascii_stricmp(behavior_name->name, "vehicle") == 0)
            {
                new_behaviors.set(_enter_vehicle_behavior, definition->behaviors.test(index));
                matched_behaviors.set(_enter_vehicle_behavior, true);
            }
        }

        definition->behaviors = new_behaviors;
    }
    else
    {
        matched_behaviors.set_all();
    }

    if (runtime_platform_building_for_cache_file())
    {
        tag_block_resize(&definition->behavior_names, 0);
    }
    else
    {
        tag_block_resize(&definition->behavior_names, k_behavior_count);
        for (index = 0; index < k_behavior_count; index++)
        {
            style_behavior_name * behavior_name = static_cast<style_behavior_name *>(tag_block_get_element_with_size(&definition->behavior_names, index, sizeof(style_behavior_name)));
            csstrnzcpy(behavior_name->name, behavior_names[index], sizeof(behavior_name->name));
        }
    }

    definition->behaviors.set(_cure_isolation_behavior, true);
    definition->behaviors.set(_null_behavior, true);
    definition->behaviors.set(_null_discrete_behavior, true);
    definition->behaviors.set(_activity_default_behavior, true);
    definition->behaviors.set(_go_to_behavior, true);
    definition->behaviors.set(_interruptable_control_behavior, true);
    definition->behaviors.set(_arrange_sync_action_behavior, true);

    return true;
}

long style_get_by_name(char const * style_name)
{
    scenario * current_scenario = global_scenario_get();
    long result = NONE;

    for (short palette_index = 0; palette_index < current_scenario->style_palette.count; palette_index++)
    {
        style_palette_entry * entry = static_cast<style_palette_entry *>(tag_block_get_element_with_size(&current_scenario->style_palette, palette_index, sizeof(style_palette_entry)));
        style_definition * style = static_cast<style_definition *>(tag_get(STYLE_DEFINITION_TAG, entry->reference.index));
        if (ascii_stricmp(style->name, style_name) == 0)
        {
            result = entry->reference.index;
            break;
        }
    }

    return result;
}

long style_get_valid(long actor_index)
{
    long style_index = NONE;
    actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
    s_character_definition_iterator iterator;
    long character_definition_index = actor->character_definition_index;

    character_definition_iterator_new(&iterator, actor_index);
    while ((character_definition_index = character_definition_iterator_next(&iterator)) != NONE)
    {
        character_definition * character = static_cast<character_definition *>(tag_get(CHARACTER_DEFINITION_TAG, character_definition_index));
        if (character->style_index != NONE)
        {
            style_index = character->style_index;
            break;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(273, style_index!=NONE);

    return style_index;
}

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_map_variant_definitions.cpp"

/* ---------- headers */

#include "omaha\scenario\scenario_map_variant_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "core\corelib\cseries\cseries_events.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable map_variant_object_variant_block_struct_definition_legacy_vtable = { NULL, postprocess_map_variant_object_variant };
static s_tag_struct_manual_fixup_definition map_variant_object_variant_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim map_variant_object_variant_block_struct_definition_vtable_shim(&map_variant_object_variant_block_struct_definition_legacy_vtable, &map_variant_object_variant_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable map_variant_palette_entry_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition map_variant_palette_entry_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim map_variant_palette_entry_block_struct_definition_vtable_shim(&map_variant_palette_entry_block_struct_definition_legacy_vtable, &map_variant_palette_entry_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable map_variant_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition map_variant_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim map_variant_palette_block_struct_definition_vtable_shim(&map_variant_palette_block_struct_definition_legacy_vtable, &map_variant_palette_block_struct_definition_manual_fixup);

/* ---------- public code */

bool postprocess_map_variant_object_variant(long tag_index, void * data, bool for_editor)
{
    if (!for_editor)
    {
        s_map_variant_object_variant * object_variant = static_cast<s_map_variant_object_variant *>(data);
        if (object_variant->object.index != NONE)
        {
            object_definition * definition = static_cast<object_definition *>(tag_get(OBJECT_DEFINITION_TAG, object_variant->object.index));
            if (definition->object.multiplayer_object.count == 0)
            {
                generate_event(_event_error, "map_variant:tag '%s' doesn't have multiplayer properties!  removing it from the map variant palette", tag_get_name(object_variant->object.index));
                tag_reference_clear(&object_variant->object);
            }
        }
    }

    return true;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_struct_definition map_variant_palette_block_struct_definition; // "?map_variant_palette_block_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_block_definition map_variant_palette_block; // "?map_variant_palette_block@@3Us_tag_block_definition@@A"

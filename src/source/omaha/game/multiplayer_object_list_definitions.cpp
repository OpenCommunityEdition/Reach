/* ---------- headers */

#include "omaha/cseries/cseries.h"
#include "omaha/game/multiplayer_object_list_definitions.h"
#include "omaha/game/game_globals.h"
#include "omaha/math/random_math.h"
#include "omaha/main/levels.h"
#include "omaha/scenario/scenario.h"
#include "omaha/tag_files/files.h"
#include "omaha/tag_files/string_ids.h"
#include "omaha/tag_files/tag_group_definitions.h"
#include "omaha/tag_files/tag_field_locator.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\multiplayer_object_list_definitions.cpp"

/* ---------- constants */

enum
{
    _remap_none = -1,
    _remap_default = -2,
    _remap_random = -3,
    _remap_name_none = 333,
    _remap_name_default = 1,
    _remap_name_random = 0x120003
};

/* ---------- prototypes */

extern void output_message(char const * format, ...);
extern bool resolve_weak_tag_reference(s_tag_reference * reference);

static long find_multiplayer_object_collection_entry_index_by_name(s_tag_block const * types, s_tag_block const * collection, long name);
static long find_multiplayer_object_absolute_index_by_tag_index(s_tag_block const * types, s_tag_block const * collection, long tag_index);
static long find_multiplayer_object_name_by_tag_index(s_tag_block const * types, s_tag_block const * collection, long tag_index);
static s_multiplayer_object_collection_entry const * find_multiplayer_object_collection_entry_by_tag_index(s_tag_block const * types, s_tag_block const * collection, long tag_index);
static long find_multiplayer_object_loadout_menu_sprite_frame_by_tag_index(s_tag_block const * types, s_tag_block const * collection, long tag_index);
static long get_remap_table_index_by_name(long name, s_tag_block const * tables, char const * type);
static long find_multiplayer_object_remap_table_by_name(s_tag_block const * tables, long name);
static long get_special_remap_table_index_by_name(long name);
static long get_remap_table_name(long index, s_tag_block const * tables);
static long remap_object_definition_index(long definition_index, s_tag_block const * remap_table_block, long table_index, s_tag_block const * object_collection_block, s_tag_block const * types);
static long get_random_object_definition_index_from_collection(s_tag_block const * collection, s_tag_block const * types);
static long remap_object_definition_index_with_table(long definition_index, s_multiplayer_object_remap_table const * table, s_tag_block const * collection, s_tag_block const * types);
static bool resolve_multiplayer_weapon_collection_block(long tag_index, s_tag_field const * field, void const * block_index_reference, void const * element_address, __int64 locator, s_tag_block_resolve_custom_result * out_resolve_result);
static bool resolve_multiplayer_vehicle_collection_block(long tag_index, s_tag_field const * field, void const * block_index_reference, void const * element_address, __int64 locator, s_tag_block_resolve_custom_result * out_resolve_result);
static bool block_definition_can_match_multiplayer_object_collection_block(s_tag_field const * field, s_tag_block_definition const * definition);

/* ---------- globals */

static s_tag_struct_legacy_vtable const multiplayer_object_type_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const multiplayer_object_type_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim multiplayer_object_type_block_struct_definition_vtable_shim(
    &multiplayer_object_type_block_struct_definition_vtable,
    &multiplayer_object_type_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const multiplayer_object_collection_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const multiplayer_object_collection_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim multiplayer_object_collection_block_struct_definition_vtable_shim(
    &multiplayer_object_collection_block_struct_definition_vtable,
    &multiplayer_object_collection_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const multiplayer_weapon_remap_table_entry_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const multiplayer_weapon_remap_table_entry_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim multiplayer_weapon_remap_table_entry_block_struct_definition_vtable_shim(
    &multiplayer_weapon_remap_table_entry_block_struct_definition_vtable,
    &multiplayer_weapon_remap_table_entry_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const multiplayer_vehicle_remap_table_entry_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const multiplayer_vehicle_remap_table_entry_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim multiplayer_vehicle_remap_table_entry_block_struct_definition_vtable_shim(
    &multiplayer_vehicle_remap_table_entry_block_struct_definition_vtable,
    &multiplayer_vehicle_remap_table_entry_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const multiplayer_weapon_remap_table_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const multiplayer_weapon_remap_table_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim multiplayer_weapon_remap_table_block_struct_definition_vtable_shim(
    &multiplayer_weapon_remap_table_block_struct_definition_vtable,
    &multiplayer_weapon_remap_table_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const multiplayer_vehicle_remap_table_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const multiplayer_vehicle_remap_table_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim multiplayer_vehicle_remap_table_block_struct_definition_vtable_shim(
    &multiplayer_vehicle_remap_table_block_struct_definition_vtable,
    &multiplayer_vehicle_remap_table_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const multiplayer_object_type_list_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const multiplayer_object_type_list_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim multiplayer_object_type_list_struct_definition_vtable_shim(
    &multiplayer_object_type_list_struct_definition_vtable,
    &multiplayer_object_type_list_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_multiplayer_object_type_list_vtable = {};
s_tag_group_stream_definition legacy_multiplayer_object_type_list_stream_definition = {};
s_tag_group_sync_definition legacy_multiplayer_object_type_list_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_multiplayer_object_type_list_vtable_shim(
    &legacy_multiplayer_object_type_list_vtable,
    &legacy_multiplayer_object_type_list_stream_definition,
    &legacy_multiplayer_object_type_list_xsync_declaration);

s_tag_reference_definition global_multiplayer_object_type_list_reference = { 0, MULTIPLAYER_OBJECT_TYPE_LIST_TAG };
static s_tag_reference_definition multiplayer_object_reference = { 1, 'obje' };
static s_tag_field const multiplayer_object_type_fields[] =
{
    { _field_explanation, "WARNING", "This block is readonly because adding, removing, reordering, or renaming elements after we ship a map pack will completely break the game.  And I will punch you.  Hard.  In the face." },
    { _field_string_id, "name^*" },
    { _field_tag_reference, "object", &multiplayer_object_reference },
    { _field_terminator }
};

static s_tag_struct_definition multiplayer_object_type_block_struct_definition =
{
    "multiplayer_object_type_block", "multiplayer_object_type_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 823,
    { { 0x817E82BA, 0xFCB54E3E, 0x81A64345, 0x9EDA7B38 } },
    multiplayer_object_type_fields, sizeof(s_multiplayer_object_type), "sizeof(s_multiplayer_object_type)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &multiplayer_object_type_block_struct_definition_vtable_shim
};

static s_tag_block_definition multiplayer_object_type_block =
{
    "multiplayer_object_type_block", "multiplayer_object_type_block",
    k_multiplayer_object_type_maximum_count, "k_multiplayer_object_type_maximum_count",
    &multiplayer_object_type_block_struct_definition
};

static s_tag_field const multiplayer_object_collection_fields[] =
{
    { _field_long_block_index, "object type^", &multiplayer_object_type_block },
    { _field_string_id, "object description" },
    { _field_real, "random weight" },
    { _field_long_integer, "loadout menu sprite frame" },
    { _field_terminator }
};

static s_tag_struct_definition multiplayer_object_collection_block_struct_definition =
{
    "multiplayer_object_collection_block", "multiplayer_object_collection_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 838,
    { { 0x8E221E91, 0x46EA4375, 0x90D5D964, 0xD0A95CB8 } },
    multiplayer_object_collection_fields, sizeof(s_multiplayer_object_collection_entry), "sizeof(s_multiplayer_object_collection_entry)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &multiplayer_object_collection_block_struct_definition_vtable_shim
};

static s_tag_block_definition multiplayer_object_collection_block =
{
    "multiplayer_object_collection_block", "multiplayer_object_collection_block",
    k_multiplayer_object_type_maximum_count, "k_multiplayer_object_type_maximum_count",
    &multiplayer_object_collection_block_struct_definition
};

static s_multiplayer_collection_search_definition const multiplayer_weapon_collection_search_definition =
{
    "multiplayer_weapon_collection_search_definition",
    resolve_multiplayer_weapon_collection_block,
    block_definition_can_match_multiplayer_object_collection_block
};

static s_tag_field const multiplayer_weapon_remap_table_entry_fields[] =
{
    { static_cast<e_tag_field>(49), "from object", &multiplayer_weapon_collection_search_definition },
    { static_cast<e_tag_field>(49), "to object", &multiplayer_weapon_collection_search_definition },
    { _field_terminator }
};

static s_tag_struct_definition multiplayer_weapon_remap_table_entry_block_struct_definition =
{
    "multiplayer_weapon_remap_table_entry_block", "multiplayer_weapon_remap_table_entry_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 914,
    { { 0x4C7E7EBC, 0xBF9D4357, 0x8BACB076, 0x3DFC779A } },
    multiplayer_weapon_remap_table_entry_fields, sizeof(s_multiplayer_object_remap_table_entry), "sizeof(s_multiplayer_object_remap_table_entry)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &multiplayer_weapon_remap_table_entry_block_struct_definition_vtable_shim
};

static s_tag_block_definition multiplayer_weapon_remap_table_entry_block =
{
    "multiplayer_weapon_remap_table_entry_block", "multiplayer_weapon_remap_table_entry_block",
    k_maximum_number_of_multiplayer_remap_table_entries, "k_maximum_number_of_multiplayer_remap_table_entries",
    &multiplayer_weapon_remap_table_entry_block_struct_definition
};

static s_multiplayer_collection_search_definition const multiplayer_vehicle_collection_search_definition =
{
    "multiplayer_vehicle_collection_search_definition",
    resolve_multiplayer_vehicle_collection_block,
    block_definition_can_match_multiplayer_object_collection_block
};

static s_tag_field const multiplayer_vehicle_remap_table_entry_fields[] =
{
    { static_cast<e_tag_field>(49), "from object", &multiplayer_vehicle_collection_search_definition },
    { static_cast<e_tag_field>(49), "to object", &multiplayer_vehicle_collection_search_definition },
    { _field_terminator }
};

static s_tag_struct_definition multiplayer_vehicle_remap_table_entry_block_struct_definition =
{
    "multiplayer_vehicle_remap_table_entry_block", "multiplayer_vehicle_remap_table_entry_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 927,
    { { 0xFD90B365, 0x80804E2F, 0xB147502F, 0x907D75DB } },
    multiplayer_vehicle_remap_table_entry_fields, sizeof(s_multiplayer_object_remap_table_entry), "sizeof(s_multiplayer_object_remap_table_entry)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &multiplayer_vehicle_remap_table_entry_block_struct_definition_vtable_shim
};

static s_tag_block_definition multiplayer_vehicle_remap_table_entry_block =
{
    "multiplayer_vehicle_remap_table_entry_block", "multiplayer_vehicle_remap_table_entry_block",
    k_maximum_number_of_multiplayer_remap_table_entries, "k_maximum_number_of_multiplayer_remap_table_entries",
    &multiplayer_vehicle_remap_table_entry_block_struct_definition
};

static s_tag_field const multiplayer_weapon_remap_table_fields[] =
{
    { _field_string_id, "name^" },
    { _field_block, "remap table", &multiplayer_weapon_remap_table_entry_block },
    { _field_terminator }
};

static s_tag_struct_definition multiplayer_weapon_remap_table_block_struct_definition =
{
    "multiplayer_weapon_remap_table_block", "multiplayer_weapon_remap_table_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 940,
    { { 0x5D3D9F30, 0x90004CB3, 0x96C20653, 0x745D3F42 } },
    multiplayer_weapon_remap_table_fields, sizeof(s_multiplayer_object_remap_table), "sizeof(s_multiplayer_object_remap_table)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &multiplayer_weapon_remap_table_block_struct_definition_vtable_shim
};

static s_tag_block_definition multiplayer_weapon_remap_table_block =
{
    "multiplayer_weapon_remap_table_block", "multiplayer_weapon_remap_table_block",
    k_maximum_number_of_multiplayer_weapon_sets, "k_maximum_number_of_multiplayer_weapon_sets",
    &multiplayer_weapon_remap_table_block_struct_definition
};

static s_tag_field const multiplayer_vehicle_remap_table_fields[] =
{
    { _field_string_id, "name^" },
    { _field_block, "remap table", &multiplayer_vehicle_remap_table_entry_block },
    { _field_terminator }
};

static s_tag_struct_definition multiplayer_vehicle_remap_table_block_struct_definition =
{
    "multiplayer_vehicle_remap_table_block", "multiplayer_vehicle_remap_table_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 952,
    { { 0xFCC3A7AF, 0x57C246DD, 0x85D85E79, 0x8FA0C8A0 } },
    multiplayer_vehicle_remap_table_fields, sizeof(s_multiplayer_object_remap_table), "sizeof(s_multiplayer_object_remap_table)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &multiplayer_vehicle_remap_table_block_struct_definition_vtable_shim
};

static s_tag_block_definition multiplayer_vehicle_remap_table_block =
{
    "multiplayer_vehicle_remap_table_block", "multiplayer_vehicle_remap_table_block",
    k_maximum_number_of_multiplayer_weapon_sets, "k_maximum_number_of_multiplayer_weapon_sets",
    &multiplayer_vehicle_remap_table_block_struct_definition
};

static s_tag_field const multiplayer_object_type_list_fields[] =
{
    { _field_explanation, "MEGALO", "After changing this tag you will need to run the tool command multiplayer-generate-global-object-type-list (once) and rebuild the .mapinfo file for each multiplayer scenario in order to use the new objects in megalo" },
    { _field_block, "object types*", &multiplayer_object_type_block },
    { _field_block, "weapons", &multiplayer_object_collection_block },
    { _field_block, "vehicles", &multiplayer_object_collection_block },
    { _field_block, "grenades", &multiplayer_object_collection_block },
    { _field_block, "equipment", &multiplayer_object_collection_block },
    { _field_explanation, "REMAPPING TABLES", "Note - if a remap table has a single element whose 'from' is NONE, then every object will be remapped to the 'to' object" },
    { _field_block, "weapon remapping", &multiplayer_weapon_remap_table_block },
    { _field_block, "vehicle remapping", &multiplayer_vehicle_remap_table_block },
    { _field_long_integer, "random weapon menu sprite frame" },
    { _field_long_integer, "random equipment menu sprite frame" },
    { _field_terminator }
};

static s_tag_struct_definition multiplayer_object_type_list_struct_definition =
{
    "multiplayer_object_type_list_struct_definition", "multiplayer_object_type_list_struct_definition", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 969,
    { { 0x85887EB3, 0x26F44812, 0x81B36A2A, 0x51B63FC9 } },
    multiplayer_object_type_list_fields, sizeof(s_multiplayer_object_type_list), "sizeof(s_multiplayer_object_type_list)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &multiplayer_object_type_list_struct_definition_vtable_shim
};

s_tag_block_definition multiplayer_object_type_list_block =
{
    "multiplayer_object_type_list_block", "multiplayer_object_type_list_block",
    1, "1",
    &multiplayer_object_type_list_struct_definition
};

s_tag_group multiplayer_object_type_list_group =
{
    "multiplayer_object_type_list", 3, MULTIPLAYER_OBJECT_TYPE_LIST_TAG, -1, 1, false,
    &legacy_multiplayer_object_type_list_vtable_shim, &multiplayer_object_type_list_block
};

/* ---------- public code */

long s_multiplayer_object_type_list::get_total_object_type_count(void) const
{
    return object_types.count;
}

long s_multiplayer_object_type_list::find_multiplayer_object_type_index_by_name(long name) const
{
    long result = NONE;
    for (long index = 0; index < get_total_object_type_count(); index++)
    {
        s_multiplayer_object_type const * object_type = get_multiplayer_object_type(index);
        if (name == object_type->name)
        {
            result = index;
            break;
        }
    }
    return result;
}

s_multiplayer_object_type const * s_multiplayer_object_type_list::find_multiplayer_object_type_by_name(long name) const
{
    s_multiplayer_object_type const * object_type = NULL;
    long index = find_multiplayer_object_type_index_by_name(name);
    if (index != NONE)
        object_type = get_multiplayer_object_type(index);
    return object_type;
}

s_multiplayer_object_type const * s_multiplayer_object_type_list::get_multiplayer_object_type(long object_type_index) const
{
    return static_cast<s_multiplayer_object_type const *>(tag_block_get_element_with_size(&object_types, object_type_index, sizeof(s_multiplayer_object_type)));
}

s_multiplayer_object_type * s_multiplayer_object_type_list::get_multiplayer_object_type(long object_type_index)
{
    return static_cast<s_multiplayer_object_type *>(tag_block_get_element_with_size(&object_types, object_type_index, sizeof(s_multiplayer_object_type)));
}

long s_multiplayer_object_type_list::get_multiplayer_weapon_count(void) const
{
    return weapons.count;
}

s_multiplayer_object_collection_entry const * s_multiplayer_object_type_list::get_multiplayer_weapon(long absolute_index) const
{
    return static_cast<s_multiplayer_object_collection_entry const *>(tag_block_get_element_with_size(&weapons, absolute_index, sizeof(s_multiplayer_object_collection_entry)));
}

long s_multiplayer_object_type_list::find_multiplayer_weapon_index_by_name(long name) const
{
    return find_multiplayer_object_collection_entry_index_by_name(&object_types, &weapons, name);
}

long s_multiplayer_object_type_list::find_multiplayer_weapon_absolute_index_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_absolute_index_by_tag_index(&object_types, &weapons, tag_index);
}

long s_multiplayer_object_type_list::find_multiplayer_weapon_name_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_name_by_tag_index(&object_types, &weapons, tag_index);
}

s_multiplayer_object_collection_entry const * s_multiplayer_object_type_list::find_multiplayer_weapon_object_collection_entry_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_collection_entry_by_tag_index(&object_types, &weapons, tag_index);
}

long s_multiplayer_object_type_list::find_multiplayer_weapon_loadout_menu_sprite_frame_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_loadout_menu_sprite_frame_by_tag_index(&object_types, &weapons, tag_index);
}

long s_multiplayer_object_type_list::get_multiplayer_vehicle_count(void) const
{
    return vehicles.count;
}

s_multiplayer_object_collection_entry const * s_multiplayer_object_type_list::get_multiplayer_vehicle(long absolute_index) const
{
    return static_cast<s_multiplayer_object_collection_entry const *>(tag_block_get_element_with_size(&vehicles, absolute_index, sizeof(s_multiplayer_object_collection_entry)));
}

long s_multiplayer_object_type_list::find_multiplayer_vehicle_index_by_name(long name) const
{
    return find_multiplayer_object_collection_entry_index_by_name(&object_types, &vehicles, name);
}

long s_multiplayer_object_type_list::find_multiplayer_vehicle_absolute_index_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_absolute_index_by_tag_index(&object_types, &vehicles, tag_index);
}

long s_multiplayer_object_type_list::find_multiplayer_vehicle_name_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_name_by_tag_index(&object_types, &vehicles, tag_index);
}

s_multiplayer_object_collection_entry const * s_multiplayer_object_type_list::find_multiplayer_vehicle_object_collection_entry_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_collection_entry_by_tag_index(&object_types, &vehicles, tag_index);
}

long s_multiplayer_object_type_list::find_multiplayer_vehicle_loadout_menu_sprite_frame_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_loadout_menu_sprite_frame_by_tag_index(&object_types, &vehicles, tag_index);
}

long s_multiplayer_object_type_list::find_multiplayer_grenade_name_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_name_by_tag_index(&object_types, &grenades, tag_index);
}

s_multiplayer_object_collection_entry const * s_multiplayer_object_type_list::find_multiplayer_grenade_object_collection_entry_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_collection_entry_by_tag_index(&object_types, &grenades, tag_index);
}

long s_multiplayer_object_type_list::find_multiplayer_grenade_loadout_menu_sprite_frame_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_loadout_menu_sprite_frame_by_tag_index(&object_types, &grenades, tag_index);
}

long s_multiplayer_object_type_list::get_multiplayer_equipment_count(void) const
{
    return equipment.count;
}

s_multiplayer_object_collection_entry const * s_multiplayer_object_type_list::get_multiplayer_equipment(long absolute_index) const
{
    return static_cast<s_multiplayer_object_collection_entry const *>(tag_block_get_element_with_size(&equipment, absolute_index, sizeof(s_multiplayer_object_collection_entry)));
}

long s_multiplayer_object_type_list::find_multiplayer_equipment_index_by_name(long name) const
{
    return find_multiplayer_object_collection_entry_index_by_name(&object_types, &equipment, name);
}

long s_multiplayer_object_type_list::find_multiplayer_equipment_absolute_index_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_absolute_index_by_tag_index(&object_types, &equipment, tag_index);
}

long s_multiplayer_object_type_list::find_multiplayer_equipment_name_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_name_by_tag_index(&object_types, &equipment, tag_index);
}

s_multiplayer_object_collection_entry const * s_multiplayer_object_type_list::find_multiplayer_equipment_object_collection_entry_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_collection_entry_by_tag_index(&object_types, &equipment, tag_index);
}

long s_multiplayer_object_type_list::find_multiplayer_equipment_loadout_menu_sprite_frame_by_tag_index(long tag_index) const
{
    return find_multiplayer_object_loadout_menu_sprite_frame_by_tag_index(&object_types, &equipment, tag_index);
}

s_multiplayer_object_type_list const * try_and_get_global_multiplayer_object_type_list(void)
{
    s_multiplayer_object_type_list const * result = NULL;
    s_game_globals const * globals = scenario_try_and_get_game_globals();
    scenario const * map = global_scenario_try_and_get();
    // The scenario override reference starts at 0x248.
    if (map && reinterpret_cast<s_tag_reference const *>(map->pad_248)->index != NONE)
        result = static_cast<s_multiplayer_object_type_list const *>(tag_get(MULTIPLAYER_OBJECT_TYPE_LIST_TAG, reinterpret_cast<s_tag_reference const *>(map->pad_248)->index));
    else if (globals && globals->multiplayer_object_type_list.index != NONE)
        result = static_cast<s_multiplayer_object_type_list const *>(tag_get(MULTIPLAYER_OBJECT_TYPE_LIST_TAG, globals->multiplayer_object_type_list.index));
    return result;
}

long multiplayer_get_weapon_set_index_by_name(long name)
{
    s_multiplayer_object_type_list const * list = try_and_get_global_multiplayer_object_type_list();
    return get_remap_table_index_by_name(name, list == NULL ? NULL : &list->weapon_remapping, "weapon");
}

long multiplayer_get_weapon_set_name(long index)
{
    s_multiplayer_object_type_list const * list = try_and_get_global_multiplayer_object_type_list();
    return get_remap_table_name(index, list == NULL ? NULL : &list->weapon_remapping);
}

long multiplayer_get_vehicle_set_index_by_name(long name)
{
    s_multiplayer_object_type_list const * list = try_and_get_global_multiplayer_object_type_list();
    return get_remap_table_index_by_name(name, list == NULL ? NULL : &list->vehicle_remapping, "vehicle");
}

long multiplayer_get_vehicle_set_name(long index)
{
    s_multiplayer_object_type_list const * list = try_and_get_global_multiplayer_object_type_list();
    return get_remap_table_name(index, list == NULL ? NULL : &list->vehicle_remapping);
}

long multiplayer_remap_weapon_definition_index(long definition_index, long table_index)
{
    s_multiplayer_object_type_list const * list = try_and_get_global_multiplayer_object_type_list();
    return list == NULL
        ? remap_object_definition_index(definition_index, NULL, table_index, NULL, NULL)
        : remap_object_definition_index(definition_index, &list->weapon_remapping, table_index, &list->weapons, &list->object_types);
}

long multiplayer_remap_vehicle_definition_index(long definition_index, long table_index)
{
    s_multiplayer_object_type_list const * list = try_and_get_global_multiplayer_object_type_list();
    return list == NULL
        ? remap_object_definition_index(definition_index, NULL, table_index, NULL, NULL)
        : remap_object_definition_index(definition_index, &list->vehicle_remapping, table_index, &list->vehicles, &list->object_types);
}

void multiplayer_object_type_list_dump_bitvector_for_scenario(void)
{
    s_multiplayer_object_type_list const * list = try_and_get_global_multiplayer_object_type_list();
    if (list)
    {
        s_file_reference output_file;
        c_big_flags_typed_no_init<long, k_multiplayer_object_type_maximum_count> bitvector;
        bitvector.clear();
        for (long index = 0; index < list->get_total_object_type_count(); index++)
        {
            s_multiplayer_object_type const * entry = list->get_multiplayer_object_type(index);
            bool valid = entry->object.index != NONE;
            if (valid)
                bitvector.set(index, true);
            output_message("%4d %-32s %d", index, string_id_get_string_const(entry->name), valid);
        }

        file_reference_create_from_path(&output_file, "multiplayer_object_types.bin", false);
        if (file_create(&output_file))
        {
            unsigned long error;
            if (file_open(&output_file, 2, &error))
            {
                unsigned long * end = bitvector.get_writeable_bits_direct() + sizeof(bitvector) / sizeof(unsigned long);
                for (unsigned long * word = bitvector.get_writeable_bits_direct(); word != end; word++)
                    *word = (*word >> 24) | ((*word >> 8) & 0xFF00) | ((*word << 8) & 0xFF0000) | (*word << 24);
                file_write(&output_file, sizeof(bitvector), &bitvector);
                file_close(&output_file);
            }
            else
            {
                generate_event(_event_error, "multiplayer:generate_scenario_object_type_bitvector: failed to open output file with code %d", error);
            }
        }
    }
}

bool multiplayer_object_type_list_verify_mapinfo_for_scenario(void)
{
    bool valid = true;
    s_multiplayer_object_type_list const * list = try_and_get_global_multiplayer_object_type_list();
    s_level_datum level;
    if (list && levels_try_and_get_multiplayer_map(*reinterpret_cast<e_map_id const *>(&global_scenario_get()->pad_000[12]), &level))
    {
        for (long index = 0; index < list->get_total_object_type_count(); index++)
        {
            s_multiplayer_object_type const * object = list->get_multiplayer_object_type(index);
            bool in_scenario = object->object.index != NONE;
            {
                bool in_mapinfo = level.multiplayer_object_types.test(index);
                if (in_scenario != in_mapinfo)
                {
                    generate_event(_event_critical, "multiplayer: object type bitvector mismatch: %d. scenario(%d) mapinfo(%d) - %s", index, in_scenario, in_mapinfo, string_id_get_string_const(object->name));
                    valid = false;
                }
            }
        }
        if (valid)
            output_message("mapinfo matches scenario correctly! good job!");
    }
    return valid;
}

/* ---------- private code */

static long find_multiplayer_object_collection_entry_index_by_name(s_tag_block const * types, s_tag_block const * collection, long name)
{
    long result = NONE;
    for (long index = 0; index < collection->count; index++)
    {
        s_multiplayer_object_collection_entry const * entry = static_cast<s_multiplayer_object_collection_entry const *>(tag_block_get_element_with_size(collection, index, sizeof(s_multiplayer_object_collection_entry)));
        if (entry->object_type_index != NONE)
        {
            s_multiplayer_object_type const * object_type = static_cast<s_multiplayer_object_type const *>(tag_block_get_element_with_size(types, entry->object_type_index, sizeof(s_multiplayer_object_type)));
            if (object_type->name == name)
            {
                result = index;
                break;
            }
        }
    }
    return result;
}

static long find_multiplayer_object_absolute_index_by_tag_index(s_tag_block const * types, s_tag_block const * collection, long tag_index)
{
    long result = NONE;
    for (long index = 0; index < collection->count; index++)
    {
        s_multiplayer_object_collection_entry const * entry = static_cast<s_multiplayer_object_collection_entry const *>(tag_block_get_element_with_size(collection, index, sizeof(s_multiplayer_object_collection_entry)));
        if (entry->object_type_index != NONE)
        {
            s_multiplayer_object_type const * object_type = static_cast<s_multiplayer_object_type const *>(tag_block_get_element_with_size(types, entry->object_type_index, sizeof(s_multiplayer_object_type)));
            if (object_type->object.index == tag_index)
            {
                result = index;
                break;
            }
        }
    }
    return result;
}

static long find_multiplayer_object_name_by_tag_index(s_tag_block const * types, s_tag_block const * collection, long tag_index)
{
    long name = 0;
    long index = find_multiplayer_object_absolute_index_by_tag_index(types, collection, tag_index);
    if (index != NONE)
    {
        s_multiplayer_object_collection_entry const * entry = static_cast<s_multiplayer_object_collection_entry const *>(tag_block_get_element_with_size(collection, index, sizeof(s_multiplayer_object_collection_entry)));
        s_multiplayer_object_type const * object_type = static_cast<s_multiplayer_object_type const *>(tag_block_get_element_with_size(types, entry->object_type_index, sizeof(s_multiplayer_object_type)));
        name = object_type->name;
    }
    return name;
}

static s_multiplayer_object_collection_entry const * find_multiplayer_object_collection_entry_by_tag_index(s_tag_block const * types, s_tag_block const * collection, long tag_index)
{
    s_multiplayer_object_collection_entry const * result = NULL;
    {
        long entry_index = find_multiplayer_object_absolute_index_by_tag_index(types, collection, tag_index);
        if (entry_index != NONE)
        {
            s_multiplayer_object_collection_entry const * entry = static_cast<s_multiplayer_object_collection_entry const *>(tag_block_get_element_with_size(collection, entry_index, sizeof(s_multiplayer_object_collection_entry)));
            result = entry;
        }
    }
    return result;
}

static long find_multiplayer_object_loadout_menu_sprite_frame_by_tag_index(s_tag_block const * types, s_tag_block const * collection, long tag_index)
{
    long frame = NONE;
    s_multiplayer_object_collection_entry const * entry = find_multiplayer_object_collection_entry_by_tag_index(types, collection, tag_index);
    if (entry)
        frame = entry->loadout_menu_sprite_frame;
    return frame;
}

static long get_remap_table_index_by_name(long name, s_tag_block const * tables, char const * type)
{
    long index = get_special_remap_table_index_by_name(name);
    if (!index)
    {
        if (!tables)
        {
            index = _remap_default;
            generate_event(_event_warning, "multiplayer:tried to find '%s' remapping table named '%s' but global list is not available - reverting to default", type, string_id_get_string_const(name));
        }
        else
        {
            index = find_multiplayer_object_remap_table_by_name(tables, name);
            if (index == NONE)
            {
                index = _remap_default;
                generate_event(_event_warning, "multiplayer:failed to find %s remapping table named '%s', reverting to default for this map", type, string_id_get_string_const(name));
            }
        }
    }
    return index;
}

static long find_multiplayer_object_remap_table_by_name(s_tag_block const * tables, long name)
{
    long result = NONE;
    for (long index = 0; index < tables->count; index++)
    {
        s_multiplayer_object_remap_table const * table = static_cast<s_multiplayer_object_remap_table const *>(tag_block_get_element_with_size(tables, index, sizeof(s_multiplayer_object_remap_table)));
        if (table->name == name)
        {
            result = index;
            break;
        }
    }
    return result;
}

static long get_special_remap_table_index_by_name(long name)
{
    long index;
    switch (name)
    {
    case _remap_name_none:
        index = _remap_none;
        break;
    case _remap_name_default:
        index = _remap_default;
        break;
    case _remap_name_random:
        index = _remap_random;
        break;
    default:
        index = 0;
    }
    return index;
}

static long get_remap_table_name(long index, s_tag_block const * tables)
{
    long name;
    switch (index)
    {
    case _remap_none:
        name = _remap_name_none;
        break;
    case _remap_default:
        name = _remap_name_default;
        break;
    case _remap_random:
        name = _remap_name_random;
        break;
    default:
        if (tables == NULL)
            name = 0;
        else
            name = static_cast<s_multiplayer_object_remap_table const *>(tag_block_get_element_with_size(tables, index, sizeof(s_multiplayer_object_remap_table)))->name;
    }
    return name;
}

static long remap_object_definition_index(long definition_index, s_tag_block const * remap_table_block, long table_index, s_tag_block const * object_collection_block, s_tag_block const * types)
{
    long result;
    if (table_index == _remap_none)
        result = NONE;
    else if (table_index == _remap_default)
        result = definition_index;
    else if (types)
    {
        assert_tag_debug_untracked_jul_11_2011(711, remap_table_block);
        assert_tag_debug_untracked_jul_11_2011(712, object_collection_block);
        if (table_index == _remap_random)
            result = get_random_object_definition_index_from_collection(object_collection_block, types);
        else
        {
            s_multiplayer_object_remap_table const * table = static_cast<s_multiplayer_object_remap_table const *>(tag_block_get_element_with_size(remap_table_block, table_index, sizeof(s_multiplayer_object_remap_table)));
            result = remap_object_definition_index_with_table(definition_index, table, object_collection_block, types);
        }
    }
    else
    {
        result = definition_index;
        generate_event(_event_error, "multiplayer: tried to remap tag %s using remap table %d, but the global object type list is not available", tag_get_name(definition_index), table_index);
    }
    return result;
}

static long get_random_object_definition_index_from_collection(s_tag_block const * collection, s_tag_block const * types)
{
    long result = NONE;
    float total_weight = 0.0f;
    for (long index = 0; index < collection->count; index++)
    {
        s_multiplayer_object_collection_entry const * entry = static_cast<s_multiplayer_object_collection_entry const *>(tag_block_get_element_with_size(collection, index, sizeof(s_multiplayer_object_collection_entry)));
        s_multiplayer_object_type const * object_type = static_cast<s_multiplayer_object_type const *>(tag_block_get_element_with_size(types, entry->object_type_index, sizeof(s_multiplayer_object_type)));
        if (object_type->object.index != NONE)
            total_weight += entry->weight;
    }
    if (total_weight > 0.0f)
    {
        float weight = _real_random_range(get_random_seed_address(), "multiplayer-random-object-selection", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 576, 0.0f, total_weight);
        for (long index = 0; index < collection->count; index++)
        {
            s_multiplayer_object_collection_entry const * entry = static_cast<s_multiplayer_object_collection_entry const *>(tag_block_get_element_with_size(collection, index, sizeof(s_multiplayer_object_collection_entry)));
            s_multiplayer_object_type const * object_type = static_cast<s_multiplayer_object_type const *>(tag_block_get_element_with_size(types, entry->object_type_index, sizeof(s_multiplayer_object_type)));
            if (object_type->object.index != NONE)
            {
                weight -= entry->weight;
                if (weight <= 0.0f)
                {
                    result = object_type->object.index;
                    break;
                }
            }
        }
    }
    return result;
}

static long remap_object_definition_index_with_table(long definition_index, s_multiplayer_object_remap_table const * table, s_tag_block const * collection, s_tag_block const * types)
{
    long result = definition_index;
    for (long index = 0; index < table->entries.count; index++)
    {
        s_multiplayer_object_remap_table_entry const * entry = static_cast<s_multiplayer_object_remap_table_entry const *>(tag_block_get_element_with_size(&table->entries, index, sizeof(s_multiplayer_object_remap_table_entry)));
        bool valid = false;
        if (table->entries.count == 1 && entry->from_object == NONE)
            valid = true;
        else if (entry->from_object == NONE)
            valid = false;
        else
        {
            s_multiplayer_object_collection_entry const * collection_object = static_cast<s_multiplayer_object_collection_entry const *>(tag_block_get_element_with_size(collection, entry->from_object, sizeof(s_multiplayer_object_collection_entry)));
            s_multiplayer_object_type const * object = static_cast<s_multiplayer_object_type const *>(tag_block_get_element_with_size(types, collection_object->object_type_index, sizeof(s_multiplayer_object_type)));
            valid = definition_index == object->object.index;
        }
        if (valid)
        {
            if (entry->to_object != NONE)
            {
                s_multiplayer_object_collection_entry const * collection_object = static_cast<s_multiplayer_object_collection_entry const *>(tag_block_get_element_with_size(collection, entry->to_object, sizeof(s_multiplayer_object_collection_entry)));
                s_multiplayer_object_type const * object = static_cast<s_multiplayer_object_type const *>(tag_block_get_element_with_size(types, collection_object->object_type_index, sizeof(s_multiplayer_object_type)));
                result = object->object.index;
            }
            else
                result = NONE;
            break;
        }
    }
    return result;
}

void resolve_multiplayer_object_type_list_references(s_multiplayer_object_type_list * list, bool resolve)
{
    for (long index = 0; index < list->get_total_object_type_count(); index++)
    {
        s_multiplayer_object_type * object_type = list->get_multiplayer_object_type(index);
        if (resolve)
            resolve_tag_reference(&object_type->object);
        else
            resolve_weak_tag_reference(&object_type->object);
    }
}

static bool resolve_multiplayer_weapon_collection_block(long tag_index, s_tag_field const * field, void const * block_index_reference, void const * element_address, __int64 locator, s_tag_block_resolve_custom_result * out_resolve_result)
{
    assert_tag_debug_untracked_jul_11_2011(856, out_resolve_result);
    assert_tag_debug_untracked_jul_11_2011(857, block_index_reference);
    assert_tag_debug_untracked_jul_11_2011(858, element_address);
    s_multiplayer_object_type_list const * list = static_cast<s_multiplayer_object_type_list const *>(tag_get(MULTIPLAYER_OBJECT_TYPE_LIST_TAG, tag_index));
    out_resolve_result->block = &list->weapons;
    out_resolve_result->locator_offset = tag_get_locator_offset_to_block(tag_index, &list->weapons);
    return true;
}

static bool resolve_multiplayer_vehicle_collection_block(long tag_index, s_tag_field const * field, void const * block_index_reference, void const * element_address, __int64 locator, s_tag_block_resolve_custom_result * out_resolve_result)
{
    assert_tag_debug_untracked_jul_11_2011(876, out_resolve_result);
    assert_tag_debug_untracked_jul_11_2011(877, block_index_reference);
    assert_tag_debug_untracked_jul_11_2011(878, element_address);
    s_multiplayer_object_type_list const * list = static_cast<s_multiplayer_object_type_list const *>(tag_get(MULTIPLAYER_OBJECT_TYPE_LIST_TAG, tag_index));
    out_resolve_result->block = &list->vehicles;
    out_resolve_result->locator_offset = tag_get_locator_offset_to_block(tag_index, &list->vehicles);
    return true;
}

static bool block_definition_can_match_multiplayer_object_collection_block(s_tag_field const * field, s_tag_block_definition const * definition)
{
    return definition == &multiplayer_object_collection_block;
}

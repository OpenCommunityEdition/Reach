#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\items\\item_definitions.cpp"

/* ---------- headers */

#include "omaha\items\item_definitions.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool item_postprocess(long tag_index, bool for_editor);

/* ---------- globals */

extern s_tag_reference_definition global_damage_reference;

s_tag_field item_detonation_damage_fields_v1[] =
{
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_field item_detonation_damage_fields_v2[] =
{
    { _field_tag_reference, "detonation damage effect", &global_damage_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition item_detonation_damage_struct_field_set[] =
{
    declare_legacy_field_set(item_detonation_damage_fields_v1, "item_detonation_damage_fields_v1", 0, 0, NONE, NULL),
    declare_legacy_field_set(item_detonation_damage_fields_v2, "item_detonation_damage_fields_v2", sizeof(s_tag_reference), 0, NONE, NULL),
};

static s_tag_struct_legacy_vtable item_detonation_damage_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition item_detonation_damage_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim item_detonation_damage_struct_vtable_shim(&item_detonation_damage_struct_legacy_vtable, &item_detonation_damage_struct_manual_fixup);

static s_tag_struct_definition item_detonation_damage_struct =
{
    "item_detonation_damage_struct",
    "item_detonation_damage_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    59,
    { 0xA9469C92, 0x3B3A4AA6, 0xB57EABCF, 0xFEC22D73 },
    item_detonation_damage_struct_field_set[NUMBEROF(item_detonation_damage_struct_field_set) - 1].fields,
    item_detonation_damage_struct_field_set[NUMBEROF(item_detonation_damage_struct_field_set) - 1].struct_size,
    item_detonation_damage_struct_field_set[NUMBEROF(item_detonation_damage_struct_field_set) - 1].size_string,
    item_detonation_damage_struct_field_set[NUMBEROF(item_detonation_damage_struct_field_set) - 1].alignment_bits,
    'masd',
    NONE,
    NULL,
    NUMBEROF(item_detonation_damage_struct_field_set) - 1,
    item_detonation_damage_struct_field_set,
    NUMBEROF(item_detonation_damage_struct_field_set),
    NUMBEROF(item_detonation_damage_struct_field_set) > 1 ? &item_detonation_damage_struct_field_set[NUMBEROF(item_detonation_damage_struct_field_set) - 2] : NULL,
    false,
    &item_detonation_damage_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable predicted_bitmaps_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition predicted_bitmaps_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim predicted_bitmaps_block_struct_definition_vtable_shim(&predicted_bitmaps_block_struct_definition_legacy_vtable, &predicted_bitmaps_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable item_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition item_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim item_struct_definition_vtable_shim(&item_struct_definition_legacy_vtable, &item_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_item_vtable =
{
    item_postprocess,
    NULL,
    NULL,
    NULL
};
s_tag_group_stream_definition legacy_item_stream_definition;
s_tag_group_sync_definition legacy_item_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_item_vtable_shim(&legacy_item_vtable, &legacy_item_stream_definition, &legacy_item_xsync_declaration);

/* ---------- public code */

bool item_postprocess(long tag_index, bool for_editor)
{
    return true;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_block_definition item_block; // "?item_block@@3Us_tag_block_definition@@A"
// struct s_tag_reference_definition global_item_reference; // "?global_item_reference@@3Us_tag_reference_definition@@A"
// struct s_tag_group item_group; // "?item_group@@3Us_tag_group@@A"

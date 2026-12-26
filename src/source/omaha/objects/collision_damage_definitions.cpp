/* ---------- headers */

#include "omaha\objects\collision_damage_definitions.h"

#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"

/* ---------- constants */

#define __COLLISION_DAMAGE_DEFINITIONS_FILE__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\collision_damage_definitions.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_field collision_damage_function_fields[] =
{
    { _field_custom, NULL, NULL, (void const *)-1 },
    { _field_struct, "mapping", &mapping_function, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable const collision_damage_function_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const collision_damage_function_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim collision_damage_function_vtable_shim(
    &collision_damage_function_legacy_vtable,
    &collision_damage_function_manual_fixup);

static s_tag_struct_definition collision_damage_function =
{
    "collision_damage_function",
    "collision_damage_function",
    __COLLISION_DAMAGE_DEFINITIONS_FILE__,
    15,
    { 0x1de4baa4, 0xfbc74c13, 0x9576f17a, 0x8f464147 },
    collision_damage_function_fields,
    sizeof(c_function_definition),
    "sizeof(c_function_definition)",
    0,
    'cdfs',
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &collision_damage_function_vtable_shim,
};

static s_tag_field collision_damage_fields[] =
{
    { _field_explanation, "Applying collision damage", "for things that want to cause more or less collision damage", NULL },
    { _field_real, "Apply collision damage scale#0 means 1.  1 is standard scale.  Some things may want to apply more damage", NULL, NULL },
    { _field_real, "Friendly apply collision damage scale#0 means 1.  1 is standard scale.  Some things may want to apply more damage, yet go soft on their friends", NULL, NULL },
    { _field_explanation, "Game collision damage parameters", "0 - means take default value from globals.globals", NULL },
    { _field_real, "minimum velocity for game damage#if you are going below this velocity we stop all game damage", NULL, NULL },
    { _field_struct, "game collision damage", &collision_damage_function, NULL },
    { _field_real_bounds, "game acceleration#0-Infinity", NULL, NULL },
    { _field_explanation, "Applying absolute collision damage", "for things that want to cause more or less collision damage", NULL },
    { _field_real, "Apply absolute collision damage scale#0 means 1.  1 is standard scale.  Some things may want to apply more damage", NULL, NULL },
    { _field_real, "Friendly apply absolute collision damage scale#0 means 1.  1 is standard scale.  Some things may want to apply more damage, yet go soft on their friends", NULL, NULL },
    { _field_explanation, "Absolute collision damage parameters", "0 - means take default value from globals.globals", NULL },
    { _field_real, "minimum velocity for absolute damage#if you are going below this velocity we stop all absolute damage", NULL, NULL },
    { _field_struct, "absolute collision damage", &collision_damage_function, NULL },
    { _field_real_bounds, "absolute acceleration#0-Infinity", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable const collision_damage_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const collision_damage_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim collision_damage_struct_definition_vtable_shim(
    &collision_damage_struct_definition_legacy_vtable,
    &collision_damage_struct_definition_manual_fixup);

static s_tag_struct_definition collision_damage_struct_definition =
{
    "collision_damage_struct_definition",
    "collision_damage_struct_definition",
    __COLLISION_DAMAGE_DEFINITIONS_FILE__,
    23,
    { 0x50fef768, 0x5e0f4d35, 0x8b165f16, 0xbeaaf2e6 },
    collision_damage_fields,
    sizeof(s_collision_damage_definition),
    "sizeof(s_collision_damage_definition)",
    0,
    0xffffffff,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &collision_damage_struct_definition_vtable_shim,
};

s_tag_block_definition collision_damage_block =
{
    "collision_damage_block",
    "collision_damage_block",
    1,
    "1",
    &collision_damage_struct_definition,
};

s_tag_group_legacy_vtable legacy_collision_damage_vtable = {};
s_tag_group_stream_definition legacy_collision_damage_stream_definition = {};
s_tag_group_sync_definition legacy_collision_damage_xsync_declaration = {};

c_legacy_tag_group_vtable_shim legacy_collision_damage_vtable_shim(
    &legacy_collision_damage_vtable,
    &legacy_collision_damage_stream_definition,
    &legacy_collision_damage_xsync_declaration);

s_tag_group collision_damage_group =
{
    "collision_damage",
    2,
    COLLISION_DAMAGE_TAG,
    0xffffffff,
    1,
    false,
    &legacy_collision_damage_vtable_shim,
    &collision_damage_block,
};

/* ---------- public code */

/* ---------- private code */

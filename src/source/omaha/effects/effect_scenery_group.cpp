/* ---------- headers */

#include "omaha\effects\effect_scenery_group.h"

#include "omaha\cseries\cseries.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const effect_scenery_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const effect_scenery_struct_definition_manual_fixup = { NULL, NULL };

s_tag_group_legacy_vtable legacy_effect_scenery_vtable;
s_tag_group_stream_definition legacy_effect_scenery_stream_definition;
s_tag_group_sync_definition legacy_effect_scenery_xsync_declaration;

static c_legacy_tag_struct_vtable_shim effect_scenery_struct_definition_vtable_shim(
    &effect_scenery_struct_definition_legacy_vtable,
    &effect_scenery_struct_definition_manual_fixup);

c_legacy_tag_group_vtable_shim legacy_effect_scenery_vtable_shim(
    &legacy_effect_scenery_vtable,
    &legacy_effect_scenery_stream_definition,
    &legacy_effect_scenery_xsync_declaration);

/* ---------- reverse engineering */

// struct s_tag_block_definition effect_scenery_block; // "?effect_scenery_block@@3Us_tag_block_definition@@A"
// struct s_tag_group effect_scenery_group; // "?effect_scenery_group@@3Us_tag_group@@A"

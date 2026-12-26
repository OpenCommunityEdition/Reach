/* ---------- headers */

#include "omaha\objects\crate_definitions.h"

#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable const crate_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const crate_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim crate_struct_definition_vtable_shim(
    &crate_struct_definition_legacy_vtable, &crate_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_crate_vtable;
s_tag_group_stream_definition legacy_crate_stream_definition;
s_tag_group_sync_definition legacy_crate_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_crate_vtable_shim(
    &legacy_crate_vtable, &legacy_crate_stream_definition, &legacy_crate_xsync_declaration);

/* ---------- public code */

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_block_definition crate_block; // "?crate_block@@3Us_tag_block_definition@@A"
// struct s_tag_group crate_group; // "?crate_group@@3Us_tag_group@@A"

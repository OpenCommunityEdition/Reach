/* ---------- headers */

#include "omaha\bitmaps\color_table_group.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const color_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const color_block_struct_definition_manual_fixup = {};
static s_tag_struct_legacy_vtable const color_table_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const color_table_struct_definition_manual_fixup = {};

s_tag_group_legacy_vtable legacy_color_table_vtable;
s_tag_group_stream_definition legacy_color_table_stream_definition;
s_tag_group_sync_definition legacy_color_table_xsync_declaration;

static c_legacy_tag_struct_vtable_shim color_block_struct_definition_vtable_shim(
    &color_block_struct_definition_legacy_vtable, &color_block_struct_definition_manual_fixup);
static c_legacy_tag_struct_vtable_shim color_table_struct_definition_vtable_shim(
    &color_table_struct_definition_legacy_vtable, &color_table_struct_definition_manual_fixup);
c_legacy_tag_group_vtable_shim legacy_color_table_vtable_shim(
    &legacy_color_table_vtable, &legacy_color_table_stream_definition, &legacy_color_table_xsync_declaration);

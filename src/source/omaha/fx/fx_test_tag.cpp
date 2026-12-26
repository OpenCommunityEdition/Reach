/* ---------- headers */

#include "omaha\fx\fx_test_tag.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const fx_test_scalar_function_struct_vtable = {};
static s_tag_struct_manual_fixup_definition const fx_test_scalar_function_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim fx_test_scalar_function_struct_vtable_shim(
    &fx_test_scalar_function_struct_vtable,
    &fx_test_scalar_function_struct_manual_fixup);

static s_tag_struct_legacy_vtable const fx_property_default_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const fx_property_default_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim fx_property_default_block_struct_definition_vtable_shim(
    &fx_property_default_block_struct_definition_vtable,
    &fx_property_default_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const fx_property_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const fx_property_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim fx_property_block_struct_definition_vtable_shim(
    &fx_property_block_struct_definition_vtable,
    &fx_property_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const fx_test_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const fx_test_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim fx_test_struct_definition_vtable_shim(
    &fx_test_struct_definition_vtable,
    &fx_test_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_fx_test_vtable = { &s_fx_test::postprocess_proc };
s_tag_group_stream_definition legacy_fx_test_stream_definition = {};
s_tag_group_sync_definition legacy_fx_test_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_fx_test_vtable_shim(
    &legacy_fx_test_vtable,
    &legacy_fx_test_stream_definition,
    &legacy_fx_test_xsync_declaration);

/* ---------- public code */

bool s_fx_test::postprocess_proc(long tag_index, bool new_tag)
{
    return true;
}

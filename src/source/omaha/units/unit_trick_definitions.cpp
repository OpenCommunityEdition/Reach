/* ---------- headers */

#include "omaha\units\unit_trick_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const unit_trick_definition_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const unit_trick_definition_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim unit_trick_definition_block_struct_definition_vtable_shim(
    &unit_trick_definition_block_struct_definition_legacy_vtable,
    &unit_trick_definition_block_struct_definition_manual_fixup);

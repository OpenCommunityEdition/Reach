/* ---------- headers */

#include "omaha\ai\firing_position_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const firing_positions_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const firing_positions_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim firing_positions_block_struct_definition_vtable_shim(
    &firing_positions_block_struct_definition_legacy_vtable,
    &firing_positions_block_struct_definition_manual_fixup);

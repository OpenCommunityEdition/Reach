/* ---------- headers */

#include "omaha\game\game_coop_spawning_globals.h"

#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const coop_spawning_globals_definition_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const coop_spawning_globals_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim coop_spawning_globals_definition_struct_definition_vtable_shim(
    &coop_spawning_globals_definition_struct_definition_legacy_vtable,
    &coop_spawning_globals_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_coop_spawning_globals_definition_vtable;
s_tag_group_stream_definition legacy_coop_spawning_globals_definition_stream_definition;
s_tag_group_sync_definition legacy_coop_spawning_globals_definition_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_coop_spawning_globals_definition_vtable_shim(
    &legacy_coop_spawning_globals_definition_vtable,
    &legacy_coop_spawning_globals_definition_stream_definition,
    &legacy_coop_spawning_globals_definition_xsync_declaration);

/* ---------- headers */

#include "omaha\game\game_performance_throttle_definitions.h"

#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const game_performance_throttle_filter_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const game_performance_throttle_filter_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_performance_throttle_filter_struct_vtable_shim(
    &game_performance_throttle_filter_struct_legacy_vtable,
    &game_performance_throttle_filter_struct_manual_fixup);

static s_tag_struct_legacy_vtable const game_performance_throttle_profile_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const game_performance_throttle_profile_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_performance_throttle_profile_struct_vtable_shim(
    &game_performance_throttle_profile_struct_legacy_vtable,
    &game_performance_throttle_profile_struct_manual_fixup);

static s_tag_struct_legacy_vtable const game_performance_throttle_entries_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const game_performance_throttle_entries_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_performance_throttle_entries_block_struct_definition_vtable_shim(
    &game_performance_throttle_entries_block_struct_definition_legacy_vtable,
    &game_performance_throttle_entries_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const game_performance_throttle_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const game_performance_throttle_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_performance_throttle_struct_definition_vtable_shim(
    &game_performance_throttle_struct_definition_legacy_vtable,
    &game_performance_throttle_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_game_performance_throttle_vtable;
s_tag_group_stream_definition legacy_game_performance_throttle_stream_definition;
s_tag_group_sync_definition legacy_game_performance_throttle_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_game_performance_throttle_vtable_shim(
    &legacy_game_performance_throttle_vtable,
    &legacy_game_performance_throttle_stream_definition,
    &legacy_game_performance_throttle_xsync_declaration);

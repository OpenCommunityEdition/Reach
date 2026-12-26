/* ---------- headers */

#include "omaha\camera\camera_track_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_tag_group_legacy_vtable legacy_camera_track_vtable;
s_tag_group_stream_definition legacy_camera_track_stream_definition;
s_tag_group_sync_definition legacy_camera_track_xsync_declaration;

static s_tag_struct_legacy_vtable const camera_track_control_point_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const camera_track_control_point_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim camera_track_control_point_block_struct_definition_vtable_shim(
    &camera_track_control_point_block_struct_definition_legacy_vtable,
    &camera_track_control_point_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const camera_track_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const camera_track_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim camera_track_struct_definition_vtable_shim(
    &camera_track_struct_definition_legacy_vtable,
    &camera_track_struct_definition_manual_fixup);

c_legacy_tag_group_vtable_shim legacy_camera_track_vtable_shim(
    &legacy_camera_track_vtable,
    &legacy_camera_track_stream_definition,
    &legacy_camera_track_xsync_declaration);

/* ---------- public code */

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_block_definition camera_track_block; // "?camera_track_block@@3Us_tag_block_definition@@A"
// struct s_tag_group camera_track_group; // "?camera_track_group@@3Us_tag_group@@A"
// struct s_tag_reference_definition global_camera_track_reference; // "?global_camera_track_reference@@3Us_tag_reference_definition@@A"

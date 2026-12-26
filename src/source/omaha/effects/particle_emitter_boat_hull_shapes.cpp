/* ---------- headers */

#include "omaha\effects\particle_emitter_boat_hull_shapes.h"

#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable const particle_emitter_boat_hull_group_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const particle_emitter_boat_hull_group_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim particle_emitter_boat_hull_group_block_struct_definition_vtable_shim(
    &particle_emitter_boat_hull_group_block_struct_definition_legacy_vtable,
    &particle_emitter_boat_hull_group_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const particle_emitter_boat_hull_shape_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const particle_emitter_boat_hull_shape_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim particle_emitter_boat_hull_shape_struct_definition_vtable_shim(
    &particle_emitter_boat_hull_shape_struct_definition_legacy_vtable,
    &particle_emitter_boat_hull_shape_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_particle_emitter_boat_hull_shape_vtable;
s_tag_group_stream_definition legacy_particle_emitter_boat_hull_shape_stream_definition;
s_tag_group_sync_definition legacy_particle_emitter_boat_hull_shape_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_particle_emitter_boat_hull_shape_vtable_shim(
    &legacy_particle_emitter_boat_hull_shape_vtable,
    &legacy_particle_emitter_boat_hull_shape_stream_definition,
    &legacy_particle_emitter_boat_hull_shape_xsync_declaration);

/* ---------- public code */

/* ---------- private code */

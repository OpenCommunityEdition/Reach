/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_interpolation_definitions.h"

#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const single_domain_blending_configuration_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const single_domain_blending_configuration_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim single_domain_blending_configuration_struct_vtable_shim(
    &single_domain_blending_configuration_struct_legacy_vtable,
    &single_domain_blending_configuration_struct_manual_fixup);

static s_tag_struct_legacy_vtable const single_domain_velocity_bumps_configuration_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const single_domain_velocity_bumps_configuration_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim single_domain_velocity_bumps_configuration_struct_vtable_shim(
    &single_domain_velocity_bumps_configuration_struct_legacy_vtable,
    &single_domain_velocity_bumps_configuration_struct_manual_fixup);

static s_tag_struct_legacy_vtable const single_domain_configuration_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const single_domain_configuration_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim single_domain_configuration_struct_vtable_shim(
    &single_domain_configuration_struct_legacy_vtable,
    &single_domain_configuration_struct_manual_fixup);

static s_tag_struct_legacy_vtable const simulation_interpolation_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const simulation_interpolation_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim simulation_interpolation_struct_definition_vtable_shim(
    &simulation_interpolation_struct_definition_legacy_vtable,
    &simulation_interpolation_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_simulation_interpolation_vtable;
s_tag_group_stream_definition legacy_simulation_interpolation_stream_definition;
s_tag_group_sync_definition legacy_simulation_interpolation_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_simulation_interpolation_vtable_shim(
    &legacy_simulation_interpolation_vtable,
    &legacy_simulation_interpolation_stream_definition,
    &legacy_simulation_interpolation_xsync_declaration);

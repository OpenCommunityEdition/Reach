/* ---------- headers */

#include "omaha/objects/widgets/fluid_dynamics.h"
#include "omaha/tag_files/tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const fluid_dynamics_squirter_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const fluid_dynamics_squirter_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim fluid_dynamics_squirter_block_struct_definition_vtable_shim(
    &fluid_dynamics_squirter_block_struct_definition_vtable,
    &fluid_dynamics_squirter_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const fluid_dynamics_inflow_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const fluid_dynamics_inflow_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim fluid_dynamics_inflow_block_struct_definition_vtable_shim(
    &fluid_dynamics_inflow_block_struct_definition_vtable,
    &fluid_dynamics_inflow_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const fluid_dynamics_outflow_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const fluid_dynamics_outflow_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim fluid_dynamics_outflow_block_struct_definition_vtable_shim(
    &fluid_dynamics_outflow_block_struct_definition_vtable,
    &fluid_dynamics_outflow_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const fluid_dynamics_obstacle_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const fluid_dynamics_obstacle_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim fluid_dynamics_obstacle_block_struct_definition_vtable_shim(
    &fluid_dynamics_obstacle_block_struct_definition_vtable,
    &fluid_dynamics_obstacle_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const g_single_scalar_function_evaluation_struct_vtable = {};
static s_tag_struct_manual_fixup_definition const g_single_scalar_function_evaluation_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim g_single_scalar_function_evaluation_struct_vtable_shim(
    &g_single_scalar_function_evaluation_struct_vtable,
    &g_single_scalar_function_evaluation_struct_manual_fixup);

static s_tag_struct_legacy_vtable const fluid_dynamics_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const fluid_dynamics_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim fluid_dynamics_struct_definition_vtable_shim(
    &fluid_dynamics_struct_definition_vtable,
    &fluid_dynamics_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_fluid_dynamics_vtable = {};
s_tag_group_stream_definition legacy_fluid_dynamics_stream_definition = {};
s_tag_group_sync_definition legacy_fluid_dynamics_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_fluid_dynamics_vtable_shim(
    &legacy_fluid_dynamics_vtable,
    &legacy_fluid_dynamics_stream_definition,
    &legacy_fluid_dynamics_xsync_declaration);

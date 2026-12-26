#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_lightmap_definitions.cpp"

/* ---------- headers */

#include <math.h>
#include <string.h>
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\errors\events\event_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\formatted_output.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\rasterizer\rasterizer_geometry.h"
#include "omaha\rasterizer\rasterizer_vertex_definitions.h"
#include "omaha\render\lightmap_sample.h"
#include "omaha\scenario\scenario_definitions.h"
#include "omaha\scenario\scenario_lightmap_definitions.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_vertex_buffers.h"

/* ---------- prototypes */

extern s_file_reference * create_report_file_reference(s_file_reference * reference, char const * filename, bool use_reports_directory);

/* ---------- globals */

bool prune_scenario_lightmaps;

static s_tag_struct_legacy_vtable lightprobe_terms_vtable = {};
static s_tag_struct_manual_fixup_definition lightprobe_terms_fixup = {};
static c_legacy_tag_struct_vtable_shim lightprobe_terms_struct_definition_vtable_shim(
    &lightprobe_terms_vtable, &lightprobe_terms_fixup);

static s_tag_struct_legacy_vtable single_vmf_terms_vtable = {};
static s_tag_struct_manual_fixup_definition single_vmf_terms_fixup = {};
static c_legacy_tag_struct_vtable_shim single_vmf_terms_struct_definition_vtable_shim(
    &single_vmf_terms_vtable, &single_vmf_terms_fixup);

static s_tag_struct_legacy_vtable dual_vmf_terms_vtable = {};
static s_tag_struct_manual_fixup_definition dual_vmf_terms_fixup = {};
static c_legacy_tag_struct_vtable_shim dual_vmf_terms_struct_definition_vtable_shim(
    &dual_vmf_terms_vtable, &dual_vmf_terms_fixup);

static s_tag_struct_legacy_vtable full_lightprobe_vtable = {};
static s_tag_struct_manual_fixup_definition full_lightprobe_fixup = {};
static c_legacy_tag_struct_vtable_shim full_lightprobe_struct_definition_vtable_shim(
    &full_lightprobe_vtable, &full_lightprobe_fixup);

static s_tag_struct_legacy_vtable converted_lightprobe_vtable = {};
static s_tag_struct_manual_fixup_definition converted_lightprobe_fixup = {};
static c_legacy_tag_struct_vtable_shim converted_lightprobe_struct_definition_vtable_shim(
    &converted_lightprobe_vtable, &converted_lightprobe_fixup);

static s_tag_struct_legacy_vtable scenario_lightmap_lightprobe_value_vtable = {};
static s_tag_struct_manual_fixup_definition scenario_lightmap_lightprobe_value_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_lightmap_lightprobe_value_struct_definition_vtable_shim(
    &scenario_lightmap_lightprobe_value_vtable, &scenario_lightmap_lightprobe_value_fixup);

static s_tag_struct_legacy_vtable scenario_lightmap_airprobe_value_vtable = {};
static s_tag_struct_manual_fixup_definition scenario_lightmap_airprobe_value_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_lightmap_airprobe_value_struct_definition_vtable_shim(
    &scenario_lightmap_airprobe_value_vtable, &scenario_lightmap_airprobe_value_fixup);

static s_tag_struct_legacy_vtable scenario_lightmap_scenery_probe_value_vtable = {};
static s_tag_struct_manual_fixup_definition scenario_lightmap_scenery_probe_value_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_lightmap_scenery_probe_value_struct_definition_vtable_shim(
    &scenario_lightmap_scenery_probe_value_vtable, &scenario_lightmap_scenery_probe_value_fixup);

static s_tag_struct_legacy_vtable scenario_lightmap_device_machine_probe_value_vtable = {};
static s_tag_struct_manual_fixup_definition scenario_lightmap_device_machine_probe_value_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_lightmap_device_machine_probe_value_struct_definition_vtable_shim(
    &scenario_lightmap_device_machine_probe_value_vtable, &scenario_lightmap_device_machine_probe_value_fixup);

static s_tag_struct_legacy_vtable scenario_lightmap_device_machine_probe_data_value_vtable = {};
static s_tag_struct_manual_fixup_definition scenario_lightmap_device_machine_probe_data_value_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_lightmap_device_machine_probe_data_value_struct_definition_vtable_shim(
    &scenario_lightmap_device_machine_probe_data_value_vtable, &scenario_lightmap_device_machine_probe_data_value_fixup);

static s_tag_struct_legacy_vtable scenario_lightmap_pervertex_data_vtable = {};
static s_tag_struct_manual_fixup_definition scenario_lightmap_pervertex_data_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_lightmap_pervertex_data_struct_definition_vtable_shim(
    &scenario_lightmap_pervertex_data_vtable, &scenario_lightmap_pervertex_data_fixup);

static s_tag_struct_legacy_vtable scenario_lightmap_pervertex_data_run_time_vtable = {};
static s_tag_struct_manual_fixup_definition scenario_lightmap_pervertex_data_run_time_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_lightmap_pervertex_data_run_time_struct_definition_vtable_shim(
    &scenario_lightmap_pervertex_data_run_time_vtable, &scenario_lightmap_pervertex_data_run_time_fixup);

static s_tag_struct_legacy_vtable scenario_lightmap_cluster_data_vtable = {};
static s_tag_struct_manual_fixup_definition scenario_lightmap_cluster_data_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_lightmap_cluster_data_struct_definition_vtable_shim(
    &scenario_lightmap_cluster_data_vtable, &scenario_lightmap_cluster_data_fixup);

static s_tag_struct_legacy_vtable scenario_lightmap_instance_data_vtable = {};
static s_tag_struct_manual_fixup_definition scenario_lightmap_instance_data_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_lightmap_instance_data_struct_definition_vtable_shim(
    &scenario_lightmap_instance_data_vtable, &scenario_lightmap_instance_data_fixup);

static s_tag_struct_legacy_vtable wentness_bit_vector_vtable = {};
static s_tag_struct_manual_fixup_definition wentness_bit_vector_fixup = {};
static c_legacy_tag_struct_vtable_shim wentness_bit_vector_struct_definition_vtable_shim(
    &wentness_bit_vector_vtable, &wentness_bit_vector_fixup);

static s_tag_struct_legacy_vtable wentness_byte_vector_vtable = {};
static s_tag_struct_manual_fixup_definition wentness_byte_vector_fixup = {};
static c_legacy_tag_struct_vtable_shim wentness_byte_vector_struct_definition_vtable_shim(
    &wentness_byte_vector_vtable, &wentness_byte_vector_fixup);

static s_tag_struct_legacy_vtable cluster_wetness_offset_block_vtable = {};
static s_tag_struct_manual_fixup_definition cluster_wetness_offset_block_fixup = {};
static c_legacy_tag_struct_vtable_shim cluster_wetness_offset_block_struct_definition_vtable_shim(
    &cluster_wetness_offset_block_vtable, &cluster_wetness_offset_block_fixup);

static s_tag_struct_legacy_vtable instance_wetness_instance_block_vtable = {};
static s_tag_struct_manual_fixup_definition instance_wetness_instance_block_fixup = {};
static c_legacy_tag_struct_vtable_shim instance_wetness_instance_block_struct_definition_vtable_shim(
    &instance_wetness_instance_block_vtable, &instance_wetness_instance_block_fixup);

static s_tag_struct_legacy_vtable triangle_mapping_block_vtable = {};
static s_tag_struct_manual_fixup_definition triangle_mapping_block_fixup = {};
static c_legacy_tag_struct_vtable_shim triangle_mapping_block_struct_definition_vtable_shim(
    &triangle_mapping_block_vtable, &triangle_mapping_block_fixup);

static s_tag_struct_legacy_vtable triangle_mapping_per_mesh_block_vtable = {};
static s_tag_struct_manual_fixup_definition triangle_mapping_per_mesh_block_fixup = {};
static c_legacy_tag_struct_vtable_shim triangle_mapping_per_mesh_block_struct_definition_vtable_shim(
    &triangle_mapping_per_mesh_block_vtable, &triangle_mapping_per_mesh_block_fixup);

c_tag_group_vtable<c_scenario_lightmap_bsp_data_vtable> scenario_lightmap_bsp_data_vtable;

c_tag_struct_vtable<c_scenario_lightmap_bsp_data_vtable> scenario_lightmap_bsp_data_block_struct_struct_vtable;

static s_tag_struct_legacy_vtable scenario_wetness_bsp_data_vtable = {};
static s_tag_struct_manual_fixup_definition scenario_wetness_bsp_data_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_wetness_bsp_data_struct_definition_vtable_shim(
    &scenario_wetness_bsp_data_vtable, &scenario_wetness_bsp_data_fixup);

s_tag_group_legacy_vtable legacy_scenario_wetness_bsp_data_vtable = {};
s_tag_group_stream_definition legacy_scenario_wetness_bsp_data_stream_definition = {};
s_tag_group_sync_definition legacy_scenario_wetness_bsp_data_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_scenario_wetness_bsp_data_vtable_shim(
    &legacy_scenario_wetness_bsp_data_vtable,
    &legacy_scenario_wetness_bsp_data_stream_definition,
    &legacy_scenario_wetness_bsp_data_xsync_declaration);

static s_tag_struct_legacy_vtable obsolete_scenario_lightmap_bsp_data_vtable = { 0, postprocess_lightmap_bsp_data };
static s_tag_struct_manual_fixup_definition obsolete_scenario_lightmap_bsp_data_fixup = {};
static c_legacy_tag_struct_vtable_shim obsolete_scenario_lightmap_bsp_data_struct_definition_vtable_shim(
    &obsolete_scenario_lightmap_bsp_data_vtable, &obsolete_scenario_lightmap_bsp_data_fixup);

static s_tag_struct_legacy_vtable uber_light_index_mapping_per_bsp_data_vtable = {};
static s_tag_struct_manual_fixup_definition uber_light_index_mapping_per_bsp_data_fixup = {};
static c_legacy_tag_struct_vtable_shim uber_light_index_mapping_per_bsp_data_struct_definition_vtable_shim(
    &uber_light_index_mapping_per_bsp_data_vtable, &uber_light_index_mapping_per_bsp_data_fixup);

static s_tag_struct_legacy_vtable uber_light_index_mapping_data_vtable = {};
static s_tag_struct_manual_fixup_definition uber_light_index_mapping_data_fixup = {};
static c_legacy_tag_struct_vtable_shim uber_light_index_mapping_data_struct_definition_vtable_shim(
    &uber_light_index_mapping_data_vtable, &uber_light_index_mapping_data_fixup);

static s_tag_struct_legacy_vtable scenario_lightmap_bsp_data_reference_block_vtable = {};
static s_tag_struct_manual_fixup_definition scenario_lightmap_bsp_data_reference_block_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_lightmap_bsp_data_reference_block_struct_definition_vtable_shim(
    &scenario_lightmap_bsp_data_reference_block_vtable, &scenario_lightmap_bsp_data_reference_block_fixup);

c_tag_group_vtable<c_scenario_lightmap_definition_vtable> scenario_lightmap_vtable;

c_tag_struct_vtable<c_scenario_lightmap_definition_vtable> scenario_lightmap_block_struct_struct_vtable;

extern s_tag_block_definition global_error_report_categories_block;
extern s_tag_block_definition global_self_track_block;
extern s_tag_struct_definition global_render_geometry_struct;
extern s_tag_struct_definition scenario_object_id_struct;

static s_tag_field lightprobe_terms_struct_fields[] =
{
    { _field_short_integer, "coefficient*" },
    { _field_terminator }
};

static s_tag_struct_definition lightprobe_terms_struct_definition =
{
    "lightprobe_terms", "lightprobe_terms",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 207,
    { 0xE915B33A, 0xD4A2428B, 0xBC8EF424, 0xEFDB0F70 },
    lightprobe_terms_struct_fields, 2, "sizeof(short)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &lightprobe_terms_struct_definition_vtable_shim
};

static s_tag_array_definition lightprobe_terms_array =
{
    "lightprobe_terms", 9, "((3)*(3))", &lightprobe_terms_struct_definition
};

static s_tag_field single_vmf_terms_struct_fields[] =
{
    { _field_short_integer, "single vmf coefficient*" },
    { _field_terminator }
};

static s_tag_struct_definition single_vmf_terms_struct_definition =
{
    "single_vmf_terms", "single_vmf_terms",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 213,
    { 0x004D956E, 0xC8B04E09, 0xA1FDFECE, 0x8F0735AD },
    single_vmf_terms_struct_fields, 2, "sizeof(short)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &single_vmf_terms_struct_definition_vtable_shim
};

static s_tag_array_definition single_vmf_terms_array =
{
    "single_vmf_terms", 9, "k_single_vmf_basis_real_coefficients_count", &single_vmf_terms_struct_definition
};

static s_tag_field dual_vmf_terms_struct_fields[] =
{
    { _field_short_integer, "dual vmf coefficient*" },
    { _field_terminator }
};

static s_tag_struct_definition dual_vmf_terms_struct_definition =
{
    "dual_vmf_terms", "dual_vmf_terms",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 219,
    { 0x0E0FABA4, 0x51F74A05, 0x852BD2AC, 0xDA03B75B },
    dual_vmf_terms_struct_fields, 2, "sizeof(short)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &dual_vmf_terms_struct_definition_vtable_shim
};

static s_tag_array_definition dual_vmf_terms_array =
{
    "dual_vmf_terms", 16, "k_dual_vmf_basis_real_coefficients_count", &dual_vmf_terms_struct_definition
};

static s_tag_field full_lightprobe_struct_fields[] =
{
    { _field_array, "red lightprobe terms", &lightprobe_terms_array },
    { _field_array, "green lightprobe terms", &lightprobe_terms_array },
    { _field_array, "blue lightprobe terms", &lightprobe_terms_array },
    { _field_short_integer, "analytical visibility data" },
    { _field_long_integer, "analytical light index" },
    { _field_terminator }
};

static s_tag_struct_definition full_lightprobe_struct_definition =
{
    "full_lightprobe", "full_lightprobe",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 226,
    { 0xFFA946E9, 0x71DE4108, 0xADDDD92D, 0xCF0E8117 },
    full_lightprobe_struct_fields, 60, "sizeof(struct half_rgb_lightprobe_analytical_light)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &full_lightprobe_struct_definition_vtable_shim
};

static s_tag_block_definition full_lightprobe_block =
{
    "full_lightprobe", "full_lightprobe", 16777214, "MAXIMUM_VERTICES_PER_GEOMETRY_SECTION",
    &full_lightprobe_struct_definition
};

static s_tag_field converted_lightprobe_struct_fields[] =
{
    { _field_array, "vmf terms", &single_vmf_terms_array },
    { _field_terminator }
};

static s_tag_struct_definition converted_lightprobe_struct_definition =
{
    "converted_lightprobe", "converted_lightprobe",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 237,
    { 0x4B401AC7, 0x28C24EA4, 0x8ECBFFD1, 0x0DCD5794 },
    converted_lightprobe_struct_fields, 18, "sizeof(struct half_single_vmf_lightprobe)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &converted_lightprobe_struct_definition_vtable_shim
};

static s_tag_block_definition converted_lightprobe_block =
{
    "converted_lightprobe", "converted_lightprobe", 16777214, "MAXIMUM_VERTICES_PER_GEOMETRY_SECTION",
    &converted_lightprobe_struct_definition
};

static s_tag_field scenario_lightmap_lightprobe_value_struct_fields[] =
{
    { _field_array, "vmf terms", &dual_vmf_terms_array },
    { _field_long_integer, "analytical light index" },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_lightprobe_value_struct_definition =
{
    "scenario_lightmap_lightprobe_value", "scenario_lightmap_lightprobe_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 246,
    { 0x8A43FCFC, 0x348747AA, 0xBBFC7C0A, 0xC425DD0C },
    scenario_lightmap_lightprobe_value_struct_fields, 36, "sizeof(struct half_dual_vmf_lightprobe_with_analytical_light_index)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_lightprobe_value_struct_definition_vtable_shim
};

static s_tag_block_definition scenario_lightmap_lightprobe_value_block =
{
    "scenario_lightmap_lightprobe_value", "scenario_lightmap_lightprobe_value", 65535, "UNSIGNED_SHORT_MAX",
    &scenario_lightmap_lightprobe_value_struct_definition
};

static s_tag_field scenario_lightmap_airprobe_value_struct_fields[] =
{
    { _field_real_point_3d, "airprobe position" },
    { _field_string_id, "airprobe name^" },
    { _field_short_integer, "manual bsp flags!" },
    { _field_pad, "probe_pad", reinterpret_cast<void const *>(2) },
    { _field_array, "vmf terms", &dual_vmf_terms_array },
    { _field_long_integer, "analytical light index" },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_airprobe_value_struct_definition =
{
    "scenario_lightmap_airprobe_value", "scenario_lightmap_airprobe_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 253,
    { 0x51851D4A, 0x54A64B69, 0xA6B0BA23, 0xAE40825D },
    scenario_lightmap_airprobe_value_struct_fields, 56, "sizeof(struct s_scenario_lightmap_airprobe)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_airprobe_value_struct_definition_vtable_shim
};

static s_tag_block_definition scenario_lightmap_airprobe_value_block =
{
    "scenario_lightmap_airprobe_value", "scenario_lightmap_airprobe_value", 512, "k_max_airprobes_per_scenario",
    &scenario_lightmap_airprobe_value_struct_definition
};

static s_tag_field scenario_lightmap_scenery_probe_value_struct_fields[] =
{
    { _field_struct, "object id", &scenario_object_id_struct },
    { _field_array, "vmf terms", &dual_vmf_terms_array },
    { _field_long_integer, "analytical light index" },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_scenery_probe_value_struct_definition =
{
    "scenario_lightmap_scenery_probe_value", "scenario_lightmap_scenery_probe_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 266,
    { 0xC567A6F7, 0xEDBB4B89, 0x9E94D24A, 0x811050F8 },
    scenario_lightmap_scenery_probe_value_struct_fields, 44, "sizeof(struct s_scenario_lightmap_scenery_probe)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_scenery_probe_value_struct_definition_vtable_shim
};

static s_tag_block_definition scenario_lightmap_scenery_probe_value_block =
{
    "scenario_lightmap_scenery_probe_value", "scenario_lightmap_scenery_probe_value", 2000, "MAXIMUM_SCENERY_DATUMS_PER_SCENARIO",
    &scenario_lightmap_scenery_probe_value_struct_definition
};

static s_tag_field scenario_lightmap_device_machine_probe_value_struct_fields[] =
{
    { _field_real_point_3d, "position" },
    { _field_array, "vmf terms", &dual_vmf_terms_array },
    { _field_long_integer, "analytical light index" },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_device_machine_probe_value_struct_definition =
{
    "scenario_lightmap_device_machine_probe_value", "scenario_lightmap_device_machine_probe_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 276,
    { 0x6AD4B1AA, 0xD6554D18, 0x9EB581E4, 0x6721828E },
    scenario_lightmap_device_machine_probe_value_struct_fields, 48, "sizeof(struct s_scenario_lightmap_device_machine_probe)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_device_machine_probe_value_struct_definition_vtable_shim
};

static s_tag_block_definition scenario_lightmap_device_machine_probe_value_block =
{
    "scenario_lightmap_device_machine_probe_value", "scenario_lightmap_device_machine_probe_value", 65535, "UNSIGNED_SHORT_MAX",
    &scenario_lightmap_device_machine_probe_value_struct_definition
};

static s_tag_field scenario_lightmap_device_machine_probe_data_value_struct_fields[] =
{
    { _field_struct, "object id", &scenario_object_id_struct },
    { _field_real, "x0" },
    { _field_real, "x1" },
    { _field_real, "y0" },
    { _field_real, "y1" },
    { _field_real, "z0" },
    { _field_real, "z1" },
    { _field_block, "probes", &scenario_lightmap_device_machine_probe_value_block },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_device_machine_probe_data_value_struct_definition =
{
    "scenario_lightmap_device_machine_probe_data_value", "scenario_lightmap_device_machine_probe_data_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 286,
    { 0xBA9A8872, 0xAE5B4F65, 0xA6462078, 0xEAEAD21B },
    scenario_lightmap_device_machine_probe_data_value_struct_fields, 44, "sizeof(struct s_scenario_lightmap_device_machine_probe_data)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_device_machine_probe_data_value_struct_definition_vtable_shim
};

static s_tag_block_definition scenario_lightmap_device_machine_probe_data_value_block =
{
    "scenario_lightmap_device_machine_probe_data_value", "scenario_lightmap_device_machine_probe_data_value", 65535, "UNSIGNED_SHORT_MAX",
    &scenario_lightmap_device_machine_probe_data_value_struct_definition
};

static s_tag_field scenario_lightmap_pervertex_data_struct_fields[] =
{
    { _field_block, "full lightprobe data", &full_lightprobe_block },
    { _field_block, "converted lightprobe", &converted_lightprobe_block },
    { _field_real, "vertex buffer hdr scale" },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_pervertex_data_struct_definition =
{
    "scenario_lightmap_pervertex_data", "scenario_lightmap_pervertex_data",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 324,
    { 0x3DD36A68, 0x5AEB4412, 0xB0413C8F, 0xCEF9B4A7 },
    scenario_lightmap_pervertex_data_struct_fields, 28, "sizeof(struct s_scenario_lightmap_pervertex_data)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_pervertex_data_struct_definition_vtable_shim
};

static s_tag_block_definition scenario_lightmap_pervertex_data_block =
{
    "scenario_lightmap_pervertex_data", "scenario_lightmap_pervertex_data", 32768, "(1024*32)",
    &scenario_lightmap_pervertex_data_struct_definition
};

static s_tag_field scenario_lightmap_pervertex_data_run_time_struct_fields[] =
{
    { _field_short_integer, "vertex buffer index" },
    { _field_short_integer, "vertex buffer hdr scale" },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_pervertex_data_run_time_struct_definition =
{
    "scenario_lightmap_pervertex_data_run_time", "scenario_lightmap_pervertex_data_run_time",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 334,
    { 0x5404B6C8, 0xA20A4BD3, 0x8344BBB3, 0x2D5DAD6D },
    scenario_lightmap_pervertex_data_run_time_struct_fields, 4, "sizeof(struct s_scenario_lightmap_pervertex_data_run_time)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_pervertex_data_run_time_struct_definition_vtable_shim
};

static s_tag_block_definition scenario_lightmap_pervertex_data_run_time_block =
{
    "scenario_lightmap_pervertex_data_run_time", "scenario_lightmap_pervertex_data_run_time", 32768, "(1024*32)",
    &scenario_lightmap_pervertex_data_run_time_struct_definition
};

static s_tag_field scenario_lightmap_cluster_data_struct_fields[] =
{
    { _field_short_integer, "lightprobe texture array index" },
    { _field_short_integer, "pervertex block index" },
    { _field_long_integer, "pervertex block offset" },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_cluster_data_struct_definition =
{
    "scenario_lightmap_cluster_data", "scenario_lightmap_cluster_data",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 343,
    { 0x103A0755, 0xE4ED4051, 0x96CE9FBE, 0x00A61E8F },
    scenario_lightmap_cluster_data_struct_fields, 8, "sizeof(struct s_scenario_lightmap_cluster_data)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_cluster_data_struct_definition_vtable_shim
};

static s_tag_block_definition scenario_lightmap_cluster_data_block =
{
    "scenario_lightmap_cluster_data", "scenario_lightmap_cluster_data", 65535, "UNSIGNED_SHORT_MAX",
    &scenario_lightmap_cluster_data_struct_definition
};

static s_tag_field scenario_lightmap_instance_data_struct_fields[] =
{
    { _field_short_integer, "lightprobe texture array index" },
    { _field_short_integer, "pervertex block index" },
    { _field_short_integer, "probe block index" },
    { _field_pad, "LHWCHFX", reinterpret_cast<void const *>(2) },
    { _field_long_integer, "analytical light index" },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_instance_data_struct_definition =
{
    "scenario_lightmap_instance_data", "scenario_lightmap_instance_data",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 354,
    { 0x02B9848C, 0x68E0495A, 0x8BAAD777, 0x64AF9F2F },
    scenario_lightmap_instance_data_struct_fields, 12, "sizeof(struct s_scenario_lightmap_instance_data)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_instance_data_struct_definition_vtable_shim
};

static s_tag_block_definition scenario_lightmap_instance_data_block =
{
    "scenario_lightmap_instance_data", "scenario_lightmap_instance_data", 65535, "UNSIGNED_SHORT_MAX",
    &scenario_lightmap_instance_data_struct_definition
};

static s_tag_reference_definition lightmap_bitmap_reference = { 2, 'bitm', NULL };

static char const * scenario_lightmap_bsp_flags_strings[] =
{
    "compressed",
    "xsynced geometry*!",
    "relightmapped",
    "generate fake small lightmaps",
    "generated from match data",
    "only a checker board",
    "surface to triangle mapping pruned{surface to tirnalge mapping pruned}",
    "faked lightmap tag for cache build",
    "Optimized for less dp all",
    "hand painted"
};

static s_string_list_definition scenario_lightmap_bsp_flags =
{
    "scenario_lightmap_bsp_flags", NUMBEROF(scenario_lightmap_bsp_flags_strings), scenario_lightmap_bsp_flags_strings,
    NULL, NULL, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 371 }
};

static s_tag_field wentness_bit_vector_struct_fields[] =
{
    { _field_long_integer, "bits" },
    { _field_terminator }
};

static s_tag_struct_definition wentness_bit_vector_struct_definition =
{
    "wentness_bit_vector", "wentness_bit_vector",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 385,
    { 0x7D96F927, 0xE3BA4ED9, 0x854824AB, 0xE8BD309C },
    wentness_bit_vector_struct_fields, 4, "sizeof(long)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &wentness_bit_vector_struct_definition_vtable_shim
};

static s_tag_block_definition wentness_bit_vector_block =
{
    "wentness_bit_vector", "wentness_bit_vector", 65535, "UNSIGNED_SHORT_MAX",
    &wentness_bit_vector_struct_definition
};

static s_tag_field wentness_byte_vector_struct_fields[] =
{
    { _field_char_integer, "bytes" },
    { _field_terminator }
};

static s_tag_struct_definition wentness_byte_vector_struct_definition =
{
    "wentness_byte_vector", "wentness_byte_vector",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 391,
    { 0x3CA1F30D, 0xBE644E28, 0x9BA62C05, 0xF671C6DB },
    wentness_byte_vector_struct_fields, 1, "sizeof(byte)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &wentness_byte_vector_struct_definition_vtable_shim
};

static s_tag_block_definition wentness_byte_vector_block =
{
    "wentness_byte_vector", "wentness_byte_vector", 65535, "UNSIGNED_SHORT_MAX",
    &wentness_byte_vector_struct_definition
};

static s_tag_field cluster_wetness_offset_block_struct_fields[] =
{
    { _field_long_integer, "cluster offset" },
    { _field_terminator }
};

static s_tag_struct_definition cluster_wetness_offset_block_struct_definition =
{
    "cluster_wetness_offset_block", "cluster_wetness_offset_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 399,
    { 0x34C4130F, 0x9F824EFA, 0xA1ED71C7, 0x2FFB56DE },
    cluster_wetness_offset_block_struct_fields, 4, "sizeof(long)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &cluster_wetness_offset_block_struct_definition_vtable_shim
};

static s_tag_block_definition cluster_wetness_offset_block =
{
    "cluster_wetness_offset_block", "cluster_wetness_offset_block", 65535, "UNSIGNED_SHORT_MAX",
    &cluster_wetness_offset_block_struct_definition
};

static s_tag_field instance_wetness_instance_block_struct_fields[] =
{
    { _field_long_integer, "cluster offset" },
    { _field_char_integer, "single probe" },
    { _field_pad, "LHWCHFX", reinterpret_cast<void const *>(1) },
    { _field_pad, "DWCIEFG", reinterpret_cast<void const *>(2) },
    { _field_terminator }
};

static s_tag_struct_definition instance_wetness_instance_block_struct_definition =
{
    "instance_wetness_instance_block", "instance_wetness_instance_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 405,
    { 0x6AD8A521, 0xBB2C42CF, 0x8CD61432, 0x47116636 },
    instance_wetness_instance_block_struct_fields, 8, "sizeof(s_instance_wetness_info)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &instance_wetness_instance_block_struct_definition_vtable_shim
};

static s_tag_block_definition instance_wetness_instance_block =
{
    "instance_wetness_instance_block", "instance_wetness_instance_block", 65535, "UNSIGNED_SHORT_MAX",
    &instance_wetness_instance_block_struct_definition
};

static s_tag_field triangle_mapping_block_struct_fields[] =
{
    { _field_long_integer, "word*" },
    { _field_terminator }
};

static s_tag_struct_definition triangle_mapping_block_struct_definition =
{
    "triangle_mapping_block", "triangle_mapping_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 414,
    { 0xE555CA90, 0xD7984A4D, 0xA70E7F34, 0xD97143EE },
    triangle_mapping_block_struct_fields, 4, "sizeof(dword)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &triangle_mapping_block_struct_definition_vtable_shim
};

static s_tag_block_definition triangle_mapping_block =
{
    "triangle_mapping_block", "triangle_mapping_block", 2147483647, "LONG_MAX",
    &triangle_mapping_block_struct_definition
};

static s_tag_field triangle_mapping_per_mesh_block_struct_fields[] =
{
    { _field_block, "mesh", &triangle_mapping_block },
    { _field_terminator }
};

static s_tag_struct_definition triangle_mapping_per_mesh_block_struct_definition =
{
    "triangle_mapping_per_mesh_block", "triangle_mapping_per_mesh_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 421,
    { 0x662F1A28, 0xCF484602, 0x8BA6B022, 0x563BAA22 },
    triangle_mapping_per_mesh_block_struct_fields, 12, "sizeof(s_reordered_triangle)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &triangle_mapping_per_mesh_block_struct_definition_vtable_shim
};

static s_tag_block_definition triangle_mapping_per_mesh_block =
{
    "triangle_mapping_per_mesh_block", "triangle_mapping_per_mesh_block", 8191, "(8*1024-1)",
    &triangle_mapping_per_mesh_block_struct_definition
};

static s_tag_field scenario_lightmap_bsp_data_block_struct_fields[] =
{
    { _field_word_flags, "flags", &scenario_lightmap_bsp_flags },
    { _field_short_integer, "bsp reference index" },
    { _field_long_integer, "structure BSP import checksum" },
    { _field_tag_reference, "faux sh3 texture reference", &lightmap_bitmap_reference },
    { _field_real, "perpixel compression scalar" },
    { _field_tag_reference, "light direction texture reference", &lightmap_bitmap_reference },
    { _field_tag_reference, "light intensity texture reference", &lightmap_bitmap_reference },
    { _field_block, "bsp per-vertex data", &scenario_lightmap_pervertex_data_block },
    { _field_block, "bsp per-vertex run-time data", &scenario_lightmap_pervertex_data_run_time_block },
    { _field_block, "clusters", &scenario_lightmap_cluster_data_block },
    { _field_block, "instances", &scenario_lightmap_instance_data_block },
    { _field_block, "probes", &scenario_lightmap_lightprobe_value_block },
    { _field_struct, "imported geometry*", &global_render_geometry_struct },
    { _field_block, "per mesh triangle mapping", &triangle_mapping_per_mesh_block },
    { _field_block, "airprobes", &scenario_lightmap_airprobe_value_block },
    { _field_block, "scenery probes", &scenario_lightmap_scenery_probe_value_block },
    { _field_block, "device machine probes", &scenario_lightmap_device_machine_probe_data_value_block },
    { _field_block, "errors*", &global_error_report_categories_block },
    { _field_block, "self_track", &global_self_track_block },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_bsp_data_block_struct =
{
    "scenario_lightmap_bsp_data_block_struct", "scenario_lightmap_bsp_data_block_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 437,
    { 0x750464BE, 0xDF6E4973, 0x8B70B0DD, 0xDB7F6F3D },
    scenario_lightmap_bsp_data_block_struct_fields, 348, "sizeof(struct s_scenario_lightmap_bsp_data)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_bsp_data_block_struct_struct_vtable
};

static s_tag_block_definition scenario_lightmap_bsp_data_block =
{
    "scenario_lightmap_bsp_data_block", "scenario_lightmap_bsp_data_block", 1, "1",
    &scenario_lightmap_bsp_data_block_struct
};

s_tag_group scenario_lightmap_bsp_data_group =
{
    "scenario_lightmap_bsp_data", 0x11103, 'Lbsp', static_cast<unsigned long>(NONE), 2, false,
    &scenario_lightmap_bsp_data_vtable, &scenario_lightmap_bsp_data_block
};

static s_tag_field scenario_wetness_bsp_data_struct_fields[] =
{
    { _field_short_integer, "bsp reference index" },
    { _field_pad, "LHWCHFX", reinterpret_cast<void const *>(2) },
    { _field_long_integer, "structure BSP import checksum" },
    { _field_long_integer, "lightmap BSP import checksum" },
    { _field_long_integer, "design BSP checksum" },
    { _field_long_integer, "air_probe offset" },
    { _field_long_integer, "senary_probe offset" },
    { _field_long_integer, "machinery_offset" },
    { _field_tag_reference, "wetness pervertrex texture reference", &lightmap_bitmap_reference },
    { _field_block, "wetness", &wentness_bit_vector_block },
    { _field_block, "wetness in bytes", &wentness_byte_vector_block },
    { _field_block, "cluster_offset", &cluster_wetness_offset_block },
    { _field_block, "instance_offset", &instance_wetness_instance_block },
    { _field_terminator }
};

static s_tag_struct_definition scenario_wetness_bsp_data_struct_definition =
{
    "scenario_wetness_bsp_data_struct_definition", "scenario_wetness_bsp_data_struct_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 480,
    { 0xC4FBE9A5, 0x725F4AAB, 0xADC5FCB1, 0x1319CF80 },
    scenario_wetness_bsp_data_struct_fields, 92, "sizeof(struct s_scenario_wetness_bsp_data)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_wetness_bsp_data_struct_definition_vtable_shim
};

s_tag_block_definition scenario_wetness_bsp_data_block =
{
    "scenario_wetness_bsp_data_block", "scenario_wetness_bsp_data_block", 1, "1",
    &scenario_wetness_bsp_data_struct_definition
};

s_tag_group scenario_wetness_bsp_data_group =
{
    "scenario_wetness_bsp_data", 0x2, 'wetn', static_cast<unsigned long>(NONE), 1, false,
    &legacy_scenario_wetness_bsp_data_vtable_shim, &scenario_wetness_bsp_data_block
};

static s_tag_field obsolete_scenario_lightmap_bsp_data_struct_fields[] =
{
    { _field_word_flags, "flags", &scenario_lightmap_bsp_flags },
    { _field_short_integer, "bsp reference index" },
    { _field_long_integer, "structure BSP import checksum" },
    { _field_tag_reference, "faux sh3 texture reference", &lightmap_bitmap_reference },
    { _field_real, "perpixel compression scalar" },
    { _field_real, "pervertex compression scalar" },
    { _field_tag_reference, "light direction texture reference", &lightmap_bitmap_reference },
    { _field_tag_reference, "light intensity texture reference", &lightmap_bitmap_reference },
    { _field_tag_reference, "flip mask texture reference", &lightmap_bitmap_reference },
    { _field_tag_reference, "pervertex dualvMF direction texture reference", &lightmap_bitmap_reference },
    { _field_tag_reference, "pervertex dualvMF intensity texture reference", &lightmap_bitmap_reference },
    { _field_block, "bsp per-vertex data", &scenario_lightmap_pervertex_data_block },
    { _field_block, "clusters", &scenario_lightmap_cluster_data_block },
    { _field_block, "instances", &scenario_lightmap_instance_data_block },
    { _field_block, "probes", &scenario_lightmap_lightprobe_value_block },
    { _field_struct, "imported geometry*", &global_render_geometry_struct },
    { _field_terminator }
};

static s_tag_struct_definition obsolete_scenario_lightmap_bsp_data_struct_definition =
{
    "obsolete_scenario_lightmap_bsp_data", "obsolete_scenario_lightmap_bsp_data",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 498,
    { 0x05616753, 0xCB3C48EF, 0x8F0AC4E2, 0x79129381 },
    obsolete_scenario_lightmap_bsp_data_struct_fields, 316, "sizeof(struct s_obsolete_scenario_lightmap_bsp_data)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &obsolete_scenario_lightmap_bsp_data_struct_definition_vtable_shim
};

static s_tag_block_definition obsolete_scenario_lightmap_bsp_data_block =
{
    "obsolete_scenario_lightmap_bsp_data", "obsolete_scenario_lightmap_bsp_data", 32, "LONG_BITS",
    &obsolete_scenario_lightmap_bsp_data_struct_definition
};

static s_tag_field uber_light_index_mapping_per_bsp_data_struct_fields[] =
{
    { _field_char_integer, "new index" },
    { _field_terminator }
};

static s_tag_struct_definition uber_light_index_mapping_per_bsp_data_struct_definition =
{
    "uber_light_index_mapping_per_bsp_data", "uber_light_index_mapping_per_bsp_data",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 536,
    { 0x7BC7A94C, 0x39184F6C, 0x9357E4F6, 0xC0B7D8C3 },
    uber_light_index_mapping_per_bsp_data_struct_fields, 1, "sizeof(char)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &uber_light_index_mapping_per_bsp_data_struct_definition_vtable_shim
};

static s_tag_array_definition uber_light_index_mapping_per_bsp_data_array =
{
    "uber_light_index_mapping_per_bsp_data", 16, "MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO", &uber_light_index_mapping_per_bsp_data_struct_definition
};

static s_tag_field uber_light_index_mapping_data_struct_fields[] =
{
    { _field_array, "bsp mapping", &uber_light_index_mapping_per_bsp_data_array },
    { _field_terminator }
};

static s_tag_struct_definition uber_light_index_mapping_data_struct_definition =
{
    "uber_light_index_mapping_data", "uber_light_index_mapping_data",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 542,
    { 0xED813CED, 0xBFAE4F15, 0x8422468D, 0xB1AA9D2C },
    uber_light_index_mapping_data_struct_fields, 16, "sizeof(s_scenario_lightmap_uber_light_index_mapping)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &uber_light_index_mapping_data_struct_definition_vtable_shim
};

static s_tag_block_definition uber_light_index_mapping_data_block =
{
    "uber_light_index_mapping_data", "uber_light_index_mapping_data", 1, "1",
    &uber_light_index_mapping_data_struct_definition
};

static s_tag_reference_definition lightmap_bsp_data_reference = { 0, 'Lbsp', NULL };

static s_tag_reference_definition wetness_bsp_data_reference = { 0, 'wetn', NULL };

static s_tag_field scenario_lightmap_bsp_data_reference_block_struct_fields[] =
{
    { _field_tag_reference, "lightmap bsp data reference", &lightmap_bsp_data_reference },
    { _field_tag_reference, "wetness bsp reference", &wetness_bsp_data_reference },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_bsp_data_reference_block_struct_definition =
{
    "scenario_lightmap_bsp_data_reference_block", "scenario_lightmap_bsp_data_reference_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 563,
    { 0xFFDC5A33, 0x248B4BA2, 0xBC16903E, 0xABBC58E9 },
    scenario_lightmap_bsp_data_reference_block_struct_fields, 32, "sizeof(s_scenario_lightmap_bsp_data_reference)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_bsp_data_reference_block_struct_definition_vtable_shim
};

static s_tag_block_definition scenario_lightmap_bsp_data_reference_block =
{
    "scenario_lightmap_bsp_data_reference_block", "scenario_lightmap_bsp_data_reference_block", 32, "LONG_BITS",
    &scenario_lightmap_bsp_data_reference_block_struct_definition
};

static s_tag_field scenario_lightmap_block_struct_fields[] =
{
    { _field_long_integer, "job guid" },
    { _field_block, "lightmap BSP references", &scenario_lightmap_bsp_data_reference_block },
    { _field_block, "airprobes", &scenario_lightmap_airprobe_value_block },
    { _field_block, "scenery probes", &scenario_lightmap_scenery_probe_value_block },
    { _field_block, "device machine probes", &scenario_lightmap_device_machine_probe_data_value_block },
    { _field_block, "lightmap BSP's", &obsolete_scenario_lightmap_bsp_data_block },
    { _field_block, "uber light bsp index remapping", &uber_light_index_mapping_data_block },
    { _field_terminator }
};

static s_tag_struct_definition scenario_lightmap_block_struct =
{
    "scenario_lightmap_block_struct", "scenario_lightmap_block_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 578,
    { 0xD871C433, 0xD2864E9F, 0xB2E8B245, 0x76BE82ED },
    scenario_lightmap_block_struct_fields, 76, "sizeof(struct s_scenario_lightmap)",
    0, static_cast<unsigned long>(NONE), NONE, NULL, 0, NULL, 0, NULL, false,
    &scenario_lightmap_block_struct_struct_vtable
};

static s_tag_block_definition scenario_lightmap_block =
{
    "scenario_lightmap_block", "scenario_lightmap_block", 1, "1",
    &scenario_lightmap_block_struct
};

s_tag_group scenario_lightmap_group =
{
    "scenario_lightmap", 0x11103, 'sLdT', static_cast<unsigned long>(NONE), 1, false,
    &scenario_lightmap_vtable, &scenario_lightmap_block
};

/* ---------- public code */

bool postprocess_per_vertex_lightmap_data(
    long tag_index,
    s_scenario_lightmap_pervertex_data * pervertex_data,
    s_scenario_lightmap_pervertex_data_run_time * run_time,
    c_tag_geometry_editor * geometry_editor)
{
    bool success = true;
    tag_block_delete_all_elements(&pervertex_data->full_lightprobe_data);
    long element_count = pervertex_data->converted_lightprobe.count;
    run_time->vertex_buffer_index = NONE;
    if (element_count > 0)
    {
        success = false;
        run_time->vertex_buffer_index = static_cast<short>(geometry_editor->add_vertex_buffer(
            _vertex_buffer_declaration_lightmap_per_vertex_lightprobe,
            static_cast<long>(ceil(element_count * 1.5f))));
        run_time->vertex_buffer_hdr_scale = real_to_half(pervertex_data->vertex_buffer_hdr_scale);
        if (run_time->vertex_buffer_index != NONE)
        {
            c_tag_vertex_buffer_editor vertex_buffer(geometry_editor, run_time->vertex_buffer_index);
            {
                long type = rasterizer_vertex_get_declaration(_vertex_buffer_declaration_lightmap_per_vertex_lightprobe)->type;
                long stride = rasterizer_vertex_get_stride_from_declaration(type);
                assert_tag_debug_untracked_jul_11_2011(630, 4==stride);
                stride = 6;

                unsigned char * output = static_cast<unsigned char *>(vertex_buffer.write_lock());
                for (long vertex_index = 0; vertex_index < pervertex_data->converted_lightprobe.count; ++vertex_index)
                {
                    half_single_vmf_lightprobe const * vertex = static_cast<half_single_vmf_lightprobe const *>(
                        tag_block_get_element_with_size(&pervertex_data->converted_lightprobe, vertex_index, sizeof(half_single_vmf_lightprobe)));
                    s_packed_single_vmf_lightprobe bits;
                    bits.term0 = vertex->vmf_terms[0];
                    bits.term7 = static_cast<unsigned long>(sqrt(vertex->vmf_terms[7] / 65535.0f) * 3.0f);
                    bits.term4 = static_cast<unsigned long>(sqrt(vertex->vmf_terms[4] / 65535.0f) * 31.0f);
                    bits.term5 = static_cast<unsigned long>(sqrt(vertex->vmf_terms[5] / 65535.0f) * 31.0f);
                    bits.term6 = static_cast<unsigned long>(sqrt(vertex->vmf_terms[6] / 65535.0f) * 31.0f);
                    bits.term1 = static_cast<unsigned long>(sqrt(vertex->vmf_terms[1] / 65535.0f) * 255.0f);
                    bits.term2 = static_cast<unsigned long>(sqrt(vertex->vmf_terms[2] / 65535.0f) * 255.0f);
                    bits.term3 = static_cast<unsigned long>(sqrt(vertex->vmf_terms[3] / 65535.0f) * 255.0f);
                    memcpy(output + vertex_index * stride, &bits, stride);
                }
            }
            success = vertex_buffer.unlock();
        }
    }
    tag_block_delete_all_elements(&pervertex_data->converted_lightprobe);
    return success;
}

bool postprocess_lightmap_bsp_data(long tag_index, void * block, bool for_editor)
{
    if (!for_editor)
    {
        s_scenario_lightmap_bsp_data * lightmap_bsp = static_cast<s_scenario_lightmap_bsp_data *>(block);
        if (!TEST_BIT(lightmap_bsp->flags, _scenario_lightmap_processed_geometry_bit))
        {
            render_geometry_teardown(&lightmap_bsp->geometry);
            process_lightmap_bsp_pervertex_data_for_xsync(tag_index, lightmap_bsp);
            render_geometry_fixup(&lightmap_bsp->geometry);
        }
    }
    return true;
}

bool process_lightmap_bsp_pervertex_data_for_xsync(long tag_index, s_scenario_lightmap_bsp_data * lightmap_bsp)
{
    if (!TEST_BIT(lightmap_bsp->flags, _scenario_lightmap_processed_geometry_bit))
    {
        c_tag_geometry_editor output(&lightmap_bsp->geometry);
        tag_block_resize(&lightmap_bsp->pervertex_data_run_time, lightmap_bsp->pervertex_data.count);
        for (long current_index = 0; current_index < lightmap_bsp->pervertex_data.count; ++current_index)
        {
            s_scenario_lightmap_pervertex_data * source = static_cast<s_scenario_lightmap_pervertex_data *>(
                tag_block_get_element_with_size(&lightmap_bsp->pervertex_data, current_index, sizeof(s_scenario_lightmap_pervertex_data)));
            s_scenario_lightmap_pervertex_data_run_time * destination = static_cast<s_scenario_lightmap_pervertex_data_run_time *>(
                tag_block_get_element_with_size(&lightmap_bsp->pervertex_data_run_time, current_index, sizeof(s_scenario_lightmap_pervertex_data_run_time)));
            postprocess_per_vertex_lightmap_data(tag_index, source, destination, &output);
        }
        SET_FLAG(lightmap_bsp->flags, _scenario_lightmap_processed_geometry_bit, true);
        tag_block_resize(&lightmap_bsp->pervertex_data, 0);
    }
    return true;
}

bool c_scenario_lightmap_definition_vtable::can_group_ever_load_in_game(void)
{
    return !prune_scenario_lightmaps;
}

bool c_scenario_lightmap_bsp_data_vtable::can_group_ever_load_in_game(void)
{
    return !prune_scenario_lightmaps;
}

unsigned long c_scenario_lightmap_definition_vtable::get_current_xsync_version(void)
{
    return g_enable_tag_resources_on_xsync ? k_render_geometry_xsync_version : 0;
}

unsigned long c_scenario_lightmap_bsp_data_vtable::get_current_xsync_version(void)
{
    return g_enable_tag_resources_on_xsync ? k_render_geometry_xsync_version : 0;
}

bool c_scenario_lightmap_definition_vtable::postprocess_tag_on_sync(
    long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * registry, bool)
{
    bool succeeded = true;
    if (platform == _runtime_platform_xenon && (g_enable_tag_resources_on_xsync || registry))
    {
        s_scenario_lightmap * root = static_cast<s_scenario_lightmap *>(tag_get(SCENARIO_LIGHTMAP_TAG, tag_index));
        for (long type_index = 0; type_index < k_scenario_lightmap_bsp_type_count; ++type_index)
        {
            for (long bsp_index = 0; succeeded && bsp_index < root->normal_lightmap_bsp_references.count; ++bsp_index)
            {
                s_scenario_lightmap_bsp_data * data = root->get_lightmap_bsp(bsp_index);
                if (data)
                {
                    succeeded = succeeded && process_lightmap_bsp_pervertex_data_for_xsync(tag_index, data);
                    succeeded = succeeded && render_geometry_process_for_sync(&data->geometry, platform, tag_get_group_tag(tag_index));
                }
            }
        }
    }
    return succeeded;
}

bool c_scenario_lightmap_bsp_data_vtable::postprocess_tag_on_sync(
    long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * registry, bool)
{
    bool succeeded = true;
    if (platform == _runtime_platform_xenon && (g_enable_tag_resources_on_xsync || registry))
    {
        s_scenario_lightmap_bsp_data * data = static_cast<s_scenario_lightmap_bsp_data *>(tag_get(SCENARIO_LIGHTMAP_BSP_DATA_TAG, tag_index));
        succeeded = succeeded && process_lightmap_bsp_pervertex_data_for_xsync(tag_index, data);
        succeeded = succeeded && render_geometry_process_for_sync(&data->geometry, platform, tag_get_group_tag(tag_index));
    }
    return succeeded;
}

bool scenario_lightmap_reconstruct_fast_iteration_lightmaps_from_match_data(
    scenario const *scenario_definition, long lightmap_index)
{
    bool reconstructed = false;
    return reconstructed;
}

long scenario_lightmap_find_bsp_data_index(
    long lightmap_index, long bsp_index, e_scenario_lightmap_bsp_type bsp_type)
{
    long reference_index = NONE;
    if (lightmap_index != NONE)
    {
        s_scenario_lightmap *definition = static_cast<s_scenario_lightmap *>(tag_get(SCENARIO_LIGHTMAP_TAG, lightmap_index));
        if (bsp_index < definition->normal_lightmap_bsp_references.count)
        {
            s_scenario_lightmap_bsp_data *data = definition->get_lightmap_bsp(bsp_index);
            if (data)
                reference_index = bsp_index;
        }
    }
    return reference_index;
}

s_scenario_lightmap_bsp_data *scenario_lightmap_find_bsp(
    long lightmap_index, long bsp_index, e_scenario_lightmap_bsp_type bsp_type)
{
    s_scenario_lightmap_bsp_data *value = 0;
    long reference_index = scenario_lightmap_find_bsp_data_index(lightmap_index, bsp_index, bsp_type);
    if (reference_index != NONE)
    {
        s_scenario_lightmap *definition = static_cast<s_scenario_lightmap *>(tag_get(SCENARIO_LIGHTMAP_TAG, lightmap_index));
        value = definition->get_lightmap_bsp(reference_index);
    }
    return value;
}

s_scenario_wetness_bsp_data *scenario_wetness_map_find_bsp(long lightmap_index, long bsp_index)
{
    s_scenario_wetness_bsp_data *value = 0;
    s_scenario_lightmap const *definition = static_cast<s_scenario_lightmap const *>(tag_get(SCENARIO_LIGHTMAP_TAG, lightmap_index));
    if (!definition)
    {
        goto done;
    }
    if (!static_cast<long>(bsp_index >= 0 && bsp_index < definition->normal_lightmap_bsp_references.count))
    {
        goto done;
    }
    if (bsp_index >= 0 && bsp_index < definition->normal_lightmap_bsp_references.count)
    {
        s_scenario_lightmap_bsp_data_reference const *reference =
            static_cast<s_scenario_lightmap_bsp_data_reference const *>(tag_block_get_element_with_size(
                &definition->normal_lightmap_bsp_references, bsp_index, sizeof(s_scenario_lightmap_bsp_data_reference)));
        long tag_index = reference->wetness_bsp_data.index;
        if (NONE != tag_index)
            value = static_cast<s_scenario_wetness_bsp_data *>(tag_get(SCENARIO_WETNESS_BSP_DATA_TAG, tag_index));
    }
done:
    return value;
}

c_rasterizer_vertex_buffer * scenario_lightmap_bsp_get_runtime_vertex_buffer(
    s_scenario_lightmap_bsp_data const * lightmap_bsp,
    long vertex_buffer_index,
    long structure_bsp_index)
{
    c_rasterizer_vertex_buffer * buffer = 0;
    s_render_geometry const * definition = 0;

    assert_tag_debug_untracked_jul_11_2011(1197, lightmap_bsp);
    assert_tag_debug_untracked_jul_11_2011(1198, vertex_buffer_index!=NONE);

    definition = scenario_structure_bsp_get_render_geometry(global_scenario_index_get(), structure_bsp_index);
    if (definition)
    {
        buffer = render_geometry_get_vertex_buffer(definition, vertex_buffer_index);
    }

    return buffer;
}

s_scenario_lightmap_bsp_data *s_scenario_lightmap::get_lightmap_bsp(long bsp_index)
{
    if (bsp_index >= 0 && bsp_index < normal_lightmap_bsp_references.count)
    {
        s_scenario_lightmap_bsp_data_reference const *element =
            static_cast<s_scenario_lightmap_bsp_data_reference const *>(tag_block_get_element_with_size(
                &normal_lightmap_bsp_references, bsp_index, sizeof(s_scenario_lightmap_bsp_data_reference)));
        long index = element->lightmap_bsp_data.index;
        if (NONE != index)
        {
            s_scenario_lightmap_bsp_data *data = static_cast<s_scenario_lightmap_bsp_data *>(tag_get(SCENARIO_LIGHTMAP_BSP_DATA_TAG, index));
            return data;
        }
    }
    return 0;
}

s_scenario_lightmap_bsp_data const *s_scenario_lightmap::get_lightmap_bsp(long bsp_index) const
{
    if (bsp_index >= 0 && bsp_index < normal_lightmap_bsp_references.count)
    {
        s_scenario_lightmap_bsp_data_reference const *element =
            static_cast<s_scenario_lightmap_bsp_data_reference const *>(tag_block_get_element_with_size(
                &normal_lightmap_bsp_references, bsp_index, sizeof(s_scenario_lightmap_bsp_data_reference)));
        long index = element->lightmap_bsp_data.index;
        if (NONE != index)
        {
            s_scenario_lightmap_bsp_data const *data = static_cast<s_scenario_lightmap_bsp_data const *>(tag_get(SCENARIO_LIGHTMAP_BSP_DATA_TAG, index));
            return data;
        }
    }
    return 0;
}

s_scenario_wetness_bsp_data const * scenario_wetness_bsp_data_get_by_index(long structure_bsp_index)
{
    s_scenario_wetness_bsp_data const * result = 0;
    scenario const * source = global_scenario_get();

    if (!source)
    {
        goto done;
    }
    if (source->lightmap.index != NONE)
    {
        s_scenario_lightmap const * lightmap =
            static_cast<s_scenario_lightmap const *>(tag_get(SCENARIO_LIGHTMAP_TAG, source->lightmap.index));

        if (!lightmap)
        {
            goto done;
        }
        if (VALID_INDEX(structure_bsp_index, source->structure_bsp_references.count) == 0)
        {
            goto done;
        }
        {
            long bsp_tag_index = scenario_structure_bsp_tag_index_get(source, structure_bsp_index);
            if (bsp_tag_index == NONE)
            {
                goto done;
            }
            if (VALID_INDEX(structure_bsp_index, lightmap->normal_lightmap_bsp_references.count))
            {
                s_scenario_lightmap_bsp_data_reference const * reference =
                    static_cast<s_scenario_lightmap_bsp_data_reference const *>(tag_block_get_element_with_size(
                        &lightmap->normal_lightmap_bsp_references,
                        structure_bsp_index,
                        sizeof(s_scenario_lightmap_bsp_data_reference)));
                long tag_index = reference->wetness_bsp_data.index;
                if (NONE != tag_index)
                {
                    result = static_cast<s_scenario_wetness_bsp_data const *>(tag_get(SCENARIO_WETNESS_BSP_DATA_TAG, tag_index));
                }
            }
        }
    }

done:
    return result;
}

s_scenario_lightmap_bsp_data const * scenario_bsp_lightmap_data_get_by_index(long scenario_index, long structure_bsp_index)
{
    s_scenario_lightmap_bsp_data const * result = 0;
    scenario const * scenario = static_cast<::scenario const *>(tag_get('scnr', scenario_index));

    if (!scenario)
    {
        goto done;
    }
    if (scenario->lightmap.index != NONE)
    {
        s_scenario_lightmap const * lightmap =
            static_cast<s_scenario_lightmap const *>(tag_get(SCENARIO_LIGHTMAP_TAG, scenario->lightmap.index));

        if (!lightmap)
        {
            goto done;
        }
        if (VALID_INDEX(structure_bsp_index, scenario->structure_bsp_references.count) == 0)
        {
            goto done;
        }
        {
            long bsp_tag_index = scenario_structure_bsp_tag_index_get(scenario, structure_bsp_index);
            if (bsp_tag_index == NONE)
            {
                goto done;
            }
            {
                result = lightmap->get_lightmap_bsp(structure_bsp_index);
            }
        }
    }

done:
    return result;
}

void inspect_lightmap_status(void)
{
    events_suppress_output(false);
    events_set_output_level_by_name("inspection:", _event_verbose);

    generate_event(_event_message, "inspection: %s using default lighting", render_default_lighting ? "" : "not");

    struct scenario const * scenario = global_scenario_get();
    if (!scenario)
        return;

    if (NONE == scenario->lightmap.index)
    {
        generate_event(_event_error, "inspection: lightmap reference from scenario is broken %s", scenario->lightmap.name);
        if (prune_scenario_lightmaps)
        {
            generate_event(_event_warning, "inspection: you ordered 'prune_scenario_lightmaps' in init.txt");
        }
    }
    else
    {
        generate_event(_event_message, "inspection: lightmap referenced to %s", scenario->lightmap.name);

        long zone_set_index = scenario_zone_set_index_get();
        s_scenario_zone_set const * scenario_zone_set = static_cast<s_scenario_zone_set const *>(
            tag_block_get_element_with_size(&scenario->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
        unsigned long bsp_zone_flags = scenario_zone_set->bsp_zone_flags;
        s_scenario_lightmap const * scenario_lightmap = static_cast<s_scenario_lightmap const *>(
            tag_get(SCENARIO_LIGHTMAP_TAG, scenario->lightmap.index));

        if (scenario_lightmap->normal_lightmap_bsp_references.count != scenario->structure_bsp_references.count)
        {
            generate_event(_event_error, "inspection: scenario_lightmap need to be updated by 'link to scenario lightmap', and try force-xsync with the latest tool.exe");
            return;
        }

        for (long bsp_index = 0; bsp_index < scenario->structure_bsp_references.count; ++bsp_index)
        {
            if (!TEST_BIT(bsp_zone_flags, bsp_index))
                continue;

            s_tag_reference const * bsp_reference = global_structure_bsp_tag_reference_get(scenario, bsp_index);
            generate_event(_event_message, "inspection: status for bsp %s:", bsp_reference->name);

            struct structure_bsp const * structure_bsp = static_cast<struct structure_bsp const *>(
                tag_get(STRUCTURE_BSP_TAG, bsp_reference->index));

            assert_tag_debug_untracked_jul_11_2011(1376, scenario_lightmap->normal_lightmap_bsp_references.count > bsp_index);
            s_scenario_lightmap_bsp_data_reference const * lightmap_reference = static_cast<s_scenario_lightmap_bsp_data_reference const *>(
                tag_block_get_element_with_size(&scenario_lightmap->normal_lightmap_bsp_references, bsp_index, sizeof(s_scenario_lightmap_bsp_data_reference)));
            if (!lightmap_reference)
            {
                generate_event(_event_message, "inspection: reference not found");
            }
            else
            {
                generate_event(_event_message, "inspection: referenced to %s. %s", lightmap_reference->lightmap_bsp_data.name,
                    NONE == lightmap_reference->lightmap_bsp_data.index ? " not resolved!!" : "successfully resolved");

                if (NONE != lightmap_reference->lightmap_bsp_data.index)
                {
                    s_scenario_lightmap_bsp_data const * lightmap_bsp_data = static_cast<s_scenario_lightmap_bsp_data const *>(
                        tag_get(SCENARIO_LIGHTMAP_BSP_DATA_TAG, lightmap_reference->lightmap_bsp_data.index));

                    if (lightmap_bsp_data->bsp_index != bsp_index)
                    {
                        generate_event(_event_warning, "inspection: bsp index does not match, but we don't care it anymore");
                    }

                    assert_tag_debug_untracked_jul_11_2011(1398, lightmap_bsp_data);
                    if (lightmap_bsp_data->structure_bsp_checksum != structure_bsp->checksum)
                    {
                        generate_event(_event_error, "inspection: checksum does not match");
                    }
                    else
                    {
                        generate_event(_event_message, "inspection: checksum match");
                    }
                }
            }
        }
    }
}

void s_scenario_wetness_bsp_data::clear(void)
{
    bsp_index = NONE;
    structure_bsp_checksum = NONE;
    machinery_offset = NONE;
    scenery_probe_offset = NONE;
    air_probe_offset = NONE;
    tag_reference_clear(&wetness_map);
    tag_block_delete_all_elements(&wetness_bit_vector);
    tag_block_delete_all_elements(&wetness_byte_vector);
    tag_block_delete_all_elements(&cluster_wetness_offsets);
    tag_block_delete_all_elements(&instance_wetness_offsets);
}

void fix_analytical_index(long * analytical_light_index, s_scenario_lightmap_uber_light_index_mapping * mapping)
{
    if ((*analytical_light_index & 0xFFBEEF00) != 0xFFBEEF00 && *analytical_light_index != 0)
    {
        long bsp_index;
        long index;
        decode_max_light_unique_id(&bsp_index, &index, *analytical_light_index);
        assert_tag_debug_untracked_jul_11_2011(1434, VALID_INDEX(bsp_index, MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO));
        bsp_index = mapping->bsp_mapping[bsp_index];
        *analytical_light_index = build_max_light_unique_id(bsp_index, index);
    }
}

void s_scenario_lightmap_bsp_data::update_uber_light_index(s_scenario_lightmap_uber_light_index_mapping * mapping)
{
    for (long instance_index = 0; instance_index < instance_data.count; ++instance_index)
    {
        s_scenario_lightmap_instance_data * instance = static_cast<s_scenario_lightmap_instance_data *>(
            tag_block_get_element_with_size(&instance_data, instance_index, sizeof(s_scenario_lightmap_instance_data)));
        fix_analytical_index(&instance->analytical_light_index, mapping);
    }

    for (long probe_index = 0; probe_index < probes.count; ++probe_index)
    {
        half_dual_vmf_lightprobe_with_analytical_light_index * probe = static_cast<half_dual_vmf_lightprobe_with_analytical_light_index *>(
            tag_block_get_element_with_size(&probes, probe_index, sizeof(half_dual_vmf_lightprobe_with_analytical_light_index)));
        fix_analytical_index(&probe->analytical_light_index, mapping);
    }

    for (long probe_index = 0; probe_index < airprobes.count; ++probe_index)
    {
        s_scenario_lightmap_airprobe * probe = static_cast<s_scenario_lightmap_airprobe *>(
            tag_block_get_element_with_size(&airprobes, probe_index, sizeof(s_scenario_lightmap_airprobe)));
        fix_analytical_index(&probe->analytical_light_index, mapping);
    }

    for (long probe_index = 0; probe_index < scenery_probes.count; ++probe_index)
    {
        s_scenario_lightmap_scenery_probe * probe = static_cast<s_scenario_lightmap_scenery_probe *>(
            tag_block_get_element_with_size(&scenery_probes, probe_index, sizeof(s_scenario_lightmap_scenery_probe)));
        fix_analytical_index(&probe->analytical_light_index, mapping);
    }

    for (long machine_index = 0; machine_index < device_machine_probes.count; ++machine_index)
    {
        s_scenario_lightmap_device_machine_probe_data * machine = static_cast<s_scenario_lightmap_device_machine_probe_data *>(
            tag_block_get_element_with_size(&device_machine_probes, machine_index, sizeof(s_scenario_lightmap_device_machine_probe_data)));
        for (long probe_index = 0; probe_index < machine->probes.count; ++probe_index)
        {
            s_scenario_lightmap_device_machine_probe * probe = static_cast<s_scenario_lightmap_device_machine_probe *>(
                tag_block_get_element_with_size(&machine->probes, probe_index, sizeof(s_scenario_lightmap_device_machine_probe)));
            fix_analytical_index(&probe->analytical_light_index, mapping);
        }
    }

    for (long mesh_index = 0; mesh_index < geometry.meshes.count; ++mesh_index)
    {
        s_mesh * mesh = static_cast<s_mesh *>(
            tag_block_get_element_with_size(&geometry.meshes, mesh_index, sizeof(s_mesh)));
        for (long subpart_index = 0; subpart_index < mesh->subparts.count; ++subpart_index)
        {
            s_subpart * subpart = static_cast<s_subpart *>(
                tag_block_get_element_with_size(&mesh->subparts, subpart_index, sizeof(s_subpart)));
            fix_analytical_index(&subpart->analytical_light_index, mapping);
        }
    }
}

void inspect_lightmap_bsp_memory(long bsp_index)
{
    structure_bsp const * bsp = global_structure_bsp_get(bsp_index);
    s_scenario_lightmap_bsp_data const * lightmap = global_get_lightmap_bsp_data(bsp_index);
    if (lightmap)
    {
        long uv_bytes = 0;
        long uv_buffer_count = 0;
        long total_size = 0;
        long total_count = 0;
        s_file_reference report_file;
        c_static_string<256> filename;
        filename.print("bsp_%d.report.txt", bsp_index);
        create_report_file_reference(&report_file, filename.get_string(), true);
        if (!file_exists(&report_file))
            file_create(&report_file);
        unsigned long error = 0;
        if (file_open(&report_file, 2, &error))
        {
            {
                c_file_formatted_output output(&report_file);
                output.printf("type\tname\traw(Bytes)\tprt(Bytes)\tpp lighting size(Bytes)\tpv lighting size(Bytes)\tindex size(Bytes)\r\n");

                for (long cluster_index = 0; cluster_index < bsp->clusters.count; ++cluster_index)
                {
                    unsigned long lightmap_size = 0;
                    unsigned long lightprobe_bytes = 0;
                    unsigned long raw_size = 0;
                    unsigned long index_size = 0;

                    structure_cluster const * cluster = static_cast<structure_cluster const *>(
                        tag_block_get_element_with_size(&bsp->clusters, cluster_index, sizeof(structure_cluster)));
                    s_mesh const * mesh = static_cast<s_mesh const *>(
                        tag_block_get_element_with_size(&lightmap->geometry.meshes, cluster->mesh_index, sizeof(s_mesh)));

                    unsigned short texcoord_buffer_index = mesh->vertex_buffer_indices[_vertex_buffer_usage_lightmap_uv];
                    if (NONE != texcoord_buffer_index)
                    {
                        c_rasterizer_vertex_buffer const * buffer =
                            render_geometry_get_vertex_buffer(&lightmap->geometry, texcoord_buffer_index);
                        unsigned long total = 0;
                        unsigned long size = 0;
                        total = buffer->get_vertex_count();
                        size = buffer->get_vertex_stride();
                        uv_bytes += total * size;
                        ++uv_buffer_count;
                        lightmap_size = total * size;
                    }

                    unsigned short raw_vertex_buffer_index = mesh->vertex_buffer_indices[_vertex_buffer_usage_standard];
                    if (NONE != raw_vertex_buffer_index)
                    {
                        c_rasterizer_vertex_buffer const * buffer =
                            render_geometry_get_vertex_buffer(&lightmap->geometry, raw_vertex_buffer_index);
                        unsigned long total = buffer->get_vertex_count();
                        unsigned long size = buffer->get_vertex_stride();
                        raw_size = total * size;
                    }

                    if (reinterpret_cast<unsigned short const &>(mesh->index_buffer_index) != NONE)
                    {
                        c_rasterizer_index_buffer const * index_buffer =
                            render_geometry_get_index_buffer(&lightmap->geometry, static_cast<unsigned short>(mesh->index_buffer_index));
                        index_size = index_buffer->get_index_count() * sizeof(unsigned short);
                    }

                    s_scenario_lightmap_cluster_data const * cluster_data =
                        static_cast<s_scenario_lightmap_cluster_data const *>(tag_block_get_element_with_size(
                            &lightmap->clusters, cluster_index, sizeof(s_scenario_lightmap_cluster_data)));
                    if (cluster_data->per_vertex_data_index != NONE)
                    {
                        s_scenario_lightmap_pervertex_data_run_time const * per_vertex_data =
                            static_cast<s_scenario_lightmap_pervertex_data_run_time const *>(tag_block_get_element_with_size(
                                &lightmap->pervertex_data_run_time, cluster_data->per_vertex_data_index,
                                sizeof(s_scenario_lightmap_pervertex_data_run_time)));
                        if (NONE != per_vertex_data->vertex_buffer_index)
                        {
                            unsigned long count = 0;
                            unsigned long size = 0;
                            c_rasterizer_vertex_buffer const * buffer =
                                render_geometry_get_vertex_buffer(&lightmap->geometry, per_vertex_data->vertex_buffer_index);
                            count = buffer->get_vertex_count();
                            size = buffer->get_vertex_stride();
                            total_size += count * size;
                            ++total_count;
                            lightprobe_bytes = count * size;
                        }
                    }

                    output.printf("cluster\t%d\t%d\t\t%d\t%d\t%d\r\n",
                        cluster_index, raw_size, lightmap_size, lightprobe_bytes, index_size);
                }

                for (long instance_index = 0; instance_index < bsp->instanced_geometry_instances.count; ++instance_index)
                {
                    long instance_uv_bytes = 0;
                    long lightprobe_bytes = 0;
                    long raw_size = 0;
                    long prt_size = 0;
                    long index_size = 0;

                    s_scenario_lightmap_instance_data const * instance_data =
                        static_cast<s_scenario_lightmap_instance_data const *>(tag_block_get_element_with_size(
                            &lightmap->instance_data, instance_index, sizeof(s_scenario_lightmap_instance_data)));
                    structure_instanced_geometry_instance const * instance =
                        static_cast<structure_instanced_geometry_instance const *>(tag_block_get_element_with_size(
                            &bsp->instanced_geometry_instances, instance_index, sizeof(structure_instanced_geometry_instance)));
                    s_mesh const * mesh = static_cast<s_mesh const *>(tag_block_get_element_with_size(
                        &lightmap->geometry.meshes, instance->mesh_index, sizeof(s_mesh)));

                    {
                        unsigned short vertex_buffer_index = mesh->vertex_buffer_indices[_vertex_buffer_usage_standard];
                        if (NONE != vertex_buffer_index)
                        {
                            c_rasterizer_vertex_buffer const * buffer =
                                render_geometry_get_vertex_buffer(&lightmap->geometry, vertex_buffer_index);
                            long total = buffer->get_vertex_count();
                            long size = buffer->get_vertex_stride();
                            raw_size = total * size;
                        }
                    }

                    {
                        unsigned short vertex_buffer_index = mesh->vertex_buffer_indices[_vertex_buffer_usage_prt];
                        if (NONE != vertex_buffer_index)
                        {
                            c_rasterizer_vertex_buffer const * buffer =
                                render_geometry_get_vertex_buffer(&lightmap->geometry, vertex_buffer_index);
                            long total = buffer->get_vertex_count();
                            long size = buffer->get_vertex_stride();
                            prt_size = total * size;
                        }
                    }

                    if (reinterpret_cast<unsigned short const &>(mesh->index_buffer_index) != NONE)
                    {
                        c_rasterizer_index_buffer const * index_buffer =
                            render_geometry_get_index_buffer(&lightmap->geometry, static_cast<unsigned short>(mesh->index_buffer_index));
                        index_size = index_buffer->get_index_count() * sizeof(unsigned short);
                    }

                    if (instance_index < lightmap->geometry.per_instance_lightmap_texcoords_vertex_buffer.count)
                    {
                        short vertex_buffer_index = *static_cast<short const *>(tag_block_get_element_with_size(
                            &lightmap->geometry.per_instance_lightmap_texcoords_vertex_buffer, instance_index, sizeof(short)));
                        if (NONE != vertex_buffer_index)
                        {
                            long total = 0;
                            long size = 0;
                            c_rasterizer_vertex_buffer const * buffer =
                                render_geometry_get_vertex_buffer(&lightmap->geometry, vertex_buffer_index);
                            total = buffer->get_vertex_count();
                            size = buffer->get_vertex_stride();
                            uv_bytes += total * size;
                            ++uv_buffer_count;
                            instance_uv_bytes = total * size;
                        }
                    }

                    if (instance_data->per_vertex_data_index != NONE)
                    {
                        s_scenario_lightmap_pervertex_data_run_time const * per_vertex_data =
                            static_cast<s_scenario_lightmap_pervertex_data_run_time const *>(tag_block_get_element_with_size(
                                &lightmap->pervertex_data_run_time, instance_data->per_vertex_data_index,
                                sizeof(s_scenario_lightmap_pervertex_data_run_time)));
                        if (NONE != per_vertex_data->vertex_buffer_index)
                        {
                            long count = 0;
                            long size = 0;
                            c_rasterizer_vertex_buffer const * buffer =
                                render_geometry_get_vertex_buffer(&lightmap->geometry, per_vertex_data->vertex_buffer_index);
                            count = buffer->get_vertex_count();
                            size = buffer->get_vertex_stride();
                            total_size += count * size;
                            ++total_count;
                            lightprobe_bytes = count * size;
                        }
                    }

                    output.printf("instance\t%s\t%d\t%d\t%d\t%d\t%d\r\n",
                        string_id_get(structure_bsp_get_instance_name(bsp, instance_index)),
                        raw_size, prt_size, instance_uv_bytes, lightprobe_bytes, index_size);
                }

                generate_event(_event_message, "inspection: bsp %d uv: %.1fK(count:%d), per_vertex: %.1fK(count:%d)",
                    bsp_index, uv_bytes / 1024.0f, uv_buffer_count, total_size / 1024.0f, total_count);
            }
            file_close(&report_file);
        }
    }
}

void inspect_lightmap_memories(void)
{
    scenario const * current = global_scenario_get();
    long zone_set_index = scenario_zone_set_index_get();
    s_scenario_zone_set const * definition = static_cast<s_scenario_zone_set const *>(
        tag_block_get_element_with_size(&current->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
    unsigned long flags = definition->bsp_zone_flags;
    for (long bsp_index = 0; bsp_index < MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO; ++bsp_index)
    {
        if (!TEST_BIT(flags, bsp_index))
            continue;
        inspect_lightmap_bsp_memory(bsp_index);
    }
}

bool c_scenario_lightmap_bsp_data_vtable::postprocess_tag(long tag_index, bool for_editor)
{
    if (!for_editor)
    {
        s_scenario_lightmap_bsp_data * lightmap_bsp = static_cast<s_scenario_lightmap_bsp_data *>(tag_get(SCENARIO_LIGHTMAP_BSP_DATA_TAG, tag_index));
        if (!TEST_BIT(lightmap_bsp->flags, _scenario_lightmap_processed_geometry_bit))
        {
            render_geometry_teardown(&lightmap_bsp->geometry);
            process_lightmap_bsp_pervertex_data_for_xsync(tag_index, lightmap_bsp);
            render_geometry_fixup(&lightmap_bsp->geometry);
        }
    }

    if (!for_editor)
    {
        s_scenario_lightmap_bsp_data * lightmap_bsp = static_cast<s_scenario_lightmap_bsp_data *>(tag_get(SCENARIO_LIGHTMAP_BSP_DATA_TAG, tag_index));
        if (runtime_platform_building_for_cache_file())
        {
            assert_tag_debug_untracked_jul_11_2011(196, TEST_BIT(lightmap_bsp->flags, _scenario_lightmap_processed_geometry_bit));
            render_geometry_commit(tag_index, &lightmap_bsp->geometry);
        }
    }
    return true;
}

bool c_scenario_lightmap_bsp_data_vtable::valid_for_reload_stage(e_tag_reload_stage reload_stage)
{
    return reload_stage >= 1;
}

bool c_scenario_lightmap_definition_vtable::postprocess_tag(long tag_index, bool for_editor)
{
    if (!for_editor)
    {
        s_scenario_lightmap * lightmap = static_cast<s_scenario_lightmap *>(tag_get(SCENARIO_LIGHTMAP_TAG, tag_index));
        if (lightmap->uber_light_index_mapping.count > 0)
        {
            s_scenario_lightmap_uber_light_index_mapping * mapping = static_cast<s_scenario_lightmap_uber_light_index_mapping *>(lightmap->uber_light_index_mapping.address);
            for (long bsp_index = 0; bsp_index < lightmap->normal_lightmap_bsp_references.count; ++bsp_index)
            {
                s_scenario_lightmap_bsp_data_reference const * reference = static_cast<s_scenario_lightmap_bsp_data_reference const *>(
                    tag_block_get_element_with_size(&lightmap->normal_lightmap_bsp_references, bsp_index, sizeof(s_scenario_lightmap_bsp_data_reference)));
                if (NONE != reference->lightmap_bsp_data.index)
                {
                    s_scenario_lightmap_bsp_data * lightmap_bsp = static_cast<s_scenario_lightmap_bsp_data *>(tag_get(SCENARIO_LIGHTMAP_BSP_DATA_TAG, reference->lightmap_bsp_data.index));
                    lightmap_bsp->update_uber_light_index(mapping);
                }
            }
        }
    }
    return true;
}

bool c_scenario_lightmap_definition_vtable::valid_for_reload_stage(e_tag_reload_stage reload_stage)
{
    return reload_stage >= 1;
}

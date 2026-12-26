#pragma once
#ifndef __SCENARIO_LIGHTMAP_DEFINITIONS_H__
#define __SCENARIO_LIGHTMAP_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\cseries\runtime_platform.h"
#include "omaha\geometry\geometry_definitions.h"
#include "omaha\objects\object_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    SCENARIO_LIGHTMAP_TAG = 'sLdT',
    SCENARIO_LIGHTMAP_BSP_DATA_TAG = 'Lbsp',
    SCENARIO_WETNESS_BSP_DATA_TAG = 'wetn',
};

enum e_scenario_lightmap_bsp_type
{
    _scenario_lightmap_bsp_type_normal = 0,
    k_scenario_lightmap_bsp_type_count,
};

enum e_scenario_lightmap_bsp_flags
{
    _scenario_lightmap_compressed_bit = 0,
    _scenario_lightmap_processed_geometry_bit,
    _scenario_lightmap_relightmapped_bit,
    _scenario_lightmap_generate_fake_small_lightmaps_bit,
    _scenario_lightmap_generated_from_match_data_bit,
    _scenario_lightmap_only_a_checker_board_bit,
    _scenario_lightmap_surface_to_triangle_mapping_pruned_bit,
    _scenario_lightmap_faked_lightmap_tag_for_cache_build_bit,
    _scenario_lightmap_optimized_for_less_dp_all_bit,
    _scenario_lightmap_hand_painted_bit,
    k_scenario_lightmap_bsp_flags_count,
};

enum
{
    k_dual_vmf_basis_real_coefficients_count = 16,
};

/* ---------- definitions */

struct half_single_vmf_lightprobe
{
    unsigned short vmf_terms[9];
};

struct s_scenario_lightmap_pervertex_data
{
    s_tag_block full_lightprobe_data;
    s_tag_block converted_lightprobe;
    float vertex_buffer_hdr_scale;
};

struct s_scenario_lightmap_pervertex_data_run_time
{
    short vertex_buffer_index;
    unsigned short vertex_buffer_hdr_scale;
};

// The XDK lays out the fields from the most significant bit down.
struct s_packed_single_vmf_lightprobe
{
    unsigned long term1 : 8;
    unsigned long term6 : 5;
    unsigned long term5 : 5;
    unsigned long term4 : 5;
    unsigned long term7 : 2;
    unsigned long term0 : 7;
    unsigned long : 16;
    unsigned long term3 : 8;
    unsigned long term2 : 8;
};

struct s_scenario_lightmap_cluster_data
{
    short lightprobe_texture_array_index;
    short per_vertex_data_index;
    long per_vertex_data_offset;
};

struct s_scenario_lightmap_instance_data
{
    short lightprobe_texture_array_index;
    short per_vertex_data_index;
    short probe_block_index;
    short padding;
    long analytical_light_index;
};

struct half_dual_vmf_lightprobe_with_analytical_light_index
{
    short vmf_terms[k_dual_vmf_basis_real_coefficients_count];
    long analytical_light_index;
};

struct s_scenario_lightmap_airprobe
{
    real_point3d position;
    long name;
    short manual_bsp_flags;
    short probe_pad;
    short vmf_terms[k_dual_vmf_basis_real_coefficients_count];
    long analytical_light_index;
};

struct s_scenario_lightmap_scenery_probe
{
    c_object_identifier object_id;
    short vmf_terms[k_dual_vmf_basis_real_coefficients_count];
    long analytical_light_index;
};

struct s_scenario_lightmap_device_machine_probe
{
    real_point3d position;
    short vmf_terms[k_dual_vmf_basis_real_coefficients_count];
    long analytical_light_index;
};

struct s_scenario_lightmap_device_machine_probe_data
{
    c_object_identifier object_id;
    float x0, x1;
    float y0, y1;
    float z0, z1;
    s_tag_block probes;
};

struct s_scenario_lightmap_uber_light_index_mapping
{
    char bsp_mapping[MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO];
};

struct s_scenario_lightmap_bsp_data_reference
{
    s_tag_reference lightmap_bsp_data;
    s_tag_reference wetness_bsp_data;
};

struct s_scenario_lightmap_bsp_data
{
    unsigned short flags;
    short bsp_index;
    long structure_bsp_checksum;
    s_tag_reference faux_sh3_texture;
    float perpixel_compression_scalar;
    s_tag_reference light_direction_texture;
    s_tag_reference light_intensity_texture;
    s_tag_block pervertex_data;
    s_tag_block pervertex_data_run_time;
    s_tag_block clusters;
    s_tag_block instance_data;
    s_tag_block probes;
    s_render_geometry geometry;
    s_tag_block per_mesh_triangle_mapping;
    s_tag_block airprobes;
    s_tag_block scenery_probes;
    s_tag_block device_machine_probes;
    s_tag_block errors;
    s_tag_block self_track;

    void update_uber_light_index(s_scenario_lightmap_uber_light_index_mapping *mapping);
};

struct s_scenario_wetness_bsp_data
{
    short bsp_index;
    unsigned char pad_02[2];
    long structure_bsp_checksum;
    long lightmap_bsp_checksum;
    long design_bsp_checksum;
    long air_probe_offset;
    long scenery_probe_offset;
    long machinery_offset;
    s_tag_reference wetness_map;
    s_tag_block wetness_bit_vector;
    s_tag_block wetness_byte_vector;
    s_tag_block cluster_wetness_offsets;
    s_tag_block instance_wetness_offsets;

    void clear(void);
};

struct s_scenario_lightmap
{
    long job_guid;
    s_tag_block normal_lightmap_bsp_references;
    s_tag_block airprobes;
    s_tag_block scenery_probes;
    s_tag_block device_machine_probes;
    s_tag_block obsolete_lightmap_bsps;
    s_tag_block uber_light_index_mapping;

    s_scenario_lightmap_bsp_data *get_lightmap_bsp(long bsp_index);
    s_scenario_lightmap_bsp_data const *get_lightmap_bsp(long bsp_index) const;
};

enum e_runtime_platform_type;
enum e_tag_reload_stage;
class c_cache_file_global_tag_registry;

class c_scenario_lightmap_definition_vtable
{
public:
    static bool can_group_ever_load_in_game(void);
    static unsigned long get_current_xsync_version(void);
    static bool postprocess_tag_on_sync(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * registry, bool for_editor);
    static bool postprocess_tag(long tag_index, bool for_editor);
    static bool valid_for_reload_stage(e_tag_reload_stage reload_stage);
};

class c_scenario_lightmap_bsp_data_vtable
{
public:
    static bool can_group_ever_load_in_game(void);
    static unsigned long get_current_xsync_version(void);
    static bool postprocess_tag_on_sync(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * registry, bool for_editor);
    static bool postprocess_tag(long tag_index, bool for_editor);
    static bool valid_for_reload_stage(e_tag_reload_stage reload_stage);
};

/* ---------- prototypes */

class c_tag_geometry_editor;
extern bool postprocess_per_vertex_lightmap_data(long tag_index, s_scenario_lightmap_pervertex_data * pervertex_data,
    s_scenario_lightmap_pervertex_data_run_time * run_time, c_tag_geometry_editor * geometry_editor);

extern bool postprocess_lightmap_bsp_data(long tag_index, void * block, bool for_editor);
extern bool process_lightmap_bsp_pervertex_data_for_xsync(long tag_index, s_scenario_lightmap_bsp_data * lightmap_bsp);

bool scenario_lightmap_reconstruct_fast_iteration_lightmaps_from_match_data(scenario const *scenario_definition, long lightmap_index);
long scenario_lightmap_find_bsp_data_index(long lightmap_index, long bsp_index, e_scenario_lightmap_bsp_type bsp_type);
s_scenario_lightmap_bsp_data *scenario_lightmap_find_bsp(long lightmap_index, long bsp_index, e_scenario_lightmap_bsp_type bsp_type);
s_scenario_wetness_bsp_data *scenario_wetness_map_find_bsp(long lightmap_index, long bsp_index);

extern class c_rasterizer_vertex_buffer * scenario_lightmap_bsp_get_runtime_vertex_buffer(
    s_scenario_lightmap_bsp_data const * lightmap_bsp, long vertex_buffer_index, long structure_bsp_index);
extern s_scenario_wetness_bsp_data const * scenario_wetness_bsp_data_get_by_index(long structure_bsp_index);
extern s_scenario_lightmap_bsp_data const * scenario_bsp_lightmap_data_get_by_index(long scenario_index, long structure_bsp_index);

extern s_scenario_lightmap_bsp_data const * global_get_lightmap_bsp_data(long bsp_index);
extern void inspect_lightmap_status(void);
extern void inspect_lightmap_bsp_memory(long bsp_index);
extern void inspect_lightmap_memories(void);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_LIGHTMAP_DEFINITIONS_H__


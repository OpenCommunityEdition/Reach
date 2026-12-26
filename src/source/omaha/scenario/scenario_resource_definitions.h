#pragma once
#ifndef __SCENARIO_RESOURCE_DEFINITIONS_H__
#define __SCENARIO_RESOURCE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

enum e_scenario_resource_type
{
    _scenario_resource_scenery,
    _scenario_resource_bipeds,
    _scenario_resource_vehicles,
    _scenario_resource_equipment,
    _scenario_resource_weapons,
    _scenario_resource_lights,
    _scenario_resource_devices,
    _scenario_resource_effect_scenery,
    _scenario_resource_decals,
    _scenario_resource_cinematics,
    _scenario_resource_trigger_volumes,
    _scenario_resource_cluster_data,
    _scenario_resource_sound_scenery,
    _scenario_resource_comments,
    _scenario_resource_creatures,
    _scenario_resource_structure_lighting,
    _scenario_resource_decorators,
    _scenario_resource_sky_references,
    _scenario_resource_cubemap,
    _scenario_resource_performances,
    _scenario_resource_dumplings,
    k_scenario_resource_type_count
};

enum scenario_ai_resource_type
{
    _scenario_ai_resource_master,
    _scenario_ai_resource_cinematic,
    k_scenario_ai_resource_type_count
};

/* ---------- definitions */

struct s_scenario_resources_definition_v0
{
    s_tag_block resources;
    s_tag_block hs_source_files;
    s_tag_block ai_resources;
};

struct scenario_resources_definition
{
    s_scenario_split_resource split_resources;
};

struct scenario_resource_reference
{
    s_tag_reference reference;
};

struct s_hs_source_reference
{
    s_tag_reference reference;
};

struct s_ai_resource_reference
{
    s_tag_reference reference;
};

struct s_scenario_split_resource_state
{
    s_tag_block resources;
};

struct scenario_resource_field_definition
{
    long type;
    s_tag_block_definition const * block_definition;
    long scenario_offset;
    long resource_offset;
    bool (*match_reference)(void *, void *);
    long sort_order;
};

struct scenario_resource_private_definition
{
    e_scenario_resource_type type;
    unsigned long group_tag;
    scenario_resource_field_definition fields[];
};

class c_scenario_resources_vtable
{
public:
    static s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(
        c_basic_buffer<void> & source, s_tag_struct_definition const * source_definition,
        c_basic_buffer<void> & destination, s_tag_struct_definition const * destination_definition,
        c_tag_allocator * allocator, bool source_from_disk);
};

/* ---------- prototypes */

extern bool scenario_prepare_for_split_ai(scenario * scenario_data);
extern bool scenario_merge_scenario_resources_internal(long scenario_index, bool resolve_children);
extern long scenario_resource_type_from_group_tag(unsigned long group_tag);
extern void tag_group_dependencies_register_dependency(long tag_index, long dependency_index);
extern void tag_load_children(long tag_index);
extern void reassign_tag_block_and_memory(s_tag_block * destination, s_tag_block * source);
extern void reassign_tag_reference_and_memory(s_tag_reference * destination, s_tag_reference * source);

/* ---------- globals */

extern s_tag_block_definition scenario_resources_block;
extern long default_scenario_ai_type;

/* ---------- public code */

struct s_tag_group;
struct s_tag_field;
struct s_file_reference;
struct hs_source_file;
enum e_scenario_designer_zone_palette_type;
enum e_scenario_content_source;
extern e_scenario_content_source global_structure_bsp_tag_source_get(scenario const * scenario_data, long structure_bsp_index);
extern bool scenario_cluster_data_is_dirty(long scenario_index, long structure_bsp_index);
extern void scenario_cluster_data_update(long scenario_index, long structure_bsp_index);

enum split_ai_action
{
    _split_ai_delete = 0,
    _split_ai_load,
    _split_ai_save,
    _split_ai_adjust_indexes,
    _split_ai_append
};

enum
{
    _scenario_resource_block_master_by_index = 4,
    _scenario_resource_block_object_names = 5,
    _scenario_resource_field_end = 8
};

extern s_tag_group scenario_group;
extern s_tag_group scenario_ai_resource_group;
extern s_tag_block_definition scenario_structure_bsp_reference_block;
extern s_tag_block_definition scenario_weapon_palette_block;
extern s_tag_block_definition scenario_vehicle_palette_block;
extern s_tag_block_definition scenario_vehicle_block;
extern s_tag_block_definition scenario_trigger_volume_block;
extern s_tag_block_definition g_scenario_editor_folder_block;
extern s_tag_block_definition cs_script_data_block;
extern void * offset_pointer(void * pointer, long offset);
extern void tag_block_indexes_adjust(long tag_index, s_tag_block * block, long const * indexes, long index_count);
extern bool match_structure_reference(void * left, void * right);
extern bool match_scenario_palette_reference(void * left, void * right);
extern bool match_scenario_datum_reference(void * left, void * right);
extern bool match_scenario_trigger_volume_reference(void * left, void * right);
extern void scenario_resource_merge(long scenario_index, long resource_index, scenario_resource_field_definition const * fields);
extern scenario_ai_resource_type scenario_get_active_ai_type(void);
extern bool scenario_has_split_ai_resources(long scenario_index);
extern bool scenario_update_split_ai(long scenario_index, long ai_resource_index, split_ai_action action);
extern void scenario_ai_resource_update_references(long scenario_index, long ai_resource_index);
extern bool scenario_update_split_ai_recursive(long scenario_index, long ai_resource_index,
    s_tag_block * scenario_block, s_tag_block * ai_block, split_ai_action action);
extern bool block_is_ai_struct_block(s_tag_block_definition const * block_definition);
extern bool scenario_handle_split_ai_action(long scenario_index, long ai_resource_index,
    s_tag_block * scenario_block, s_tag_block * ai_block, split_ai_action action);
extern bool block_is_ignored_on_load_block(s_tag_block_definition const * block_definition);
extern bool scenario_active_ai_resource_editable(long scenario_index);

extern bool scenario_resource_can_edit_block_definition(long scenario_index,
    s_tag_block_definition const * block_definition, bool * block_in_resource);
extern long scenario_resource_type_from_block_definition(s_tag_block_definition const * block_definition);
extern scenario_resource_private_definition const * get_resource_definition(long type);
extern bool scenario_resource_type_can_edit(long scenario_index, long resource_type, bool * block_in_resource);
extern bool block_definition_has_block_definition_recursive(s_tag_block_definition const * definition,
    s_tag_block_definition const * target);
extern void scenario_resources_initialize(void);
extern bool sort_resource_field(scenario_resource_field_definition const * a,
    scenario_resource_field_definition const * b, void const * context);
extern scenario_resource_reference * scenario_resources_try_to_get_resource(
    scenario_resources_definition const * resources_definition, long resource_type);
extern scenario_resource_field_definition const * master_block_start[k_scenario_resource_type_count];

extern bool scenario_has_split_scenario_resources(long scenario_index);
extern void scenario_prepare_for_resource_merge(scenario * scenario_data);
extern char const * scenario_get_scenario_resource_name(e_scenario_resource_type type);
extern bool scenario_resource_load(long scenario_index, scenario_resources_definition const * definition,
    e_scenario_resource_type type, bool resolve_children);
extern void mark_scenario_stale_block_reference(s_tag_field const * field, void * address,
    s_tag_block * block, long element_index, void * context);
extern long scenario_block_get_designer_zone_palette_type(long scenario_index, s_tag_block const * block);
extern void tag_process_block_references(long tag_index, s_tag_block * block,
    void (*callback)(s_tag_field const *, void *, s_tag_block *, long, void *), void * context);
extern void tag_remove_block_indices(long tag_index, s_tag_block * block, unsigned long const * indices);
extern long tag_field_get_block_index(s_tag_field const * field, void const * address);

extern void scenario_resource_prepare_block_for_merge(scenario_resource_field_definition const * resource_field,
    long resource_index, void * resource, scenario * scenario_data);
extern void scenario_designer_zones_remap_merged_palette(long scenario_index,
    e_scenario_designer_zone_palette_type palette_type, s_tag_block const * source_block);
extern bool tag_field_copy(s_tag_field const * field, void * destination, void const * source);
extern long tag_block_find_element(s_tag_block const * block, s_tag_block const * source_block,
    long source_index, bool (*match_reference)(void *, void *));
extern long tag_block_find_element_in_range(s_tag_block const * block, long start_index, long element_count,
    s_tag_block const * source_block, long source_index, bool (*match_reference)(void *, void *));
extern bool duplicate_recursive_tag_block(s_tag_block const * source_block, long source_index,
    s_tag_block * destination_block, long destination_index);

extern void scenario_resource_save_begin(scenario_resources_definition *, bool);
extern long get_loadable_tag_index(long tag_index, bool resolve_children);
extern void unload_resource_tag_index(long scenario_index, long resource_index);

extern bool scenario_rebuild_hs_source(long scenario_index);
extern int alphabetize_file_references(void const * left, void const * right);
extern bool scenario_save_split_hs_source(long scenario_index);
extern bool scenario_merge_hs_source(long scenario_index);
extern bool scenario_has_split_hs_source(long scenario_index);
extern void ai_fragments_handle_rebuild_hs_source(long scenario_index, char * directory);
extern void ai_performances_handle_rebuild_hs_source(long scenario_index, char * directory);
extern bool hs_scenario_clean(scenario * scenario_data);
extern bool hs_initialize_source_file(hs_source_file * file, s_file_reference * reference);
extern bool hs_rebuild_source_file(hs_source_file * file, s_file_reference const * directory);
extern void hs_build_source_directory(char const * name, char * directory, long directory_size, char * path, long path_size);
extern long find_files(unsigned long flags, s_file_reference const * directory, long maximum_count, s_file_reference * files);
extern bool tag_save(long tag_index);

extern bool scenario_resource_make_valid_for_scenario(long scenario_index);
extern bool scenario_split_hs_source(long scenario_index);
extern bool scenario_add_hs_source(long scenario_index, char const * path, short * source_index, bool report_errors);
extern bool create_hs_source_file(s_file_reference * file, char const * tag_name, s_tag_reference * reference);
extern long tag_block_insert_element(s_tag_block * block, long index);
extern void output_message(char const * format, ...);

extern bool scenario_set_active_ai_resource(long scenario_index, scenario_ai_resource_type type);
extern bool scenario_save_ai_resource(long scenario_index, scenario_ai_resource_type type);
extern void scenario_reset_ai_resource_names(long scenario_index);
extern bool scenario_split_ai_resources(long scenario_index, scenario_ai_resource_type type);
extern bool scenario_merge_ai_resources(long scenario_index, bool active_only);

extern s_tag_block_definition character_palette_block;
extern s_tag_block_definition device_group_block;
extern s_tag_block_definition dont_use_me_scenario_environment_object_block;
extern s_tag_block_definition editor_comment_block;
extern s_tag_block_definition recorded_animation_block;
extern s_tag_block_definition scenario_acoustic_sector_block;
extern s_tag_block_definition scenario_acoustic_transition_block;
extern s_tag_block_definition scenario_acoustics_palette_block_definition;
extern s_tag_block_definition scenario_atmosphere_dumpling_block;
extern s_tag_block_definition scenario_atmosphere_palette_block;
extern s_tag_block_definition scenario_biped_block;
extern s_tag_block_definition scenario_biped_palette_block;
extern s_tag_block_definition scenario_camera_fx_palette_block;
extern s_tag_block_definition scenario_cheap_particle_system_palette_block;
extern s_tag_block_definition scenario_cheap_particle_systems_block;
extern s_tag_block_definition scenario_cinematics_block;
extern s_tag_block_definition scenario_cluster_data_block;
extern s_tag_block_definition scenario_control_block;
extern s_tag_block_definition scenario_control_palette_block;
extern s_tag_block_definition scenario_crate_block;
extern s_tag_block_definition scenario_crate_palette_block;
extern s_tag_block_definition scenario_creature_block;
extern s_tag_block_definition scenario_creature_palette_block;
extern s_tag_block_definition scenario_cubemap_block;
extern s_tag_block_definition scenario_cutscene_camera_point_block;
extern s_tag_block_definition scenario_cutscene_flag_block;
extern s_tag_block_definition scenario_decal_palette_block;
extern s_tag_block_definition scenario_decals_block;
extern s_tag_block_definition scenario_decorator_block;
extern s_tag_block_definition scenario_effect_scenery_block;
extern s_tag_block_definition scenario_effect_scenery_palette_block;
extern s_tag_block_definition scenario_equipment_block;
extern s_tag_block_definition scenario_equipment_palette_block;
extern s_tag_block_definition scenario_light_block;
extern s_tag_block_definition scenario_light_palette_block;
extern s_tag_block_definition scenario_machine_block;
extern s_tag_block_definition scenario_machine_palette_block;
extern s_tag_block_definition scenario_named_location_volume_block;
extern s_tag_block_definition scenario_object_names_block;
extern s_tag_block_definition scenario_performances_block;
extern s_tag_block_definition scenario_scenery_block;
extern s_tag_block_definition scenario_scenery_palette_block;
extern s_tag_block_definition scenario_sky_reference_block;
extern s_tag_block_definition scenario_sound_scenery_block;
extern s_tag_block_definition scenario_sound_scenery_palette_block;
extern s_tag_block_definition scenario_terminal_block;
extern s_tag_block_definition scenario_terminal_palette_block;
extern s_tag_block_definition scenario_weapon_block;
extern s_tag_block_definition scenario_weather_dumpling_block;
extern s_tag_block_definition scenario_weather_palette_block;
extern s_tag_block_definition trigger_volume_mopp_code_block;
extern bool match_cluster_data_reference(void *, void *);
extern bool match_scenario_object_name_reference(void *, void *);

#endif // __SCENARIO_RESOURCE_DEFINITIONS_H__


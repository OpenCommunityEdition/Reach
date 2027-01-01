#pragma once
#ifndef __SCENARIO_H__
#define __SCENARIO_H__

/* ---------- headers */

#include "omaha\main\loading.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

static float const k_maximum_world_coordinate = 32768.0f;

enum
{
    MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO = 16,
};

enum e_scenario_flags
{
    _scenario_always_draw_sky_bit = 0,
    _scenario_dont_strip_pathfinding_bit,
    _scenario_symmetric_multiplayer_map_bit,
    _scenario_quick_loading_bit,
    _scenario_characters_use_previous_mission_weapons_bit,
    _scenario_lightmaps_smooth_palettes_with_neighbors_bit,
    _scenario_snap_to_white_at_start_bit,
    _scenario_override_globals_bit,
    _scenario_big_vehicle_use_center_point_for_light_sampling_bit,
    _scenario_dont_use_campaign_sharing_bit,
    _scenario_ignore_size_and_cant_ship_bit,
    _scenario_always_run_lightmaps_per_bsp_bit,
    _scenario_in_space_bit,
    _scenario_survival_bit,
    _scenario_do_not_strip_variants_bit,
    k_number_of_scenario_flags,
};

enum e_scenario_split_resource_bit
{
    _scenario_split_resource_dont_modify_path_on_save_bit = 0,
    k_number_of_scenario_split_resource_bits,
};

/* ---------- definitions */

struct s_game_cluster_bit_vectors;
struct s_cluster_reference;

struct s_scenario_zone_set_switch_trigger_volume
{
    unsigned char m_pad_00[0x04];
    short trigger_volume_index;
    short commit_zone_set_index;
};

struct scenario_object_name
{
    long name;
    union
    {
    unsigned char pad_04[4];
        struct
        {
            short object_type;
            short runtime_scenario_datum_index;
        };
    };
};

struct scenario_cutscene_flag
{
    unsigned char pad_00[4];
    long name;
    real_point3d position;
    euler_angles2d facing;
    short editor_folder_index;
    unsigned char pad_1E[2];
};

struct s_ai_spawn_point_definition
{
    unsigned char pad_00[0x0C];
    long name;
    unsigned char pad_10[0x7C - 0x10];
};

struct s_scenario_squad_datum
{
    char name[32];
    unsigned char pad_20[0x0A];
    short initial_objective_index;
    union
    {
        struct
        {
    short initial_objective_task_index;
    unsigned char pad_2E[0x6C - 0x2E];
        };
        struct
        {
            unsigned char pad_2C[0x3C - 0x2C];
            s_tag_block spawn_points;
        };
    };
};

struct s_scenario_objective_datum
{
    unsigned char pad_00[0x18];
    s_tag_block tasks;
};

struct s_scenario_resource_references
{
    s_tag_reference scenery;
    s_tag_reference bipeds;
    s_tag_reference vehicles;
    s_tag_reference equipment;
    s_tag_reference weapons;
    unsigned char pad_050[0x80 - 0x50];
    s_tag_reference decals;
    s_tag_reference cinematics;
    unsigned char pad_0A0[0xE0 - 0xA0];
    s_tag_reference creatures;
    unsigned char pad_0F0[0x100 - 0xF0];
    s_tag_reference decorators;
    unsigned char pad_110[0x150 - 0x110];
};

struct s_scenario_split_resource
{
    c_flags_no_init<e_scenario_split_resource_bit, unsigned long, k_number_of_scenario_split_resource_bits> flags;
    s_tag_block hs_source_files;
    s_tag_block ai_resources;
    s_tag_block references;
};

struct s_scenario_firefight_start_camera
{
    real_point3d position;
    euler_angles2d facing;
    short m_unknown_14;
    short campaign_team_mask;
    unsigned char m_pad_18[0x04];
};

struct scenario_player_starting_location
{
    real_point3d position;
    float facing;
    unsigned char pad_10[0x1C - 0x10];
};

struct s_scenario_cinematic_lighting_palette_entry
{
    long name;
    s_tag_reference lighting;
};

struct s_cutscene_camera_point
{
    unsigned char pad_000[0x34];
    real_euler_angles3d orientation;
};

struct scenario
{
    union
    {
    unsigned char pad_000[0x10];
        struct
        {
            unsigned char pad_000_flags[2];
            unsigned short flags;
        };
        c_enum_no_init<e_scenario_type, short, _scenario_type_solo, k_scenario_type_count> type;
    };
    long map_name;
    unsigned char pad_014[0x28 - 0x14];
    vector3d world_offset;
    unsigned char pad_034[0x4C - 0x34];
    s_tag_block structure_bsp_references;
    s_tag_block structure_design_references;
    unsigned char pad_064[0x84 - 0x64];
    s_tag_block sky_references;
    s_tag_block zone_set_pvs;
    s_tag_block zone_set_audibility;
    s_tag_block zone_sets;
    union
    {
    unsigned char pad_0B4[0x224 - 0xB4];
        struct
        {
            unsigned char pad_0B4_prefix[0xC0 - 0xB4];
            s_tag_block predicted_resources;
            unsigned char pad_0CC[0xD8 - 0xCC];
            s_tag_data editor_scenario_data;
            unsigned char pad_0EC[0xF8 - 0xEC];
            s_tag_block environment_objects;
            s_tag_block object_names; // 0x104
            s_tag_block scenery;
            s_tag_block scenery_palette;
            s_tag_block bipeds;
            s_tag_block biped_palette;
            s_tag_block vehicles;
            s_tag_block vehicle_palette;
            s_tag_block equipment;
            s_tag_block equipment_palette;
            s_tag_block weapons;
            s_tag_block weapon_palette;
            unsigned char pad_188[0x1AC - 0x188];
            s_tag_block terminals;
            s_tag_block terminal_palette;
            unsigned char pad_1C4[0x1F4 - 0x1C4];
            s_tag_block giants;
            s_tag_block giant_palette;
        };
    };
    s_tag_block lights;
    s_tag_block light_palette;
    s_tag_block map_variant_palettes;
    union
    {
    unsigned char pad_248[0x270 - 0x248];
        struct
        {
            unsigned char pad_248_prefix[0x264 - 0x248];
            s_tag_block soft_ceilings;
        };
    };
    s_tag_block starting_profiles; // 0x270
    union
    {
        struct
        {
        s_tag_block starting_locations; // 0x27C
            s_tag_block trigger_volumes; // 0x288
        };
        s_tag_block firefight_start_cameras; // 0x27C
    unsigned char pad_27C[0x2AC - 0x27C];
    };
    s_tag_block atmosphere_dumplings;
    s_tag_block weather_dumplings;
    s_tag_block recorded_animations;
    union
    {
    unsigned char pad_2D0[0x2F8 - 0x2D0];
        s_tag_block zone_set_switch_trigger_volumes;
        struct
        {
            unsigned char pad_2D0_to_2DC[0x2DC - 0x2D0];
            s_tag_block named_location_volumes; // 0x2DC
        };
        struct
        {
            unsigned char pad_2D0_to_2E8[0x2E8 - 0x2D0];
            s_tag_reference airstrike; // 0x2E8
        };
    };
    s_tag_block enemy_forbid_influence;
    s_tag_block enemy_bias_influence;
    s_tag_block ally_bias_influence;
    s_tag_block selected_ally_bias_influence;
    s_tag_block dead_teammate_influence;
    s_tag_block weapon_spawn_influencers;
    s_tag_block vehicle_spawn_influencers;
    s_tag_block projectile_spawn_influencers;
    s_tag_block equipment_spawn_influencers;
    union
    {
    unsigned char pad_364[0x3AC - 0x364];
        struct
        {
            unsigned char pad_364_to_370[0x370 - 0x364];
            s_tag_block decals;
            s_tag_block decal_palette;
            union
            {
            unsigned char pad_388[0x394 - 0x388];
                s_tag_block detail_object_collection_palette;
            };
            s_tag_block style_palette;
            s_tag_block ai_squad_groups;
        };
    };
    s_tag_block squads;
    union
    {
    unsigned char pad_3B8[0x430 - 0x3B8];
        struct
        {
            s_tag_block ai_zones;
            s_tag_block ai_squad_patrols;
            unsigned char pad_3D0[0x3F4 - 0x3D0];
            s_tag_block ai_mission_dialogue_scenes;
            s_tag_block ai_character_palette;
            s_tag_block ai_pathfinding_data;
            s_tag_block ai_user_hints;
            s_tag_block ai_recording_references;
        };
    };
    s_tag_data hs_string_constants;
    s_tag_block scripts; // 0x444
    union
    {
    unsigned char pad_450[0x4D0 - 0x450];
        struct
        {
            s_tag_block hs_globals;
            s_tag_block hs_references;
            s_tag_block hs_source_files;
            s_tag_block cs_script_data;
            s_tag_block cutscene_flags;
            s_tag_block cutscene_camera_points;
            s_tag_block cutscene_chapter_titles;
            s_tag_reference custom_object_names;
            s_tag_reference chapter_title_text;
            s_tag_block scenario_resources;
        };
    };
    s_tag_block hs_unit_seats;
    union
    {
    unsigned char pad_4DC[0x548 - 0x4DC];
        struct
        {
            s_tag_block kill_trigger_volumes;
            unsigned char pad_4E8[0x518 - 0x4E8];
            s_tag_block hs_syntax_datums;
            s_tag_block ai_orders;
            s_tag_block ai_triggers;
        };
    };
    s_tag_block atmosphere;
    union
    {
    s_tag_block camera_fx_palette;
    unsigned char pad_554[0x604 - 0x554];
        struct
        {
            unsigned char pad_554_to_cluster_data[0x56C - 0x554];
            s_tag_block cluster_data;
        };
        struct
        {
            unsigned char pad_554_prefix[0x5F8 - 0x554];
            s_tag_block spawn_data;
        };
    };
    s_tag_reference sound_effect_collection;
    union
    {
    unsigned char pad_614[0x684 - 0x614];
        struct
        {
            s_tag_block crates;
            s_tag_block crate_palette;
            unsigned char pad_62C[0x644 - 0x62C];
            s_tag_reference subtitles;
            s_tag_block creatures;
            s_tag_block creature_palette;
            unsigned char pad_66C[0x678 - 0x66C];
            s_tag_block editor_folders;
        };
    };
    s_tag_reference game_engine_strings; // 0x684
    union
    {
    unsigned char pad_694[0x760 - 0x694];
        struct
        {
            unsigned char pad_694_to_714[0x714 - 0x694];
            s_tag_reference atmosphere_globals; // 0x714
        };
        struct
        {
            unsigned char pad_694_to_704[0x704 - 0x694];
            s_tag_reference old_atmosphere_globals; // 0x704
        };
        struct
        {
            unsigned char pad_694_to_724[0x724 - 0x694];
            s_tag_reference chocolate_mountain_settings; // 0x724
            s_tag_reference lightmap; // 0x734
        };
        struct
        {
            unsigned char pad_694_prefix[0x69C - 0x694];
            s_tag_block ai_mission_dialogue;
            s_tag_reference objectives_reference;
            union
            {
            unsigned char pad_6B8[0x6C8 - 0x6B8];
                s_tag_reference scenario_interpolators;
            };
            s_tag_block shared_references;
            union
            {
            unsigned char pad_6D4[0x754 - 0x6D4];
                s_tag_reference camera_fx_settings;
            };
            s_tag_block ai_reference_frames;
        };
        struct
        {
            unsigned char pad_694_to_screen_effect[0x6E4 - 0x694];
            s_tag_reference global_screen_effect;
            s_tag_reference ssao;
        };
    };
    s_tag_block objectives;
    s_tag_block designer_zones;
    union
    {
        s_tag_block designer_zone_debugger;
    unsigned char pad_778[0x7A8 - 0x778];
        struct
        {
            unsigned char pad_778_prefix[0x784 - 0x778];
            s_tag_block decorators;
        };
        struct
        {
            unsigned char pad_778_to_cheap_particles[0x790 - 0x778];
            s_tag_block cheap_particle_emitter_palette;
            s_tag_block cheap_particle_emitters;
        };
    };
    s_tag_block cinematics;
    union
    {
    unsigned char pad_7B4[0x7E4 - 0x7B4];
        s_tag_block cinematic_lighting_palette;
        struct
        {
            unsigned char pad_7B4_prefix[0x7C0 - 0x7B4];
            s_tag_block override_player_representations;
        };
    };
    s_tag_block cubemaps;
    unsigned char pad_7F0[0x830 - 0x7F0];
    s_tag_block garbage_collection;
};

struct scenario_starting_weapon
{
    s_tag_reference weapon;
    short rounds_loaded;
    short rounds_total;
};

struct scenario_starting_profile
{
    unsigned char pad_000[0x28];
    scenario_starting_weapon starting_weapons[2]; // 0x28
    unsigned char pad_050[0x54 - 0x50];
    s_tag_reference starting_equipment; // 0x54
    unsigned char pad_064[0x68 - 0x64];
};

struct scenario_structure_bsp_reference
{
    unsigned char pad_000[0x52];
    short default_sky_index;
    unsigned char pad_054[0x58 - 0x54];
    s_tag_reference cubemap_bitmap_group_reference;
    s_tag_reference wind;
    unsigned char pad_078[0xAC - 0x78];
};

struct s_scenario_sky_reference
{
    s_tag_reference sky;
    union
    {
    unsigned char pad_010[0x2C - 0x10];
        struct
        {
            float cloud_texture_scale;
            float cloud_texture_speed;
            float cloud_texture_direction;
            s_tag_reference cloud_texture;
        };
    };
    short name_index;
    unsigned char pad_02E[0x30 - 0x2E];
};

struct s_scenario_atmosphere_palette_entry
{
    union
    {
    unsigned char pad_00[0x8];
        struct
        {
            long name;
            unsigned short old_atmosphere_index;
            unsigned short pad_06;
        };
    };
    s_tag_reference atmosphere_definition;
};

struct s_scenario_zone_set
{
    union
    {
    unsigned char pad_000[0x104];
        long name;
    };
    long zone_set_pvs_index;
    unsigned char pad_108[0x114 - 0x108];
    unsigned long bsp_zone_flags;
    unsigned char pad_118[0x11C - 0x118];
    unsigned long required_designer_zone_flags;
    unsigned long forbidden_designer_zone_flags;
    unsigned long cinematic_zone_flags;
    unsigned char pad_128[0x12C - 0x128];
    long new_audibility_index;
    unsigned char pad_130[0x13C - 0x130];
};

class c_section_thread_timer
{
public:
	c_section_thread_timer(void);
	void mark(char const * name);
	unsigned char m_storage[48];
};

class c_tag_resources_game_lock
{
public:
	c_tag_resources_game_lock(void);
	~c_tag_resources_game_lock(void);

private:
	long m_lock_token;
};

/* ---------- prototypes */

extern long scenario_zone_set_structure_bsp_cluster_visible_sky_index_get(scenario const * scenario_ptr, long zone_set_index, long bsp_index, long cluster_index);

extern scenario * global_scenario_get(void);
extern char const * scenario_get_name(void);
extern long global_structure_bsp_first_active_index_get(void);
extern long global_structure_bsp_next_active_index_get(long structure_bsp_index);
extern class c_collision_bsp_reference global_collision_bsp_get(long structure_bsp_index);
extern long global_structure_bsp_tag_index_get(scenario const * scenario, long structure_bsp_index);
extern struct s_game_globals * scenario_get_game_globals(void);
extern long global_scenario_game_globals_index_get(void);
extern scenario * global_scenario_try_and_get(void);
extern bool scenario_is_quick_loading(void);
extern struct s_game_globals * scenario_try_and_get_game_globals(void);
extern long global_structure_design_first_active_index_get(void);
extern long global_structure_design_next_active_index_get(long structure_design_index);
extern bool global_structure_design_is_active(long structure_design_index);
extern struct s_structure_design const * global_structure_design_get(scenario const * scenario, long structure_design_index);
extern bool global_cinematic_zone_is_active(long cinematic_zone_index);
extern short scenario_object_name_index_from_string(scenario const * scenario, long name);

// void scenario_initialize(void);
// void scenario_dispose(void);
// void scenario_initialize_for_new_map(void);
// void scenario_dispose_from_old_map(void);
// void scenario_initialize_for_new_structure_bsp(unsigned long);
// void scenario_initialize_for_new_structure_bsp_internal(long, struct s_structure_seams const *, unsigned long);
// void scenario_dispose_from_old_structure_bsp(unsigned long);
// void scenario_frame_update(float);
// char const * scenario_get_name(void);
// char const * scenario_get_path(void);
// void scenario_force_pruning_for_cubemaps(void);
// bool scenario_save_tag_groups_state(class c_persist_stream *);
// bool scenario_restore_tag_groups_state(class c_persist_stream *);
// bool scenario_load(enum e_game_mode, enum e_campaign_id, enum e_map_id, struct s_scenario_tags_load_parameters const *);
// void scenario_invalidate_internal(void);
// void scenario_invalidate_zone_set_internal(void);
// bool scenario_tag_package_load(char const *);
// bool scenario_load(enum e_game_mode, enum e_campaign_id, enum e_map_id, char const *, enum e_language);
// class c_empty_wrapped_array make_empty_wrapped_array(void);
// void scenario_unload(void);
// enum e_scenario_content_source global_scenario_content_source_get(struct scenario const *);
// enum e_scenario_content_source global_scenario_master_content_source_get(struct scenario const *);
// struct s_structure_seams const * global_structure_seams_get(void);
// struct s_structure_seams const * global_structure_seams_get(struct scenario const *, enum e_scenario_content_source);
// long global_scenario_get_game_globals_tag_index(void);
// void scenario_set_name_on_reload(char const *);
// void scenario_unload_level_only(void);
// bool scenario_is_quick_loading(void);
// enum e_scenario_type scenario_get_type(char const *, unsigned short *);
// enum e_scenario_type global_scenario_get_type(unsigned short *);
// enum e_scenario_type global_scenario_try_and_get_type(unsigned short *);
extern e_scenario_type global_scenario_try_and_get_type(unsigned short * out_flags);
extern void global_scenario_handle_tag_reloads(void);
// long scenario_tag_load(unsigned long, char const *);
extern long scenario_tag_load(unsigned long group_tag, char const * tag_path);
// void scenario_reconnect_active_zone_set(void);
// public: c_tag_resources_game_lock::c_tag_resources_game_lock(void);
// public: c_tag_resources_game_lock::~c_tag_resources_game_lock(void);
// void scenario_commit_new_zone_set_internal(long, bool);
// void scenario_zones_render_debug(void);
// void scenario_display_zone_size_estimates(bool);
// void scenario_dump_zone_size_estimates(void);
// char const * scenario_tag_get_structure_bsp_name(long, long);
// char const * scenario_get_structure_bsp_name(long);
// char const * scenario_get_structure_bsp_string_from_mask(unsigned long, char *, unsigned int);
extern char const * scenario_get_structure_bsp_string_from_mask(unsigned long structure_bsp_mask, char * string, unsigned int string_size);
// char const * scenario_get_designer_zone_string_from_mask(unsigned long, char *, unsigned int);
// char const * scenario_get_cinematic_zone_string_from_mask(unsigned long, char *, unsigned int);
// char const * scenario_zone_set_get_name(long);
// long global_structure_bsp_first_active_index_get(void);
// long global_structure_bsp_next_active_index_get(long);
// long global_structure_design_first_active_index_get(void);
// unsigned long global_structure_design_active_mask_get(void);
// long global_structure_design_next_active_index_get(long);
// bool global_structure_design_is_active(long);
extern unsigned long global_structure_bsp_active_mask_get(void);
// bool global_structure_bsp_is_active(long);
extern bool global_structure_bsp_is_active(long structure_bsp_index);
// bool global_cinematic_zone_is_active(long);
// unsigned long scenario_get_touched_bsp_mask_internal(void);
// unsigned long global_designer_zone_active_mask_get(void);
extern unsigned long global_designer_zone_active_mask_get(void);
// unsigned long global_cinematic_zone_active_mask_get(void);
// unsigned long scenario_get_touched_cinematics_mask_internal(void);
// class c_collision_bsp_reference global_collision_bsp_get(long);
// enum e_registered_threads get_current_thread_cache_context(void);
// struct structure_instanced_geometry_definition const * global_instance_geometry_definition_get(long, long);
// struct s_tag_block * global_instance_definitions_block_get(long);
// enum e_scenario_content_source global_structure_bsp_tag_source_get(struct scenario const *, long);
// bool global_structure_tag_manifest_matches(struct scenario const *, char const *, enum e_scenario_content_source);
// struct s_tag_reference const * global_structure_bsp_tag_reference_get_explicit_source(struct scenario const *, long, enum e_scenario_content_source);
// struct s_tag_reference const * global_structure_bsp_tag_reference_get(struct scenario const *, long);
extern s_tag_reference const * global_structure_bsp_tag_reference_get(scenario const * scenario, long structure_bsp_index);
// struct s_tag_reference * global_structure_bsp_tag_reference_get_writable(struct scenario *, long);
// long global_structure_bsp_tag_index_get(struct scenario const *, long);
extern struct s_render_geometry const * scenario_structure_bsp_get_render_geometry(long scenario_index, long bsp_index);
struct structure_bsp const * global_structure_bsp_get(long);
// struct structure_bsp const * global_structure_bsp_get(struct scenario const *, long);
// struct structure_bsp const * global_structure_bsp_try_and_get(long);
// struct structure_bsp const * global_structure_bsp_try_and_get(struct scenario const *, long);
// enum e_scenario_content_source global_structure_design_tag_source_get(struct scenario const *, long);
// struct s_tag_reference const * global_structure_design_tag_reference_get(struct scenario const *, long);
extern s_tag_reference const * global_structure_design_tag_reference_get(scenario const * scenario, long structure_design_index);
// struct s_tag_reference * global_structure_design_tag_reference_get_writable(struct scenario *, long);
// long global_structure_design_tag_index_get(struct scenario const *, long);
// struct s_structure_design const * global_structure_design_get(struct scenario const *, long);
// struct s_tag_reference const * global_structure_lighting_info_tag_reference_get(struct scenario const *, long);
// struct s_structure_lighting_info const * global_structure_lighting_info_get(long);
extern long global_scenario_index_get(void);
// long global_scenario_game_globals_index_get(void);
// struct scenario * global_scenario_get_internal(bool);
// bool game_tag_defense_enabled(void);
class c_game_tag_defense_push_scope
{
public:
    c_game_tag_defense_push_scope(bool enabled);
    ~c_game_tag_defense_push_scope(void);

private:
    bool m_enabled;
};
// struct scenario * global_scenario_get(void);
extern struct scenario * global_scenario_get(void);
// struct scenario * global_scenario_try_and_get(void);
// struct s_game_globals * scenario_get_game_globals(void);
extern struct s_game_globals * scenario_get_game_globals(void);
// struct s_game_globals * scenario_try_and_get_game_globals(void);
// long global_structure_bsp_tag_index_get(long);
// bool scenario_location_valid(struct s_location);
// bool scenario_cluster_reference_valid(struct s_cluster_reference);
// void scenario_location_from_leaf(struct s_location *, long, long);
extern void scenario_location_from_point(struct s_location * location, union real_point3d const * point);
// void scenario_location_from_line(struct s_location *, struct s_location const *, union real_point3d const *, union real_point3d const *);
// bool scenario_location_deafening(struct s_location const *);
// bool scenario_illumination_at_point(union real_point3d const *, union vector3d *, union vector3d *, union rgb_color *, union rgb_color *);
// bool scenario_ensure_point_within_world(union real_point3d *);
// long scenario_leaf_index_from_point(long, union real_point3d const *);
// long scenario_leaf_index_from_point(union real_point3d const *, long *);
// struct s_cluster_reference scenario_cluster_reference_from_leaf_index(long, long);
// struct s_cluster_reference scenario_cluster_reference_from_point(long, union real_point3d const *);
// struct s_cluster_reference scenario_cluster_reference_from_point(union real_point3d const *);
// short scenario_structure_index_from_point(union real_point3d const *);
// bool scenario_test_pvs(struct s_cluster_reference, struct s_cluster_reference);
// bool scenario_location_potentially_visible_local(struct s_location const *);
// bool scenario_location_potentially_visible(struct s_location const *);
// short scenario_object_name_index_from_string(struct scenario const *, long);
// bool scenario_position_underwater(union real_point3d const *, class c_global_material_type *, union rgb_color *, float *);
// public: s_water_physics_test_sphere_result::s_water_physics_test_sphere_result(void);
// float scenario_position_water_depth(union real_point3d const *);
// long scenario_zone_set_index_get(void);
extern long scenario_zone_set_index_get(void);
// long scenario_zone_set_index_from_string(char const *);
extern char const * scenario_zone_set_string_get(void);
// char const * scenario_zone_set_string_get(long);
// long scenario_zone_set_name_get(void);
// long scenario_zone_set_index_get_if_fully_activated(void);
// unsigned long scenario_get_startup_designer_zone_mask(void);
// bool scenario_preload_initial_zone_set(char const *);
// void scenario_recover_from_tag_package_load(void);
// bool scenario_activate_initial_designer_zones(long);
// bool scenario_zone_set_is_fully_active(long);
// void scenario_reset_zone_resources_from_main(void);
// bool scenario_activate_initial_zone_set(long);
// bool scenario_connect_zone_set_resources(long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, bool);
// void scenario_zone_set_debug_status(char const *, long);
// bool scenario_prepare_to_switch_zone_set(long);
// void scenario_do_resource_fixup_for_havok(void);
extern void scenario_do_resource_fixup_for_havok(void);
// bool scenario_modify_zone_activation_internal(long, unsigned long, unsigned long, unsigned long, struct s_scenario_zone_change const *, unsigned long, bool);
// bool scenario_disconnect_game_from_old_bsps(unsigned long, unsigned long);
// void scenario_unload_old_bsps(unsigned long, unsigned long, bool);
// bool scenario_postprocess_new_bsps_after_zone_switch(unsigned long);
// bool scenario_add_preplaced_decals_to_new_bsps_after_zone_switch(unsigned long);
// bool scenario_load_new_bsps(unsigned long, unsigned long, unsigned long *);
// void scenario_connect_game_resources_to_new_bsps(unsigned long, unsigned long);
// bool scenario_connect_game_to_new_bsps(unsigned long, unsigned long);
// void scenario_disconnect_from_old_zone_set(unsigned long, unsigned long);
// bool scenario_prepare_zone_set_for_cache_builder(long);
// bool scenario_switch_zone_set_internal(long, bool);
// void scenario_activate_all_designer_zones(void);
// void scenario_deactivate_all_zones_for_cache_builder(void);
extern bool scenario_switch_zone_set(long);
// void scenario_switch_to_null_zone_set(void);
// void scenario_detach_game_from_old_non_bsp_zones(unsigned long, unsigned long, struct s_scenario_zone_change const *, bool);
// public: unsigned long s_scenario_zone_change::get_deactivating_designer_zone_mask(void) const;
// public: unsigned long s_scenario_zone_change::get_deactivating_cinematic_zone_mask(void) const;
// public: unsigned long s_scenario_zone_change::pre_switch_designer_zone_mask(void) const;
// public: unsigned long s_scenario_zone_change::pre_switch_cinematic_zone_mask(void) const;
// public: bool s_scenario_zone_change::any_zone_changes(void) const;
// public: bool s_scenario_zone_change::any_designer_zone_changes(void) const;
// public: bool s_scenario_zone_change::any_cinematic_zone_changes(void) const;
// bool scenario_attach_game_to_new_non_bsp_zones(struct s_scenario_zone_change const *);
// public: unsigned long s_scenario_zone_change::get_activating_designer_zone_mask(void) const;
// public: unsigned long s_scenario_zone_change::get_activating_cinematic_zone_mask(void) const;
// bool scenario_modify_active_zones(struct s_scenario_zone_activation const *);
// bool scenario_switch_to_designer_zone_mask(unsigned long);
// bool scenario_activate_structure_bsp(long);
// void scenario_get_global_zone_state(struct s_scenario_zone_state *);
// unsigned long debug_touched_bsp_active_mask_get(void);
// long scenario_get_zone_set_index_by_name(struct scenario const *, char const *, bool);
// char const * scenario_get_structure_bsp_path(struct scenario const *, short);
// long scenario_get_structure_bsp_reference_index_by_name(struct scenario const *, char const *, bool);
// void scenario_player_get_position_and_facing(struct scenario_player_starting_location const *, union real_point3d *, float *);
// void scenario_debug_lruv_cache_to_file(void *, class c_formatted_output *);
// char const * global_scenario_zone_set_get_name(void);
// void scenario_rebuild_active_zone_set(void);
// public: c_wait_for_render_thread::c_wait_for_render_thread(char const *, long);
// public: c_wait_for_render_thread::~c_wait_for_render_thread(void);
// void scenario_reload_active_zone_set(void);
// void scenario_set_and_activate_runtime_cinematic_tag(long);
extern void scenario_handle_invalid_structure_materials(void);
extern void scenario_recalculate_all_bsp_geometry_flags(void);
// long scenario_load_and_connect_game_globals(void);
// void scenario_make_flags_and_prune(long);
// bool scenario_tags_load(enum e_game_mode, struct s_scenario_tags_load_parameters const *);
// struct s_ai_globals_data * ai_globals_try_and_get_data(struct s_ai_globals_definition const *);
// public: c_tag_group_allocation_section_timer::c_tag_group_allocation_section_timer(void);
// public: void c_tag_group_allocation_section_timer::report(char const *);
// public: void c_tag_group_allocation_section_timer::reset(void);
// public: void c_section_thread_timer::mark(char const *);
// public: c_section_thread_timer::c_section_thread_timer(void);
// public: c_scenario_tag_prediction_manager::c_scenario_tag_prediction_manager(void);
// public: virtual bool c_scenario_tag_prediction_manager::predict_tag(unsigned long, char const *);
// public: c_tag_files_prediction_manager::c_tag_files_prediction_manager(void);
// void scenario_tags_load_finished(void);
// bool scenario_tag_package_tags_load(char const *);
// void scenario_load_tag_children(long);
// void scenario_tags_unload(void);
// void scenario_structure_bsp_unload(long, short, struct s_tag_reference *);
// public: virtual void `void scenario_structure_bsp_unload(long, short, struct s_tag_reference *)'::`2'::c_structure_bsp_unload_visitor::visit(enum e_scenario_bsp_tag, struct s_tag_reference *);
// public: `void scenario_structure_bsp_unload(long, short, struct s_tag_reference *)'::`2'::c_structure_bsp_unload_visitor::c_structure_bsp_unload_visitor(void);
// public: c_scenario_bsp_tags_visitor::c_scenario_bsp_tags_visitor(void);
// bool scenario_structure_bsp_load(long, short, struct s_tag_reference *);
// public: virtual void `bool scenario_structure_bsp_load(long, short, struct s_tag_reference *)'::`3'::c_structure_bsp_load_visitor::visit(enum e_scenario_bsp_tag, struct s_tag_reference *);
// bool scenario_resolve_tag_reference(struct s_tag_reference *);
// public: `bool scenario_structure_bsp_load(long, short, struct s_tag_reference *)'::`3'::c_structure_bsp_load_visitor::c_structure_bsp_load_visitor(void);
// bool scenario_language_pack_load(void);
// void scenario_language_pack_unload(void);
// bool scenario_structure_bsp_load_runtime(long, short, struct s_tag_reference *);
// bool scenario_tags_match(enum e_campaign_id, enum e_map_id, char const *);
// void scenario_initialize_scenario_soft_ceilings_for_activating_structure_bsps(long, unsigned long);
// void scenario_zone_set_fixup_and_build_pvs(long);
// bool scenario_active_zone_is_tag_available(long);
// long scenario_budget_resource_get_model_animation_graph_reference(long);
// long scenario_budget_resource_get_looping_sound_reference(long);
// long scenario_budget_resource_get_sound_reference(long);
// bool scenario_use_designer_zones(void);
// bool scenario_do_not_attach_unused_designer_zone_resources(void);
// bool scenario_couple_structure_objects_to_structure(void);
// void scenario_initialize_game_state(struct s_scenario_game_state *);
// bool scenario_prepare_for_game_state_revert(struct s_scenario_game_state const *);
// bool scenario_game_states_match(struct s_scenario_game_state const *, struct s_scenario_game_state const *);
// bool scenario_game_state_matches_global_state(struct s_scenario_game_state const *);
// void scenario_game_state_grab_global_state(struct s_scenario_game_state *);
// bool scenario_position_inside_safe_zone(union real_point3d const *, bool);
// void scenario_prepare_for_map_reset(char const *);
// class c_static_string<256> scenario_game_state_describe(struct s_scenario_game_state const *);
extern void scenario_handle_tag_resource_lock(long thread_index);
extern void scenario_handle_tag_resource_unlock(long thread_index);
extern bool scenario_use_designer_zones(void);
// void scenario_alias_tag_resource_shortcuts_to_thread(long);
// void scenario_clear_tag_resource_shortcuts_in_thread(long);
// bool scenario_is_in_space(void);
// struct s_tag_block * scenario_get_palette_block(struct scenario *, enum e_scenario_palette);
// struct s_tag_reference * scenario_get_tag_reference_from_palette_entry(struct scenario *, enum e_scenario_palette, long);
// enum e_scenario_palette scenario_get_palette_from_tag(unsigned long);
// unsigned long scenario_get_tag_from_palette(enum e_scenario_palette);
// struct s_tag_block * scenario_get_requisition_palette(long);
// bool scenario_player_can_use_requisition_zone(long, long, struct s_scenario_requisition_trigger_volume const *);
// bool scenario_player_is_in_requisition_zone(long, long);
// class c_flags<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver> scenario_player_get_requisition_zone_flags(long, long);
// void scenario_get_location_name_by_player(long, class c_static_wchar_string<32> *, union real_point3d *);
// void scenario_get_location_name_by_unit(long, class c_static_wchar_string<32> *, union real_point3d *);
// void scenario_print_zone_sets(void);
// void scenario_print_current_zone_set(void);
// void scenario_debug_update(void);
// void scenario_print_map_info(bool);
// void print_message_to_source(bool, long *, char const *, ...);
// void scenario_print_map_info(void);
// public: virtual void c_tag_groups_scenario_memory_usage::report_usage(void);
// public: virtual void c_tag_groups_scenario_memory_usage::report_brief(long, char *);
// public: virtual long c_tag_groups_scenario_memory_usage::upload_report(long, class c_file_path *);
// public: enum e_scenario_type c_enum_no_init<enum e_scenario_type, short, 0, 5, struct s_default_enum_string_resolver>::operator enum e_scenario_type(void) const;
// public: c_flags<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::c_flags<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>(class c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>);
// public: c_stop_watch_template<class c_default_stop_watch_traits>::c_stop_watch_template<class c_default_stop_watch_traits>(void);
// public: c_stop_watch_template<class c_thread_stop_watch_traits>::c_stop_watch_template<class c_thread_stop_watch_traits>(void);
// public: struct c_status_line * s_static_array<struct c_status_line, 16>::get_elements(void);
// public: static long s_static_array<struct c_status_line, 16>::get_count(void);
// public: c_flags<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::c_flags<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>(class c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>);
// public: c_wrapped_array<char>::c_wrapped_array<char>(char *, long);
// public: char * c_wrapped_array_no_init<char>::begin(void);
// public: long c_wrapped_array_no_init<char>::count(void) const;
// public: void c_wrapped_array_no_init<char>::set_elements(char *, long);
// public: bool c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::test(enum e_scenario_requisition_trigger_volume_flag) const;
// public: class c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver> c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::operator|(class c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver> const &) const;
// public: class c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver> & c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::operator|=(class c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver> const &);
// public: static class c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver> c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::make_flag(enum e_scenario_requisition_trigger_volume_flag);
// public: unsigned short c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::get_unsafe(void) const;
// public: void c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::set_unsafe(unsigned short);
// public: c_flags<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::c_flags<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>(void);
// public: unsigned long const * c_big_flags_typed_no_init<long, 20000>::get_bits_direct(void) const;
// public: void c_big_flags_typed_no_init<long, 20000>::set_bits_direct_destructive(long, unsigned long const *);
// public: void c_flags_no_init<enum e_scenario_game_state_bit, unsigned long, 1, struct s_default_enum_string_resolver>::clear(void);
// public: bool c_flags_no_init<enum e_scenario_game_state_bit, unsigned long, 1, struct s_default_enum_string_resolver>::test(enum e_scenario_game_state_bit) const;
// public: void c_flags_no_init<enum e_scenario_game_state_bit, unsigned long, 1, struct s_default_enum_string_resolver>::set(enum e_scenario_game_state_bit, bool);
// public: bool c_flags_no_init<enum e_scenario_game_state_bit, unsigned long, 1, struct s_default_enum_string_resolver>::operator==(class c_flags_no_init<enum e_scenario_game_state_bit, unsigned long, 1, struct s_default_enum_string_resolver> const &) const;
// class c_wrapped_array<char const *> make_wrapped_array<char const *, 1>(char const * (&)[1]);
// public: class c_wrapped_array<char const *> c_empty_wrapped_array::operatorcast<char const *>(void);
// public: void s_static_string<1024>::print_va(char const *, char *);
// public: class c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver> c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::operator|(class c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver> const &) const;
// public: static class c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver> c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::make_flag(enum e_scenario_prune_flags);
// public: unsigned long c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::get_unsafe(void) const;
// public: void c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::set_unsafe(unsigned long);
// public: c_flags<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::c_flags<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>(void);
// public: wchar_t const * c_static_wchar_string<32>::print(wchar_t const *, ...);
// public: struct c_status_line & s_static_array<struct c_status_line, 16>::operator[]<long>(long);
// public: unsigned long & s_static_array<unsigned long, 256>::operator[]<long>(long);
// public: c_wrapped_array<char const *>::c_wrapped_array<char const *>(void);
// public: void c_wrapped_array_no_init<char const *>::set_elements(char const **, long);
// public: void c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::clear(void);
// public: bool c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::is_clear(void) const;
// public: static bool c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::valid_bit(enum e_scenario_requisition_trigger_volume_flag);
// public: bool c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::valid(void) const;
// private: static unsigned short c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::flag_size_type(enum e_scenario_requisition_trigger_volume_flag);
// public: bool c_big_flags_typed_no_init<long, 20000>::valid(void) const;
// public: static bool c_flags_no_init<enum e_scenario_game_state_bit, unsigned long, 1, struct s_default_enum_string_resolver>::valid_bit(enum e_scenario_game_state_bit);
// private: static unsigned long c_flags_no_init<enum e_scenario_game_state_bit, unsigned long, 1, struct s_default_enum_string_resolver>::flag_size_type(enum e_scenario_game_state_bit);
// public: c_wrapped_array<char const *>::ctor<1>(char const * (&)[1]);
// public: void c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::clear(void);
// public: bool c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::is_clear(void) const;
// public: static bool c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::valid_bit(enum e_scenario_prune_flags);
// public: bool c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::valid(void) const;
// private: static unsigned long c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::flag_size_type(enum e_scenario_prune_flags);
// public: static bool s_static_array<struct c_status_line, 16>::valid<long>(long);
// public: static bool s_static_array<unsigned long, 256>::valid<long>(long);
// private: static unsigned short c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::make_mask_with_all_valid_bits_on_size_type(void);
// protected: static unsigned long c_big_flags_typed_no_init<long, 20000>::get_mask_of_second_slice_of_chunk_inclusive(long);
// private: static unsigned long c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::make_mask_with_all_valid_bits_on_size_type(void);
// private: static unsigned short c_flags_no_init<enum e_scenario_requisition_trigger_volume_flag, unsigned short, 5, struct s_default_enum_string_resolver>::make_N_bit_mask_size_type(enum e_scenario_requisition_trigger_volume_flag);
// protected: static long c_big_flags_typed_no_init<long, 20000>::flag_chunk_index_to_bit_index(long);
// protected: static long c_big_flags_typed_no_init<long, 20000>::bit_index_to_flag_chunk_index(long);
// protected: static unsigned long c_big_flags_typed_no_init<long, 20000>::get_valid_mask_of_last_chunk(void);
// private: static unsigned long c_flags_no_init<enum e_scenario_prune_flags, unsigned long, 8, struct s_default_enum_string_resolver>::make_N_bit_mask_size_type(enum e_scenario_prune_flags);
// protected: static unsigned long c_big_flags_typed_no_init<long, 20000>::get_mask_of_first_slice_of_chunk_exclusive(long);
// public: c_scenario_zone_tags_registry::c_scenario_zone_tags_registry(void);
// public: virtual void c_tag_groups_observer::on_tag_postprocess_success(long);
// public: virtual void c_tag_groups_observer::on_tag_resolved(long, long);
// public: virtual void c_tag_groups_observer::on_tag_delete_end(long);
// public: virtual void c_tag_groups_observer::on_tag_reload_begin(long);
// public: virtual void c_tag_groups_observer::on_tag_reload_succeeded(long);
// public: virtual void c_tag_groups_observer::on_tag_reload_failed(long);
// public: virtual void c_tag_groups_observer::on_tag_get(long);
// public: c_tag_groups_observer::c_tag_groups_observer(void);
// public: virtual void c_tag_groups_observer::on_tag_new(long);
// public: virtual void c_tag_groups_observer::on_tag_delete_begin(long);
// public: s_static_array<class c_tag_marker, 16>::s_static_array<class c_tag_marker, 16>(void);
// public: s_static_array<class c_tag_marker, 32>::s_static_array<class c_tag_marker, 32>(void);
// public: s_static_array<class c_scenario_bsp_zone_lightmap_resources_registry, 16>::s_static_array<class c_scenario_bsp_zone_lightmap_resources_registry, 16>(void);
// public: s_static_array<struct c_scenario_zone_tags_registry::s_zone_status_line, 16>::s_static_array<struct c_scenario_zone_tags_registry::s_zone_status_line, 16>(void);
// public: s_static_array<struct c_scenario_zone_tags_registry::s_zone_status_line, 32>::s_static_array<struct c_scenario_zone_tags_registry::s_zone_status_line, 32>(void);
// public: c_scenario_zone_tags_registry::s_zone_status_line::s_zone_status_line(void);
// public: c_scenario_tags_estimated_size_registry::c_scenario_tags_estimated_size_registry(void);
// public: c_scenario_bsp_zone_lightmap_resources_registry::c_scenario_bsp_zone_lightmap_resources_registry(void);
// public: c_static_sized_dynamic_array<long, 3>::c_static_sized_dynamic_array<long, 3>(void);
// public: c_static_string<40>::c_static_string<40>(void);
// public: void s_static_string<40>::clear(void);
// public: c_tag_groups_scenario_memory_usage::c_tag_groups_scenario_memory_usage(void);
// public: c_debug_memory_reporter::c_debug_memory_reporter(void);
// public: s_static_array<struct c_status_line, 16>::s_static_array<struct c_status_line, 16>(void);
// public: s_collision_bsp_cache::s_collision_bsp_cache(void);
// public: s_collision_resource_address_table::s_collision_resource_address_table(void);
extern bool scenario_position_inside_safe_zone(real_point3d const * position, bool ignore_soft_safe_zones);
extern struct s_game_globals * scenario_try_and_get_game_globals(void);
template<long k_maximum_count> class c_static_wchar_string;
extern void scenario_get_location_name_by_unit(long unit_index, c_static_wchar_string<32> * out_name, real_point3d * out_position);

/* ---------- globals */

extern unsigned short global_scenario_flags;
extern bool global_scenario_has_first_person_spartan;
extern bool global_scenario_has_first_person_elite;
extern bool global_scenario_has_first_person_monitor;

/* ---------- public code */

extern bool scenario_location_valid(s_location location);
extern bool scenario_kill_trigger_volume_test_camera(real_point3d const * position);
extern bool zone_set_switch_trigger_volume_is_enabled(long zone_set_switch_trigger_volume_index);
extern bool scenario_trigger_volume_test_point(long trigger_volume_index, real_point3d const * point);
template<typename t_type, long k_element_count> class s_static_array;
extern void players_compute_combined_pvs(s_game_cluster_bit_vectors * pvs, bool include_dead, s_static_array<s_static_array<long, 255>, 16> * out_player_clusters);
extern bool game_clusters_test(s_game_cluster_bit_vectors const * pvs, s_cluster_reference cluster_reference);

#endif // __SCENARIO_H__

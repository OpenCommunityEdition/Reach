#pragma once
#ifndef __GAME_GLOBALS_H__
#define __GAME_GLOBALS_H__

/* ---------- headers */

#include "omaha\cseries\language.h"
#include "omaha\game\materials.h"
#include "omaha\math\color_math.h"
#include "omaha\math\function_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\text_group.h"

/* ---------- constants */

enum
{
    GAME_GLOBALS_DEFINITION_TAG = 'matg',
    k_game_globals_definition_version = 3,
};

enum e_grenade_type
{
    _grenade_type_human_fragmentation = 0,
    _grenade_type_covenant_plasma,
    k_number_of_grenade_types,
};

enum
{
    _global_sound_water_in = 0,
    _global_sound_water_out,
    NUMBER_OF_GLOBAL_SOUNDS,
};

/* ---------- definitions */

class c_game_team;
struct s_string_list_definition;

struct s_game_globals_havok_cleanup_resources
{
    s_tag_reference object_cleanup_effect;
};

struct s_game_globals_player_information
{
    unsigned char pad_00[0x28];
    vector3d grenade_origin; // 0x28
    c_function_definition grenade_aim_function; // 0x34
};

struct s_game_globals_grenade
{
    short maximum_count;
    unsigned char pad_02[2];
    float drop_percentage;
    s_tag_reference throwing_effect;
    s_tag_reference equipment;
    s_tag_reference projectile;
};

struct s_game_globals_soft_ceiling
{
    float biped_spring_constant;
    float biped_normal_damping;
    float biped_tangent_damping;
    float biped_minimum_tangent_damping_velocity;
    float vehicle_spring_constant;
    float vehicle_normal_damping;
    float vehicle_tangent_damping;
};

struct s_game_globals_tag_reference
{
    s_tag_reference reference;
};

struct s_multiplayer_visor_color
{
    long name;
    real_rgb_color tertiary_color;
    real_rgb_color quaternary_color;
};

struct s_elite_specular_color
{
    real_rgb_color tertiary_color;
    real_rgb_color quaternary_color;
};

struct s_named_rgb_color
{
    long name;
    real_rgb_color color;
};

struct s_game_globals
{
    unsigned char pad_000[0xAC];
    e_language language;
    s_tag_block havok_cleanup_resources;
    s_tag_block sound_globals;
    s_tag_block deprecated_ai_globals;
    s_tag_reference ai_globals;
    s_tag_block damage_table;
    s_tag_reference load_screen_globals;
    s_tag_block sounds;
    s_tag_block camera;
    s_tag_block controller_input;
    s_tag_block player_control;
    s_tag_block default_player_traits;
    s_tag_block difficulty_information;
    s_tag_block coop_difficulty_information;
    s_tag_block grenades;
    s_tag_block soft_ceilings;
    s_tag_block unused_16C;
    s_tag_block interface_tag_references;
    s_tag_block cheat_weapons;
    s_tag_block cheat_powerups;
    s_tag_block player_information;
    s_tag_block player_representation;
    s_tag_block damage_globals;
    s_tag_block shield_boost;
    s_tag_block materials;
    s_tag_block profile_colors;
    s_tag_block emblem_colors;
    s_tag_block visor_colors;
    s_elite_specular_color elite_specular_color;
    s_tag_block forge_colors;
    s_tag_reference game_engine_globals;
    s_tag_reference multiplayer_globals;
    s_tag_reference survival_mode_globals;
    s_tag_reference multiplayer_object_type_list;
    s_tag_block cinematics_globals;
    s_tag_block campaign_metagame_globals;
    s_tag_reference game_medal_globals;
    c_language_pack language_packs[k_language_count];
    s_tag_reference rasterizer_globals;
    s_tag_reference default_camera_fx_settings;
    s_tag_reference default_wind_settings;
    s_tag_reference weather_globals;
    s_tag_reference collision_damage_effect;
    s_tag_reference collision_damage;
    long global_water_material;
    long global_air_material;
    c_global_material_type global_water_material_type;
    c_global_material_type global_air_material_type;
    s_tag_reference effect_globals;
    s_tag_reference havok_collision_filter;
    s_tag_reference default_item_grounded_friction;
    s_tag_block active_camo_globals;
    s_tag_reference incident_global_properties;
    s_tag_reference player_grade_globals;
    s_tag_reference player_model_customization_globals;
    s_tag_reference loadout_globals;
    s_tag_reference challenge_globals;
    s_tag_reference game_completion_rewards_globals;
    s_tag_reference game_achievements;
    s_tag_reference game_avatar_awards;
    s_tag_reference game_performance_throttles;
    s_tag_block garbage_collection;
    s_tag_block camera_impulse;
    s_tag_block runtime_materials;
};

/* ---------- prototypes */

extern e_language get_map_language(void);
extern long get_map_minor_version(void);
extern bool get_map_minor_version_is_tracked(void);
extern char * format_grenade_block(long tag_index, __int64 locator, s_tag_block * block, long block_index, char * buffer, long buffer_size);
extern bool soft_ceiling_globals_on_new_proc(void * element);
extern bool soft_ceiling_globals_postprocess_proc(long tag_index, void * element, bool for_editor);
extern char * format_global_sound(long tag_index, __int64 locator, s_tag_block * block, long sound_index, char * buffer, long buffer_size);
extern bool game_globals_postprocess(long tag_index, bool for_editor);
extern void game_globals_postprocess_materials(s_game_globals * game_globals);
extern void recursive_material_inherit(s_game_globals * game_globals, c_global_material_type parent_material_type, short depth);
extern bool inherit_tag_reference(s_tag_reference const * source, s_tag_reference * in_out_dest);
extern bool inherit_string_id(long source, long * in_out_dest);
extern bool inherit_real(float source, float * in_out_dest);
extern void game_globals_postprocess_setup_wet_materials(s_game_globals * game_globals);
extern void game_globals_postprocess_create_wet_materials(s_game_globals * game_globals);
extern long game_globals_postprocess_get_wet_material_name(long material_name);
extern void game_globals_postprocess_setup_wet_material_hierarchy(s_game_globals * game_globals);
extern bool is_wet_material_name(long material_name);
extern void game_globals_postprocess_setup_runtime_materials(s_game_globals * game_globals);
extern void game_globals_discard_unused_resources(enum e_scenario_type scenario_type, long game_globals_tag_index);
extern float game_difficulty_get_value(short value_type);
extern float game_difficulty_get_value_by_difficulty(short value_type, enum e_campaign_difficulty_level difficulty);
extern float game_difficulty_get_team_value(short value_type, c_game_team team);
extern float game_coop_difficulty_get_multiplier(enum e_game_coop_difficulty_multipliers value_type);
extern long game_get_grenade_type_index_from_item_definition(long item_definition_index);
extern long game_get_grenade_type_index_from_projectile_definition(long projectile_definition_index);
extern char const * game_globals_definition_path_get(void);

/* ---------- globals */

extern long const k_default_map_minor_version_untracked;
extern bool g_prune_globals_for_scenario_type;
extern bool prune_global_use_empty;
extern char const * global_grenade_type_enum_strings[];
extern s_string_list_definition global_grenade_type_enum;
extern char const * global_sound_names[];

/* ---------- public code */

#endif // __GAME_GLOBALS_H__


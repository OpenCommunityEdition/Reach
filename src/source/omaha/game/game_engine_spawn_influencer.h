#ifndef __GAME_ENGINE_SPAWN_INFLUENCER_H__
#define __GAME_ENGINE_SPAWN_INFLUENCER_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_constants.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_spawn_influencer.h"

/* ---------- constants */

enum
{
    k_maximum_user_placed_dynamic_spawn_influencers = 16,
    k_maximum_netgame_goal_object_influencers = 16,
    k_maximum_dynamic_spawn_influencers = 228,
    k_maximum_saved_respawn_states = 4
};

enum e_dynamic_spawn_influencer_shape
{
    _spawn_influencer_shape_cylinder = 0,
    _spawn_influencer_shape_pill,
    _spawn_influencer_shape_cone,
    _spawn_influencer_shape_box,
    _spawn_influencer_shape_sphere,
    k_spawn_influencer_shape_count
};

enum e_dynamic_spawn_influencer_type
{
    _spawn_influencer_type_enemy_forbid = 0,
    _spawn_influencer_type_enemy_bias,
    _spawn_influencer_type_ally_bias,
    _spawn_influencer_type_selected_ally_bias,
    _spawn_influencer_type_dead_teammate,
    _spawn_influencer_type_respawn_zone,
    _spawn_influencer_type_weapon,
    _spawn_influencer_type_vehicle,
    _spawn_influencer_type_projectile,
    _spawn_influencer_type_equipment,
    _spawn_influencer_type_fireteam_1_respawn_zone,
    _spawn_influencer_type_fireteam_2_respawn_zone,
    _spawn_influencer_type_fireteam_3_respawn_zone,
    _spawn_influencer_type_fireteam_4_respawn_zone,
    k_spawn_influencer_type_count
};

enum e_spawn_influencer_debug_flags
{
    _spawn_influencers_debug_active_bit = 0,
    _spawn_influencers_debug_respawn_zones_bit,
    _spawn_influencers_debug_proximity_forbid_bit,
    _spawn_influencers_debug_vehicles_bit,
    _spawn_influencers_debug_weapons_bit,
    _spawn_influencers_debug_projectiles_bit,
    _spawn_influencers_debug_equipment_bit,
    _spawn_influencers_debug_enemies_bit,
    _spawn_influencers_debug_teammates_bit,
    _spawn_influencers_debug_dead_teammates_bit,
    _spawn_influencers_debug_random_weight_component_bit,
    _spawn_influencers_debug_nominal_weight_bit,
    _spawn_influencers_debug_natural_weight_bit,
    k_spawn_influencers_debug_flag_count
};

/* ---------- definitions */

struct player_datum;
struct s_equipment_spawn_influence;
struct s_multiplayer_constants;
struct s_player_spawn_influence;
struct s_projectile_spawn_influence;
struct s_vehicle_spawn_influence;
struct s_weapon_spawn_influence;

struct s_netgame_goal_influencer
{
    e_dynamic_spawn_influencer_type type; // 0x0
    long object_index; // 0x4
};

struct s_dynamic_spawn_influencer
{
    c_enum<e_dynamic_spawn_influencer_shape, unsigned char, _spawn_influencer_shape_cylinder, k_spawn_influencer_shape_count, s_default_enum_string_resolver> shape; // 0x0
    c_enum<e_dynamic_spawn_influencer_type, unsigned char, _spawn_influencer_type_enemy_forbid, k_spawn_influencer_type_count, s_default_enum_string_resolver> type; // 0x1
    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> team_designator; // 0x2
    union
    {
        struct
        {
            float radius;
        } sphere;
        struct
        {
            float radius;
            float height;
        } pill;
        struct
        {
            float full_weight_radius;
            float falloff_radius;
            s_tag_block const * falloff_function;
            float height;
        } cylinder;
        struct
        {
            float full_weight_range;
            float falloff_range;
            float radius;
        } cone;
        struct
        {
            float width;
            float length;
            float height;
        } box;
    } geometry; // 0x4
    real_matrix4x3 transform; // 0x14
    float raw_weight; // 0x48
};

struct s_dynamic_spawn_influencer_collection
{
    void set(s_dynamic_spawn_influencer_collection const * source);

    short absolute_player_index; // 0x0
    short volatile count; // 0x2
    s_dynamic_spawn_influencer influencers[k_maximum_dynamic_spawn_influencers]; // 0x4
};

struct s_spawn_influencer_globals
{
    c_flags<e_spawn_influencer_debug_flags, unsigned long, k_spawn_influencers_debug_flag_count, s_default_enum_string_resolver> debug_flags; // 0x0
    long debug_player_index; // 0x4
    long debug_respawn_state_index; // 0x8
    s_dynamic_spawn_influencer_collection saved_respawn_state[k_maximum_saved_respawn_states]; // 0xC
    s_dynamic_spawn_influencer_collection current_debug_respawn_state; // 0x10EDC
};

/* ---------- prototypes */

extern void game_engine_spawn_influencers_initialize(void);
extern void game_engine_spawn_influencers_dispose(void);
extern void game_engine_spawn_influencers_initialize_for_new_map(void);
extern void game_engine_spawn_influencers_dispose_from_old_map(void);
extern void game_engine_spawn_influencers_initialize_for_new_round(void);
extern void game_engine_spawn_influencers_update(void);
extern void game_engine_spawn_influencers_render(void);
extern void game_engine_spawn_influencers_build_collection_for_player(long player_index, s_dynamic_spawn_influencer_collection * spawn_influencer_collection);
extern void game_engine_spawn_influencer_record_player_spawn(long player_index);
extern void game_engine_spawn_influencer_record_player_death(long player_index);
extern bool game_engine_spawn_influencer_test_point(real_point3d const * point, s_dynamic_spawn_influencer const * influencer, float * out_percentage_of_nominal_weight);
extern float game_engine_calculate_cumulative_spawn_location_weight(real_point3d const * spawn_point, bool spawn_is_initial_player_spawn, bool spawn_point_is_initial_spawn_point_type, float natural_spawn_point_weight, float randomness, s_dynamic_spawn_influencer_collection const * spawn_influencer_collection);
extern bool game_engine_spawn_influencers_projectiles_near_point(real_point3d const * point, bool render_debug);
extern void game_engine_debug_spawn_influencers(bool activate);
extern void game_engine_debug_respawn_zone_influencers(bool activate);
extern void game_engine_debug_spawn_influencers_proximity_forbid(bool activate);
extern void game_engine_debug_spawn_influencers_vehicles(bool activate);
extern void game_engine_debug_spawn_influencers_weapons(bool activate);
extern void game_engine_debug_spawn_influencers_projectiles(bool activate);
extern void game_engine_debug_spawn_influencers_equipment(bool activate);
extern void game_engine_debug_spawn_influencers_enemies(bool activate);
extern void game_engine_debug_spawn_influencers_teammates(bool activate);
extern void game_engine_debug_spawn_influencers_dead_teammates(bool activate);
extern void game_engine_debug_spawn_influencers_random_weight_component(bool activate);
extern void game_engine_debug_spawn_influencers_nominal_weight(bool activate);
extern void game_engine_debug_spawn_influencers_natural_weight(bool activate);
extern void game_engine_debug_spawn_influencers_set_target_player(char const * player_name);
extern void game_engine_debug_spawn_influencers_rotate_target(void);
extern void game_engine_debug_spawn_influencers_use_historic_spawn_state(long previous_respawn_state);
extern bool game_engine_spawn_influencer_build(e_dynamic_spawn_influencer_type type, long object_index, s_dynamic_spawn_influencer * out_influencer, float * out_duration_seconds);
extern bool game_engine_build_respawn_zone_influencer(long object_index, s_dynamic_spawn_influencer * out_influencer);
extern bool game_engine_build_player_spawn_influencer(s_player_spawn_influence const * source_influencer, real_matrix4x3 const * matrix, s_dynamic_spawn_influencer * out_influencer);
extern bool game_engine_build_weapon_spawn_influencer(long object_index, s_dynamic_spawn_influencer * out_influencer);
extern bool game_engine_build_vehicle_spawn_influencer(long object_index, s_dynamic_spawn_influencer * out_influencer);
extern bool game_engine_build_projectile_spawn_influencer(long object_index, s_dynamic_spawn_influencer * out_influencer);
extern bool game_engine_build_equipment_spawn_influencer(long object_index, s_dynamic_spawn_influencer * out_influencer);
extern bool game_engine_spawn_influencer_type_is_active(s_dynamic_spawn_influencer const * influencer);
extern float game_engine_spawn_influencer_get_minimum_weight_cap(s_dynamic_spawn_influencer const * influencer, float percentage_of_nominal_weight);
extern float game_engine_spawn_influencer_get_maximum_weight_cap(s_dynamic_spawn_influencer const * influencer, float percentage_of_nominal_weight);
extern float game_engine_spawn_influencer_get_nominal_weight(s_dynamic_spawn_influencer const * influencer, float percentage_of_nominal_weight);
extern void game_engine_spawn_influencers_add_enemy_forbid_influence(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection);
extern void game_engine_spawn_influencers_add_enemy_bias_influence(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection);
extern void game_engine_spawn_influencers_add_ally_bias(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection);
extern bool game_engine_spawn_influencers_should_add_ally_bias(long player_index, long ally_player_index);
extern void game_engine_spawn_influencers_add_dead_teammate_influence(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection);
extern void game_engine_spawn_influencers_add_user_placed_influence(long player_index, s_dynamic_spawn_influencer_collection * spawn_influencer_collection);
extern void game_engine_spawn_influencers_add_weapon_influence(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection);
extern void game_engine_spawn_influencers_add_vehicle_influence(player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection);
extern void game_engine_spawn_influence_add_projectile_influence(player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection);
extern void game_engine_spawn_influence_add_equipment_influence(player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection);
extern void game_engine_spawn_influence_add_netgame_goal_object_influence(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection);
extern s_multiplayer_constants const * game_engine_multiplayer_constants_try_and_get(void);
extern s_player_spawn_influence const * game_engine_enemy_forbid_influence_try_and_get(void);
extern s_player_spawn_influence const * game_engine_enemy_bias_influence_try_and_get(void);
extern s_player_spawn_influence const * game_engine_ally_bias_influence_try_and_get(long player_unit_index);
extern s_player_spawn_influence const * game_engine_selected_ally_bias_influence_try_and_get(void);
extern s_player_spawn_influence const * game_engine_dead_teammate_influence_get(float * duration_seconds);
extern s_weapon_spawn_influence const * game_engine_weapon_spawn_influence_try_and_get(long object_index);
extern s_vehicle_spawn_influence const * game_engine_vehicle_spawn_influence_try_and_get(long object_index, vector3d * velocity, float * collision_model_radius);
extern s_projectile_spawn_influence const * game_engine_projectile_spawn_influence_try_and_get(long object_index, vector3d * velocity);
extern s_equipment_spawn_influence const * game_engine_equipment_spawn_influence_try_and_get(long object_index);
extern long game_engine_get_object_owner_biped_index(long object_index);
extern void game_engine_spawn_influencers_update_tracked_player(void);
extern void game_engine_spawn_influencer_render_debug(s_dynamic_spawn_influencer const * influencer);
extern void game_engine_spawn_influencer_collection_render_debug(s_dynamic_spawn_influencer_collection const * collection);
extern argb_color const * game_engine_spawn_influencer_get_debug_color(float weight);
extern void game_engine_spawn_point_weights_render_debug(s_dynamic_spawn_influencer_collection const * collection);
extern void game_engine_spawn_influencer_get_debug_color_relative(float weight, float minimum_weight, float maximum_weight, argb_color * out_color);
extern bool game_engine_get_spawn_weight_from_object(long object_index, enum e_multiplayer_team team, long fireteam_index, s_dynamic_spawn_influencer_collection const * collection, float * out_weight);
extern void game_engine_spawn_influencers_tracked_player_render_debug(void);

/* ---------- globals */

/* ---------- public code */

inline void s_dynamic_spawn_influencer_collection::set(s_dynamic_spawn_influencer_collection const * source)
{
    assert_tag_debug_untracked_jul_11_2011(143, source!=NULL);
    absolute_player_index = source->absolute_player_index;
    count = source->count;
    memcpy(influencers, source->influencers, sizeof(influencers));
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __GAME_ENGINE_SPAWN_INFLUENCER_H__


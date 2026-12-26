#pragma once
#ifndef __SIMULATION_GAME_ACTION_H__
#define __SIMULATION_GAME_ACTION_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\game_interface\simulation_game_entities.h"

/* ---------- constants */

enum e_simulation_query_control
{
    _simulation_query_control_motion = 0,
    _simulation_query_control_weapon,
    k_simulation_query_control_count
};

/* ---------- definitions */

class c_global_material_type;
struct collision_result;
struct s_damage_aftermath_result_data;
struct s_incident_networked;
struct s_location;
struct s_object_placement_data;
struct s_projectile_attached_event_sending_data;
struct s_simulation_action_projectile_fire_result;
struct s_simulation_biped_melee_damage_event_data;
struct s_simulation_damage_aftermath_event_data;
struct s_simulation_projectile_object_impact_effect_event_data;
struct s_unit_player_melee_damage_target;
struct s_weapon_fire_event_sending_data;
union real_point3d;
union vector3d;
enum e_damage_section_response_type;
enum e_equipment_request_type;
enum e_simulation_biped_update_flag;
enum e_simulation_breakable_surface_group_update_flag;
enum e_simulation_device_update_flag;
enum e_simulation_generic_update_flag;
enum e_simulation_item_update_flag;
enum e_simulation_object_update_flag;
enum e_simulation_projectile_effect_flag;
enum e_simulation_projectile_update_flag;
enum e_simulation_vehicle_update_flag;
enum e_simulation_weapon_update_flag;
enum e_weapon_addition_method;
enum e_weapon_purchase_slot;

class c_simulation_object_update_flags
{
public:
    c_simulation_object_update_flags(void);
    c_simulation_object_update_flags(long object_index, e_simulation_object_update_flag update_flag)
    {
        set_flag(object_index, update_flag);
    }

    c_simulation_object_update_flags(long biped_index, e_simulation_biped_update_flag update_flag)
    {
        set_flag(biped_index, update_flag);
    }

    c_simulation_object_update_flags(long item_index, e_simulation_item_update_flag update_flag)
    {
        set_flag(item_index, update_flag);
    }

    c_simulation_object_update_flags(long projectile_index, e_simulation_projectile_update_flag update_flag)
    {
        set_flag(projectile_index, update_flag);
    }

    c_simulation_object_update_flags(long weapon_index, e_simulation_weapon_update_flag update_flag)
    {
        set_flag(weapon_index, update_flag);
    }

    c_simulation_object_update_flags(long generic_index, e_simulation_generic_update_flag update_flag)
    {
        set_flag(generic_index, update_flag);
    }

    c_simulation_object_update_flags(long device_index, e_simulation_device_update_flag update_flag)
    {
        set_flag(device_index, update_flag);
    }

    c_simulation_object_update_flags(long breakable_surface_group_index, e_simulation_breakable_surface_group_update_flag update_flag)
    {
        set_flag(breakable_surface_group_index, update_flag);
    }

    c_simulation_object_update_flags(long vehicle_index, e_simulation_vehicle_update_flag update_flag)
    {
        set_flag(vehicle_index, update_flag);
    }

    void set_flag(long object_index, e_simulation_object_update_flag update_flag);
    void set_flag(long biped_index, e_simulation_biped_update_flag update_flag);
    void set_flag(long item_index, e_simulation_item_update_flag update_flag);
    void set_flag(long projectile_index, e_simulation_projectile_update_flag update_flag);
    void set_flag(long weapon_index, e_simulation_weapon_update_flag update_flag);
    void set_flag(long generic_index, e_simulation_generic_update_flag update_flag);
    void set_flag(long device_index, e_simulation_device_update_flag update_flag);
    void set_flag(long breakable_surface_group_index, e_simulation_breakable_surface_group_update_flag update_flag);
    void set_flag(long vehicle_index, e_simulation_vehicle_update_flag update_flag);

    c_flags<long, unsigned __int64, 64> m_flags;

private:
    e_simulation_entity_type get_simulation_entity_type(long object_index);
};

class c_dirty_simulation_flags_object_functor
{
public:
    c_dirty_simulation_flags_object_functor(c_simulation_object_update_flags update_flags) :
        m_update_flags(update_flags)
    {
    }

    void operator()(long object_index) const;

private:
    c_simulation_object_update_flags m_update_flags;
};

struct s_simulation_game_engine_request_boot_player_event_data
{
    long booted_player_absolute_index; // 0x0
    long booting_player_absolute_index; // 0x4
};

struct s_simulation_player_purchase_request_event_data
{
    long player_absolute_index; // 0x0
    long purchase_item_index; // 0x4
    e_weapon_purchase_slot weapon_purchase_slot; // 0x8
};

struct s_simulation_player_loadout_request_event_data
{
    long player_absolute_index; // 0x0
    long loadout_index; // 0x4
};

struct s_simulation_player_account_balance_notification_event_data
{
    long player_absolute_index; // 0x0
    long notification_amount; // 0x4
};

struct s_simulation_player_set_respawn_target_transform_event_data
{
    long player_absolute_index; // 0x0
    real_point3d position; // 0x4
    vector3d facing; // 0x10
};

struct s_simulation_player_set_orbiting_camera_target_event_data
{
    long player_absolute_index; // 0x0
    long target_player_absolute_index; // 0x4
    bool respawn_on_target; // 0x8
};

struct s_simulation_player_force_base_respawn_event_data
{
    short player_absolute_index; // 0x0
};
struct s_incident_networked;

/* ---------- prototypes */

extern void simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_action_game_engine_player_update(short player_index, c_flags<long, unsigned __int64, 64> update_flags);

extern bool simulation_query_object_placement(s_object_placement_data const * placement_data);
extern bool simulation_object_is_attached_to_distributed_networking(long object_index);
extern bool simulation_query_object_is_predicted(long object_index);
extern bool simulation_query_local_control(long object_index, long query_type);
extern bool simulation_query_local_predictive_control(long object_index, long query_type);
extern bool simulation_query_control(long object_index, long query_type, long * out_player_index);
extern bool simulation_query_predictive_event(long object_index, long query_type, long * out_exclude_player_index);
extern void simulation_action_game_engine_globals_create(void);
extern void simulation_action_game_engine_globals_force_update(c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_action_game_engine_globals_delete(void);
extern void simulation_action_game_statborg_create(long statborg_index);
extern void simulation_action_game_statborg_update(long statborg_index, c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_action_game_statborg_delete(long statborg_index);
extern void simulation_action_debug_globals_create(void);
extern void simulation_action_debug_globals_update(c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_action_debug_globals_delete(void);
extern void simulation_action_game_ai_create(void);
extern void simulation_action_game_ai_update(c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_action_game_ai_delete(void);
extern void simulation_action_game_map_variant_create_for_chunk(long chunk_index);
extern void simulation_action_game_map_variant_create_all(void);
extern void simulation_action_game_map_variant_update(long map_variant_index, unsigned __int64 flags);
extern void simulation_action_game_map_variant_update_internal(long map_variant_index, unsigned __int64 flags, bool force);
extern void simulation_action_game_map_variant_update_all_properties(long map_variant_index);
extern void simulation_action_game_map_variant_force_update(long map_variant_index, unsigned __int64 flags);
extern void simulation_action_game_map_variant_delete(void);
extern void simulation_action_game_engine_player_create(short player_absolute_index);
extern long game_engine_player_entity_index_from_player_absolute_index(long player_absolute_index);
extern void simulation_action_game_engine_player_force_update(short player_absolute_index, c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_action_game_engine_player_delete(short player_absolute_index);
extern void simulation_action_object_create(long object_index);
extern void simulation_action_object_recapture_creation_data(long object_index);
extern void simulation_action_object_create_build_entity_types(long object_index, long parent_object_index, long maximum_entity_count, long * out_entity_count, e_simulation_entity_type * out_entity_types, long * out_entity_object_indices);
extern void simulation_action_object_update(long object_index, c_simulation_object_update_flags update_flags);
extern void simulation_action_object_update_internal(long object_index, c_simulation_object_update_flags update_flags);
extern void simulation_action_object_force_update(long object_index, c_simulation_object_update_flags update_flags);
extern void simulation_action_object_delete(long object_index);
extern void simulation_action_object_update_multiplayer_properties(long object_index, bool force_update);
extern void simulation_action_actor_create(long unit_index);
extern void simulation_action_actor_died(long unit_index);
extern void simulation_action_breakable_surfaces_create(void);
extern void simulation_action_breakable_surface_update(long structure_bsp_index, long group_index);
extern void simulation_action_breakable_surfaces_delete(void);
extern void simulation_action_incident(s_incident_networked const * incident, long * player_response_list, long player_response_count);
extern void simulation_action_held_weapon_state_update(long weapon_index);
extern bool construct_weapon_fire_event_data(long weapon_index, long barrel_index, bool barrel_should_recover, unsigned long random_seed, float projectile_error, short unit_zoom_level, s_simulation_action_projectile_fire_result const * projectile_results, long projectile_result_count, s_weapon_fire_event_sending_data * sending_data);
extern void simulation_request_weapon_fire(long weapon_index, long barrel_index, bool barrel_should_recover, unsigned long random_seed, float projectile_error, short unit_zoom_level, s_simulation_action_projectile_fire_result const * projectile_results, long projectile_result_count);
extern void simulation_action_weapon_fire(long weapon_index, long barrel_index, bool barrel_should_recover, unsigned long random_seed, float projectile_error, short unit_zoom_level, s_simulation_action_projectile_fire_result const * projectile_results, long projectile_result_count, bool insert_in_simulation_queue);
extern void simulation_action_weapon_effect(long weapon_index, real_point3d const * position, long effect_type);
extern void simulation_action_damage_aftermath(long object_index, s_damage_aftermath_result_data const * result_data);
extern bool should_send_damage_aftermath_event(long object_index, s_damage_aftermath_result_data const * result_data);
extern bool damage_aftermath_is_important(long object_index, s_damage_aftermath_result_data const * result_data);
extern void build_damage_aftermath_event_data(long object_index, s_damage_aftermath_result_data const * result_data, s_simulation_damage_aftermath_event_data * event_data, long reference_object_indices[]);
extern void simulation_action_damage_aftermath_exclusive_list(long object_index, s_damage_aftermath_result_data const * result_data, long const * player_indices, long player_count);
extern void simulation_action_damage_section_response(long object_index, long damage_section_index, long response_index, e_damage_section_response_type response_type);
extern void simulation_action_projectile_attached(long projectile_index, long parent_object_index, short parent_node_index, real_point3d const * position, s_location const * location);
extern bool construct_projectile_attached_event_data(long projectile_index, long parent_object_index, short parent_node_index, real_point3d const * position, s_location const * location, s_projectile_attached_event_sending_data * sending_data);
extern void simulation_request_projectile_attachment(long projectile_index, long parent_object_index, short parent_node_index, real_point3d const * position, s_location const * location, collision_result const * collision, float material_effect_scale, float material_effect_error, vector3d const * impact_direction_normal, bool detonation_timer_started, bool generated_from_impact);
extern void build_projectile_object_impact_effect_event_from_collision(s_simulation_projectile_object_impact_effect_event_data * event_data, bool detonation_timer_started, long projectile_index, float material_effect_scale, float material_effect_error, vector3d const * impact_direction_normal, collision_result const * collision, bool generated_from_impact, long parent_object_index);
extern void build_projectile_object_impact_effect_event(s_simulation_projectile_object_impact_effect_event_data * event_data, long projectile_definition_index, float material_effect_scale, float material_effect_error, vector3d const * impact_direction_normal, real_point3d const * collision_point, vector3d const * collision_plane_normal, c_global_material_type global_material_type, bool collided_with_object, long collision_object_index, long collision_node_index, bool detonation_timer_started, bool generated_from_impact);
extern bool collision_result_is_object(collision_result const * collision);
extern void simulation_action_projectile_impact_raw(long projectile_definition_index, float material_effect_scale, float material_effect_error, vector3d const * impact_direction_normal, real_point3d const * collision_point, vector3d const * collision_plane_normal, c_global_material_type global_material_type, bool collided_with_object, long collision_object_index, long collision_node_index, bool detonation_timer_started, bool generated_from_impact);
extern void simulation_action_projectile_impact(bool detonation_timer_started, long projectile_index, float material_effect_scale, float material_effect_error, vector3d const * impact_direction_normal, collision_result const * collision, bool generated_from_impact);
extern void simulation_action_projectile_detonate(long projectile_definition_index, real_point3d const * position, vector3d const * forward, vector3d const * hit_normal, float damage_scale, c_flags<e_simulation_projectile_effect_flag, unsigned char, 6> projectile_effect_flags, c_global_material_type global_material_type, s_location const * location, long projectile_index, long owner_player_index, bool detonation_visible, bool detonation_audible, bool collided_with_invalid_material);
extern void simulation_action_breakable_surface_break(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_index, long seed_surface_index, real_point3d const * epicenter, s_location const * location, vector3d const * direction);
extern void simulation_action_breakable_surface_damage_aoe(s_location const * location, real_point3d const * epicenter, float radius);
extern void simulation_action_pickup_ammo(long unit_index, long item_definition_index, long weapon_definition_index, long ammo_count);
extern void simulation_action_pickup_equipment(long unit_index, long equipment_definition_index);
extern void simulation_action_pickup_powerup(long unit_index, long equipment_definition_index);
extern void simulation_action_pickup_weapon(long unit_index, long weapon_definition_index);
extern void simulation_action_teleporter_blocked(long unit_index);
extern void simulation_action_apply_predicted_object(long player_index, long object_index, real_point3d const * position, vector3d const * forward, vector3d const * up, vector3d const * linear_velocity, vector3d const * angular_velocity);
extern void simulation_action_unit_exit_vehicle(long unit_index);
extern void simulation_action_unit_debug_teleport(long unit_index, real_point3d const * position);
extern void simulation_action_unit_board_vehicle(long unit_index);
extern void simulation_action_unit_grenade_initiate(long unit_index, short grenade_type);
extern void simulation_action_unit_equipment_initiate(long unit_index, long equipment_definition_index);
extern void simulation_action_unit_melee_initiate(long unit_index, long weapon_definition_index, long target_object_index, long player_melee_type, long melee_prediction_type);
extern void simulation_action_unit_melee_clang(long source_unit_index, long target_unit_index, long clang_effect_index, real_point3d const * position, vector3d const * forward);
extern void simulation_action_unit_reload(long unit_index, bool reload_primary, bool reload_secondary);
extern void simulation_action_unit_interrupt_reload(long unit_index, bool interrupt_reload_primary, bool interrupt_reload_secondary, bool rounds_loaded_before_interruption);
extern void simulation_action_weapon_empty_click(long weapon_index, long barrel_index);
extern void simulation_request_pickup_equipment(long unit_index, long equipment_index);
extern void simulation_request_pickup_grenade(long unit_index, long grenade_index);
extern void simulation_request_autopickup_equipment(long unit_index, long equipment_index);
extern void simulation_request_autopickup_powerup(long unit_index, long powerup_index);
extern void simulation_request_autopickup_grenade(long unit_index, long grenade_index);
extern void simulation_request_autopickup_ammo(long unit_index, long weapon_index, long ammo_object_index);
extern void simulation_request_pickup_weapon(long unit_index, long weapon_index, e_weapon_addition_method weapon_addition_method);
extern void simulation_request_put_away_weapon(long unit_index, short weapon_set_index);
extern void simulation_request_drop_weapon(long unit_index, short weapon_set_index);
extern void simulation_request_flip_vehicle(long unit_index, long vehicle_index);
extern void simulation_request_vehicle_trick(long vehicle_index, long vehicle_trick_type);
extern void simulation_request_touch_device(long unit_index, long device_index);
extern void simulation_action_unit_touch_device(long unit_index, long device_index);
extern void simulation_action_biped_dodge(long biped_index, long animation_name, vector3d const * direction);
extern void simulation_action_unit_update_desired_weapon_set(long unit_index);
extern void simulation_request_unit_throw_release(long unit_index, short throw_type, long throw_type_index, real_point3d const * aiming_origin, vector3d const * aiming_vector);
extern void simulation_request_unit_melee_damage(long unit_index, long damage_definition_index, long clang_damage_definition_index, s_unit_player_melee_damage_target const * damage_target);
extern void simulation_request_unit_melee_damage_with_prebuilt_event_data(long unit_index, long target_object_index, s_simulation_biped_melee_damage_event_data * event_data);
extern void simulation_action_helper_build_melee_damage_event_data(long unit_index, long damage_definition_index, long clang_damage_definition_index, s_unit_player_melee_damage_target const * damage_target, s_simulation_biped_melee_damage_event_data * event_data);
extern void simulation_request_unit_assassinate(long unit_index, long target_unit_index, long sync_action_name, real_point3d const * sync_action_position, vector3d const * sync_action_forward, vector3d const * sync_action_up, s_simulation_biped_melee_damage_event_data const * melee_damage_event_data);
extern void simulation_request_unit_enter_vehicle(long unit_index, long vehicle_index, short parent_seat_index);
extern void simulation_request_unit_exit_vehicle(long unit_index);
extern void simulation_request_unit_exit_and_detach_vehicle(long unit_index);
extern void simulation_request_player_boot(long booted_player_index, long booting_player_index);
extern void simulation_request_object_refresh(long object_index);
extern void simulation_request_player_purchase(long player_index, long purchase_item_index, e_weapon_purchase_slot weapon_purchase_slot);
extern void simulation_request_player_loadout(long player_index, long loadout_index);
extern void simulation_request_unit_debug_teleport(long unit_index, real_point3d const * position);
extern void simulation_equipment_activation(long unit_index, e_equipment_request_type request_type, bool activation);
extern void simulation_action_unit_zoom(long unit_index, long zoom_level);
extern void simulation_action_player_account_balance_notification(long player_index, long notification_amount);
extern void simulation_set_player_respawn_target_transform(long player_index, real_point3d const * position, vector3d const * facing);
extern void simulation_set_player_desired_respawn_target_player(long player_index, long target_player_index, bool respawn_on_target);
extern void simulation_player_force_base_respawn(long player_index);
extern void simulation_request_projectile_supercombine(long projectile_index);
extern void simulation_request_weapon_tether_release(long weapon_index);
extern bool simulation_request_player_attach(long unit_index, long player_index);
extern void simulation_request_player_detach(long unit_index);
extern bool simulation_request_actor_create(long unit_index, long simulation_actor_index);
extern void simulation_request_actor_delete(long unit_index);

template<typename t_update_flag>
void simulation_action_object_update(long object_index, t_update_flag update_flag);

template<typename t_update_flag>
void simulation_action_object_update_internal(long object_index, t_update_flag update_flag);

/* ---------- globals */

/* ---------- public code */

template<typename t_update_flag>
void simulation_action_object_update(long object_index, t_update_flag update_flag)
{
    simulation_action_object_update(object_index, c_simulation_object_update_flags(object_index, update_flag));
}

template<typename t_update_flag>
void simulation_action_object_update_internal(long object_index, t_update_flag update_flag)
{
    simulation_action_object_update_internal(object_index, c_simulation_object_update_flags(object_index, update_flag));
}

inline void c_dirty_simulation_flags_object_functor::operator()(long object_index) const
{
    simulation_action_object_update(object_index, m_update_flags);
}

#endif // __SIMULATION_GAME_ACTION_H__


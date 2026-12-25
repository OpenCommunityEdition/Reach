#pragma once
#ifndef __VEHICLE_TYPE_COMPONENT_H__
#define __VEHICLE_TYPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- definitions */

struct s_unit_camera_info;
struct s_observer_command;
struct s_havok_vehicle_physics_instance;
struct s_unit_trick_definition;
struct s_damage_owner;
struct s_vehicle_engine;
class c_vehicle_auto_turret;
class c_vehicle_type_base;
class c_vehicle_type_human_tank;
class c_vehicle_type_human_jeep;
class c_vehicle_type_human_plane;
class c_vehicle_type_wolverine;
class c_vehicle_type_alien_fighter;
class c_vehicle_type_alien_scout;
class c_vehicle_type_jackal_glider;
class c_vehicle_type_turret;
class c_vehicle_type_mantis;
class c_vehicle_type_guardian;
class c_vehicle_type_vtol;
class c_vehicle_type_chopper;
class c_vehicle_type_boat;
class c_vehicle_type_space_fighter;
class c_vehicle_type_revenant;

class c_vehicle_type_component
{
public:
    void reset(long vehicle_index);
    void handled_changed_vehicle_type(long vehicle_index);
    void handle_deleted_object(long vehicle_index, long deleted_object_index);
    void accelerate_notify(long vehicle_index, vector3d const * linear_acceleration, vector3d const * angular_acceleration);
    void set_velocity_notify(long vehicle_index, vector3d const * linear_velocity, vector3d const * angular_velocity);
    float get_camera_yaw_scale(long vehicle_index);
    void offset_camera_focus_position(long vehicle_index, real_point3d * focus_position);
    bool apply_custom_camera(long vehicle_index, s_unit_camera_info const * camera_info, s_observer_command * observer_command);
    bool has_variable_camera_up(long vehicle_index) const;
    void move(long vehicle_index);
    float get_turret_power_fraction(long vehicle_index);
    void adjust_gravity(long vehicle_index, float * gravity_acceleration);
    void update_control(long vehicle_index);
    bool should_override_deactivation(long vehicle_index);
    void deplete_function_variables(long vehicle_index);
    void update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance);
    bool kills_riders_at_terminal_velocity(long vehicle_index);
    bool physics_disabled(long vehicle_index);
    bool is_stopped(long vehicle_index);
    void create_effects(long vehicle_index);
    bool vector_is_upsides_down(long vehicle_index, vector3d const * vector);
    bool compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active);
    void start_trick(long vehicle_index, long trick_type);
    bool is_running_trick(long vehicle_index);
    void get_trick_reference_up(long vehicle_index, vector3d * reference_up);
    void get_trick_reference_frame(long vehicle_index, real_matrix4x3 * reference_frame) const;
    void get_trick_desired_transform(long vehicle_index, real_matrix4x3 * desired_transform) const;
    void finished_trick(long vehicle_index, matrix3x3 const * orientation);
    s_unit_trick_definition const * get_current_trick_definition(long vehicle_index) const;
    long get_trick_ticks_left(long vehicle_index) const;
    c_vehicle_auto_turret * get_auto_turret(long vehicle_index);
    void set_auto_turret_damage_owner(long vehicle_index, long damage_owner_index);
    bool init_auto_turret(long vehicle_index, long trigger_volume, float min_range, float alt_range, float alt_time, long creator_object_index);
    bool auto_control(long vehicle_index);
    bool get_auto_turret_damage_owner(long vehicle_index, s_damage_owner * damage_owner);
    bool is_e_braking(long vehicle_index);
    bool is_altitude_locked(long vehicle_index);
    void force_alternate_state(long vehicle_index, bool state);
    bool is_in_alternate_state(long vehicle_index);
    float get_turn(long vehicle_index);
    void force_flying(long vehicle_index);
    void notify_in_soft_ceiling(long vehicle_index, vector3d const * normal);
    long get_active_soft_ceiling_normal(long vehicle_index, vector3d * normal);
    s_vehicle_engine const * get_engine(long vehicle_index);

    c_vehicle_type_base * get_type_base(void);
    c_vehicle_type_human_tank * get_type_human_tank(void);
    c_vehicle_type_human_jeep * get_type_human_jeep(void);
    c_vehicle_type_human_plane * get_type_human_plane(void);
    c_vehicle_type_wolverine * get_type_wolverine(void);
    c_vehicle_type_alien_fighter * get_type_alien_fighter(void);
    c_vehicle_type_alien_scout * get_type_alien_scout(void);
    c_vehicle_type_jackal_glider * get_type_jackal_glider(void);
    c_vehicle_type_turret * get_type_turret(void);
    c_vehicle_type_mantis * get_type_mantis(void);
    c_vehicle_type_guardian * get_type_guardian(void);
    c_vehicle_type_vtol * get_type_vtol(void);
    c_vehicle_type_chopper * get_type_chopper(void);
    c_vehicle_type_boat * get_type_boat(void);
    c_vehicle_type_space_fighter * get_type_space_fighter(void);
    c_vehicle_type_revenant * get_type_revenant(void);

private:
    unsigned long m_vehicle_type_buffer[96]; // 0x000
    char m_initialization_type;              // 0x180
};

#endif // __VEHICLE_TYPE_COMPONENT_H__

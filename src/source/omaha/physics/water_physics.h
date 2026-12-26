#pragma once
#ifndef __WATER_PHYSICS_H__
#define __WATER_PHYSICS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\location.h"
#include "omaha\game\materials.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\structures\structure_design_definitions.h"
#include "omaha\structures\structures.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    WATER_PHYSICS_DRAG_PROPERTIES_TAG = 'wpdp',
    k_maximum_water_physics_caches = 96,
    k_maximum_water_physics_cache_primitives = 16,
    k_maximum_water_instance_hits = 2048,
    k_maximum_water_mopp_hits = 1024,
    k_maximum_water_effects_hull_surfaces = 64,
};

/* ---------- definitions */

struct s_data_array;
class c_havok_component;

struct s_physics_force_function
{
    c_function_definition velocity_to_pressure;
    float maximum_velocity;
};

struct s_water_physics_drag_properties
{
    s_physics_force_function pressure;
    s_physics_force_function suction;
    float linear_damping;
    float angular_damping;
};

struct s_water_physics_drag_override
{
    long material_name;
    s_water_physics_drag_properties drag_properties;
};

struct s_water_physics_hull_surface_definition
{
    enum e_hull_surface_flags
    {
        _hull_surface_works_on_land_bit = 0,
        _hull_surface_effects_only_bit,
        k_hull_surface_flag_count
    };

    c_flags<e_hull_surface_flags, unsigned short, k_hull_surface_flag_count> flags;
    long marker_name;
    float radius;
    s_tag_block drag_overrides;
};

struct s_water_physics_model
{
    enum
    {
        k_maximum_spheres_count = 16,
        k_maximum_rigid_bodies_count = 10,
    };

    struct s_sphere
    {
        real_point3d position;
        float radius;
    };

    struct s_rigid_body
    {
        long water_density_type;
        c_static_stack<s_sphere, k_maximum_spheres_count> spheres;
    };

    struct s_hull_surface
    {
        real_matrix4x3 matrix;
        long rigid_body_index;
        s_water_physics_hull_surface_definition const * definition;
        s_water_physics_drag_properties const * drag_properties;
    };

    c_static_stack<s_rigid_body, k_maximum_rigid_bodies_count> rigid_bodies;
    c_global_material_type material_type;
    long total_sphere_count;
};

struct s_water_physics_test_sphere_result
{
    float surface_distance;
    plane3d surface_plane;
    plane3d plane;
    vector3d water_velocity;
    float underwater_t;
    long structure_design_index;
    long water_instance_index;
    c_global_material_type material_type;
};

struct s_water_physics_effect_parameters
{
    vector3d water_velocity;
    vector3d water_interaction_velocity;
};

struct s_water_physics_test_vector_result
{
    real_point3d position;
    plane3d plane;
    float t;
    long structure_design_index;
    long water_instance_index;
    c_global_material_type material_type;
    s_water_physics_effect_parameters effect_parameters;
    bool starts_inside;
};

struct s_water_physics_cache
{
    struct s_primitive
    {
        short structure_design_index;
        short water_instance_index;
    };

    short identifier;
    bool in_water;
    bool primitives_overflowed;
    long object_index;
    real_point3d center;
    float radius;
    s_water_physics_test_sphere_result result;
    s_static_array<s_primitive, k_maximum_water_physics_cache_primitives> primitives;
    long primitive_count;
};

struct s_water_physics_drag_results
{
    float submerged_fraction;
    float force_fraction;
    float velocity_fraction;
    real_point3d surface_point;
    real_point3d center;
    vector3d force;
    vector3d torque;
};

struct instance_hit_info
{
    float t;
    bool entering;
    long structure_design_index;
    long water_instance_index;
    long plane_index;
};

struct s_water_effects_hull_surface_state
{
    long hull_surface_index;
    s_water_physics_drag_results drag_results;
};

struct s_water_effects_state
{
    c_static_stack<s_water_effects_hull_surface_state, k_maximum_water_effects_hull_surfaces> hull_surfaces;
};

/* ---------- prototypes */

extern void __tls_set_g_water_physics_cache_data_allocator(void * new_address);
extern void water_physics_initialize(void);
extern void water_physics_dispose(void);
extern void water_physics_initialize_for_new_map(void);
extern void water_physics_dispose_from_old_map(void);
extern void water_physics_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
extern void water_physics_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);
extern bool water_physics_object_should_update(long object_index);
extern bool water_physics_model_new(long object_index, s_water_physics_model * water_physics_model);
extern void water_physics_disconnect_object(long object_index);
extern bool water_physics_test_point(real_point3d const * point, c_global_material_type * material_type);
extern bool water_physics_test_point(real_point3d const * point, s_water_physics_test_sphere_result * result);
extern bool water_physics_test_sphere(real_point3d const * center, float radius, s_water_physics_test_sphere_result * result);
extern bool water_physics_test_sphere(real_point3d const * center, float radius, long cache_index, s_water_physics_test_sphere_result * result);
extern bool water_physics_test_sphere(bool force_full_test, real_point3d const * center, float radius, s_water_physics_test_sphere_result * result);
extern bool water_physics_test_sphere(bool force_full_test, real_point3d const * center, float radius, s_water_physics_test_sphere_result * result, s_water_physics_cache * cache);
extern void water_physics_test_sphere_result_write(s_water_physics_test_sphere_result * result, float surface_distance, plane3d const * surface_plane, plane3d const * plane, vector3d const * water_velocity, long structure_design_index, long water_instance_index, float underwater_t);
extern bool water_physics_test_primitive(s_structure_design_physics const * physics, long water_instance_index, real_point3d const * center, float radius, float * underwater_t, float * surface_distance, plane3d * surface_plane, long * plane_index);
extern float const water_physics_calculate_sphere_t(real_point3d const * center, float radius, plane3d const * plane, float * surface_distance);
extern bool compare_underwater_hit_data(void const * a, void const * b, void const * context);
extern bool water_physics_test_vector(real_point3d const * position, vector3d const * vector, bool thin, s_water_physics_test_vector_result * result);
extern bool water_physics_test_vector_solid(real_point3d const * position, vector3d const * vector, s_water_physics_test_vector_result * result);
extern bool water_physics_test_vector_thin(real_point3d const * position, vector3d const * vector, s_water_physics_test_vector_result * result);
extern float water_physics_calculate_water_depth_scale_at_position(real_point3d const * position);
extern void water_physics_get_object_test_bounding_sphere(long object_index, real_point3d * center, float * radius);
extern bool water_physics_update_internal(long object_index);
extern void water_physics_object_float_reset(long object_index);
extern float get_clamped_rigid_body_speed(c_havok_component const * havok_component, long rigid_body_index, real_point3d const * point);
extern void set_rigid_body_water_density_type(long object_index, long rigid_body_index, s_water_physics_model * water_physics_model);
extern e_material_physics_drag_class water_physics_object_material_physics_drag_class_get(long object_index);
extern s_water_physics_drag_properties const * water_physics_find_drag_properties(long object_index, s_global_material_definition const * material);
extern bool water_physics_model_sphere_should_create_ripple(s_water_physics_model const * model, long object_index, float depth, float velocity, long serialized_sphere_index, long sphere_count);
extern float water_physics_get_water_ripple_interaction_max_distance(long ripple_index);
extern void create_rigid_body_spheres(long object_index, long rigid_body_index, s_water_physics_model * water_physics_model);
extern bool object_is_boat(long object_index);
extern void water_physics_compute_drag(real_point3d const * position, vector3d const * forward, real_point3d const * center_of_mass, vector3d const * linear_velocity, vector3d const * angular_velocity, float radius, float underwater_t, vector3d const * water_normal, vector3d const * water_velocity, s_physics_force_function const * pressure, s_physics_force_function const * suction, bool apply_at_position, s_water_physics_drag_results * results);
extern void water_physics_apply_total_forces(long object_index, long rigid_body_index, s_water_physics_model::s_hull_surface const * surface, float underwater_t, vector3d const * total_force, vector3d const * total_torque);
extern void compute_velocity_damping(s_water_physics_model::s_hull_surface const * surface, float underwater_t, vector3d * linear_velocity, vector3d * angular_velocity);
extern bool water_physics_test_extruded_water(long object_index, float depth, real_point3d const * position, vector3d const * direction, float radius, float * underwater_t);
extern void render_debug_hull_surface(real_point3d const * position, vector3d const * forward, float radius, float submerged_fraction, float force_fraction, real_point3d const * force_position, vector3d const * force, vector3d const * torque);
extern void render_debug_disk(real_point3d const * center, vector3d const * normal, float radius, argb_color const * color);
extern void water_physics_render_debug(real_point3d const * camera_position, vector3d const * camera_forward);
extern s_water_effects_state * water_effects_get(long object_index);
extern s_location object_get_location(long object_index);

/* ---------- globals */

extern struct s_tag_reference_definition water_physics_drag_properties_reference;

extern __declspec(thread) s_data_array * g_water_physics_cache_data;
extern t_restricted_allocation_manager<1, NULL, NULL, &__tls_set_g_water_physics_cache_data_allocator> g_water_physics_cache_data_allocator;
extern bool water_physics_debug;
extern float water_physics_velocity_minimum;
extern float water_physics_velocity_maximum;
extern float k_full_scale_effect_velocity;
extern float k_minimum_water_effect_period;
extern float k_maximum_water_scale_velocity;
extern float k_maximum_surface_distance;
extern bool debug_structure_water;

/* ---------- public code */

#endif // __WATER_PHYSICS_H__

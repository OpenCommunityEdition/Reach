#pragma once
#ifndef __OBJECT_EARLY_MOVERS_H__
#define __OBJECT_EARLY_MOVERS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    k_maximum_object_early_movers_count = 32,
};

/* ---------- definitions */

struct s_object_early_mover_obb
{
    real_rectangle3d aabb;
    real_matrix4x3 transform;
};

struct s_object_early_movers_globals
{
    struct s_meta
    {
        vector3d current_linear_velocity;
        vector3d current_angular_velocity;
        real_point3d current_center_of_mass;
        real_point3d last_frame_center_of_mass;
        real_point3d frame_center_of_mass;
        vector3d last_frame_linear_velocity;
        vector3d frame_linear_velocity;
        vector3d last_frame_angular_velocity;
        vector3d frame_angular_velocity;
        real_matrix4x3 last_frame_transform;
        real_matrix4x3 frame_transform;
        real_matrix4x3 step_transform;
        bool valid_last_frame_transform;
        bool valid_frame_transform;
        bool valid_current_velocities;
        long bsp_reference_count;
        s_static_array<unsigned long, 8> bsp_references;
    };

    s_meta meta[k_maximum_object_early_movers_count];
    long object_indexes[k_maximum_object_early_movers_count];
    long object_index_count;
    bool map_initialized;
};

/* ---------- prototypes */

extern void __tls_set_g_object_early_movers_globals_allocator(void * new_address);
extern void object_early_movers_initialize(void);
extern void object_early_movers_dispose(void);
extern void object_early_movers_initialize_for_new_map(void);
extern void object_early_movers_dispose_from_old_map(void);
extern void object_early_mover_new(long early_mover_object_index);
extern void object_early_mover_delete(long early_mover_object_index);
extern void object_get_early_movers(long const ** object_early_movers, long * object_early_movers_count);
extern void object_early_mover_notify_local_objects(long early_mover_object_index);
extern void object_early_mover_update(long early_mover_object_index, long early_mover_array_index);
extern void object_early_mover_move(long early_mover_object_index, long early_mover_array_index);
extern long object_early_mover_local_space_index(long moving_object_index);
extern bool object_move_in_early_mover_local_space(long moving_object_index, vector3d * local_space_velocity, vector3d * unswept_velocity, bool moving_object_can_use_early_mover_localized_physics);
extern bool object_get_early_mover_local_space_velocity(long object_index, vector3d * linear_velocity, vector3d * angular_velocity, bool localized_physics_early_movers_only, bool current);
extern bool object_get_early_mover_local_space_velocity(long moving_object_index, real_point3d const * position, vector3d * linear_local_space_velocity, vector3d * angular_local_space_velocity, bool localized_physics_early_movers_only, bool current);
extern bool object_get_early_mover_local_space_acceleration(long moving_object_index, real_point3d const * position, vector3d * linear_local_space_acceleration, vector3d * angular_local_space_acceleration, bool localized_physics_early_movers_only, bool current);
extern void object_in_early_mover_join(long early_mover_object_index, long joining_object_index, bool accept);
extern void object_early_mover_delete_early_mover_childern(long early_mover_object_index);
extern void object_in_early_mover_join(long object_index, long joining_object_index);
extern void object_in_early_mover_physics_update(long object_index);
extern void object_in_early_mover_physics_move(long object_index, bool unknown0, bool unknown1, void (*localize_callback)(long));
extern bool object_in_early_mover_localize(long object_index);
extern void object_in_early_mover_detach(long object_index);
extern bool object_in_early_mover_transform_get(long object_index, real_matrix4x3 * transform);
extern void object_early_mover_render_debug(void);
extern bool object_is_valid_early_mover(long object_index, bool localized_physics_early_movers_only);

/* ---------- globals */

extern __declspec(thread) s_object_early_movers_globals * g_object_early_movers_globals;
extern t_restricted_allocation_manager<k_game_state_shared_region, NULL, NULL, &__tls_set_g_object_early_movers_globals_allocator> g_object_early_movers_globals_allocator;

/* ---------- public code */

#endif // __OBJECT_EARLY_MOVERS_H__


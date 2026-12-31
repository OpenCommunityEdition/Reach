#pragma once
#ifndef __RENDER_SHIELD_H__
#define __RENDER_SHIELD_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_visible_object_render_visibility;
struct s_shield_parameters;

class c_render_shield
{
public:
    enum
    {
        k_max_cached_objects = 12,
        k_max_cached_points_per_object = 1,
        k_max_effect_objects = 32,
    };

    struct s_cached_point
    {
        long region_index;
        long node_index;
        real_point3d position;
        real age;
    };

    struct s_cached_object
    {
        long object_index;
        s_cached_point points[k_max_cached_points_per_object];

        void update(real dt);
        void initialize(long new_object_index);
        void add_point(long region_index, long node_index, real_point3d * position);
    };

    struct s_effect_object
    {
        union
        {
        s_visible_object_render_visibility * visibility;
            s_visible_object_render_visibility * visibility_object;
        };
        long object_index;
        long node_index;
        real scale;
        real_point3d position;
    };

    static void cache_object_collision_point_for_shield_rendering(long object_index, real_point3d const * point, long node_index, long region_index);
    static s_cached_object * get_cached_object(long object_index);
    static void update_cached_objects(real dt);
    static s_effect_object * add_effect_object(s_visible_object_render_visibility * visibility, long object_index, long node_index, real scale, real_point3d * position);

    static void add_object_to_transparency_list(s_visible_object_render_visibility const * visibility_object, long render_index);
    static void add_first_person_effect_object_to_transparency_list(long object_index, long shield_index, float scale, real_point3d * position);
    static void add_effect_object_to_transparency_list(long object_index, long shield_index, float scale, real_point3d * position);

private:
    static void render_object_callback(void const * data, long index, short, short);
    static void render_effect_object_callback(void const * data, long index, short override_projection, short);
    static void render_object_internal(s_visible_object_render_visibility const * visibility_object, long render_index, s_shield_parameters const * parameters, float recent_damage, float current_damage, float vitality, float scale, s_cached_object * cached_object);

    static s_effect_object g_effect_objects[k_max_effect_objects];
    static s_cached_object g_cached_objects[k_max_cached_objects];
    static long g_effect_object_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_SHIELD_H__

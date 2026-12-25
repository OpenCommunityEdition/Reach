#pragma once
#ifndef __ANTENNA_H__
#define __ANTENNA_H__

/* ---------- headers */

#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_data_array;
struct s_location;
struct antenna_definition;

struct s_location
{
    long leaf_index;
    short cluster_index;
    short bsp_index;
};

struct antenna_vertex_datum
{
    real_point3d position;
    vector3d velocity;
    short sprite_index;
};

struct antenna_datum
{
    short identifier;
    unsigned short flags;
    bool invalid;
    bool first_update;
    long definition_index;
    long object_index;
    real_point3d last_attachment_location;
    antenna_vertex_datum vertices[2];
    long last_update_index;
    vector3d attachment_vector;
};

struct object_marker
{
    unsigned char marker_info[0x38];
    real_matrix4x3 matrix;
    float scale;
};

class c_hermite
{
public:
    c_hermite(real_point3d & p0, real_point3d & p1, vector3d & t0, vector3d & t1)
    {
        m_p0 = p0;
        m_p1 = p1;
        m_t0 = t0;
        m_t1 = t1;
    }

    void evaluate(float t, real_point3d * output)
    {
        float h1 = 2.0f * t * t * t - 3.0f * t * t + 1.0f;
        float h2 = -2.0f * t * t * t + 3.0f * t * t;
        float h3 = t * t * t - 2.0f * t * t + t;
        float h4 = t * t * t - t * t;

        for (long n = 0; n < 3; n++)
        {
            output->n[n] = h1 * m_p0.n[n] + h2 * m_p1.n[n] + h3 * m_t0.n[n] + h4 * m_t1.n[n];
        }
    }

private:
    real_point3d m_p0;
    real_point3d m_p1;
    vector3d m_t0;
    vector3d m_t1;
};

/* ---------- prototypes */

extern void __tls_set_g_antenna_data_allocator(void * new_address);
extern void antennas_initialize(void);
extern void antennas_initialize_for_new_map(void);
extern void antennas_dispose_from_old_map(void);
extern void antennas_dispose(void);
extern long antenna_new(long antenna_definition_index, long object_index, real_matrix4x3 * unattached_matrix);
extern void antenna_delete(long antenna_index);
extern void antenna_render_transparent(void const * user_data, long context, short arg2, short arg3);
extern void antenna_get_sorting_position(long antenna_index, real_point3d * position, s_location * location, long * object_index);
extern void antennas_update(float dt);
extern void get_vertex_scale_by_distance(antenna_definition const * definition, long vertex_definition_index, float world_length, vector2d * out_scale);
extern void antenna_render_debug(long object_index, long antenna_index);

extern bool object_has_markers_by_string_id(long object_index, long marker_id);
extern short object_get_markers_by_string_id(long object_index, long marker_id, object_marker * markers, short maximum_marker_count);
extern s_location * object_get_location(long object_index, s_location * location);
extern void scenario_location_from_point(s_location * location, real_point3d const * point);
extern float angle_between_vectors3d(vector3d const * a, vector3d const * b);
extern float sine(float angle);
extern vector3d * rotate_vector_about_axis(vector3d * vector, vector3d const * axis, float sin_angle, float cos_angle);
extern float abs(float x);

/* ---------- globals */

extern bool render_debug_antennas;
extern __declspec(thread) s_data_array * antenna_data;
extern t_restricted_allocation_manager<4, NULL, NULL, &__tls_set_g_antenna_data_allocator> g_antenna_data_allocator;

/* ---------- public code */

#endif // __ANTENNA_H__

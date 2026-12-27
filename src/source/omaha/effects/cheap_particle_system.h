#pragma once
#ifndef __CHEAP_PARTICLE_SYSTEM_H__
#define __CHEAP_PARTICLE_SYSTEM_H__

/* ---------- headers */

#include <xtl.h>
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_max_cheap_particles = 8192,
    k_max_cheap_particle_emitters = 200,
    k_max_cheap_particle_emitters_from_update_thread = 200,
};

/* ---------- definitions */

struct s_quiet_nan_vector4d
{
    unsigned long i;
    unsigned long j;
    unsigned long k;
    unsigned long l;
};

struct s_game_non_bsp_zone_set;
class c_scenario_resource_registry;
struct s_data_array;

struct s_cheap_particle_emitter_from_update_thread
{
    long identifier;
    real_point3d position;
    vector3d forward;
    vector3d up;
    long definition_tag_index;

    static s_cheap_particle_emitter_from_update_thread * get(long datum_index);
};

struct s_scenario_cheap_particle_emitter_palette_entry
{
    s_tag_reference emitter;
};

struct s_scenario_cheap_particle_emitter
{
    short palette_index;
    short reserved_02;
    real_point3d position;
    euler_angles3d rotation;
};

struct s_particle_buffers
{
    D3DVertexBuffer position_buffer;
    D3DVertexBuffer velocity_buffer;
    D3DVertexBuffer state_buffer;
    long write_offset;
    bool initialized;
    bool clear_required;
    float turbulence_offset_u;
    float turbulence_offset_v;

    s_particle_buffers(void);
    void clear_if_required(void);
    bool initialize(void);
    void clear(void);
    void setup_vertex_streams(void);
    void begin_memexport(long particle_write_offset, long particle_count);
    void end_memexport(void);
    void spawn(long count);
    void update(void);
};

struct s_emitter_list
{
    struct s_emitter
    {
        real_point3d position;
        vector3d forward;
        vector3d up;
        long definition_tag_index;
        float rate_scale;
        float size_scale;
        float lighting_scale;
        long object_index;

        void spawn(s_particle_buffers * buffers, float delta_time);
        void setup_emitter_spawn_state(void);
    };

    real_point3d camera_position;
    s_emitter emitters[k_max_cheap_particle_emitters];
    long emitter_count;

    s_emitter_list(void);
    void clear_and_initialize_emitter_list(real_point3d const * camera_pos);
    void add_emitter(
        real_point3d const * position,
        vector3d const * forward,
        vector3d const * up,
        long tag_index,
        float rate_scale,
        float size_scale,
        float lighting_scale,
        long object_index);
};

struct s_cheap_particle_system
{
    enum
    {
        k_max_particles = k_max_cheap_particles,
        k_max_emitters = k_max_cheap_particle_emitters,
    };

    static void initialize_for_game(void);
    static void initialize_for_map(void);
    static void prepare_for_non_bsp_zone_set_switch(
        s_game_non_bsp_zone_set const * old_zone_set,
        s_game_non_bsp_zone_set const * new_zone_set,
        c_scenario_resource_registry * registry);
    static void initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
    static void dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);
    static void dispose_from_map(void);
    static void dispose_from_game(void);
    static void shell_initialize(void);
    static void handle_game_state_after_load(void);
    static void clear_and_initialize_active_emitter_list(real_point3d const * camera_pos);
    static void add_active_emitter(
        real_point3d const * position,
        vector3d const * forward,
        vector3d const * up,
        long cheap_emitter_definition_tag_index,
        float rate_scale,
        float size_scale,
        float lighting_scale,
        long object_index);
    static void add_scenario_emitters(void);
    static void update(float delta_time);
    static void render(float delta_time);
    static void debug_render(void);
};

/* ---------- prototypes */

extern void add_active_cheap_particle_emitter_from_update_thread(
    long definition_tag_index,
    real_point3d const * position,
    vector3d const * forward,
    vector3d const * up);
extern void clear_cheap_particle_emitters_from_update_thread(void);
extern void render_debug_cheap_particles(bool enable);

/* ---------- globals */

extern bool g_cheap_particles_spawn_enabled;
extern bool g_cheap_particles_update_enabled;
extern bool g_cheap_particles_render_enabled;
extern bool g_cheap_particles_debug_enabled;
extern float g_time_until_all_particles_die;
extern __declspec(thread) s_data_array * cheap_particle_emitter_from_update_thread_data;

/* ---------- public code */

#endif // __CHEAP_PARTICLE_SYSTEM_H__


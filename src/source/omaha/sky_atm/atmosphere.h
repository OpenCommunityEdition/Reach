#pragma once
#ifndef __ATMOSPHERE_H__
#define __ATMOSPHERE_H__

/* ---------- headers */

/* ---------- constants */

enum e_atmosphere_constants_type
{
    _atmosphere_constants_type_none = 0,
    _atmosphere_constants_type_1 = 1,
    _atmosphere_constants_type_pixel = 2,
    _atmosphere_constants_type_vertex = 3,
    k_atmosphere_constants_type_count = 4,
};

enum e_atmosphere_fog_type
{
    _atmosphere_fog_type_none = 0,
    _atmosphere_fog_type_1 = 1,
    _atmosphere_fog_type_2 = 2,
    k_atmosphere_fog_type_count = 3,
};

/* ---------- definitions */

struct s_atmosphere_parameters;
struct s_cluster_reference;
struct s_game_cluster_bit_vectors;
struct real_linear_rgb_color;
union real_point3d;
union vector3d;

class c_atmosphere_fog_interface
{
public:
    static void enable_atmosphere(e_atmosphere_constants_type type, int enable);
    static float get_cluster_weight_for_effects(s_cluster_reference cluster_reference);
    static void initialize_for_new_map(void);
    static void initialize_for_new_structure_bsp(unsigned long bsp_mask);
    static void change_pvs(s_game_cluster_bit_vectors const * old_pvs, s_game_cluster_bit_vectors const * new_pvs, bool local_pvs);
    static void compute_scattering(s_atmosphere_parameters const * parameters, real_point3d const & camera_position, real_point3d const & target_position, float distance, real_linear_rgb_color * out_transmittance, real_linear_rgb_color * out_inscatter);
    static void render_screen_atm_fog(e_atmosphere_fog_type current_fog_type);
    static e_atmosphere_fog_type submit_default_atmosphere(e_atmosphere_constants_type type);
    static void sample_atmosphere(s_cluster_reference cluster_reference, real_point3d const * eye_point, s_atmosphere_parameters * out_parameters);
    static s_atmosphere_parameters const * set_default_atmosphere(s_atmosphere_parameters const * parameters);
    static e_atmosphere_fog_type set_constants_internal(s_atmosphere_parameters const * parameters, e_atmosphere_constants_type type);
    static void set_screen_fog_LUT_constants_for_cheap_particles(s_atmosphere_parameters const * parameters);
    static void set_screen_fog_LUT_constants(s_atmosphere_parameters const * parameters);

    static bool m_use_local_pvs;
    static s_atmosphere_parameters const * const g_default_atmosphere;
    static s_atmosphere_parameters const g_disabled_atmosphere;

private:
    static void get_sun_parameters(s_cluster_reference cluster_reference, real_linear_rgb_color * out_color, vector3d * out_direction);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ATMOSPHERE_H__


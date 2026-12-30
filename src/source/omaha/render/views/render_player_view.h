#ifndef __RENDER_PLAYER_VIEW_H__
#define __RENDER_PLAYER_VIEW_H__
#pragma once

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"
#include "omaha\math\real_math.h"
#include "omaha\cseries\location.h"
#include "omaha\math\integer_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_patchy_effect_camera_parameters
{
    real_point3d position;
    vector3d forward;
    vector3d up;
    short_rectangle2d viewport_bounds;
    short_rectangle2d screen_bounds;
    real_matrix4x3 world_to_view;
    float z_near;
    float projection_matrix[4][4];
};

struct s_render_thread_globals
{
    unsigned char m_pad_00[0x02];
    bool atmospheric_fog_enabled;
    bool patchy_fog_enabled;
    unsigned char m_pad_04[0x03];
    bool planar_fog_enabled;
};

struct s_atmosphere_globals
{
    unsigned char m_pad_00[0x1C];
    float sort_distance;
    unsigned char layer;
    static s_atmosphere_globals const * get(void);
};

struct game_time_globals_definition
{
    unsigned char m_pad_00[0x0C];
    float delta_time;
};

struct s_rain_occlusion_parameter
{
    static vector3d const x_axis;
    static vector3d const y_axis;
    static vector3d const z_axis;
    union
    {
        struct
        {
    real occlusion_bias;
    real occlusion_scale;
    real occlusion_fade_start;
    real occlusion_fade_end;
    real occlusion_height;
        };
        struct
        {
            real_point3d origin;
            float depth;
            float width;
        };
    };
    long map_resolution;
    union
    {
    s_cluster_reference cluster_reference;
    unsigned short cluster_index;
    };
};

class c_rain_light_volume
{
public:
    static void frame_advance_all(float elapsed_time);
};

class c_planar_fog_render
{
public:
    static bool build_visible_fog_list(void);
    static bool render(s_patchy_effect_camera_parameters const * camera, long player_window_index);
};

union short_rectangle2d;

class c_tron_effect
{
public:
    static bool get_z_camera_active(void);
    static void process_z_camera(void);
    static void resolve_z_camera(short_rectangle2d const * bounds);
};

struct s_vision_mode_definition
{
    static s_vision_mode_definition const * get_active(void);
    unsigned char m_pad_00[0x134];
    s_tag_reference m_camera_fx;
};

/* ---------- prototypes */

/* ---------- globals */

extern s_rain_occlusion_parameter occlusion_settings;

/* ---------- public code */

#endif // __RENDER_PLAYER_VIEW_H__


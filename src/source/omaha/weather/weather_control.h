#ifndef __WEATHER_CONTROL_H__
#define __WEATHER_CONTROL_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\math\color_math.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_rain_definition;

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\weather\\weather_control.h"

struct s_rain_ripple_setting
{
    s_tag_reference rain_ripple_texture; // 0x00
    real group_period_time; // 0x10
    real texture_tile_size; // 0x14
    real reflection_intensify; // 0x18
};

struct s_weather_globals
{
    enum e_texture
    {
        _texture_drop = 0,
        _texture_ripple = 1,
        k_texture_count
    };

    s_tag_block m_textures; // 0x00
    s_tag_reference m_unknown_0C; // 0x0C
    s_tag_reference m_ripple_texture; // 0x1C

    static s_weather_globals const * get(void);
    static bool postprocess(long tag_index, bool verify);
    s_tag_reference const * get_global_texture_ref(e_texture global_texture_index) const
    {
        assert_tag_debug_untracked_jul_11_2011(63, VALID_INDEX(global_texture_index, m_textures.count));
        return static_cast<s_tag_reference const *>(tag_block_get_element_with_size(&m_textures, global_texture_index, sizeof(s_tag_reference)));
    }
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

struct s_rain_effect_parameters
{
    long screen_effect;
    long screen_effect2;
    real screen_effect_weight;
    real screen_effect_weight2;
};

struct s_rain_parameters
{
    bool normalized;
    real weight;
    real total_weight;
    long particle_system_index;
    s_rain_effect_parameters effects;
    long splash_effect_index;
    long screen_effect_enabled;
    bool occlusion_enabled;
    long sheet_shader_index;
    long ripple_texture_index;
    real occlusion_intensity;
    vector3d wind_velocity;
    real drop_size;
    real drop_speed;
    real drop_density;
    real drop_length;
    real drop_width;
    real_rgb_color drop_color;
    real sheet_speed;
    real sheet_density;
    real sheet_opacity;
    real sheet_depth;
    real sheet_fade_distance;
    real sheet_width;
    real sheet_length;
    real_rgb_color sheet_color;
    real splash_density;
    real splash_lifetime;
    real splash_size;
    real splash_speed;
    real splash_scale;
    unsigned char m_pad[0x24];
    long light_volume_shader_index;
    real light_volume_intensity;
    real light_volume_depth;
    real light_volume_fade_distance;
    real light_volume_scroll_speed;
    real light_volume_tiling;
    real light_volume_brightness;
    real light_volume_falloff;
    real light_volume_opacity;
    long ripple_count;
    long ambient_sound_index;
    real ripple_intensity;
    real ripple_size;
    real ripple_speed;
    real ripple_density;
    real ripple_lifetime;
    unsigned char m_pad2[0x4];
    real wetness_intensity;
    real wetness_speed;
    real wetness_sharpness;
    real wetness_darkness;
    real wetness_reflectivity;
    real wetness_puddle_coverage;
    real maximum_weight;
    real accumulated_weight;

    void reset(void);
    void accum(s_rain_definition const * definition, real weight);
    void normalize(void);

    struct s_particle
    {
        long active; // 0x00 (0x24)
        bool drop_enabled; // 0x04 (0x28)
        unsigned char pad_05[3]; // 0x05
        long drop_bitmap_tag_index; // 0x08 (0x2C)
        long splash_bitmap_tag_index; // 0x0C (0x30)
        float box_size; // 0x10 (0x34)
        float box_height; // 0x14
        float unknown_18; // 0x18
        float unknown_1C; // 0x1C
        float unknown_20; // 0x20
        float drop_size; // 0x24
        float drop_unknown_28; // 0x28
        float drop_aspect_ratio; // 0x2C
        float drop_stretch; // 0x30
        float drop_color_r; // 0x34
        float drop_color_g; // 0x38
        float drop_color_b; // 0x3C
        float drop_color_a; // 0x40
        float drop_fade_range; // 0x44
        float splash_intensity; // 0x48
        float splash_size; // 0x4C
        float splash_density; // 0x50
        float splash_speed; // 0x54
        float splash_fade_range; // 0x58
        float splash_color_r; // 0x5C
        float splash_color_g; // 0x60
        float splash_color_b; // 0x64
        float splash_color_a; // 0x68
        float wind_i; // 0x6C
        float wind_j; // 0x70
        float wind_k; // 0x74
        float wind_w; // 0x78
        float offset_x; // 0x7C
        float offset_y; // 0x80
        float offset_z; // 0x84
        float offset_w; // 0x88
        float camera_offset_x; // 0x8C
        float camera_offset_y; // 0x90
        float motion_x; // 0x94
        float motion_y; // 0x98
        float motion_z; // 0x9C
    };

    s_particle * get_particle(void)
    {
        return reinterpret_cast<s_particle *>(reinterpret_cast<unsigned char *>(this) + 0x24);
    }
};

struct s_rain_parameters_deterministic
{
    real weight;
    real total_weight;
    real wetness_speed;
    real wetness_sharpness;
    real maximum_weight;
    real accumulated_weight;

    void reset(void);
    void accum(s_rain_definition const * definition, real weight);
    void normalize(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WEATHER_CONTROL_H__

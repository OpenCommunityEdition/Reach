#pragma once
#ifndef __CHUD_GLOBALS_DEFINITIONS_H__
#define __CHUD_GLOBALS_DEFINITIONS_H__

/* ---------- headers */

#include "omaha/math/color_math.h"
#include "omaha/math/function_definitions.h"

/* ---------- constants */

enum e_chud_shader_type
{
    k_chud_shader_type_count = 21
};

enum e_chud_skin_color
{
    k_chud_skin_color_count = 32
};

enum e_chud_motion_sensor_blip_color
{
    k_chud_motion_sensor_blip_color_count = 9
};

/* ---------- definitions */

struct s_game_medal_definition;

struct s_chud_curvature_info
{
    long flags;
    real_point2d points[9];
    real_point2d coefficients[9];
};

struct s_chud_shader
{
    s_tag_reference vertex_shader;
    s_tag_reference pixel_shader;
};

struct s_chud_skin_info
{
    long flags;
    argb_color colors[k_chud_skin_color_count];
    c_function_definition motion_sensor_blip_color_functions[k_chud_motion_sensor_blip_color_count];
    c_function_definition motion_sensor_height_curve;
    float max_height_offset;
    float unknown_2D0;
    float unknown_2D4;
    float min_height_offset;
    union
    {
        struct
        {
            unsigned char pad2DC_to_440[0x440 - 0x2DC];
            s_tag_reference chud_text; // 0x440
            unsigned char pad450_to_46C[0x46C - 0x450];
            long medal_animation_index; // 0x46C
        };
    unsigned char pad2DC[0x584 - 0x2DC];
    };
};

struct s_chud_minimap_ping_definition
{
    float duration;
    unsigned char pad_04[0x1C - 0x04];
};

struct s_chud_globals_definition
{
    union
    {
        struct
        {
            s_tag_block skins;
            s_tag_block shaders;
        };
    unsigned char pad_00[0xFC];
    };
    float minimap_activation_duration; // 0xFC
    unsigned char pad_100[0x12C - 0x100];
    s_chud_minimap_ping_definition minimap_pings[1]; // 0x12C, indexed by e_minimap_ping_cause (count unknown)

    s_chud_shader const * get_shaders(e_chud_shader_type shader_type);
    s_tag_reference const * get_vertex_shader_ref(e_chud_shader_type shader_type);
    s_tag_reference const * get_pixel_shader_ref(e_chud_shader_type shader_type);
    s_game_medal_definition const * get_medal_definition(long medal_name);
    void get_skin_color(long skin_index, e_chud_skin_color color_index, argb_color * out_skin_color);
    argb_color const * get_skin_color_reference(long skin_index, e_chud_skin_color color_index);
    float reparameterize_motion_sensor_height_offset(long skin_index, float height_offset);
    unsigned long get_skin_motion_sensor_blip_color(long skin_index, e_chud_motion_sensor_blip_color color_index, float height_offset);
};

struct s_chud_suck_dial
{
    float dial_min;
    float dial_max;
    float dial_power;

    float eval(float t_in);
};

class c_chud_skin_info_block_vtable
{
public:
    static bool postprocess_proc(long tag_index, void * block, bool on_load);
    static bool on_new_proc(void * block);
    static void set_defaults(c_function_definition_editor * editor);
};

/* ---------- prototypes */

extern bool chud_curvature_info_postprocess(long tag_index, void * block, bool on_load);
extern bool postprocess_chud_globals_definition_block(long tag_index, void * block, bool on_load);

/* ---------- globals */

/* ---------- public code */

#endif // __CHUD_GLOBALS_DEFINITIONS_H__


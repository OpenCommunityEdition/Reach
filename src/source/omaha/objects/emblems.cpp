/* ---------- headers */

#include "omaha\objects\emblems.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\bitmaps\bitmaps.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\color_math.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\units\units.h"

/* ---------- constants */

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\emblems.cpp"

enum
{
    k_ps_emblem_color_background_argb = 55,
    k_ps_emblem_color_icon1_argb = 56,
    k_ps_emblem_color_icon2_argb = 57,
};

/* ---------- definitions */

/* ---------- prototypes */

extern vector4d * set_real_vector4d(vector4d * vector, real i, real j, real k, real w);
extern rgb_color player_emblem_get_rgb_color(long color_index);

/* ---------- globals */

/* ---------- private variables */

static s_emblem_info g_user_interface_emblem_info;

/* ---------- public code */

inline fRGBA::fRGBA(void)
{
}

bool emblem_set_render_constants_from_user_interface(s_emblem_info const * emblem_info)
{
    assert_tag_debug_untracked_jul_11_2011(34, emblem_info!=NULL);

    g_user_interface_emblem_info = *emblem_info;

    bool const emblem_alternate_foreground_channel_enabled = !emblem_info->emblem_info_flags.test(_emblem_info_flag_alternate_foreground_channel_off);
    bool const emblem_flip_foreground = emblem_info->emblem_info_flags.test(_emblem_info_flag_flip_foreground);
    bool const emblem_flip_background = emblem_info->emblem_info_flags.test(_emblem_info_flag_flip_background);

    fRGBA color_rgba;
    real_vector4d emblem_color_background;
    color_rgba = fRGBA(player_emblem_get_rgb_color(emblem_info->background_color_index), emblem_alternate_foreground_channel_enabled ? 1.0f : 0.0f);
    fRGBA_color_to_real_vector4d_color(&color_rgba, &emblem_color_background);

    real_vector4d emblem_color_icon1;
    color_rgba = fRGBA(player_emblem_get_rgb_color(emblem_info->primary_color_index), emblem_flip_foreground ? 1.0f : 0.0f);
    fRGBA_color_to_real_vector4d_color(&color_rgba, &emblem_color_icon1);

    real_vector4d emblem_color_icon2;
    color_rgba = fRGBA(player_emblem_get_rgb_color(emblem_info->secondary_color_index), emblem_flip_background ? 1.0f : 0.0f);
    fRGBA_color_to_real_vector4d_color(&color_rgba, &emblem_color_icon2);

    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_emblem_color_background_argb, 1, &emblem_color_background);
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_emblem_color_icon1_argb, 1, &emblem_color_icon1);
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_emblem_color_icon2_argb, 1, &emblem_color_icon2);

    bool success = true;
    return success;
}

void fRGBA_color_to_real_vector4d_color(fRGBA const * in_color, real_vector4d * out_color)
{
    set_real_vector4d(out_color, in_color->r, in_color->g, in_color->b, in_color->a);
}

s_emblem_info * emblem_get_render_constants_emblem_info_from_user_interface(s_emblem_info * emblem_info)
{
    assert_tag_debug_untracked_jul_11_2011(85, emblem_info!=NULL);

    *emblem_info = g_user_interface_emblem_info;

    return emblem_info;
}

/* ---------- private code */

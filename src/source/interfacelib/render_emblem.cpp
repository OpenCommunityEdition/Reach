/* ---------- headers */

#include "interfacelib\render_emblem.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\bitmaps\bitmaps.h"
#include "omaha\interface\emblem\emblem_library.h"
#include "omaha\objects\emblems.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void setup_emblem_layer(
    s_emblem_library const * emblem_library,
    s_emblem_library::s_emblem_runtime const * layer,
    long sampler_index_0,
    long sampler_index_1,
    long constant_index)
{
    render_method_submit_set_texture(sampler_index_0, emblem_library->emblem_bitmaps.index, layer->bitmap0_index);
    c_rasterizer_samplers::set_sampler_address_mode(
        sampler_index_0,
        static_cast<e_sampler_address_mode>(layer->bitmap0_address_x),
        static_cast<e_sampler_address_mode>(layer->bitmap0_address_y),
        _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(sampler_index_0, _sampler_filter_bilinear);

    render_method_submit_set_texture(sampler_index_1, emblem_library->emblem_bitmaps.index, layer->bitmap1_index);
    c_rasterizer_samplers::set_sampler_address_mode(
        sampler_index_1,
        static_cast<e_sampler_address_mode>(layer->bitmap1_address_x),
        static_cast<e_sampler_address_mode>(layer->bitmap1_address_y),
        _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(sampler_index_1, _sampler_filter_bilinear);

    c_rasterizer_shaders::set_pixel_shader_constant(constant_index, 6, layer->bitmap_transform);
}

void setup_emblem_constants(
    s_emblem_library const * emblem_library,
    long foreground_emblem_index,
    long background_emblem_index,
    fRGBA * colors,
    c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> emblem_info_flags)
{
    foreground_emblem_index = PIN(foreground_emblem_index, 0, emblem_library->runtime_front.count - 1);
    background_emblem_index = PIN(background_emblem_index, 0, emblem_library->runtime_back.count - 1);

    if (VALID_INDEX(foreground_emblem_index, emblem_library->runtime_front.count) &&
        VALID_INDEX(background_emblem_index, emblem_library->runtime_back.count))
    {
        s_emblem_library::s_emblem_front_runtime const * front_emblem = emblem_library->get_runtime_front_emblem(foreground_emblem_index);
        s_emblem_library::s_emblem_runtime const * back_emblem = emblem_library->get_runtime_back_emblem(background_emblem_index);

        long primary_layer = PIN(front_emblem->primary_layer, 0, 1);
        long secondary_layer = (primary_layer == 0);
        fRGBA * secondary_color = &colors[secondary_layer];
        if (primary_layer == 1)
        {
            fRGBA temp_color = colors[0];
            colors[0] = colors[1];
            colors[1] = temp_color;
        }
        if (emblem_info_flags.test(_emblem_info_flag_alternate_foreground_channel_off))
        {
            *secondary_color = fRGBA(0.0f, 0.0f, 0.0f, 0.0f);
        }

        c_rasterizer_shaders::set_pixel_shader_constant(32, 3, reinterpret_cast<vector4d const *>(colors));
        setup_emblem_layer(emblem_library, &front_emblem->layers[0], 0, 1, 36);
        setup_emblem_layer(emblem_library, &front_emblem->layers[1], 2, 3, 42);
        setup_emblem_layer(emblem_library, back_emblem, 4, 5, 48);
    }
}

s_emblem_library::s_emblem_front_runtime const * s_emblem_library::get_runtime_front_emblem(long index) const
{
    return static_cast<s_emblem_front_runtime const *>(tag_block_get_element_with_size(&runtime_front, index, sizeof(s_emblem_front_runtime)));
}

s_emblem_library::s_emblem_runtime const * s_emblem_library::get_runtime_back_emblem(long index) const
{
    return static_cast<s_emblem_runtime const *>(tag_block_get_element_with_size(&runtime_back, index, sizeof(s_emblem_runtime)));
}

/* ---------- private code */

/* ---------- headers */

#include "omaha\scenario\wind.h"

#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cubemaps\cubemap_sample.h"
#include "omaha\game\game_globals.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\scenario\scenario.h"

/* ---------- constants */

enum
{
    k_wind_sampler = 23,
    k_default_wind_texture = 10,
};

/* ---------- public code */

s_wind_definition const * get_wind_definition(real_point3d const * point)
{
    s_wind_definition const * wind_definition = NULL;
    scenario const * global_scenario = global_scenario_get();
    long wind_index = NONE;
    s_cluster_reference cluster_reference = scenario_cluster_reference_from_point(point);
    if (cluster_reference.bsp_index != NONE)
    {
        scenario_structure_bsp_reference const * bsp_reference = static_cast<scenario_structure_bsp_reference const *>(
            tag_block_get_element_with_size(&global_scenario->structure_bsp_references,
                cluster_reference.bsp_index, sizeof(scenario_structure_bsp_reference)));
        wind_index = bsp_reference->wind.index;
    }
    else
    {
        s_game_globals const * game_globals = scenario_get_game_globals();
        wind_index = game_globals->default_wind_settings.index;
    }

    if (wind_index != NONE)
        wind_definition = s_wind_definition::get(wind_index);
    return wind_definition;
}

s_wind_definition const * s_wind_definition::get(long wind_index)
{
    return static_cast<s_wind_definition const *>(tag_get(WIND_DEFINITION_TAG, wind_index));
}

void setup_wind_constants(s_wind_definition const * definition, s_wind_values const * values)
{
    c_rasterizer_texture_ref texture;
    if (definition && definition->wind_bitmap.index != NONE)
    {
        bitmap_group_get_bitmap_hardware_format(definition->wind_bitmap.index, 0, &texture);
    }
    else
    {
        c_rasterizer_globals const * rasterizer_globals = scenario_get_game_globals()->rasterizer_globals.index != NONE
            ? static_cast<c_rasterizer_globals const *>(tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index))
            : NULL;
        texture = rasterizer_globals->get_default_texture_rasterizer_texture_ref(k_default_wind_texture);
    }

    c_rasterizer_samplers::set_sampler_texture(k_wind_sampler, texture);
    c_rasterizer_samplers::set_sampler_address_mode(k_wind_sampler, _sampler_address_wrap);
    c_rasterizer_samplers::set_sampler_filter_mode(k_wind_sampler, _sampler_filter_bilinear);
    c_rasterizer_shaders::set_vertex_shader_constant(246, 1, &values->wind_constants[0]);
    c_rasterizer_shaders::set_vertex_shader_constant(247, 1, &values->wind_constants[1]);
}

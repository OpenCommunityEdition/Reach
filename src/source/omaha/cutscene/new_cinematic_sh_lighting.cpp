#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cutscene\\new_cinematic_sh_lighting.cpp"

#include "omaha\cutscene\new_cinematic_sh_lighting.h"

#include "omaha\cseries\cseries.h"
#include "omaha\cutscene\cinematic_lighting.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\profiler\profiler.h"

#define BLEND_LIGHT_COMPONENT(destination, source, weight) \
    ((destination) = (destination) * (1.0f - weight) + (source) * (weight))

void s_cinematic_sh_lighting_interface::apply_cinematic_lighting(long object_index, render_lighting * lighting)
{
    static long profile_index = profiler_add_new_definition("object_update_lighting_cinematic", 5, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 24);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
        profile.begin();

    s_cinematic_light_globals * globals = get_cinematic_light_globals();
    long sh_light_index = globals->sh_light_get(object_index, false);
    if (sh_light_index != NONE)
    {
        s_cinematic_light_globals::s_sh_light_state & sh_light = *globals->get_sh_light_state(sh_light_index);
        lighting->cinematic_sh_light_index = sh_light_index;
        s_lightmap_sample const & lightmap_sample = lighting->lightprobe_sample.lightmap_sample;

        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_dual_vmf.lights[0].direction.i, lightmap_sample.m_dual_vmf.lights[0].direction.i, sh_light.direct_light_scale);
        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_dual_vmf.lights[0].direction.j, lightmap_sample.m_dual_vmf.lights[0].direction.j, sh_light.direct_light_scale);
        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_dual_vmf.lights[0].direction.k, lightmap_sample.m_dual_vmf.lights[0].direction.k, sh_light.direct_light_scale);

        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_dual_vmf.lights[0].color.red, lightmap_sample.m_dual_vmf.lights[0].color.red, sh_light.direct_light_scale);
        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_dual_vmf.lights[0].color.green, lightmap_sample.m_dual_vmf.lights[0].color.green, sh_light.direct_light_scale);
        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_dual_vmf.lights[0].color.blue, lightmap_sample.m_dual_vmf.lights[0].color.blue, sh_light.direct_light_scale);

        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_dual_vmf.lights[1].color.red, lightmap_sample.m_dual_vmf.lights[1].color.red, sh_light.direct_light_scale);
        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_dual_vmf.lights[1].color.green, lightmap_sample.m_dual_vmf.lights[1].color.green, sh_light.direct_light_scale);
        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_dual_vmf.lights[1].color.blue, lightmap_sample.m_dual_vmf.lights[1].color.blue, sh_light.direct_light_scale);

        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_analytical_light.direction.i, lightmap_sample.m_directional_analytical_light.direction.i, sh_light.indirect_light_scale);
        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_analytical_light.direction.j, lightmap_sample.m_directional_analytical_light.direction.j, sh_light.indirect_light_scale);
        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_analytical_light.direction.k, lightmap_sample.m_directional_analytical_light.direction.k, sh_light.indirect_light_scale);

        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_analytical_light.color.red, lightmap_sample.m_directional_analytical_light.color.red, sh_light.indirect_light_scale);
        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_analytical_light.color.green, lightmap_sample.m_directional_analytical_light.color.green, sh_light.indirect_light_scale);
        BLEND_LIGHT_COMPONENT(sh_light.lighting.m_analytical_light.color.blue, lightmap_sample.m_directional_analytical_light.color.blue, sh_light.indirect_light_scale);

        sh_light.lighting.m_analytical_light.is_directional_light = true;
        sh_light.lighting.m_analytical_light.unique_id = 0xFFCAFE00;
        sh_light.lighting.m_dual_vmf.lights[0].analytical_mask = 1.0f;
        sh_light.lighting.m_dual_vmf.lights[1].analytical_mask = 1.0f;
    }
}

#undef BLEND_LIGHT_COMPONENT

bool s_cinematic_sh_lighting_interface::get_final_render_lighting(render_lighting const * const lighting, render_lighting const ** final_lighting)
{
    s_cinematic_light_globals * globals = get_cinematic_light_globals();
    bool result = false;
    *final_lighting = lighting;
    if (lighting && lighting->cinematic_sh_light_index >= 0 && lighting->cinematic_sh_light_index < globals->sh_light_count)
    {
        *final_lighting = &globals->get_sh_light_state(lighting->cinematic_sh_light_index)->render_state;
        result = true;
    }
    return result;
}

/* ---------- headers */

#include <string.h>

#include "omaha\render\render_information.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\objects\objects.h"
#include "omaha\rasterizer\rasterizer_performance_throttles.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\render\render_frame_memory.h"
#define __RENDER_MESH_IMPLEMENTATION__
#include "omaha\render\render_mesh.h"
#include "omaha\visibility\visibility_collection.h"
#include "omaha\visibility\visibility_collection_items.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_information.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

extern long g_decorators_rendered;
extern long g_decorators_vertices;
extern long g_decorators_decimated_vertices;
extern long g_decorators_dp_calls;
extern long g_single_pass_rendered;
extern long g_instance_setup;

c_render_information::e_attribution c_render_information::current_attributee;
c_render_information::e_modifier c_render_information::current_modifyee;
long c_render_information::indices_counters[c_render_information::k_number_of_attribution_sources][c_render_information::k_number_of_modifiers];
long c_render_information::vertices_counters[c_render_information::k_number_of_attribution_sources][c_render_information::k_number_of_modifiers];
long c_render_information::object_types[c_render_information::k_number_of_render_object_types][k_number_collection_types];
long c_render_information::total_object_count[k_number_collection_types];
long c_render_information::object_imposter_count[k_number_collection_types];
long c_render_information::shader_count[c_render_information::k_number_of_attribution_sources];
long c_render_information::cpu_dynamic_light_count[4];
long c_render_information::gpu_dynamic_light_count[4];
long c_render_information::screenspace_dynamic_light_count[4];
long c_render_information::dynamic_shadow_count;
long c_render_information::cluster_count[k_number_collection_types];
long c_render_information::instance_count[k_number_collection_types];
long c_render_information::instance_imposter_group_count[k_number_collection_types];
long c_render_information::instance_imposter_individual_count[k_number_collection_types];
long c_render_information::sky_count;
long c_render_information::lighting_raycast_count;

/* ---------- public code */

void c_render_information::clear_frame(void)
{
    set_attribution(_attribution_object, _modifier_albedo);

    for (long attribution_index = 0; attribution_index < k_number_of_attribution_sources; attribution_index++)
    {
        for (long modifier_index = 0; modifier_index < k_number_of_modifiers; modifier_index++)
        {
            indices_counters[attribution_index][modifier_index] = 0;
            vertices_counters[attribution_index][modifier_index] = 0;
        }
    }

    for (long object_type_index = 0; object_type_index < k_number_of_render_object_types; object_type_index++)
    {
        for (long visibility_type = 0; visibility_type < k_number_collection_types; visibility_type++)
        {
            object_types[object_type_index][visibility_type] = 0;
        }
    }

    for (long collection_type_index = 0; collection_type_index < k_number_collection_types; collection_type_index++)
    {
        total_object_count[collection_type_index] = 0;
        object_imposter_count[collection_type_index] = 0;
        cluster_count[collection_type_index] = 0;
        instance_count[collection_type_index] = 0;
        instance_imposter_group_count[collection_type_index] = 0;
        instance_imposter_individual_count[collection_type_index] = 0;
    }

    for (long shader_attribution_index = 0; shader_attribution_index < k_number_of_attribution_sources; shader_attribution_index++)
    {
        shader_count[shader_attribution_index] = 0;
    }

    sky_count = 0;
    dynamic_shadow_count = 0;
    lighting_raycast_count = 0;

    memset(cpu_dynamic_light_count, 0, sizeof(cpu_dynamic_light_count));
    memset(gpu_dynamic_light_count, 0, sizeof(gpu_dynamic_light_count));
    memset(screenspace_dynamic_light_count, 0, sizeof(screenspace_dynamic_light_count));
}

void c_render_information::set_attribution(c_render_information::e_attribution attributee, c_render_information::e_modifier modifyee)
{
    current_attributee = attributee;
    current_modifyee = modifyee;
}

void c_render_information::add_index_count(long count)
{
#line 100
    assert_tag_debug_untracked_jul_11_2011(100, count>=0);
    indices_counters[current_attributee][current_modifyee] += count;
}

void c_render_information::add_vertex_count(long count)
{
#line 107
    assert_tag_debug_untracked_jul_11_2011(107, count>=0);
    vertices_counters[current_attributee][current_modifyee] += count;
}

void c_render_information::add_shader_count(long count)
{
#line 114
    assert_tag_debug_untracked_jul_11_2011(114, count>=0);
    if (current_modifyee != _modifier_dynamic_shadow)
    {
        shader_count[current_attributee] += count;
    }
}

void c_render_information::add_shadow_count(long count)
{
#line 125
    assert_tag_debug_untracked_jul_11_2011(125, count>=0);
    dynamic_shadow_count += count;
}

void c_render_information::add_raycast_count(long count)
{
#line 132
    assert_tag_debug_untracked_jul_11_2011(132, count>=0);
    lighting_raycast_count += count;
}

c_render_information::e_modifier c_render_information::pass_to_modifier(e_pass pass)
{
    c_render_information::e_modifier out_modifier;
    switch (pass)
    {
        case _pass_default:
        case _pass_albedo:
        case _pass_7:
            out_modifier = _modifier_albedo;
            break;
        case _pass_static_lighting:
        case _pass_water_tessellation:
        case _pass_water_shading:
            out_modifier = _modifier_static_lighting;
            break;
        case _pass_dynamic_lighting:
            out_modifier = _modifier_dynamic_light;
            break;
        case _pass_shadow_generate:
        case _pass_shadow_apply:
        case _pass_shadow_generate_11:
            out_modifier = _modifier_dynamic_shadow;
            break;
        case _pass_active_camo:
            out_modifier = _modifier_transparent;
            break;
        case _pass_single_pass_lighting:
            out_modifier = _modifier_single_pass;
            break;
        default:
            out_modifier = _modifier_albedo;
            generate_event(_event_critical, "these types of passes should never get called");
            break;
    }

    return out_modifier;
}

void c_render_information::add_visibility_counters(e_collection_type collection_type)
{
    s_visible_instance_imposter_group * group;
    long iterator;
    {
        s_visible_instance_imposter * imposter;

        for (s_visible_object_render_visibility * object = c_visible_items::get_global_items().objects.list_iterator_new(&iterator);
            object != NULL;
            object = c_visible_items::get_global_items().objects.list_iterator_next(&iterator))
        {
            if (object->info.model_index != NONE && object->info.object_alpha > 0)
            {
                long object_index = object->object_index;
                long type = PIN(static_cast<long>(object_get_type(object_index)), _render_object_type_biped, _render_object_type_other);
#line 201
                assert_tag_debug_untracked_jul_11_2011(201, VALID_INDEX((long)collection_type, NUMBEROF(object_types[type])));
#line 202
                assert_tag_debug_untracked_jul_11_2011(202, VALID_INDEX((long)collection_type, NUMBEROF(total_object_count)));
                object_types[type][collection_type]++;
                total_object_count[collection_type]++;
            }

            if (object->info.imposter_index != NONE && object->info.imposter_alpha > 0)
            {
                object_imposter_count[collection_type]++;
            }
        }

        for (s_visible_instances * instance = c_visible_items::get_global_items().instances.list_iterator_new(&iterator);
            instance != NULL;
            instance = c_visible_items::get_global_items().instances.list_iterator_next(&iterator))
        {
            if (instance->visible_flag > 0)
            {
                instance_count[collection_type]++;
            }
        }

        for (group = c_visible_items::get_global_items().imposter_groups.list_iterator_new(&iterator);
            group != NULL;
            group = c_visible_items::get_global_items().imposter_groups.list_iterator_next(&iterator))
        {
            instance_imposter_group_count[collection_type]++;
        }

        for (imposter = c_visible_items::get_global_items().imposters.list_iterator_new(&iterator);
            imposter != NULL;
            imposter = c_visible_items::get_global_items().imposters.list_iterator_next(&iterator))
        {
            instance_imposter_individual_count[collection_type]++;
        }
    }

    cluster_count[collection_type] += c_visible_items::get_global_items().clusters.get_count();

    if (collection_type == _visibility_collection_type_camera)
    {
        sky_count += c_visible_items::get_global_items().skies.get_count();
    }
}

e_object_type object_get_type(long object_index)
{
    return static_cast<e_object_type>((static_cast<object_header_datum const *>(DATA_ARRAY_GET_DATA(object_header_data)) + DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index))->type);
}

void profile_environment_artist_display(char * buffer, long buffer_size)
{
    s_profile_environment_artist_data data;
    profile_environment_artist_fetch(&data);

    csnzappendf(buffer, static_cast<size_t>(buffer_size), "GPU           %4d|n|n", static_cast<long>(data.gpu_ms));

    {
        long total_bwv = 0;
        for (long object_count_index = 0; object_count_index <= c_render_information::_render_object_type_weapon; object_count_index++)
        {
            total_bwv += data.object_types[object_count_index];
        }

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "BWV Objects:    %2d/%2d/%2d   %3.0f%%|n",
            data.object_types[c_render_information::_render_object_type_biped],
            data.object_types[c_render_information::_render_object_type_weapon],
            data.object_types[c_render_information::_render_object_type_vehicle],
            static_cast<float>(total_bwv) * 100.0f / static_cast<float>(data.bwv_objects_max));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "Other Objects: %4d/%-4d   %3.0f%%|n",
            data.object_types[c_render_information::_render_object_type_other],
            data.other_objects_max,
            static_cast<float>(data.object_types[c_render_information::_render_object_type_other]) * 100.0f / static_cast<float>(data.other_objects_max));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "       verts: %4d/%-4dK   %3.0f%%|n",
            data.object_vertices_k,
            data.object_vertices_max_k,
            static_cast<float>(data.object_vertices_k) * 100.0f / static_cast<float>(data.object_vertices_max_k));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "        inds: %4d/%-4dK   %3.0f%%|n",
            data.object_indices_k,
            data.object_indices_max_k,
            static_cast<float>(data.object_indices_k) * 100.0f / static_cast<float>(data.object_indices_max_k));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "     shaders: %4d/%-4d    %3.0f%%|n",
            data.object_shader_count,
            data.object_shader_max,
            static_cast<float>(data.object_shader_count) * 100.0f / static_cast<float>(data.object_shader_max));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "   Imposters: %4d/%-4d    %3.0f%%|n",
            data.object_imposter_count,
            data.object_imposter_max,
            static_cast<float>(data.object_imposter_count) * 100.0f / static_cast<float>(data.object_imposter_max));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "       verts: %4d/%-4dK   %3.0f%%|n",
            data.object_imposter_vertices_k,
            data.object_imposter_vertices_max_k,
            static_cast<float>(data.object_imposter_vertices_k) * 100.0f / static_cast<float>(data.object_imposter_vertices_max_k));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "        inds: %4d/%-4dK   %3.0f%%|n",
            data.object_imposter_indices_k,
            data.object_imposter_indices_max_k,
            static_cast<float>(data.object_imposter_indices_k) * 100.0f / static_cast<float>(data.object_imposter_indices_max_k));
    }

    {
        csnzappendf(buffer, static_cast<size_t>(buffer_size), "Skinning:     %4d/%-4dK   %3.0f%%|n",
            data.skinning_current_k,
            data.skinning_max_k,
            100.0f * static_cast<float>(data.skinning_current_k) / static_cast<float>(data.skinning_max_k));
        csnzappendf(buffer, static_cast<size_t>(buffer_size), "        Peak:      %-4dK|n", data.skinning_peak_k);
    }

    {
        csnzappendf(buffer, static_cast<size_t>(buffer_size), "Lighting raycasts:%4d|n|n", data.lighting_raycast_count);

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "CPU Lights: %d,%d,%d,%d/%-4d   %3.0f%%   (per window)|n",
            data.cpu_dynamic_light_count[0],
            data.cpu_dynamic_light_count[1],
            data.cpu_dynamic_light_count[2],
            data.cpu_dynamic_light_count[3],
            data.cpu_dynamic_light_max_count,
            static_cast<float>(data.cpu_dynamic_light_count[0]) * 100.0f / static_cast<float>(MAX(data.cpu_dynamic_light_max_count, 1)));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "GPU Lights: %d,%d,%d,%d/%-4d   %3.0f%%   (per window)|n",
            data.gpu_dynamic_light_count[0],
            data.gpu_dynamic_light_count[1],
            data.gpu_dynamic_light_count[2],
            data.gpu_dynamic_light_count[3],
            data.gpu_dynamic_light_max_count,
            static_cast<float>(data.gpu_dynamic_light_count[0]) * 100.0f / static_cast<float>(MAX(data.gpu_dynamic_light_max_count, 1)));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "SS Lights: %d,%d,%d,%d/%-4d    %3.0f%%   (per window)|n",
            data.screenspace_dynamic_light_count[0],
            data.screenspace_dynamic_light_count[1],
            data.screenspace_dynamic_light_count[2],
            data.screenspace_dynamic_light_count[3],
            data.screenspace_dynamic_light_max_count,
            static_cast<float>(data.screenspace_dynamic_light_count[0]) * 100.0f / static_cast<float>(MAX(data.screenspace_dynamic_light_max_count, 1)));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "Shadows:      %4d/%-4d    %3.0f%%|n",
            data.dynamic_shadow_count,
            data.shadow_generate_count,
            static_cast<float>(data.dynamic_shadow_count) * 100.0f / static_cast<float>(MAX(data.shadow_generate_count, 1)));
    }

    {
        csnzappendf(buffer, static_cast<size_t>(buffer_size), "|nInstances:    %4d/%-4d    %3.0f%%|n",
            data.instance_count,
            data.instance_max,
            static_cast<float>(data.instance_count) * 100.0f / static_cast<float>(data.instance_max));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "       verts: %4d/%-4dK   %3.0f%%|n",
            data.instance_vertices_k,
            data.instance_vertices_max_k,
            static_cast<float>(data.instance_vertices_k) * 100.0f / static_cast<float>(data.instance_vertices_max_k));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "        inds: %4d/%-4dK   %3.0f%%|n",
            data.instance_indices_k,
            data.instance_indices_max_k,
            static_cast<float>(data.instance_indices_k) * 100.0f / static_cast<float>(data.instance_indices_max_k));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "   Imposters: %4d/%-4d    %3.0f%%|n",
            data.instance_imposter_individual_count,
            data.instance_imposter_individual_max,
            static_cast<float>(data.instance_imposter_individual_count) * 100.0f / static_cast<float>(data.instance_imposter_individual_max));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "      Groups: %4d/%-4d    %3.0f%%|n",
            data.instance_imposter_group_count,
            data.instance_imposter_group_max,
            static_cast<float>(data.instance_imposter_group_count) * 100.0f / static_cast<float>(data.instance_imposter_group_max));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "       verts: %4d/%-4dK   %3.0f%%|n",
            data.instance_imposter_vertices_k,
            data.instance_imposter_vertices_max_k,
            static_cast<float>(data.instance_imposter_vertices_k) * 100.0f / static_cast<float>(data.instance_imposter_vertices_max_k));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "        inds: %4d/%-4dK   %3.0f%%|n",
            data.instance_imposter_indices_k,
            data.instance_imposter_indices_max_k,
            static_cast<float>(data.instance_imposter_indices_k) * 100.0f / static_cast<float>(data.instance_imposter_indices_max_k));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), " single-pass: %4d|n", data.single_pass_rendered);
        csnzappendf(buffer, static_cast<size_t>(buffer_size), "   d3d setup: %4d|n", data.instance_setup);
    }

    {
        csnzappendf(buffer, static_cast<size_t>(buffer_size), "|nClusters:     %4d/%-4d    %3.0f%%|n",
            data.cluster_count,
            data.cluster_max,
            static_cast<float>(data.cluster_count) * 100.0f / static_cast<float>(data.cluster_max));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "       verts: %4d/%-4dK   %3.0f%%|n",
            data.cluster_vertices_k,
            data.cluster_vertices_max_k,
            static_cast<float>(data.cluster_vertices_k) * 100.0f / static_cast<float>(data.cluster_vertices_max_k));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "        inds: %4d/%-4dK   %3.0f%%|n",
            data.cluster_indices_k,
            data.cluster_indices_max_k,
            static_cast<float>(data.cluster_indices_k) * 100.0f / static_cast<float>(data.cluster_indices_max_k));

        csnzappendf(buffer, static_cast<size_t>(buffer_size), "|nEnv shaders:  %4d/%-4d    %3.0f%%|n",
            data.env_shader_count,
            data.env_shader_max,
            static_cast<float>(data.env_shader_count) * 100.0f / static_cast<float>(data.env_shader_max));
    }

    {
        csnzappendf(buffer, static_cast<size_t>(buffer_size), "|nDecorators:   %4d|n", data.decorators_rendered);
        csnzappendf(buffer, static_cast<size_t>(buffer_size), "       verts: %4d(%3.1f%%LOD)/%-4dK(%2dcpu calls)   %3.0f%%|n",
            data.decorators_vertices_k,
            static_cast<float>(data.decorators_vertices_k) * 100.0f / static_cast<float>(data.decorators_decimated_vertices_k > 0 ? data.decorators_decimated_vertices_k : 1),
            data.decorators_vertices_max_k,
            data.decorators_dp_calls,
            static_cast<float>(data.decorators_vertices_k) * 100.0f / static_cast<float>(data.decorators_vertices_max_k));
    }
}

void profile_environment_artist_fetch(s_profile_environment_artist_data * data)
{
    memset(data, 0, sizeof(*data));

    rasterizer_profile_set_mode(_rasterizer_profile_mode_overview);

    data->gpu_ms = rasterizer_profile_get_element_elapsed_milliseconds(_rasterizer_profile_element_total);

    {
        data->other_objects_max = 110;
        data->object_indices_max_k = 1125;
        data->object_vertices_max_k = 750;
        data->bwv_objects_max = 60;
        data->object_shader_max = 1000;
        data->object_imposter_max = 150;
        data->object_imposter_indices_max_k = 300;
        data->object_imposter_vertices_max_k = 150;

        for (long object_type_index = 0; object_type_index < c_render_information::k_number_of_render_object_types; object_type_index++)
        {
            data->object_types[object_type_index] = c_render_information::object_types[object_type_index][_visibility_collection_type_camera];
        }

        for (long collection_type_index = 0; collection_type_index < k_number_collection_types; collection_type_index++)
        {
            data->object_imposter_count += c_render_information::object_imposter_count[collection_type_index];
        }

        long object_indices_k = 0;
        long object_vertices_k = 0;
        long imposter_indices_k = 0;
        long imposter_vertices_k = 0;
        for (long object_modifier_index = 0; object_modifier_index < c_render_information::k_number_of_modifiers; object_modifier_index++)
        {
            object_indices_k += c_render_information::indices_counters[c_render_information::_attribution_object][object_modifier_index];
            object_vertices_k += c_render_information::vertices_counters[c_render_information::_attribution_object][object_modifier_index];
            imposter_indices_k += c_render_information::indices_counters[c_render_information::_attribution_object_imposter][object_modifier_index];
            imposter_vertices_k += c_render_information::vertices_counters[c_render_information::_attribution_object_imposter][object_modifier_index];
        }
        object_indices_k /= 1024;
        object_vertices_k /= 1024;
        imposter_indices_k /= 1024;
        imposter_vertices_k /= 1024;

        data->object_indices_k = object_indices_k;
        data->object_vertices_k = object_vertices_k;
        data->object_shader_count = c_render_information::shader_count[c_render_information::_attribution_object];
        data->object_imposter_indices_k = imposter_indices_k;
        data->object_imposter_vertices_k = imposter_vertices_k;
        data->lighting_raycast_count = c_render_information::lighting_raycast_count;
    }

    {
        long current_bytes;
        long max_bytes;
        long peak_bytes;
        c_render_frame_memory::memory_info(&current_bytes, &max_bytes, &peak_bytes);

        data->skinning_current_k = current_bytes / 1024;
        data->skinning_max_k = max_bytes / 1024;
        data->skinning_peak_k = peak_bytes / 1024;
    }

    {
        s_performance_throttles const * throttles = c_performance_throttles::get_current_performance_throttles();

        memcpy(data->cpu_dynamic_light_count, c_render_information::cpu_dynamic_light_count, sizeof(data->cpu_dynamic_light_count));
        data->cpu_dynamic_light_max_count = throttles->cpu_dynamic_light_max_count;
        memcpy(data->gpu_dynamic_light_count, c_render_information::gpu_dynamic_light_count, sizeof(data->gpu_dynamic_light_count));
        data->gpu_dynamic_light_max_count = throttles->gpu_dynamic_light_max_count;
        memcpy(data->screenspace_dynamic_light_count, c_render_information::screenspace_dynamic_light_count, sizeof(data->screenspace_dynamic_light_count));
        data->screenspace_dynamic_light_max_count = throttles->gpu_dynamic_light_cluster_max_count;
        data->dynamic_shadow_count = c_render_information::dynamic_shadow_count;
        data->shadow_generate_count = throttles->shadow_generate_count;
    }

    {
        data->instance_indices_max_k = 2080;
        data->instance_vertices_max_k = 650;
        data->instance_max = 450;
        data->instance_imposter_indices_max_k = 800;
        data->instance_imposter_vertices_max_k = 200;
        data->instance_imposter_group_max = 200;
        data->instance_imposter_individual_max = 500;

        long instance_indices_k = 0;
        long instance_vertices_k = 0;
        long instance_imposter_indices_k = 0;
        long instance_imposter_vertices_k = 0;
        for (long instance_modifier_index = 0; instance_modifier_index < c_render_information::k_number_of_modifiers; instance_modifier_index++)
        {
            instance_indices_k += c_render_information::indices_counters[c_render_information::_attribution_instance][instance_modifier_index];
            instance_vertices_k += c_render_information::vertices_counters[c_render_information::_attribution_instance][instance_modifier_index];
            instance_imposter_indices_k += c_render_information::indices_counters[c_render_information::_attribution_instance_imposter][instance_modifier_index];
            instance_imposter_vertices_k += c_render_information::vertices_counters[c_render_information::_attribution_instance_imposter][instance_modifier_index];
        }
        instance_indices_k /= 1024;
        instance_vertices_k /= 1024;
        instance_imposter_indices_k /= 1024;
        instance_imposter_vertices_k /= 1024;

        data->instance_count = c_render_information::instance_count[_visibility_collection_type_camera];
        data->instance_imposter_group_count = c_render_information::instance_imposter_group_count[_visibility_collection_type_camera];
        data->instance_imposter_individual_count = c_render_information::instance_imposter_individual_count[_visibility_collection_type_camera];
        data->instance_indices_k = instance_indices_k;
        data->instance_vertices_k = instance_vertices_k;
        data->instance_imposter_indices_k = instance_imposter_indices_k;
        data->instance_imposter_vertices_k = instance_imposter_vertices_k;
    }

    {
        data->cluster_indices_max_k = 500;
        data->cluster_vertices_max_k = 150;
        data->cluster_max = 30;

        long cluster_indices_k = 0;
        long cluster_vertices_k = 0;
        for (long cluster_modifier_index = 0; cluster_modifier_index < c_render_information::k_number_of_modifiers; cluster_modifier_index++)
        {
            cluster_indices_k += c_render_information::indices_counters[c_render_information::_attribution_structure][cluster_modifier_index];
            cluster_vertices_k += c_render_information::vertices_counters[c_render_information::_attribution_structure][cluster_modifier_index];
        }
        cluster_indices_k /= 1024;
        cluster_vertices_k /= 1024;

        data->cluster_count = c_render_information::cluster_count[_visibility_collection_type_camera];
        data->cluster_indices_k = cluster_indices_k;
        data->cluster_vertices_k = cluster_vertices_k;
        data->env_shader_max = 1500;
        data->env_shader_count = c_render_information::shader_count[c_render_information::_attribution_structure] + c_render_information::shader_count[c_render_information::_attribution_instance];
    }

    {
        data->decorators_rendered = g_decorators_rendered;
        data->decorators_vertices_k = g_decorators_decimated_vertices / 1024;
        data->decorators_decimated_vertices_k = g_decorators_vertices / 1024;
        data->decorators_dp_calls = g_decorators_dp_calls;
        data->decorators_vertices_max_k = 300;
        data->single_pass_rendered = g_single_pass_rendered;
        data->instance_setup = g_instance_setup;
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- headers */

#include <math.h>
#include <string.h>

#include "omaha\cache\cache_file_builder_reports.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\bitmaps\bitmaps.h"
#include "omaha\game\game_globals.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\collision_bsp_references.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\rasterizer\rasterizer_vertex_definitions.h"
#include "omaha\render_methods\render_method_definitions.h"
#include "omaha\render_methods\render_method_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_builder_reports.cpp"

/* ---------- constants */

#ifndef FLAG
#define FLAG(bit) (1UL << (bit))
#endif
#ifndef NUMBEROF
#define NUMBEROF(arr) (sizeof(arr) / sizeof((arr)[0]))
#endif
#ifndef VALID_INDEX
#define VALID_INDEX(index, count) ((index) >= 0 && (index) < (count))
#endif
#ifndef VALID_COUNT
#define VALID_COUNT(count, max_count) ((count) >= 0 && (count) <= (max_count))
#endif
#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif
#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef PIN
#define PIN(v, lo, hi) MIN(MAX(v, lo), hi)
#endif
#ifndef BIT_VECTOR_OR_FLAG
#define BIT_VECTOR_OR_FLAG(v, bit) (((v)[(bit) >> 5]) |= (1UL << ((bit) & 31)))
#endif
#ifndef BIT_VECTOR_AND_NOT_FLAG
#define BIT_VECTOR_AND_NOT_FLAG(v, bit) (((v)[(bit) >> 5]) &= ~(1UL << ((bit) & 31)))
#endif
#ifndef BIT_VECTOR_SET_FLAG
#define BIT_VECTOR_SET_FLAG(v, bit, value) ((value) ? BIT_VECTOR_OR_FLAG(v, bit) : BIT_VECTOR_AND_NOT_FLAG(v, bit))
#endif
#ifndef BIT_VECTOR_TEST_FLAG
#define BIT_VECTOR_TEST_FLAG(v, bit) ((((v)[(bit) >> 5]) & (1UL << ((bit) & 31))) != 0)
#endif
#ifndef TAG_GET
#define TAG_GET(tag, type, index) static_cast<type *>(tag_get(tag, index))
#endif
#ifndef TAG_GET_SAFE
#define TAG_GET_SAFE(tag, type, index) ((index) != NONE ? TAG_GET(tag, type, index) : NULL)
#endif
#ifndef TAG_BLOCK_GET_ELEMENT
#define TAG_BLOCK_GET_ELEMENT(block, index, type) static_cast<type *>(tag_block_get_element_with_size(block, index, sizeof(type)))
#endif

/* ---------- prototypes */

long get_mesh_texture_usage(s_render_geometry const * geometry, long mesh_index, s_tag_block const * materials, long * bitmap_count, s_static_array<long, 2048> * bitmap_group_indices, s_static_array<long, 2048> * bitmap_indices);
void get_mesh_subpart_vertex_usage(s_render_geometry const * geometry, long mesh_index, long subpart_index, long * vertex_count, long * index_count);
void get_mesh_vertex_usage(s_render_geometry const * geometry, long mesh_index, long * vertex_count, long * index_count, long * vertex_stride);
void calculate_bsp_resource_usage(long bsp_block_index, bool calculate_bsp, bool calculate_instances, s_structure_geometry_resources * bsp_resources, s_structure_geometry_resources * instance_resources, long * instance_unique_count, long * instance_total_count, long * bitmap_count, s_static_array<long, 2048> * bitmap_group_indices, s_static_array<long, 2048> * bitmap_indices, bool print_bitmap_usage);
void get_mesh_collision_usage(c_collision_bsp_reference collision_reference, long * out_collision_size_k, long * out_surface_count, long * out_mopp_size_k);

/* ---------- private variables */

static bool x_once = true;
static char x_query_name[256];

/* ---------- public code */

void clear_substring(char const * substring, char * string)
{
    while ((string = strstr(string, substring)) != NULL)
    {
        string[1] = ' ';
        string[0] = ' ';
    }
}

void print_bitmap_usage_information(long bitmap_count, s_static_array<long, 2048> * bitmap_group_indices, s_static_array<long, 2048> * bitmap_indices, bool to_event)
{
    (void)to_event;

    c_rasterizer_draw_string draw_string;
    long const k_terminal_tab_stop_count = 5;
    short const terminal_tab_stops[k_terminal_tab_stop_count] = { 160, 320, 470, 620, 770 };
    draw_string.set_tab_stops(terminal_tab_stops, static_cast<short>(k_terminal_tab_stop_count));
    for (long local_bitmap_index = 0; local_bitmap_index < bitmap_count; local_bitmap_index++)
    {
        long bitmap_group_index = (*bitmap_group_indices)[local_bitmap_index];
        long bitmap_index = (*bitmap_indices)[local_bitmap_index];
        bitmap_group const * group = static_cast<bitmap_group const *>(tag_get(BITMAP_GROUP_TAG, bitmap_group_index));
        bitmap_data const * bitmap = TAG_BLOCK_GET_ELEMENT(&group->bitmaps,
            PIN(bitmap_index, 0, group->bitmaps.count - 1),
            bitmap_data const);
        long bitmap_format;
        float size = static_cast<float>(c_rasterizer::get_bitmap_size(bitmap_group_index, bitmap_index, &bitmap_format));
        char format_name[32];
        bitmap_format_get_string(bitmap_format, format_name, NUMBEROF(format_name));
        float bytes_per_pixel = size / static_cast<float>(bitmap->width * bitmap->height);
        char output_string[256];
        csnzprintf(output_string, NUMBEROF(output_string), "%s |t|t%dx%d |t%s |t%.1fk |t%.1f Bpp",
            tag_name_strip_path(tag_get_name((*bitmap_group_indices)[local_bitmap_index])),
            bitmap->width,
            bitmap->height,
            format_name,
            size / 1024.0f,
            bytes_per_pixel);
        output_message(output_string);
        clear_substring("|t", output_string);
        generate_event(_event_warning, "%s", output_string);
    }
}

void calculate_model_resource_usage(long object_index, long model_index, long render_model_index, long * bitmap_count, s_static_array<long, 2048> * bitmap_group_indices, s_static_array<long, 2048> * bitmap_indices, long * rendered_vertices, long * total_vertices, long * rendered_bitmap_k, long * total_bitmap_k)
{
    s_static_array<long, 2048> local_bitmap_group_indices;
    s_static_array<long, 2048> local_bitmap_indices;
    s_static_array<long, 255> checked_mesh_indices_bitvector;
    long local_bitmap_count;
    char * last_rendered_permutation_indices;
    char local_permutations[16];

    render_model_definition const * render_model = TAG_GET(RENDER_MODEL_DEFINITION_TAG, render_model_definition, render_model_index);
    long instance_mesh_index = NONE;
    unsigned long * rendered_instance_bitfield = NULL;
    assert_tag_debug_untracked_jul_11_2011(979, VALID_COUNT(render_model->regions.count, NUMBEROF(local_permutations)));
    if (bitmap_count == NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(983, bitmap_group_indices==NULL);
        assert_tag_debug_untracked_jul_11_2011(984, bitmap_indices==NULL);
        bitmap_count = &local_bitmap_count;
        bitmap_group_indices = &local_bitmap_group_indices;
        bitmap_indices = &local_bitmap_indices;
        *bitmap_count = 0;
    }
    checked_mesh_indices_bitvector.set_all(0);
    if (object_index != NONE)
    {
        long region_count;
        object_get_region_information(object_index, &region_count, &last_rendered_permutation_indices, NULL);
        if (render_model->instance_starting_mesh_index != NONE && render_model->instance_placements.count > 0 && object_get_render_model_instance_bitfield_visible(object_index, &rendered_instance_bitfield))
        {
            instance_mesh_index = render_model->instance_starting_mesh_index;
        }
    }
    else
    {
        if (model_index != NONE)
        {
            s_model_definition const * model = TAG_GET(MODEL_DEFINITION_TAG, s_model_definition, model_index);
            long found_permutation_count = 0;
            if (model->variants.count > 0)
            {
                s_model_variant const * variant = TAG_BLOCK_GET_ELEMENT(&model->variants, 0, s_model_variant const);
                for (long model_region_index = 0; model_region_index < variant->regions.count; model_region_index++)
                {
                    s_model_variant_region const * region = TAG_BLOCK_GET_ELEMENT(&variant->regions, model_region_index, s_model_variant_region const);
                    if (region->permutations.count > 0)
                    {
                        s_model_variant_permutation const * permutation = TAG_BLOCK_GET_ELEMENT(&region->permutations, 0, s_model_variant_permutation const);
                        if (permutation->probability > 0.0f)
                        {
                            bool found = false;
                            for (long region_index = 0; region_index < render_model->regions.count; region_index++)
                            {
                                render_model_region const * rmodel_region = TAG_BLOCK_GET_ELEMENT(&render_model->regions, region_index, render_model_region const);
                                if (rmodel_region->name == region->name)
                                {
                                    render_model_permutation const * rmodel_permutation = TAG_BLOCK_GET_ELEMENT(&rmodel_region->permutations, 0, render_model_permutation const);
                                    assert_tag_debug_untracked_jul_11_2011(1034, VALID_INDEX(found_permutation_count, NUMBEROF(local_permutations)));
                                    local_permutations[found_permutation_count] = static_cast<char>(rmodel_permutation->mesh_index);
                                    found_permutation_count++;
                                    found = true;
                                    break;
                                }
                            }
                            if (!found)
                            {
                                assert_tag_debug_untracked_jul_11_2011(1043, VALID_INDEX(found_permutation_count, NUMBEROF(local_permutations)));
                                local_permutations[found_permutation_count] = NONE;
                                found_permutation_count++;
                            }
                        }
                    }
                }
            }
            for (long permutation_index = found_permutation_count; permutation_index < render_model->regions.count; permutation_index++)
            {
                local_permutations[permutation_index] = NONE;
            }
            last_rendered_permutation_indices = local_permutations;
        }
        else
        {
            memset(local_permutations, NONE, sizeof(local_permutations));
            last_rendered_permutation_indices = local_permutations;
        }
    }

    for (long region_index = 0; region_index < render_model->regions.count; region_index++)
    {
        char permutation_index = last_rendered_permutation_indices[region_index];
        if (permutation_index != NONE)
        {
            render_model_region const * region = TAG_BLOCK_GET_ELEMENT(&render_model->regions, region_index, render_model_region const);
            if (VALID_INDEX(permutation_index, region->permutations.count))
            {
                render_model_permutation const * permutation = TAG_BLOCK_GET_ELEMENT(&region->permutations, permutation_index, render_model_permutation const);
                if (permutation->mesh_index != NONE)
                {
                    long texture_k;
                    long mesh_vertices;
                    long mesh_indices;
                    long vertex_stride;
                    get_mesh_vertex_usage(&render_model->render_geometry, permutation->mesh_index, &mesh_vertices, &mesh_indices, &vertex_stride);
                    *rendered_vertices += mesh_vertices;
                    *total_vertices += mesh_vertices;
                    texture_k = get_mesh_texture_usage(&render_model->render_geometry, permutation->mesh_index, &render_model->materials, bitmap_count, bitmap_group_indices, bitmap_indices);
                    *rendered_bitmap_k += texture_k;
                    *total_bitmap_k += texture_k;
                    BIT_VECTOR_SET_FLAG(checked_mesh_indices_bitvector.get_elements(), permutation->mesh_index, true);
                }
            }
        }
    }

    if (instance_mesh_index != NONE)
    {
        s_mesh const * instance_mesh = TAG_BLOCK_GET_ELEMENT(&render_model->render_geometry.meshes, instance_mesh_index, s_mesh const);
        long instance_count = instance_mesh->subparts.count < render_model->instance_placements.count
            ? instance_mesh->subparts.count
            : render_model->instance_placements.count;
        for (long instance_index = 0; instance_index < instance_count; instance_index++)
        {
            if (TEST_BIT(rendered_instance_bitfield[instance_index >> 5], instance_index & 0x1F))
            {
                long texture_k;
                long mesh_vertices;
                long mesh_indices;
                get_mesh_subpart_vertex_usage(&render_model->render_geometry, instance_mesh_index, instance_index, &mesh_vertices, &mesh_indices);
                *rendered_vertices += mesh_vertices;
                texture_k = get_mesh_texture_usage(&render_model->render_geometry, instance_mesh_index, &render_model->materials, bitmap_count, bitmap_group_indices, bitmap_indices);
                *rendered_bitmap_k += texture_k;
                *total_bitmap_k += texture_k;
            }
        }
    }

    for (long mesh_index = 0; mesh_index < render_model->render_geometry.meshes.count; mesh_index++)
    {
        if (!BIT_VECTOR_TEST_FLAG(checked_mesh_indices_bitvector.get_elements(), mesh_index))
        {
            long mesh_vertices;
            long mesh_indices;
            long vertex_stride;
            get_mesh_vertex_usage(&render_model->render_geometry, mesh_index, &mesh_vertices, &mesh_indices, &vertex_stride);
            *total_vertices += mesh_vertices;
            *total_bitmap_k += get_mesh_texture_usage(&render_model->render_geometry, mesh_index, &render_model->materials, bitmap_count, bitmap_group_indices, bitmap_indices);
        }
    }

    if (!x_once)
    {
        if (strstr(tag_get_name(render_model_index), x_query_name) != NULL)
        {
            char output_string[256];
            x_once = true;
            output_string[0] = 0;
            output_message(output_string);
            output_message(output_string);
            generate_event(_event_warning, "%s", output_string);

            csnzprintf(output_string, NUMBEROF(output_string), "%s", tag_get_name(render_model_index));
            output_message(output_string);
            generate_event(_event_warning, "%s", output_string);

            output_string[0] = 0;
            output_message(output_string);
            print_bitmap_usage_information(*bitmap_count, bitmap_group_indices, bitmap_indices, true);
        }
    }
}

void output_model_report(long model_index, long render_model_index)
{
    s_static_array<long, 2048> bitmap_group_indices;
    s_static_array<long, 2048> bitmap_indices;
    long bitmap_count = 0;
    long current_vertices = 0;
    long current_bitmap_k = 0;
    long default_render_verts = 0;
    long total_vertices = 0;
    long total_bitmap_k = 0;
    s_model_definition const * model = TAG_GET(MODEL_DEFINITION_TAG, s_model_definition, model_index);
    render_model_definition const * render_model = TAG_GET(RENDER_MODEL_DEFINITION_TAG, render_model_definition, render_model_index);
    bool has_prt = render_model->render_geometry.per_mesh_prt_data.count > 0;
    long const prt_sizes[3] = { 4, 16, 36 };
    assert_tag_debug_untracked_jul_11_2011(1163, model->prt_shadow_detail>=0 && model->prt_shadow_detail<3);
    long k_vertex_size = 24;
    if (has_prt)
    {
        k_vertex_size += prt_sizes[model->prt_shadow_detail];
    }
    calculate_model_resource_usage(NONE, NONE, model->render_model.index, &bitmap_count, &bitmap_group_indices, &bitmap_indices, &current_vertices, &total_vertices, &current_bitmap_k, &total_bitmap_k);
    default_render_verts = current_vertices;
    output_message("\n%s\n", tag_get_name(model_index));
    output_message("    Geometry %d K\n    Bitmaps %d K\n", static_cast<int>(total_vertices * k_vertex_size / 1024), static_cast<int>(total_bitmap_k));
    output_message("    Default render verts %d", static_cast<int>(default_render_verts));
    output_message("    Total verts %d", static_cast<int>(total_vertices));
    if (has_prt)
    {
        output_message("    PRT order %d (%d bytes/vert)\n", model->prt_shadow_detail, static_cast<int>(prt_sizes[model->prt_shadow_detail]));
    }
    output_message("    Bitmap count %d", static_cast<int>(bitmap_count));
    print_bitmap_usage_information(bitmap_count, &bitmap_group_indices, &bitmap_indices, false);
    output_message_string("\n");
}

void render_debug_query_object_bitmap_usage(char const * string_subsection)
{
    csstrnzcpy(x_query_name, string_subsection, NUMBEROF(x_query_name));
    x_once = false;
}

void render_debug_query_bsp_resource_usage(long bsp_index, bool print_bitmap_usage)
{
    scenario const * current_scenario = global_scenario_get();
    long bsp_block_index = PIN(bsp_index, 0, current_scenario->structure_bsp_references.count - 1);
    long instance_unique_count = 0;
    long instance_total_count = 0;
    s_structure_geometry_resources bsp_resources;
    s_structure_geometry_resources instance_resources;
    memset(&bsp_resources, 0, sizeof(bsp_resources));
    memset(&instance_resources, 0, sizeof(instance_resources));
    calculate_bsp_resource_usage(bsp_block_index, true, true, &bsp_resources, &instance_resources, &instance_unique_count, &instance_total_count, NULL, NULL, NULL, print_bitmap_usage);
}

void calculate_loaded_object_resource_usage(long * texture_k, long * geometry_k)
{
    s_static_array<long, 2048> bitmap_group_indices;
    s_static_array<long, 2048> bitmap_indices;
    long bitmap_count = 0;
    long current_vertices[2];
    long hidden_vertices[2];
    long current_bitmap_k[2];
    long total_bitmap_k[2];
    current_vertices[0] = 0;
    hidden_vertices[0] = 0;
    current_bitmap_k[0] = 0;
    total_bitmap_k[0] = 0;
    current_vertices[1] = 0;
    hidden_vertices[1] = 0;
    current_bitmap_k[1] = 0;
    total_bitmap_k[1] = 0;
    long object_types[4];
    memset(object_types, 0, sizeof(object_types));
    tag_iterator iterator;
    tag_iterator_new(&iterator, OBJECT_DEFINITION_TAG);
    long tag_index;
    while ((tag_index = tag_iterator_next(&iterator)) != NONE)
    {
        object_definition const * definition = TAG_GET(OBJECT_DEFINITION_TAG, object_definition, tag_index);
        if (definition->object.model.index != NONE)
        {
            s_model_definition const * model = TAG_GET(MODEL_DEFINITION_TAG, s_model_definition, definition->object.model.index);
            if (model->render_model.index != NONE)
            {
                long object_type = PIN(definition->object.type, 0, static_cast<long>(NUMBEROF(object_types)) - 1);
                long cwv_or_not = object_type == static_cast<long>(NUMBEROF(object_types)) - 1 ? 1 : 0;
                object_types[object_type]++;
                calculate_model_resource_usage(NONE, definition->object.model.index, model->render_model.index, &bitmap_count, &bitmap_group_indices, &bitmap_indices, &current_vertices[cwv_or_not], &hidden_vertices[cwv_or_not], &current_bitmap_k[cwv_or_not], &total_bitmap_k[cwv_or_not]);
            }
        }
    }

    long const k_object_average_per_vertex_cost = 32;
    {
        char output_string[256];
        output_string[0] = 0;
        output_message(output_string);
        output_message(output_string);
        generate_event(_event_warning, "%s", output_string);

        csnzprintf(output_string, NUMBEROF(output_string), "Current object memory");
        output_message(output_string);
        generate_event(_event_warning, "%s", output_string);

        csnzprintf(output_string, NUMBEROF(output_string), "bipeds: %d   vehicles: %d   weapons: %d   other: %d", object_types[0], object_types[1], object_types[2], object_types[3]);
        output_message(output_string);
        generate_event(_event_warning, "%s", output_string);

        output_string[0] = 0;
        output_message(output_string);

        *texture_k = total_bitmap_k[0];
        *geometry_k = k_object_average_per_vertex_cost * hidden_vertices[0] / 1024;
        csnzprintf(output_string, NUMBEROF(output_string), "CWV Texture: %dk, Geometry %dk", *texture_k, *geometry_k);
        output_message(output_string);
        generate_event(_event_warning, "%s", output_string);

        *texture_k = total_bitmap_k[1];
        *geometry_k = k_object_average_per_vertex_cost * hidden_vertices[1] / 1024;
        csnzprintf(output_string, NUMBEROF(output_string), "Other Texture: %dk, Geometry %dk", *texture_k, *geometry_k);
        output_message(output_string);
        generate_event(_event_warning, "%s", output_string);
    }

    *texture_k += total_bitmap_k[0];
    *geometry_k += k_object_average_per_vertex_cost * hidden_vertices[0] / 1024;
}

void render_debug_calculate_object_resource_usage(void)
{
    long texture_k;
    long geometry_k;
    calculate_loaded_object_resource_usage(&texture_k, &geometry_k);
}

/* ---------- private code */

long get_mesh_texture_usage(s_render_geometry const * geometry, long mesh_index, s_tag_block const * materials, long * bitmap_count, s_static_array<long, 2048> * bitmap_group_indices, s_static_array<long, 2048> * bitmap_indices)
{
    s_mesh const * mesh = TAG_BLOCK_GET_ELEMENT(&geometry->meshes, mesh_index, s_mesh const);
    long result = 0;
    for (long part_index = 0; part_index < mesh->parts.count; part_index++)
    {
        s_part const * part = TAG_BLOCK_GET_ELEMENT(&mesh->parts, part_index, s_part const);
        if (part->render_method_index == NONE)
        {
            continue;
        }
        geometry_material const * material = TAG_BLOCK_GET_ELEMENT(materials, part->render_method_index, geometry_material const);
        long render_method_index = material->render_method.index;
        if (render_method_index == NONE)
        {
            continue;
        }
        c_render_method const * render_method = c_render_method::get(render_method_index);
        s_render_method_postprocess_definition const * postprocess_def = render_method->get_postprocess_definition();
        s_render_method_postprocess_texture const * textures = static_cast<s_render_method_postprocess_texture const *>(postprocess_def->m_textures.address);
        for (long texture_index = 0; texture_index < postprocess_def->m_textures.count; texture_index++)
        {
            bool already_counted = false;
            if (!already_counted)
            {
                for (long match_texture_index = 0; match_texture_index < *bitmap_count; match_texture_index++)
                {
                    if ((*bitmap_group_indices)[match_texture_index] == textures[texture_index].bitmap_reference.index
                        && (*bitmap_indices)[match_texture_index] == textures[texture_index].bitmap_index)
                    {
                        already_counted = true;
                        break;
                    }
                }
            }
            if (!already_counted)
            {
                s_game_globals const * game_globals = scenario_try_and_get_game_globals();
                if (game_globals != NULL)
                {
                    c_rasterizer_globals const * rasterizer_globals = TAG_GET_SAFE(RASTERIZER_GLOBALS_TAG, c_rasterizer_globals, game_globals->rasterizer_globals.index);
                    for (long default_texture_index = 0; default_texture_index < rasterizer_globals->get_default_texture_ref_count(); default_texture_index++)
                    {
                        s_tag_reference const * ref = rasterizer_globals->get_default_texture_ref(default_texture_index);
                        if (ref->index == textures[texture_index].bitmap_reference.index)
                        {
                            already_counted = true;
                            break;
                        }
                    }
                }
            }
            if (!already_counted)
            {
                long bitmap_format;
                long size = c_rasterizer::get_bitmap_size(textures[texture_index].bitmap_reference.index, textures[texture_index].bitmap_index, &bitmap_format);
                result += size;
                if (*bitmap_count < 2048)
                {
                    (*bitmap_group_indices)[*bitmap_count] = textures[texture_index].bitmap_reference.index;
                    (*bitmap_indices)[*bitmap_count] = textures[texture_index].bitmap_index;
                    (*bitmap_count)++;
                }
            }
        }
    }
    return result / 1024;
}

void get_mesh_subpart_vertex_usage(s_render_geometry const * geometry, long mesh_index, long subpart_index, long * vertex_count, long * index_count)
{
    s_mesh const * mesh = TAG_BLOCK_GET_ELEMENT(&geometry->meshes, mesh_index, s_mesh const);
    *vertex_count = 0;
    *index_count = 0;
    if (VALID_INDEX(subpart_index, mesh->subparts.count))
    {
        s_subpart * subpart = TAG_BLOCK_GET_ELEMENT(&mesh->subparts, subpart_index, s_subpart);
        *vertex_count += subpart->budget_vertex_count;
        *index_count += subpart->index_count;
    }
}

void get_mesh_vertex_usage(s_render_geometry const * geometry, long mesh_index, long * vertex_count, long * index_count, long * vertex_stride)
{
    s_mesh const * mesh = TAG_BLOCK_GET_ELEMENT(&geometry->meshes, mesh_index, s_mesh const);
    *vertex_count = 0;
    *index_count = 0;
    for (long part_index = 0; part_index < mesh->parts.count; part_index++)
    {
        s_part * part = TAG_BLOCK_GET_ELEMENT(&mesh->parts, part_index, s_part);
        *vertex_count += part->budget_vertex_count;
    }
    if (mesh->subparts.count > 0)
    {
        s_subpart * subpart = TAG_BLOCK_GET_ELEMENT(&mesh->subparts, mesh->subparts.count - 1, s_subpart);
        *index_count += subpart->index_start + subpart->index_count;
    }
    switch (mesh->vertex_type)
    {
    case 0:
        *vertex_stride = rasterizer_vertex_get_stride_from_declaration_platform(1, _runtime_platform_xenon);
        break;
    case 1:
        *vertex_stride = rasterizer_vertex_get_stride_from_declaration_platform(2, _runtime_platform_xenon);
        break;
    case 2:
        *vertex_stride = rasterizer_vertex_get_stride_from_declaration_platform(3, _runtime_platform_xenon);
        break;
    case 15:
        *vertex_stride = rasterizer_vertex_get_stride_from_declaration_platform(24, _runtime_platform_xenon);
        break;
    case 3:
        *vertex_stride = rasterizer_vertex_get_stride_from_declaration_platform(25, _runtime_platform_xenon);
        break;
    case 28:
        *vertex_stride = rasterizer_vertex_get_stride_from_declaration_platform(36, _runtime_platform_xenon);
        break;
    case 29:
        *vertex_stride = rasterizer_vertex_get_stride_from_declaration_platform(37, _runtime_platform_xenon);
        break;
    default:
        *vertex_stride = 0;
        break;
    }
}

void calculate_bsp_resource_usage(long bsp_block_index, bool calculate_bsp, bool calculate_instances, s_structure_geometry_resources * bsp_resources, s_structure_geometry_resources * instance_resources, long * instance_unique_count, long * instance_total_count, long * bitmap_count, s_static_array<long, 2048> * bitmap_group_indices, s_static_array<long, 2048> * bitmap_indices, bool print_bitmap_usage)
{
    s_static_array<long, 2048> local_bitmap_group_indices;
    s_static_array<long, 2048> local_bitmap_indices;
    long local_bitmap_count;
    long geometry_memory_bytes = 0;
    if (bitmap_count == NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(1227, bitmap_group_indices==NULL);
        assert_tag_debug_untracked_jul_11_2011(1228, bitmap_indices==NULL);
        bitmap_count = &local_bitmap_count;
        bitmap_group_indices = &local_bitmap_group_indices;
        bitmap_indices = &local_bitmap_indices;
        *bitmap_count = 0;
    }
    structure_bsp const * structure_bsp = global_structure_bsp_get(bsp_block_index);
    s_render_geometry const * geometry = scenario_structure_bsp_get_render_geometry(global_scenario_index_get(), bsp_block_index);
    c_collision_bsp_reference collision_reference(structure_bsp);
    if (calculate_bsp)
    {
        get_mesh_collision_usage(collision_reference, &bsp_resources->collision_size_k, &bsp_resources->collision_surface_count, &bsp_resources->mopp_size_k);
        bsp_resources->instanced_collision_size_k = 0;
        bsp_resources->instanced_collision_surface_count = 0;
        for (long cluster_index = 0; cluster_index < structure_bsp->clusters.count; cluster_index++)
        {
            structure_cluster const * cluster = TAG_BLOCK_GET_ELEMENT(&structure_bsp->clusters, cluster_index, structure_cluster const);
            if (cluster->mesh_index != NONE)
            {
                long vertex_count;
                long index_count;
                long vertex_stride;
                get_mesh_vertex_usage(geometry, cluster->mesh_index, &vertex_count, &index_count, &vertex_stride);
                bsp_resources->vert_count += vertex_count;
                bsp_resources->index_count += index_count;
                bsp_resources->bitmap_k += get_mesh_texture_usage(geometry, cluster->mesh_index, &structure_bsp->render_materials, bitmap_count, bitmap_group_indices, bitmap_indices);
                long const k_lightmap_uv_size = 4;
                geometry_memory_bytes += vertex_count * (vertex_stride + k_lightmap_uv_size);
                geometry_memory_bytes += index_count * 2;
            }
        }
    }
    bsp_resources->geometry_k += geometry_memory_bytes / 1024;

    geometry_memory_bytes = 0;
    if (calculate_instances)
    {
        s_structure_bsp_resources const * structure_resources = structure_bsp->resource_interface.get_resources();
        *instance_unique_count = structure_resources->instanced_geometry_definitions.count;
        *instance_total_count = structure_bsp->instanced_geometry_instances.count;
        for (long instance_index = 0; instance_index < structure_resources->instanced_geometry_definitions.count; instance_index++)
        {
            structure_instanced_geometry_definition const * instance_definition = TAG_BLOCK_GET_ELEMENT(&structure_bsp->resource_interface.get_resources()->instanced_geometry_definitions, instance_index, structure_instanced_geometry_definition const);
            if (instance_definition->mesh_index != static_cast<unsigned short>(NONE))
            {
                s_mesh const * mesh = TAG_BLOCK_GET_ELEMENT(&geometry->meshes, instance_definition->mesh_index, s_mesh const);
                long vertex_count;
                long index_count;
                long vertex_stride;
                get_mesh_vertex_usage(geometry, instance_definition->mesh_index, &vertex_count, &index_count, &vertex_stride);
                instance_resources->vert_count += vertex_count;
                instance_resources->index_count += index_count;
                {
                    long collision_k;
                    long collision_surfaces;
                    long mopp_size;
                    c_collision_bsp_reference collision_reference(
                        structure_bsp,
                        instance_index,
                        static_cast<c_collision_bsp_reference::e_collision_bsp_reference_type>(instance_definition->render_bsp.count != 0));
                    get_mesh_collision_usage(collision_reference, &collision_k, &collision_surfaces, &mopp_size);
                    instance_resources->collision_size_k += collision_k;
                    instance_resources->collision_surface_count += collision_surfaces;
                    instance_resources->mopp_size_k += mopp_size;
                }
                if (instance_definition->render_bsp.count != 0)
                {
                    long collision_size_k;
                    long surface_count;
                    long mopp_size;
                    c_collision_bsp_reference small_collision(
                        structure_bsp,
                        instance_index,
                        c_collision_bsp_reference::_collision_bsp_reference_type_collision);
                    get_mesh_collision_usage(small_collision, &collision_size_k, &surface_count, &mopp_size);
                    instance_resources->instanced_collision_size_k += collision_size_k;
                    instance_resources->instanced_collision_surface_count += surface_count;
                    instance_resources->mopp_size_k += mopp_size;
                }
                instance_resources->bitmap_k += get_mesh_texture_usage(geometry, instance_definition->mesh_index, &structure_bsp->render_materials, bitmap_count, bitmap_group_indices, bitmap_indices);
                long const k_lightmap_uv_size = 4;
                geometry_memory_bytes += vertex_count * (vertex_stride + k_lightmap_uv_size);
                geometry_memory_bytes += index_count * 2;
                if (mesh->vertex_buffer_indices[_vertex_buffer_usage_prt] != static_cast<unsigned short>(NONE))
                {
                    geometry_memory_bytes += (vertex_count * 3) * 16;
                }
            }
        }
    }
    instance_resources->geometry_k += geometry_memory_bytes / 1024;
    geometry_memory_bytes = 0;

    if (print_bitmap_usage)
    {
        char output_string[256];
        output_string[0] = 0;
        output_message(output_string);
        output_message(output_string);
        generate_event(_event_warning, "%s", output_string);

        csnzprintf(output_string, NUMBEROF(output_string), "BSP %d", bsp_block_index);
        output_message(output_string);
        generate_event(_event_warning, "%s", output_string);

        output_string[0] = 0;
        output_message(output_string);
        print_bitmap_usage_information(*bitmap_count, bitmap_group_indices, bitmap_indices, true);

        output_string[0] = 0;
        output_message(output_string);
        generate_event(_event_warning, "%s", output_string);

        csnzprintf(output_string, NUMBEROF(output_string), "Bsp verts %5d   Bsp tex %5d k", bsp_resources->vert_count, bsp_resources->bitmap_k);
        output_message(output_string);
        clear_substring("|t", output_string);
        generate_event(_event_warning, "%s", output_string);

        csnzprintf(output_string, NUMBEROF(output_string), "Instances %3d   Unique %3d   Instance verts %5d     Instance tex %5d k", *instance_total_count, *instance_unique_count, instance_resources->vert_count, instance_resources->bitmap_k);
        output_message(output_string);
        clear_substring("|t", output_string);
        generate_event(_event_warning, "%s", output_string);
    }
}

void get_mesh_collision_usage(c_collision_bsp_reference collision_reference, long * out_collision_size_k, long * out_surface_count, long * out_mopp_size_k)
{
    *out_mopp_size_k = 0;
    *out_collision_size_k = collision_geometry_size_calculate(collision_reference, out_mopp_size_k);
    *out_collision_size_k += collision_bsp_size_calculate(collision_reference, out_mopp_size_k);
    *out_surface_count = collision_reference.get_surface_count();
    *out_collision_size_k /= 1024;
    *out_mopp_size_k /= 1024;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

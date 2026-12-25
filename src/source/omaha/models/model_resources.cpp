/* ---------- headers */

#include "omaha\models\model_resources.h"

#include "blamlib\tag_marker.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\models.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool variant_culling_enabled = true;
bool material_culling_enabled = true;

/* ---------- public code */

void model_definition_mark_permutation_materials(
    render_model_definition const * render_model,
    render_model_permutation const * permutation,
    c_wrapped_flags out_used_materials)
{
    if (permutation->mesh_index != NONE)
    {
        for (long mesh_offset = 0; mesh_offset < permutation->mesh_count; mesh_offset++)
        {
            s_render_geometry_mesh const * mesh = static_cast<s_render_geometry_mesh const *>(
                tag_block_get_element_with_size(&render_model->meshes, permutation->mesh_index + mesh_offset, sizeof(s_render_geometry_mesh)));
            for (long part_index = 0; part_index < mesh->parts.count; part_index++)
            {
                s_render_geometry_part const * part = static_cast<s_render_geometry_part const *>(
                    tag_block_get_element_with_size(&mesh->parts, part_index, sizeof(s_render_geometry_part)));
                if (part->material_index != NONE)
                {
                    out_used_materials.set(part->material_index, true);
                }
            }
        }
    }
}

void model_definition_get_variant_used_materials(
    long model_index,
    long variant_index,
    c_wrapped_flags out_used_materials)
{
    s_model_definition const * model = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, model_index));
    render_model_definition const * render_model = model_get_render_model(model_index);
    if (render_model)
    {
#line 60 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\models\\model_resources.cpp"
        assert(variant_index!=NONE);
#line 62
        assert(out_used_materials.bit_count()>=render_model->materials.count);
#line 64
        assert(model->runtime_regions.count==render_model->regions.count);

        c_big_flags<16> regions_visited;
        s_model_variant const * model_variant = static_cast<s_model_variant const *>(
            tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant)));
        for (long variant_region_index = 0; variant_region_index < model_variant->regions.count; variant_region_index++)
        {
            s_model_variant_region const * variant_region = static_cast<s_model_variant_region const *>(
                tag_block_get_element_with_size(&model_variant->regions, variant_region_index, sizeof(s_model_variant_region)));
#line 72
            assert(variant_region->runtime_region_index!=NONE);
            render_model_region const * region = static_cast<render_model_region const *>(
                tag_block_get_element_with_size(&render_model->regions, variant_region->runtime_region_index, sizeof(render_model_region)));
            regions_visited.set(variant_region->runtime_region_index, true);
            for (long variant_permutation_index = 0; variant_permutation_index < variant_region->permutations.count; variant_permutation_index++)
            {
                s_model_variant_permutation const * variant_permutation = static_cast<s_model_variant_permutation const *>(
                    tag_block_get_element_with_size(&variant_region->permutations, variant_permutation_index, sizeof(s_model_variant_permutation)));
                if (variant_permutation->runtime_permutation_index != NONE)
                {
                    render_model_permutation const * permutation = static_cast<render_model_permutation const *>(
                        tag_block_get_element_with_size(&region->permutations, variant_permutation->runtime_permutation_index, sizeof(render_model_permutation)));
                    model_definition_mark_permutation_materials(render_model, permutation, out_used_materials);
                    if (render_model->instance_starting_mesh_index != NONE)
                    {
                        unsigned long active_instances[4] = {};
                        if (model_variant->instance_group_index != NONE)
                        {
                            s_model_instance_group const * instance_group = static_cast<s_model_instance_group const *>(
                                tag_block_get_element_with_size(&model->instance_groups, model_variant->instance_group_index, sizeof(s_model_instance_group)));
                            for (long choice_index = 0; choice_index < instance_group->member_list.count; choice_index++)
                            {
                                s_model_instance_group_member const * member = static_cast<s_model_instance_group_member const *>(
                                    tag_block_get_element_with_size(&instance_group->member_list, choice_index, sizeof(s_model_instance_group_member)));
                                for (long word_index = 0; word_index < 4; word_index++)
                                {
                                    active_instances[word_index] |= member->instance_placement_mask[word_index];
                                }
                            }
                        }
                        else
                        {
#line 106
                            assert(render_model->instance_placements.count<=k_render_model_instance_bitfield_bit_count);
                            memset(active_instances, -1, 4 * ((render_model->instance_placements.count + 31) >> 5));
                        }
                        for (long instance_index = 0; instance_index < render_model->instance_placements.count; instance_index++)
                        {
                            s_render_geometry_mesh const * instance_mesh = static_cast<s_render_geometry_mesh const *>(
                                tag_block_get_element_with_size(&render_model->meshes, render_model->instance_starting_mesh_index, sizeof(s_render_geometry_mesh)));
                            if (TEST_BIT(permutation->instance_flags[instance_index >> 5], instance_index & 31))
                            {
                                if (TEST_BIT(active_instances[instance_index >> 5], instance_index & 31))
                                {
                                    s_render_geometry_subpart const * subpart = static_cast<s_render_geometry_subpart const *>(
                                        tag_block_get_element_with_size(&instance_mesh->subparts, instance_index, sizeof(s_render_geometry_subpart)));
                                    s_render_geometry_part const * part = static_cast<s_render_geometry_part const *>(
                                        tag_block_get_element_with_size(&instance_mesh->parts, subpart->part_index, sizeof(s_render_geometry_part)));
                                    if (part->material_index != NONE)
                                    {
                                        out_used_materials.set(part->material_index, true);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        for (long region_index = 0; region_index < render_model->regions.count; region_index++)
        {
            if (!regions_visited.test(region_index))
            {
                render_model_region const * region = static_cast<render_model_region const *>(
                    tag_block_get_element_with_size(&render_model->regions, region_index, sizeof(render_model_region)));
                for (long permutation_index = 0; permutation_index < region->permutations.count; permutation_index++)
                {
                    render_model_permutation const * permutation = static_cast<render_model_permutation const *>(
                        tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(render_model_permutation)));
                    model_definition_mark_permutation_materials(render_model, permutation, out_used_materials);
                    if (render_model->instance_starting_mesh_index != NONE && model_variant->instance_group_index != NONE)
                    {
                        unsigned long active_instances[4] = {};
                        if (model_variant->instance_group_index != NONE)
                        {
                            s_model_instance_group const * instance_group = static_cast<s_model_instance_group const *>(
                                tag_block_get_element_with_size(&model->instance_groups, model_variant->instance_group_index, sizeof(s_model_instance_group)));
                            for (long choice_index = 0; choice_index < instance_group->member_list.count; choice_index++)
                            {
                                s_model_instance_group_member const * member = static_cast<s_model_instance_group_member const *>(
                                    tag_block_get_element_with_size(&instance_group->member_list, choice_index, sizeof(s_model_instance_group_member)));
                                for (long word_index = 0; word_index < 4; word_index++)
                                {
                                    active_instances[word_index] |= member->instance_placement_mask[word_index];
                                }
                            }
                        }
                        else
                        {
#line 162
                            assert(render_model->instance_placements.count<=k_render_model_instance_bitfield_bit_count);
                            memset(active_instances, -1, 4 * ((render_model->instance_placements.count + 31) >> 5));
                        }
                        for (long instance_index = 0; instance_index < render_model->instance_placements.count; instance_index++)
                        {
                            s_render_geometry_mesh const * instance_mesh = static_cast<s_render_geometry_mesh const *>(
                                tag_block_get_element_with_size(&render_model->meshes, render_model->instance_starting_mesh_index, sizeof(s_render_geometry_mesh)));
                            if (TEST_BIT(permutation->instance_flags[instance_index >> 5], instance_index & 31))
                            {
                                if (TEST_BIT(active_instances[instance_index >> 5], instance_index & 31))
                                {
                                    s_render_geometry_subpart const * subpart = static_cast<s_render_geometry_subpart const *>(
                                        tag_block_get_element_with_size(&instance_mesh->subparts, instance_index, sizeof(s_render_geometry_subpart)));
                                    s_render_geometry_part const * part = static_cast<s_render_geometry_part const *>(
                                        tag_block_get_element_with_size(&instance_mesh->parts, subpart->part_index, sizeof(s_render_geometry_part)));
                                    if (part->material_index != NONE)
                                    {
                                        out_used_materials.set(part->material_index, true);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

s_model_variant_region * model_variant_find_region_by_name(s_model_variant * variant, long name)
{
    s_model_variant_region * result = NULL;
    s_model_variant_region * variant_region;
    for (long region_index = 0; region_index < variant->regions.count; region_index++)
    {
        variant_region = static_cast<s_model_variant_region *>(
            tag_block_get_element_with_size(&variant->regions, region_index, sizeof(s_model_variant_region)));
        if (variant_region->name == name)
        {
            result = variant_region;
            break;
        }
    }
    return result;
}

render_model_region * render_model_find_region_by_name(render_model_definition * render_model, long name)
{
    long region_index;
    render_model_region * region;
    render_model_region * result = NULL;
    for (region_index = 0; region_index < render_model->regions.count; region_index++)
    {
        region = static_cast<render_model_region *>(
            tag_block_get_element_with_size(&render_model->regions, region_index, sizeof(render_model_region)));
        if (region->name == name)
        {
            result = region;
            break;
        }
    }
    return result;
}

render_model_permutation * render_model_find_permutation_by_name(render_model_region * region, long name)
{
    long index;
    render_model_permutation * current_permutation;
    render_model_permutation * result = NULL;
    for (index = 0; index < region->permutations.count; index++)
    {
        current_permutation = static_cast<render_model_permutation *>(
            tag_block_get_element_with_size(&region->permutations, index, sizeof(render_model_permutation)));
        if (current_permutation->name == name)
        {
            result = current_permutation;
        }
    }
    return result;
}

void render_model_collect_resources_for_permutation(
    render_model_definition * render_model,
    render_model_permutation * permutation,
    c_wrapped_flags out_used_materials)
{
    if (permutation->mesh_index != NONE)
    {
        for (long mesh_index = permutation->mesh_index; mesh_index < permutation->mesh_index + permutation->mesh_count; mesh_index++)
        {
            s_render_geometry_mesh * mesh = static_cast<s_render_geometry_mesh *>(
                tag_block_get_element_with_size(&render_model->meshes, mesh_index, sizeof(s_render_geometry_mesh)));
            for (long part_index = 0; part_index < mesh->parts.count; part_index++)
            {
                s_render_geometry_part * part = static_cast<s_render_geometry_part *>(
                    tag_block_get_element_with_size(&mesh->parts, part_index, sizeof(s_render_geometry_part)));
                if (part->material_index != NONE)
                {
                    out_used_materials.set(part->material_index, true);
                }
            }
        }
    }

    if (render_model->instance_starting_mesh_index != NONE)
    {
        s_render_geometry_mesh * instance_mesh = static_cast<s_render_geometry_mesh *>(
            tag_block_get_element_with_size(&render_model->meshes, render_model->instance_starting_mesh_index, sizeof(s_render_geometry_mesh)));
        for (long instance_index = 0; instance_index < instance_mesh->subparts.count; instance_index++)
        {
            if (TEST_BIT(permutation->instance_flags[instance_index >> 5], instance_index & 31))
            {
                s_render_geometry_subpart * subpart = static_cast<s_render_geometry_subpart *>(
                    tag_block_get_element_with_size(&instance_mesh->subparts, instance_index, sizeof(s_render_geometry_subpart)));
                s_render_geometry_part * instance_part = static_cast<s_render_geometry_part *>(
                    tag_block_get_element_with_size(&instance_mesh->parts, subpart->part_index, sizeof(s_render_geometry_part)));
                if (instance_part->material_index != NONE)
                {
                    out_used_materials.set(instance_part->material_index, true);
                }
            }
        }
    }
}

void render_model_collect_resources_for_model_variant(
    long render_model_tag_index,
    s_model_variant * variant,
    c_wrapped_flags out_used_materials)
{
    render_model_definition * render_model = static_cast<render_model_definition *>(
        tag_get(RENDER_MODEL_DEFINITION_TAG, render_model_tag_index));
    bool mark_all_materials = !material_culling_enabled;
    if (!mark_all_materials)
    {
        generate_event(
            _event_warning,
            "tags:cache_builder:culling: Including render model '%s' variant '%s'",
            tag_get_name(render_model_tag_index),
            string_id_get(variant->name));
        for (long region_index = 0; region_index < render_model->regions.count; region_index++)
        {
            render_model_region * region = static_cast<render_model_region *>(
                tag_block_get_element_with_size(&render_model->regions, region_index, sizeof(render_model_region)));
            s_model_variant_region * variant_region = model_variant_find_region_by_name(variant, region->name);
            if (variant_region != NULL && variant_region->permutations.count != 0)
            {
                for (long variant_permutation_index = 0; variant_permutation_index < variant_region->permutations.count; variant_permutation_index++)
                {
                    s_model_variant_permutation * variant_permutation = static_cast<s_model_variant_permutation *>(
                        tag_block_get_element_with_size(&variant_region->permutations, variant_permutation_index, sizeof(s_model_variant_permutation)));
                    render_model_permutation * permutation = render_model_find_permutation_by_name(region, variant_permutation->name);
                    if (permutation != NULL)
                    {
                        render_model_collect_resources_for_permutation(render_model, permutation, out_used_materials);
                    }
                    else if (string_id_length(variant_permutation->name) != 0)
                    {
                        generate_event(
                            _event_warning,
                            "tags:cache_builder:culling: Missing permutation '%s' for region '%s' on render model '%s', variant '%s'",
                            string_id_get(variant_permutation->name),
                            string_id_get(region->name),
                            tag_get_name(render_model_tag_index),
                            string_id_get(variant->name));
                    }
                    for (long state_index = 0; state_index < variant_permutation->states.count; state_index++)
                    {
                        s_model_variant_state * state = static_cast<s_model_variant_state *>(
                            tag_block_get_element_with_size(&variant_permutation->states, state_index, sizeof(s_model_variant_state)));
                        render_model_permutation * state_permutation = render_model_find_permutation_by_name(region, state->permutation_name);
                        if (state_permutation != NULL)
                        {
                            render_model_collect_resources_for_permutation(render_model, state_permutation, out_used_materials);
                        }
                        else if (string_id_length(state->permutation_name) != 0)
                        {
                            generate_event(
                                _event_warning,
                                "tags:cache_builder:culling: Missing permutation '%s' for region '%s' on render model '%s', variant '%s'",
                                string_id_get(state->permutation_name),
                                string_id_get(region->name),
                                tag_get_name(render_model_tag_index),
                                string_id_get(variant->name));
                        }
                    }
                }
            }
            else
            {
                generate_event(
                    _event_warning,
                    "tags:cache_builder:culling: Missing region definition '%s' on render model '%s', variant '%s'",
                    string_id_get(region->name),
                    tag_get_name(render_model_tag_index),
                    string_id_get(variant->name));
                for (long permutation_index = 0; permutation_index < region->permutations.count; permutation_index++)
                {
                    render_model_permutation * permutation = static_cast<render_model_permutation *>(
                        tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(render_model_permutation)));
                    render_model_collect_resources_for_permutation(render_model, permutation, out_used_materials);
                }
            }
        }
    }
    if (mark_all_materials)
    {
        memset(out_used_materials.get_bits_unsafe(), -1, 4 * (((render_model->materials.count - 1) + 31) >> 5));
    }
}

void render_model_delete_unused_variants_from_object_tag(
    long object_tag_index,
    array_template<s_variant_map> * variant_maps,
    c_tag_marker * marker)
{
    if (variant_culling_enabled && variant_maps != NULL && marker != NULL)
    {
        if (tag_get_group_tag(object_tag_index) == 'vehi' ||
            tag_get_group_tag(object_tag_index) == 'scen' ||
            tag_get_group_tag(object_tag_index) == 'bloc')
        {
            s_object_definition * object_definition = static_cast<s_object_definition *>(tag_get('obje', object_tag_index));
            long model_index = object_definition->model_definition_index;
            if (model_index != NONE && marker->tag_is_marked(model_index))
            {
                s_model_definition * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));
                bool any_variant_kept = false;
                for (long variant_index = 0; variant_index < model->variants.count && !any_variant_kept; variant_index++)
                {
                    s_model_variant * variant = static_cast<s_model_variant *>(
                        tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant)));
                    for (unsigned int map_index = 0; map_index < variant_maps->size() && !any_variant_kept; map_index++)
                    {
                        if (variant_maps->get_element(map_index)->model_tag_index == model_index &&
                            variant_maps->get_element(map_index)->variant_name == variant->name)
                        {
                            any_variant_kept = true;
                        }
                    }
                }
                if (any_variant_kept)
                {
                    long variant_index = 0;
                    while (variant_index < model->variants.count)
                    {
                        bool keep_variant = false;
                        s_model_variant * variant = static_cast<s_model_variant *>(
                            tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant)));
                        for (unsigned int map_index = 0; map_index < variant_maps->size() && !keep_variant; map_index++)
                        {
                            if (variant_maps->get_element(map_index)->model_tag_index == model_index &&
                                variant_maps->get_element(map_index)->variant_name == variant->name)
                            {
                                keep_variant = true;
                                any_variant_kept = true;
                            }
                        }
                        if (!keep_variant)
                        {
                            generate_event(
                                _event_warning,
                                "tags:cache_builder:culling: Model '%s' Removing variant '%s'",
                                tag_get_name(model_index),
                                string_id_get(variant->name));
                            tag_block_delete_element(&model->variants, variant_index);
                        }
                        else
                        {
                            generate_event(
                                _event_warning,
                                "tags:cache_builder:culling: Model '%s' Keeping variant '%s'",
                                tag_get_name(model_index),
                                string_id_get(variant->name));
                            variant_index++;
                        }
                    }
                }
                else
                {
                    generate_event(
                        _event_error,
                        "tags:cache_builder:culling: All variants would be culled for model '%s', skipping object",
                        tag_get_name(model_index));
                }
            }
        }
    }
}

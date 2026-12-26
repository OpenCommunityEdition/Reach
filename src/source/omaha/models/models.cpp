/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\models\\models.cpp"

#include <stddef.h>
#include <string.h>
#include <xtl.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\models\models.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void model_initialize_permutation(long permutation_index, s_model_permutation_possibility * possibility);
long model_find_variant_region_by_region_index(long model_index, long variant_index, long region_index);
void model_find_permutation_possibilities(s_model_variant_region const * variant_region, long required_variant_permutation_index, long model_state, long state_property_flags, bool allow_random_selection, long * possibility_count, long maximum_possibility_count, s_model_permutation_possibility * possibilities);
long model_select_permutation_possibility(long possibility_count, s_model_permutation_possibility const * possibilities);

/* ---------- globals */

/* ---------- public code */

long model_find_variant_by_name(long model_index, long variant_name)
{
    long result = NONE;

    if (model_index != NONE)
    {
        s_model_definition const * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));

        if (variant_name == _string_id_empty_string)
        {
            if (model->variants.count > 0)
            {
                result = 0;
            }
        }
        else
        {
            for (long variant_index = 0; variant_index < model->variants.count; variant_index++)
            {
                s_model_variant const * variant = static_cast<s_model_variant *>(tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant)));

                if (variant->name == variant_name)
                {
                    result = variant_index;
                    break;
                }
            }

            if (result == NONE)
            {
                generate_event(
                    _event_warning,
                    "objects: model '%s' unknown variant name '%s'",
                    tag_get_name(model_index),
                    string_id_get_string_const(variant_name));
            }
        }
    }

    return result;
}

long model_find_region_by_name(long model_index, long region_name)
{
    long result = NONE;

    if (model_index != NONE && region_name != _string_id_empty_string)
    {
        long region_index;
        s_model_definition const * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));

        for (region_index = 0; region_index < model->runtime_regions.count; region_index++)
        {
            s_model_region const * region = static_cast<s_model_region *>(tag_block_get_element_with_size(&model->runtime_regions, region_index, sizeof(s_model_region)));

            if (region->name == region_name)
            {
                result = region_index;
                break;
            }
        }
    }

    return result;
}

long model_find_permutation_by_name(long model_index, long region_index, long permutation_name)
{
    long result = NONE;

    if (model_index != NONE && region_index != NONE && permutation_name != _string_id_empty_string)
    {
        s_model_definition const * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));
        s_model_region const * region = static_cast<s_model_region *>(tag_block_get_element_with_size(&model->runtime_regions, region_index, sizeof(s_model_region)));

        for (long permutation_index = 0; permutation_index < region->permutations.count; permutation_index++)
        {
            s_model_permutation const * permutation = static_cast<s_model_permutation *>(tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(s_model_permutation)));

            if (permutation->name == permutation_name)
            {
                result = permutation_index;
                break;
            }
        }
    }

    return result;
}

long model_get_variant_name(long model_index, long variant_index)
{
    long result = NONE;

    if (model_index != NONE && variant_index != NONE)
    {
        s_model_definition const * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));
        s_model_variant const * variant = static_cast<s_model_variant *>(tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant)));

        result = variant->name;
    }

    return result;
}

void model_set_region_permutation_direct(long model_index, long region_index, long permutation_index, char * region_permutation_indices, object_region_information * region_information)
{
    assert_tag_debug_untracked_jul_11_2011(178, region_information);
    assert_tag_debug_untracked_jul_11_2011(179, region_index>=0 && region_index<MAXIMUM_REGIONS_PER_MODEL);
    assert_tag_debug_untracked_jul_11_2011(180, permutation_index==NONE || (permutation_index>=0 && permutation_index<MAXIMUM_PERMUTATIONS_PER_MODEL_REGION));

    if (permutation_index != NONE)
    {
        s_model_definition const * model_definition = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));
        s_model_region const * model_region = static_cast<s_model_region *>(tag_block_get_element_with_size(&model_definition->runtime_regions, region_index, sizeof(s_model_region)));

        assert_tag_debug_untracked_jul_11_2011(189, permutation_index < model_region->permutations.count);
    }

    region_permutation_indices[region_index] = static_cast<char>(permutation_index);
    region_information[region_index].variant_permutation_index = NONE;
    region_information[region_index].region_state = 0;
    region_information[region_index].region_state_properties = 0;
}

void model_instance_group_choose_instances(s_model_definition const * model, long instance_group_index, unsigned long * instance_bitfield)
{
    if (instance_group_index != NONE)
    {
        s_model_instance_group const * instance_group = static_cast<s_model_instance_group *>(tag_block_get_element_with_size(&model->instance_groups, instance_group_index, sizeof(s_model_instance_group)));
        float random_sample = _real_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 211, 0.0f, instance_group->total_probability);
        bool choose_all = instance_group->choice == _model_instance_group_choose_all_members;

        for (long member_index = 0; member_index < instance_group->member_list.count; member_index++)
        {
            s_model_instance_group_member const * member = static_cast<s_model_instance_group_member *>(tag_block_get_element_with_size(&instance_group->member_list, member_index, sizeof(s_model_instance_group_member)));

            if (choose_all || random_sample < member->probability)
            {
                if (member->subgroup_block_index != NONE)
                {
                    unsigned long subgroup_instance_bitfield[k_render_model_instance_bitfield_dword_count] = { 0, 0 };

                    model_instance_group_choose_instances(model, member->subgroup_block_index, subgroup_instance_bitfield);
                    assert_tag_debug_untracked_jul_11_2011(224, NUMBEROF(subgroup_instance_bitfield) == k_render_model_instance_bitfield_dword_count);

                    for (long long_index = 0; long_index < k_render_model_instance_bitfield_dword_count; long_index++)
                    {
                        instance_bitfield[long_index] |= subgroup_instance_bitfield[long_index];
                    }
                }

                for (long long_index = 0; long_index < k_render_model_instance_bitfield_dword_count; long_index++)
                {
                    instance_bitfield[long_index] |= member->instance_placement_mask[long_index];
                }

                if (!choose_all)
                {
                    break;
                }
            }
            else
            {
                random_sample -= member->probability;
            }
        }
    }
    else
    {
        memset(instance_bitfield, NONE, k_render_model_instance_bitfield_dword_count * sizeof(unsigned long));
    }
}

void model_instance_group_calculate_all_possible_instances(long model_index, long instance_group_index, unsigned long * instance_bitfield)
{
    if (instance_group_index != NONE)
    {
        s_model_definition const * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));

        if (instance_group_index != 0)
        {
            s_model_instance_group const * instance_group = static_cast<s_model_instance_group *>(tag_block_get_element_with_size(&model->instance_groups, instance_group_index, sizeof(s_model_instance_group)));

            for (long member_index = 0; member_index < instance_group->member_list.count; member_index++)
            {
                s_model_instance_group_member const * member = static_cast<s_model_instance_group_member *>(tag_block_get_element_with_size(&instance_group->member_list, member_index, sizeof(s_model_instance_group_member)));

                if (member->subgroup_block_index != NONE)
                {
                    model_instance_group_calculate_all_possible_instances(model_index, member->subgroup_block_index, instance_bitfield);
                }

                assert_tag_debug_untracked_jul_11_2011(265, NUMBEROF(member->instance_placement_mask) == k_render_model_instance_bitfield_dword_count);

                for (long long_index = 0; long_index < k_render_model_instance_bitfield_dword_count; long_index++)
                {
                    instance_bitfield[long_index] |= member->instance_placement_mask[long_index];
                }
            }
        }
    }
    else
    {
        memset(instance_bitfield, NONE, k_render_model_instance_bitfield_dword_count * sizeof(unsigned long));
    }
}

void model_select_initial_instances(long model_index, long variant_index, unsigned long * instance_bitfield)
{
    s_model_definition const * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));

    memset(instance_bitfield, 0, k_render_model_instance_bitfield_dword_count * sizeof(unsigned long));

    if (variant_index != NONE)
    {
        s_model_variant const * variant = static_cast<s_model_variant *>(tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant)));

        model_instance_group_choose_instances(model, variant->instance_group_index, instance_bitfield);
    }
}

void model_compute_instance_bitfield_visible(long model_index, char const * region_permutation_indices, unsigned long const * instance_bitfield_active, unsigned long * instance_bitfield_visible)
{
    s_model_definition const * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));
    render_model_definition const * render_model = static_cast<render_model_definition *>(tag_get(RENDER_MODEL_DEFINITION_TAG, model->render_model.index));

    memset(instance_bitfield_visible, 0, k_render_model_instance_bitfield_dword_count * sizeof(unsigned long));

    for (long region_index = 0; region_index < render_model->regions.count; region_index++)
    {
        if (region_permutation_indices[region_index] != NONE)
        {
            render_model_region const * region = static_cast<render_model_region *>(tag_block_get_element_with_size(&render_model->regions, region_index, sizeof(render_model_region)));
            render_model_permutation const * permutation = static_cast<render_model_permutation *>(tag_block_get_element_with_size(&region->permutations, region_permutation_indices[region_index], sizeof(render_model_permutation)));
            assert_tag_debug_untracked_jul_11_2011(315, NUMBEROF(permutation->instance_flags) == k_render_model_instance_bitfield_dword_count);

            for (long long_index = 0; long_index < k_render_model_instance_bitfield_dword_count; long_index++)
            {
                instance_bitfield_visible[long_index] = permutation->instance_flags[long_index] | instance_bitfield_visible[long_index];
            }
        }
    }

    for (long long_index = 0; long_index < k_render_model_instance_bitfield_dword_count; long_index++)
    {
        instance_bitfield_visible[long_index] &= instance_bitfield_active[long_index];
    }
}

void model_select_initial_permutation(
    long model_index,
    long variant_index,
    char * region_permutation_indices,
    object_region_information * region_information,
    c_flags<short, unsigned short, 16, s_default_enum_string_resolver> disabled_regions,
    s_model_customization_region_permutation const * model_customization_overrides,
    long model_customization_override_count)
{
    long region_index;
    s_model_definition const * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));

    assert_tag_debug_untracked_jul_11_2011(342, region_information);

    for (region_index = 0; region_index < model->runtime_regions.count; region_index++)
    {
        region_permutation_indices[region_index] = NONE;
        region_information[region_index].variant_permutation_index = NONE;
        region_information[region_index].region_state = 0;
        region_information[region_index].region_state_properties = 0;
    }

    for (region_index = 0; region_index < model->runtime_regions.count; region_index++)
    {
        s_model_region const * region = static_cast<s_model_region *>(tag_block_get_element_with_size(&model->runtime_regions, region_index, sizeof(s_model_region)));
        bool chose_permutation = false;
        s_model_permutation_possibility override_possibility = { 0 };

        for (long override_index = 0; override_index < model_customization_override_count; override_index++)
        {
            if (region->name == model_customization_overrides[override_index].region_name)
            {
                for (long permutation_index = 0; permutation_index < region->permutations.count; permutation_index++)
                {
                    s_model_permutation const * permutation = static_cast<s_model_permutation *>(tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(s_model_permutation)));

                    if (permutation->name == model_customization_overrides[override_index].permutation_name)
                    {
                        chose_permutation = true;
                        model_initialize_permutation(permutation_index, &override_possibility);
                        break;
                    }
                }

                if (!chose_permutation)
                {
                    generate_event(
                        _event_warning,
                        "objects: region '%s' was customized but permutation '%s' was not found.",
                        string_id_get_string_const(model_customization_overrides[override_index].region_name),
                        string_id_get_string_const(model_customization_overrides[override_index].permutation_name));
                }
                else
                {
                    break;
                }
            }
        }

        if (!chose_permutation)
        {
            long possibility_count = 0;
            s_model_permutation_possibility possibilities[MAXIMUM_PERMUTATIONS_PER_MODEL_REGION];

            if (variant_index != NONE)
            {
                s_model_variant const * variant = static_cast<s_model_variant *>(tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant)));
                long variant_region_index = model_find_variant_region_by_region_index(model_index, variant_index, region_index);

                if (variant_region_index != NONE)
                {
                    s_model_variant_region const * variant_region = static_cast<s_model_variant_region *>(tag_block_get_element_with_size(&variant->regions, variant_region_index, sizeof(s_model_variant_region)));

                    model_find_permutation_possibilities(variant_region, NONE, _model_state_default, 0, true, &possibility_count, NUMBEROF(possibilities), possibilities);
                }
            }

            if (possibility_count == 0)
            {
                for (long permutation_index = 0; permutation_index < region->permutations.count; permutation_index++)
                {
                    s_model_permutation const * permutation = static_cast<s_model_permutation *>(tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(s_model_permutation)));

                    if (!TEST_BIT(permutation->flags, _model_permutation_cannot_be_chosen_randomly_bit))
                    {
                        assert_tag_debug_untracked_jul_11_2011(418, possibility_count<NUMBEROF(possibilities));

                        model_initialize_permutation(permutation_index, &possibilities[possibility_count]);
                        possibility_count++;
                    }
                }

                if (possibility_count == 0 && region->permutations.count > 0)
                {
                    assert_tag_debug_untracked_jul_11_2011(427, possibility_count<NUMBEROF(possibilities));

                    model_initialize_permutation(0, &possibilities[possibility_count]);
                    possibility_count++;
                }
            }

            if (!disabled_regions.test(static_cast<short>(region_index)))
            {
                long chosen_possibility_index = model_select_permutation_possibility(possibility_count, possibilities);

                if (chosen_possibility_index != NONE)
                {
                    assert_tag_debug_untracked_jul_11_2011(441, chosen_possibility_index>=0 && chosen_possibility_index<possibility_count);

                    override_possibility = possibilities[chosen_possibility_index];
                    chose_permutation = true;
                }
            }
        }

        if (chose_permutation)
        {
            region_permutation_indices[region_index] = static_cast<char>(override_possibility.region_permutation_index);
            assert_tag_debug_untracked_jul_11_2011(451, region_permutation_indices[region_index]==NONE || (region_permutation_indices[region_index]>=0 && region_permutation_indices[region_index]<region->permutations.count));

            region_information[region_index].variant_permutation_index = static_cast<char>(override_possibility.variant_permutation_index);
            region_information[region_index].region_state_properties = static_cast<unsigned char>(override_possibility.state_property_flags);
            region_information[region_index].region_state = static_cast<char>(override_possibility.state);
        }
    }
}

void model_initialize_permutation(long permutation_index, s_model_permutation_possibility * possibility)
{
    possibility->region_permutation_index = permutation_index;
    possibility->variant_permutation_index = NONE;
    possibility->state = 0;
    possibility->state_property_flags = 0;
    possibility->probability = 1.0f;
}

bool model_set_state_or_property_per_region(
    long object_index,
    long model_index,
    long variant_index,
    long specified_region_index,
    long model_state,
    bool force_new_state,
    long property_flag_index,
    short region_property_flag_value_bit_vector,
    char * region_permutation_indices,
    object_region_information * region_information)
{
    s_model_definition const * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));
    bool set_state = false;

    assert_tag_debug_untracked_jul_11_2011(491, region_information);
    assert_tag_debug_untracked_jul_11_2011(492, model_state==NONE || (model_state>=0 && model_state<k_number_of_model_states));

    for (long region_index = 0; region_index < model->runtime_regions.count; region_index++)
    {
        s_model_region const * region = static_cast<s_model_region *>(tag_block_get_element_with_size(&model->runtime_regions, region_index, sizeof(s_model_region)));
        long desired_state = (model_state == NONE) ? region_information[region_index].region_state : model_state;
        long desired_state_flags = region_information[region_index].region_state_properties;

        if (property_flag_index != NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(503, property_flag_index>=0 && property_flag_index<k_number_of_model_state_property_flags);
            assert_tag_debug_untracked_jul_11_2011(504, region_index<MAXIMUM_REGIONS_PER_MODEL);

            SET_FLAG(desired_state_flags, property_flag_index, TEST_BIT(region_property_flag_value_bit_vector, region_index));
        }

        if ((desired_state >= region_information[region_index].region_state || force_new_state)
            && (region_permutation_indices[region_index] != NONE || force_new_state)
            && (specified_region_index == NONE || specified_region_index == region_index))
        {
            long variant_region_index = model_find_variant_region_by_region_index(model_index, variant_index, region_index);
            long possibility_count = 0;
            s_model_permutation_possibility possibilities[MAXIMUM_PERMUTATIONS_PER_MODEL_REGION];

            if (variant_region_index != NONE)
            {
                s_model_variant const * variant = static_cast<s_model_variant *>(tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant)));
                s_model_variant_region const * variant_region = static_cast<s_model_variant_region *>(tag_block_get_element_with_size(&variant->regions, variant_region_index, sizeof(s_model_variant_region)));

                model_find_permutation_possibilities(
                    variant_region,
                    region_information[region_index].variant_permutation_index,
                    desired_state,
                    desired_state_flags,
                    false,
                    &possibility_count,
                    NUMBEROF(possibilities),
                    possibilities);
            }

            {
                long possibility_index = model_select_permutation_possibility(possibility_count, possibilities);

                if (possibility_index != NONE)
                {
                    assert_tag_debug_untracked_jul_11_2011(533, VALID_INDEX(possibility_index, NUMBEROF(possibilities)));

                    s_model_permutation_possibility const * possibility = &possibilities[possibility_index];

                    assert_tag_debug_untracked_jul_11_2011(536, possibility_index>=0 && possibility_index<possibility_count);

                    region_permutation_indices[region_index] = static_cast<char>(possibility->region_permutation_index);

                    assert_tag_debug_untracked_jul_11_2011(539, region_permutation_indices[region_index]==NONE || (region_permutation_indices[region_index]>=0 && region_permutation_indices[region_index]<region->permutations.count));

                    region_information[region_index].variant_permutation_index = static_cast<char>(possibility->variant_permutation_index);
                    region_information[region_index].region_state = static_cast<char>(possibility->state);
                    region_information[region_index].region_state_properties = static_cast<unsigned char>(possibility->state_property_flags);
                    set_state = true;
                }
            }
        }
    }

    return set_state;
}

long model_find_region_by_physics_region_index(long model_index, long physics_model_region_index)
{
    long found_region_index;
    long region_index;
    long region_count;
    s_model_definition const * model;

    model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));
    region_count = model->runtime_regions.count;
    found_region_index = NONE;

    for (region_index = 0; region_index < region_count; region_index++)
    {
        s_model_region const * region = static_cast<s_model_region *>(tag_block_get_element_with_size(&model->runtime_regions, region_index, sizeof(s_model_region)));

        if (region->physics_region_index == physics_model_region_index)
        {
            found_region_index = region_index;
            break;
        }
    }

    return found_region_index;
}

void model_adjust_node_matrices_children_recursive(render_model_definition const * render_model, real_matrix4x3 const * adjustment_matrix, long root_node_index, long node_matrices_count, real_matrix4x3 * node_matrices)
{
    assert_tag_debug_untracked_jul_11_2011(617, render_model);
    assert_tag_debug_untracked_jul_11_2011(618, adjustment_matrix);
    assert_tag_debug_untracked_jul_11_2011(619, node_matrices);
    assert_tag_debug_untracked_jul_11_2011(620, VALID_INDEX(root_node_index, node_matrices_count));

    render_model_node const * parent_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&render_model->nodes, root_node_index, sizeof(render_model_node)));
    long node_index = parent_node->first_child_node_index;
    long jump_index = NONE;
    unsigned char jump_stack[MAXIMUM_NODES_PER_MODEL];

    while (node_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(630, VALID_INDEX(node_index, node_matrices_count));

        render_model_node const * node = static_cast<render_model_node *>(tag_block_get_element_with_size(&render_model->nodes, node_index, sizeof(render_model_node)));

        matrix4x3_multiply(adjustment_matrix, &node_matrices[node_index], &node_matrices[node_index]);

        node_index = NONE;

        if (node->next_sibling_node_index != NONE)
        {
            node_index = node->next_sibling_node_index;

            if (node->first_child_node_index != NONE)
            {
                jump_index++;
                assert_tag_debug_untracked_jul_11_2011(647, VALID_INDEX(jump_index, NUMBEROF(jump_stack)));

                jump_stack[jump_index] = static_cast<unsigned char>(node->first_child_node_index);
            }
        }
        else if (node->first_child_node_index != NONE)
        {
            node_index = node->first_child_node_index;
        }
        else if (jump_index >= 0)
        {
            assert_tag_debug_untracked_jul_11_2011(660, VALID_INDEX(jump_index, NUMBEROF(jump_stack)));

            node_index = jump_stack[jump_index];
            jump_index--;
        }
    }
}

void model_get_node_orientations(render_model_definition const * render_model, long node_orientation_count, real_orientation * node_orientations_out)
{
    assert_tag_debug_untracked_jul_11_2011(674, render_model);
    assert_tag_debug_untracked_jul_11_2011(675, node_orientations_out);
    assert_tag_debug_untracked_jul_11_2011(676, node_orientation_count>=render_model->nodes.count);
    assert_tag_debug_untracked_jul_11_2011(677, (((long)node_orientations_out) & 15) == 0);

    {
        long node_copy_count = (node_orientation_count > render_model->nodes.count) ? render_model->nodes.count : node_orientation_count;
        real_orientation const * node_orientations = static_cast<real_orientation *>(tag_block_get_range_with_size(&render_model->default_node_orientations, 0, node_copy_count, sizeof(real_orientation)));

        XMemCpy(node_orientations_out, node_orientations, node_copy_count * sizeof(real_orientation));
    }

    for (long overrun_node_index = render_model->nodes.count; overrun_node_index < node_orientation_count; overrun_node_index++)
    {
        XMemCpy(&node_orientations_out[overrun_node_index], global_identity_orientation, sizeof(real_orientation));
    }
}

void model_node_matrices_from_orientations(
    render_model_definition const * render_model,
    long node_matrices_count,
    real_matrix4x3 * node_matrices,
    long node_orientations_count,
    real_orientation const * node_orientations,
    real_point3d const * origin,
    vector3d const * forward,
    vector3d const * up)
{
    assert_tag_debug_untracked_jul_11_2011(714, render_model);
    assert_tag_debug_untracked_jul_11_2011(715, node_matrices);
    assert_tag_debug_untracked_jul_11_2011(716, node_orientations);
    assert_tag_debug_untracked_jul_11_2011(717, origin);
    assert_tag_debug_untracked_jul_11_2011(718, forward);
    assert_tag_debug_untracked_jul_11_2011(719, up);
    assert_tag_debug_untracked_jul_11_2011(721, node_matrices_count==render_model->nodes.count);
    assert_tag_debug_untracked_jul_11_2011(722, node_orientations_count==render_model->nodes.count);

    real_matrix4x3 root_matrix;
    matrix4x3_from_point_and_vectors(&root_matrix, origin, forward, up);

    if (render_model->nodes.count > 0)
    {
        long node_stack[MAXIMUM_NODES_PER_MODEL];
        long read_index = 0;
        long write_index = 0;

        node_stack[write_index++] = 0;

        while (read_index != write_index)
        {
            assert_tag_debug_untracked_jul_11_2011(736, VALID_INDEX(read_index, NUMBEROF(node_stack)));

            long node_index = node_stack[read_index++];
            render_model_node const * node = static_cast<render_model_node *>(tag_block_get_element_with_size(&render_model->nodes, node_index, sizeof(render_model_node)));
            real_matrix4x3 const * parent_matrix = (node_index == MODEL_ROOT_NODE_INDEX) ? &root_matrix : &node_matrices[node->parent_node_index];

            matrix4x3_apply_orientation(parent_matrix, &node_orientations[node_index], &node_matrices[node_index]);

            if (node->next_sibling_node_index != NONE)
            {
                assert_tag_debug_untracked_jul_11_2011(745, write_index<NUMBEROF(node_stack));

                node_stack[write_index++] = node->next_sibling_node_index;
            }

            if (node->first_child_node_index != NONE)
            {
                assert_tag_debug_untracked_jul_11_2011(751, write_index<NUMBEROF(node_stack));

                node_stack[write_index++] = node->first_child_node_index;
            }
        }
    }
}

real_matrix4x3 const * model_get_default_inverse_matrix(render_model_definition const * render_model, long node_index)
{
    assert_tag_debug_untracked_jul_11_2011(764, render_model);

    return &static_cast<render_model_node *>(tag_block_get_element_with_size(&render_model->nodes, node_index, sizeof(render_model_node)))->default_inverse_matrix;
}

long model_find_node(long model_index, long name)
{
    long result = NONE;

    if (model_index != NONE)
    {
        s_model_definition const * model_definition = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));

        for (long node_index = 0; node_index < model_definition->runtime_nodes.count; node_index++)
        {
            s_model_node const * node = static_cast<s_model_node *>(tag_block_get_element_with_size(&model_definition->runtime_nodes, node_index, sizeof(s_model_node)));

            if (node->name == name)
            {
                result = node_index;
                break;
            }
        }
    }

    return result;
}

long model_find_node(long model_index, char const * name)
{
    assert_tag_debug_untracked_jul_11_2011(799, name);

    return model_find_node(model_index, string_id_retrieve(name));
}

long model_find_node_from_list(long model_index, char const ** names)
{
    long node_index = NONE;

    for (long name_index = 0; node_index == NONE && names[name_index] != NULL; name_index++)
    {
        char const * current_name = names[name_index];

        node_index = model_find_node(model_index, current_name);
    }

    return node_index;
}

long model_find_variant_region_by_region_index(long model_index, long variant_index, long region_index)
{
    long variant_region_index = NONE;

    if (model_index != NONE && variant_index != NONE && region_index != NONE)
    {
        s_model_definition const * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));
        s_model_variant const * variant = static_cast<s_model_variant *>(tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant)));

        assert_tag_debug_untracked_jul_11_2011(839, region_index>=0 && region_index<model->runtime_regions.count);

        variant_region_index = variant->runtime_variant_region_indices[region_index];
    }

    return variant_region_index;
}

void model_find_permutation_possibilities(
    s_model_variant_region const * variant_region,
    long required_variant_permutation_index,
    long model_state,
    long state_property_flags,
    bool allow_random_selection,
    long * possibility_count,
    long maximum_possibility_count,
    s_model_permutation_possibility * possibilities)
{
    long variant_permutation_index;
    long tries = 1;

    assert_tag_debug_untracked_jul_11_2011(862, variant_region);
    assert_tag_debug_untracked_jul_11_2011(863, possibility_count);
    assert_tag_debug_untracked_jul_11_2011(864, *possibility_count <= maximum_possibility_count);
    assert_tag_debug_untracked_jul_11_2011(865, possibilities);

    while (tries--)
    {
        for (variant_permutation_index = 0; variant_permutation_index < variant_region->permutations.count; variant_permutation_index++)
        {
            if (required_variant_permutation_index == NONE || required_variant_permutation_index == variant_permutation_index)
            {
                s_model_variant_permutation const * variant_permutation = static_cast<s_model_variant_permutation *>(tag_block_get_element_with_size(&variant_region->permutations, variant_permutation_index, sizeof(s_model_variant_permutation)));
                bool found_possibility = false;
                long region_permutation_index = NONE;
                long local_model_state = model_state;
                unsigned char local_state_property_flags = static_cast<unsigned char>(state_property_flags);

                if (allow_random_selection && variant_permutation->states.count > 0)
                {
                    float total_probability = 0.0f;
                    float random_sample;
                    float accumulation = 0.0f;

                    for (long variant_state_index = 0; variant_state_index < variant_permutation->states.count; variant_state_index++)
                    {
                        s_model_variant_state const * variant_state = static_cast<s_model_variant_state *>(tag_block_get_element_with_size(&variant_permutation->states, variant_state_index, sizeof(s_model_variant_state)));

                        total_probability += variant_state->initial_probability;
                    }

                    if (total_probability > 0.0f)
                    {
                        random_sample = _real_random(get_random_seed_address(), "random permutation selection", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 899) * total_probability;

                        for (long variant_state_index = 0; variant_state_index < variant_permutation->states.count; variant_state_index++)
                        {
                            s_model_variant_state const * variant_state = static_cast<s_model_variant_state *>(tag_block_get_element_with_size(&variant_permutation->states, variant_state_index, sizeof(s_model_variant_state)));

                            accumulation += variant_state->initial_probability;

                            if (random_sample < accumulation)
                            {
                                region_permutation_index = variant_state->runtime_permutation_index;
                                local_model_state = variant_state->state;
                                local_state_property_flags = variant_state->state_property_flags;
                                found_possibility = true;
                                break;
                            }
                        }
                    }

                    if (!found_possibility)
                    {
                        region_permutation_index = variant_permutation->runtime_permutation_index;
                        found_possibility = true;
                    }
                }
                else if (model_state == _model_state_default && state_property_flags == 0)
                {
                    region_permutation_index = variant_permutation->runtime_permutation_index;
                    found_possibility = true;
                }
                else
                {
                    for (long variant_state_index = 0; variant_state_index < variant_permutation->states.count; variant_state_index++)
                    {
                        s_model_variant_state const * variant_state = static_cast<s_model_variant_state *>(tag_block_get_element_with_size(&variant_permutation->states, variant_state_index, sizeof(s_model_variant_state)));

                        if (variant_state->state == model_state && variant_state->state_property_flags == state_property_flags)
                        {
                            region_permutation_index = variant_state->runtime_permutation_index;
                            found_possibility = true;
                            break;
                        }
                    }
                }

                if (found_possibility && *possibility_count < maximum_possibility_count)
                {
                    possibilities[*possibility_count].region_permutation_index = region_permutation_index;
                    possibilities[*possibility_count].variant_permutation_index = variant_permutation_index;
                    possibilities[*possibility_count].state = local_model_state;
                    possibilities[*possibility_count].state_property_flags = local_state_property_flags;
                    possibilities[*possibility_count].probability = variant_permutation->probability;
                    (*possibility_count)++;
                }
            }
        }

        if (*possibility_count == 0 && state_property_flags != 0)
        {
            tries++;
            state_property_flags = 0;
        }
    }
}

long model_select_permutation_possibility(long possibility_count, s_model_permutation_possibility const * possibilities)
{
    long possibility_index = NONE;

    assert_tag_debug_untracked_jul_11_2011(989, possibility_count==0 || possibilities!=NULL);

    if (possibility_count == 0)
    {
        possibility_index = NONE;
    }
    else if (possibility_count == 1)
    {
        possibility_index = 0;
    }
    else if (possibility_count > 1)
    {
        float p;
        float cumulative_probability;
        long index;
        float probability_sum = 0.0f;

        for (index = 0; index < possibility_count; index++)
        {
            probability_sum += possibilities[index].probability;
        }

        p = _real_random(get_random_seed_address(), "model-permutation", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1016) * probability_sum;
        cumulative_probability = 0.0f;

        for (index = 0; index < possibility_count; index++)
        {
            cumulative_probability += possibilities[index].probability;

            if (p <= cumulative_probability || index == possibility_count - 1)
            {
                possibility_index = index;
                break;
            }
        }
    }

    return possibility_index;
}

bool model_has_animation(long model_index)
{
    s_model_definition const * model_definition = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));

    bool has_animation = model_definition->animation.index != NONE;
    return has_animation;
}

render_model_definition * model_get_render_model(long model_index)
{
    render_model_definition * render_model = NULL;
    s_model_definition const * model_definition = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));

    if (model_definition->render_model.index != NONE)
    {
        render_model = static_cast<render_model_definition *>(tag_get(RENDER_MODEL_DEFINITION_TAG, model_definition->render_model.index));
    }

    return render_model;
}

long model_get_animation_graph_index(long model_index)
{
    s_model_definition const * model_definition = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, model_index));

    return model_definition->animation.index;
}

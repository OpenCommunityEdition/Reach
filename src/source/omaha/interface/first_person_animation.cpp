/* ---------- headers */

#include "omaha\interface\first_person_animation.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\animations\animation.h"
#include "omaha\animations\animation_graph.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\animations\mixing_board\channels\animation_channel.h"
#include "omaha\animations\mixing_board\channels\pose_blend_channel.h"
#include "omaha\animations\mixing_board\mixing_board.h"
#include "omaha\animations\mixing_board\mixing_board_definition.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\players.h"
#include "omaha\interface\first_person_weapons.h"
#include "omaha\items\weapons.h"
#include "omaha\objects\object_animation.h"
#include "omaha\objects\objects.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\unit_animation.h"

/* ---------- constants */

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\first_person_animation.cpp"

#define event(level, ...) \
    do { \
        static volatile long x_event_category_index = -1; \
        s_event_properties properties = { (level), 0, x_event_category_index }; \
        if (event_query(&properties)) \
        { \
            long event_id = event_process(&properties, __VA_ARGS__); \
            if (properties.category_index == -1) \
            { \
                event_store_category(event_id, &x_event_category_index); \
            } \
        } \
    } while (0)

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void first_person_animation_update_data_driven_mixing_board(
    long weapon_index,
    e_output_user_index output_user_index,
    long weapon_slot,
    c_animation_manager const * animation_manager,
    c_mixing_board_index mixing_board_type)
{
    assert_tag_debug_untracked_jul_11_2011(25, weapon_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(26, VALID_INDEX(output_user_index, k_number_of_output_users));
    assert_tag_debug_untracked_jul_11_2011(27, weapon_slot!=NONE);
    assert_tag_debug_untracked_jul_11_2011(28, animation_manager);
    assert_tag_debug_untracked_jul_11_2011(29, VALID_INDEX(mixing_board_type, k_total_mixing_board_indices));

    long mixing_board_address = NONE;
    if (mixing_board_type == _mixing_board_interpolation)
    {
        mixing_board_address = animation_manager->get_interpolation_mixing_board_address();
    }
    else
    {
        mixing_board_address = animation_manager->get_mixing_board_address();
    }

    c_mixing_board_component_iterator iterator;
    c_mixing_board_definition const * mixing_board_definition = get_mixing_board_definition(k_data_driven_mixing_board_definition);

    c_pose_blend_channel * pose_blend_channel = NULL;
    iterator.setup(mixing_board_address, mixing_board_definition, _mixing_board_pose_blend_channel);
    while (iterator.next())
    {
        if (iterator.get(reinterpret_cast<c_channel_base **>(&pose_blend_channel)) &&
            pose_blend_channel->valid() &&
            pose_blend_channel->get_blend_screen_index() != NONE)
        {
            first_person_animation_update_data_driven_blend_screen(
                weapon_index,
                output_user_index,
                weapon_slot,
                animation_manager,
                pose_blend_channel);
        }
    }

    c_animation_channel * animation_channel = NULL;
    iterator.setup(mixing_board_address, mixing_board_definition, _mixing_board_animation_channel);
    while (iterator.next())
    {
        if (iterator.get(reinterpret_cast<c_channel_base **>(&animation_channel)) &&
            animation_channel->valid() &&
            animation_channel->get_function_overlay_index() != NONE)
        {
            object_animation_update_data_driven_function_overlay(
                weapon_index,
                animation_manager,
                animation_channel,
                (weapon_slot == 0)
                    ? first_person_primary_animation_event_callback
                    : first_person_secondary_animation_event_callback,
                output_user_index);
        }
    }
}

void first_person_animation_update_data_driven_blend_screen(
    long weapon_index,
    e_output_user_index output_user_index,
    long weapon_slot,
    c_animation_manager const * animation_manager,
    c_pose_blend_channel * pose_blend_channel)
{
    assert_tag_debug_untracked_jul_11_2011(96, weapon_index);
    assert_tag_debug_untracked_jul_11_2011(97, VALID_INDEX(output_user_index, k_number_of_output_users));
    assert_tag_debug_untracked_jul_11_2011(98, weapon_slot!=NONE);
    assert_tag_debug_untracked_jul_11_2011(99, animation_manager);
    assert_tag_debug_untracked_jul_11_2011(100, pose_blend_channel);
    assert_tag_debug_untracked_jul_11_2011(101, pose_blend_channel->valid());
    assert_tag_debug_untracked_jul_11_2011(102, pose_blend_channel->get_blend_screen_index()!=NONE);

    s_new_animation_blend_screen const * blend_screen = static_cast<s_new_animation_blend_screen const *>(
        tag_block_get_element_with_size(
            &pose_blend_channel->get_graph()->definitions.dda_blend_screens,
            pose_blend_channel->get_blend_screen_index(),
            sizeof(s_new_animation_blend_screen)));

    c_mixing_board_slider * weight_slider = pose_blend_channel->get_channel_slider();
    c_short_fixed_unit slider_value = animation_manager->get_slider_value_from_chain(weight_slider);

    float weight = 1.0f;
    weight = first_person_animation_get_weight_value(
        weapon_index,
        output_user_index,
        weapon_slot,
        animation_manager,
        pose_blend_channel->get_graph_index(),
        blend_screen->blend_weight_source,
        blend_screen->weight_source_object_function);
    weight_slider->snap_to_position(weight);

    euler_angles2d angles;
    angles.yaw = 0.0f;
    angles.pitch = 0.0f;
    angles.yaw = first_person_animation_get_variable_value(
        weapon_index,
        output_user_index,
        weapon_slot,
        pose_blend_channel->get_graph_index(),
        blend_screen->blend_yaw_source,
        blend_screen->yaw_source_object_function);
    angles.pitch = first_person_animation_get_variable_value(
        weapon_index,
        output_user_index,
        weapon_slot,
        pose_blend_channel->get_graph_index(),
        blend_screen->blend_pitch_source,
        blend_screen->pitch_source_object_function);
    pose_blend_channel->set_euler_angles(angles);
}

float first_person_animation_get_variable_value(
    long weapon_index,
    e_output_user_index output_user_index,
    long weapon_slot,
    long graph_index,
    e_animation_blend_screen_variable_source variable_source,
    long function_name)
{
    assert_tag_debug_untracked_jul_11_2011(158, weapon_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(159, VALID_INDEX(output_user_index, k_number_of_output_users));
    assert_tag_debug_untracked_jul_11_2011(160, weapon_slot!=NONE);
    assert_tag_debug_untracked_jul_11_2011(161, graph_index!=NONE);

    float result = 0.0f;
    switch (variable_source)
    {
    case _animation_blend_screen_variable_source_none:
        result = 0.0f;
        break;

    case _animation_blend_screen_variable_source_object_function:
        object_get_function_value(weapon_index, function_name, graph_index, &result);
        break;

    case _animation_blend_screen_variable_source_acceleration_yaw:
    case _animation_blend_screen_variable_source_acceleration_pitch:
        {
            long owner_unit_index = weapon_get_owner_unit_index(weapon_index);
            if (owner_unit_index != NONE)
            {
                result = unit_animation_get_variable_value(owner_unit_index, graph_index, variable_source, function_name, NONE, NULL);
            }
        }
        break;

    case _animation_blend_screen_variable_source_aim_pitch:
    case _animation_blend_screen_variable_source_look_pitch:
    case _animation_blend_screen_variable_source_fp_pitch:
        result = first_person_weapon_get_pitch(output_user_index);
        break;

    case _animation_blend_screen_variable_source_aim_yaw:
    case _animation_blend_screen_variable_source_look_yaw:
    case _animation_blend_screen_variable_source_fp_turn:
        result = first_person_weapon_get_turn(output_user_index);
        break;

    case _animation_blend_screen_variable_source_owner_variable_41:
    case _animation_blend_screen_variable_source_owner_variable_42:
        {
            long owner_unit_index = weapon_get_owner_unit_index(weapon_index);
            if (owner_unit_index != NONE)
            {
                result = unit_animation_get_variable_value(owner_unit_index, graph_index, variable_source, function_name, NONE, NULL);
            }
        }
        break;

    default:
        event(_event_error, "animation:first_person: update is trying to use an unsupported variable source '%d'", variable_source);
        break;
    }

    return result;
}

float first_person_animation_get_weight_value(
    long weapon_index,
    e_output_user_index output_user_index,
    long weapon_slot,
    c_animation_manager const * animation_manager,
    long graph_index,
    e_animation_blend_screen_weight_source weight_source,
    long function_name)
{
    assert_tag_debug_untracked_jul_11_2011(249, weapon_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(250, VALID_INDEX(output_user_index, k_number_of_output_users));
    assert_tag_debug_untracked_jul_11_2011(251, weapon_slot!=NONE);
    assert_tag_debug_untracked_jul_11_2011(252, graph_index!=NONE);

    float result = 0.0f;
    switch (weight_source)
    {
    case _animation_blend_screen_weight_source_none:
        result = 1.0f;
        break;

    case _animation_blend_screen_weight_source_object_function:
        object_get_function_value(weapon_index, function_name, graph_index, &result);
        break;

    case _animation_blend_screen_weight_source_acceleration_magnitude:
        {
            long owner_unit_index = weapon_get_owner_unit_index(weapon_index);
            if (owner_unit_index != NONE)
            {
                result = unit_animation_get_weight_value(owner_unit_index, graph_index, weight_source, function_name);
            }
        }
        break;

    case _animation_blend_screen_weight_source_animation_function_0:
    case _animation_blend_screen_weight_source_animation_function_1:
    case _animation_blend_screen_weight_source_animation_function_2:
    case _animation_blend_screen_weight_source_animation_function_3:
        {
            bool found = false;
            c_animation_channel const * state_channel = animation_manager->get_state_channel();
            if (state_channel != NULL)
            {
                c_model_animation const * animation = state_channel->get_animation();
                if (animation != NULL)
                {
                    long frame_position = static_cast<long>(state_channel->get_frame_position());
                    for (long index = 0; index < animation->get_object_functions().count; index++)
                    {
                        s_animation_object_function const * object_function = static_cast<s_animation_object_function const *>(
                            tag_block_get_element_with_size(&animation->get_object_functions(), index, sizeof(s_animation_object_function)));
                        switch (weight_source)
                        {
                        case _animation_blend_screen_weight_source_animation_function_0:
                            found = (object_function->function_type == 0);
                            break;
                        case _animation_blend_screen_weight_source_animation_function_1:
                            found = (object_function->function_type == 1);
                            break;
                        case _animation_blend_screen_weight_source_animation_function_2:
                            found = (object_function->function_type == 2);
                            break;
                        case _animation_blend_screen_weight_source_animation_function_3:
                            found = (object_function->function_type == 3);
                            break;
                        default:
                            found = false;
                            break;
                        }

                        if (found)
                        {
                            if (frame_position < object_function->start_frame)
                            {
                                result = object_function->function.evaluate_scalar(0.0f, 1.0f);
                            }
                            else if (frame_position > object_function->start_frame + object_function->frame_count)
                            {
                                result = object_function->function.evaluate_scalar(1.0f, 1.0f);
                            }
                            else
                            {
                                float eval_percent = (static_cast<float>(frame_position) - static_cast<float>(object_function->start_frame)) / static_cast<float>(object_function->frame_count);
                                assert_tag_debug_untracked_jul_11_2011(339, eval_percent>=0.0f && eval_percent<=1.0f);
                                result = object_function->function.evaluate_scalar(eval_percent, 1.0f);
                            }
                            break;
                        }
                    }
                }
            }
            if (!found)
            {
                result = 1.0f;
            }
        }
        break;

    default:
        event(_event_error, "animation:first_person: update is trying to use an unsupported weight source '%d'", weight_source);
        break;
    }

    return result;
}

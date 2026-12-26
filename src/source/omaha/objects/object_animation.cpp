#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\object_animation.cpp"

/* ---------- headers */

#include "omaha\objects\object_animation.h"

#include <string.h>
#include <time.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\animations\animation_definitions.h"
#include "omaha\animations\animation_graph.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\animations\mixing_board\mixing_board.h"
#include "omaha\animations\mixing_board\channels\animation_channel.h"
#include "omaha\animations\mixing_board\channels\pose_blend_channel.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

static float const k_data_driven_blend_time = 0.5f;

#define animation_capture_warning(...) \
    do { \
        static volatile long x_event_category_index = -1; \
        s_event_properties properties = { _event_warning, 0, x_event_category_index }; \
        if (event_query(&properties)) \
        { \
            long event_id = event_process(&properties, __VA_ARGS__); \
            if (properties.category_index == -1) \
                event_store_category(event_id, &x_event_category_index); \
        } \
    } while (0)

/* ---------- prototypes */

extern bool cinematic_object_get_name_from_object_index(long object_index, char * name, long size);
extern void object_animation_callback(s_animation_event_data const * event_data, long user_data);
extern bool object_get_function_value(long object_index, long function_name, long graph_index, float * value);

/* ---------- globals */

long animation_capture_target_object_index = NONE;
long animation_capture_origin_object_index = NONE;
long animation_capture_origin_cutscene_flag_index = NONE;
long animation_capture_frame_count_file_position = NONE;
s_file_reference animation_capture_file;
long animation_capture_origin_name;
bool animation_capture_currently_recording;
long animation_capture_current_frame;
char animation_capture_file_name[64];

/* ---------- public code */

void object_animation_update_data_driven_mixing_board(long object_index, c_animation_manager const * animation_manager, c_mixing_board_index mixing_board_type)
{
    assert_tag_debug_untracked_jul_11_2011(45, object_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(46, animation_manager);
    assert_tag_debug_untracked_jul_11_2011(47, VALID_INDEX(mixing_board_type, k_total_mixing_board_indices));

    long mixing_board_address = NONE;
    if (mixing_board_type == _mixing_board_interpolation)
        mixing_board_address = animation_manager->get_interpolation_mixing_board_address();
    else
        mixing_board_address = animation_manager->get_mixing_board_address();

    c_mixing_board_component_iterator iterator;
    c_mixing_board_definition const * definition = get_mixing_board_definition(k_data_driven_mixing_board_definition);
    c_pose_blend_channel * pose_blend_channel = NULL;
    iterator.setup(mixing_board_address, definition, _mixing_board_pose_blend_channel);
    while (iterator.next())
    {
        if (iterator.get(reinterpret_cast<c_channel_base **>(&pose_blend_channel)) &&
            pose_blend_channel->valid() && pose_blend_channel->get_blend_screen_index() != NONE)
        {
            object_animation_update_data_driven_blend_screen(object_index, animation_manager, pose_blend_channel);
        }
    }

    c_animation_channel * animation_channel = NULL;
    iterator.setup(mixing_board_address, definition, _mixing_board_animation_channel);
    while (iterator.next())
    {
        if (iterator.get(reinterpret_cast<c_channel_base **>(&animation_channel)) &&
            animation_channel->valid() && animation_channel->get_function_overlay_index() != NONE)
        {
            object_animation_update_data_driven_function_overlay(object_index, animation_manager, animation_channel, object_animation_callback, object_index);
        }
    }
}

void object_animation_update_data_driven_blend_screen(long object_index, c_animation_manager const * animation_manager, c_pose_blend_channel * pose_blend_channel)
{
    assert_tag_debug_untracked_jul_11_2011(110, animation_manager);
    assert_tag_debug_untracked_jul_11_2011(111, pose_blend_channel);
    assert_tag_debug_untracked_jul_11_2011(112, pose_blend_channel->valid());
    assert_tag_debug_untracked_jul_11_2011(113, pose_blend_channel->get_blend_screen_index()!=NONE);

    s_new_animation_blend_screen const * blend_screen = static_cast<s_new_animation_blend_screen const *>(tag_block_get_element_with_size(
        &pose_blend_channel->get_graph()->definitions.dda_blend_screens, pose_blend_channel->get_blend_screen_index(), sizeof(s_new_animation_blend_screen)));
    c_mixing_board_slider * slider = pose_blend_channel->get_channel_slider();
    c_short_fixed_unit slider_value = animation_manager->get_slider_value_from_chain(slider);
    if (blend_screen->weight_source_object_function)
    {
        float weight = 1.0f;
        object_get_function_value(object_index, blend_screen->weight_source_object_function, pose_blend_channel->get_graph_index(), &weight);
        slider->snap_to_position(weight);
    }
    else if (slider_value == 0)
    {
        slider->move_to_target(_slider_target_on, _movement_pattern_full_ease_in_and_out, k_data_driven_blend_time);
    }

    euler_angles2d angles;
    angles.yaw = 0.0f;
    angles.pitch = 0.0f;
    if (blend_screen->yaw_source_object_function)
        object_get_function_value(object_index, blend_screen->yaw_source_object_function, pose_blend_channel->get_graph_index(), &angles.yaw);
    if (blend_screen->pitch_source_object_function)
        object_get_function_value(object_index, blend_screen->pitch_source_object_function, pose_blend_channel->get_graph_index(), &angles.pitch);
    pose_blend_channel->set_euler_angles(angles);
}

void object_animation_update_data_driven_function_overlay(long object_index, c_animation_manager const * animation_manager, c_animation_channel * animation_channel,
    void (*callback)(s_animation_event_data const *, long), long user_data)
{
    assert_tag_debug_untracked_jul_11_2011(171, animation_manager);
    assert_tag_debug_untracked_jul_11_2011(172, animation_channel);
    assert_tag_debug_untracked_jul_11_2011(173, animation_channel->valid());
    assert_tag_debug_untracked_jul_11_2011(174, animation_channel->get_function_overlay_index()!=NONE);

    s_new_animation_function_overlay const * function_overlay = static_cast<s_new_animation_function_overlay const *>(tag_block_get_element_with_size(
        &animation_channel->get_graph()->definitions.dda_function_overlays, animation_channel->get_function_overlay_index(), sizeof(s_new_animation_function_overlay)));
    c_mixing_board_slider * slider = animation_channel->get_channel_slider();
    c_short_fixed_unit slider_value = animation_manager->get_slider_value_from_chain(slider);
    if (function_overlay->blend_weight_object_function)
    {
        float weight = 1.0f;
        object_get_function_value(object_index, function_overlay->blend_weight_object_function, animation_channel->get_graph_index(), &weight);
        slider->snap_to_position(weight);
    }
    else if (slider_value == 0)
    {
        slider->move_to_target(_slider_target_on, _movement_pattern_full_ease_in_and_out, k_data_driven_blend_time);
    }

    if (function_overlay->frame_ratio_object_function)
    {
        float playback_ratio = animation_channel->get_playback_ratio();
        object_get_function_value(object_index, function_overlay->frame_ratio_object_function, animation_channel->get_graph_index(), &playback_ratio);
        long frame_count = animation_channel->get_frame_count();
        if (frame_count > 0)
            playback_ratio *= static_cast<float>(frame_count - 1) / static_cast<float>(frame_count);
        animation_channel->update_to_playback_ratio(playback_ratio, animation_manager, callback, user_data);
    }
    else if (function_overlay->playback_speed_object_function)
    {
        float playback_speed = 1.0f;
        object_get_function_value(object_index, function_overlay->playback_speed_object_function, animation_channel->get_graph_index(), &playback_speed);
        if (function_overlay->flags.test(_animation_function_overlay_strict_looping_bit))
        {
            long frame_count = animation_channel->get_frame_count();
            if (frame_count > 0)
            {
                float playback_ratio = animation_channel->get_playback_ratio();
                float last_frame_ratio = static_cast<float>(frame_count - 1) / static_cast<float>(frame_count);
                if (playback_ratio > last_frame_ratio)
                {
                    playback_ratio -= last_frame_ratio;
                    animation_channel->update_to_playback_ratio(playback_ratio, animation_manager, callback, user_data);
                }
            }
        }
        animation_channel->set_playback_speed(playback_speed);
    }
}

void object_animation_capture_set_target_object(long object_index)
{
    animation_capture_target_object_index = object_index;
}

void object_animation_capture_set_target_player(long player_index)
{
    long object_index = NONE;
    if (player_index != NONE)
    {
        player_datum const * player = player_get(player_index);
        object_index = player->unit_index;
    }
    object_animation_capture_set_target_object(object_index);
    if (animation_capture_target_object_index == NONE)
        animation_capture_warning("objects:animation_capture: failed to set an object index from player index (%d)", player_index);
}

void object_animation_capture_set_target_input_user(e_input_user_index user_index)
{
    long player_index = player_mapping_get_player_by_input_user(user_index);
    object_animation_capture_set_target_player(player_index);
    if (animation_capture_target_object_index == NONE)
        animation_capture_warning("objects:animation_capture: failed to set an object index from input user (%d)", user_index);
}

void object_animation_capture_set_file_name(char const * file_name)
{
    csnzprintf(animation_capture_file_name, sizeof(animation_capture_file_name), "%s", file_name);
}

void object_animation_capture_set_origin_name(long name)
{
    bool found = false;
    animation_capture_origin_name = name;
    animation_capture_origin_object_index = NONE;
    animation_capture_origin_cutscene_flag_index = NONE;
    if (!name)
        found = true;
    else
    {
        c_object_iterator<object_datum> iterator;
        iterator.begin(_object_mask_all, 0);
        while (iterator.next() && !found)
        {
            object_datum const * object = iterator.get_datum();
            if (object->object.name_index != NONE)
            {
                scenario_object_name const * object_name = static_cast<scenario_object_name const *>(tag_block_get_element_with_size(
                    &global_scenario_get()->object_names, object->object.name_index, sizeof(scenario_object_name)));
                if (name == object_name->name)
                {
                    animation_capture_origin_object_index = iterator.get_index();
                    found = true;
                }
            }
            else
            {
                char cinematic_name[32];
                if (cinematic_object_get_name_from_object_index(iterator.get_index(), cinematic_name, sizeof(cinematic_name)) &&
                    !strcmp(cinematic_name, string_id_get(name)))
                {
                    animation_capture_origin_object_index = iterator.get_index();
                    found = true;
                }
            }
        }

        if (!found)
        {
            for (long flag_index = 0; flag_index < global_scenario_get()->cutscene_flags.count; ++flag_index)
            {
                scenario_cutscene_flag const * flag = static_cast<scenario_cutscene_flag const *>(tag_block_get_element_with_size(
                    &global_scenario_get()->cutscene_flags, flag_index, sizeof(scenario_cutscene_flag)));
                if (flag->name == name)
                {
                    animation_capture_origin_cutscene_flag_index = flag_index;
                    found = true;
                }
            }
        }
    }

    if (!found)
    {
        animation_capture_warning("objects:animation_capture: failed to find an origin object named '%s'", string_id_get(name));
        animation_capture_origin_name = NONE;
    }
}

void object_animation_capture_start_recording(void)
{
    if (!animation_capture_currently_recording)
    {
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next())
        {
            player_datum const * player = iterator.get_datum();
            if (player->unit_index != NONE)
            {
                long object_index = object_get_ultimate_parent(player->unit_index);
                object_animation_capture_set_target_object(object_index);
                break;
            }
        }

        if (animation_capture_target_object_index != NONE)
        {
            object_datum const * object = static_cast<object_datum const *>(object_try_and_get(animation_capture_target_object_index));
            if (object)
            {
                c_animation_manager const * animation_manager = static_cast<c_animation_manager const *>(object_header_block_get(animation_capture_target_object_index, &object->object.animation));
                if (animation_manager)
                {
                    c_model_animation_graph const * graph = animation_manager->get_graph();
                    if (graph)
                    {
                        if (object_animation_capture_begin_file())
                        {
                            animation_capture_current_frame = 0;
                            animation_capture_currently_recording = true;
                        }
                    }
                    else
                        animation_capture_warning("objects:animation_capture: failed to get an animation graph for object '%s' to write out capture", object_describe(animation_capture_target_object_index));
                }
                else
                    animation_capture_warning("objects:animation_capture: failed to get an animation manager for object '%s' to write out capture", object_describe(animation_capture_target_object_index));
            }
            else
                animation_capture_warning("objects:animation_capture: failed to retrieve object index (%d) to write out capture", animation_capture_target_object_index);
        }
        else
            animation_capture_warning("objects:animation_capture: tried to start a recording session with no valid target object");
    }
    else
        animation_capture_warning("objects:animation_capture: tried to start a recording session when one is already active");
}

bool object_animation_capture_begin_file(void)
{
    bool result = false;
    object_datum const * object = static_cast<object_datum const *>(object_get(animation_capture_target_object_index));
    c_animation_manager const * animation_manager = static_cast<c_animation_manager const *>(object_header_block_get(animation_capture_target_object_index, &object->object.animation));
    assert_tag_debug_untracked_jul_11_2011(419, animation_manager);
    c_model_animation_graph const * graph = animation_manager->get_graph();
    assert_tag_debug_untracked_jul_11_2011(421, graph);

    long const k_maximum_file_name_size = 256;
    char file_name[k_maximum_file_name_size];
    if (animation_capture_file_name[0])
        csnzprintf(file_name, sizeof(file_name), "%s.jmm", animation_capture_file_name);
    else
        csnzprintf(file_name, sizeof(file_name), "animation_capture_session.jmm");

    file_reference_create_from_path(&animation_capture_file, file_name, false);
    if (file_create(&animation_capture_file))
    {
        unsigned long error;
        if (file_open(&animation_capture_file, _permission_write_bit, &error))
        {
            file_printf(&animation_capture_file, "%d\n%d\n", 16395, time(NULL));
            animation_capture_frame_count_file_position = file_get_position(&animation_capture_file);
            file_printf(&animation_capture_file, "                                \n%d\n%d\n%s\n%d\n",
                static_cast<long>(k_animation_frames_per_second), 1, "unnamedActor", graph->get_node_count());
            for (long node_index = 0; node_index < animation_manager->get_node_count(); ++node_index)
            {
                s_animation_graph_node const * node = graph->get_node(node_index);
                file_printf(&animation_capture_file, "%s\n%d\n", string_id_get(node->name), node->parent_node_index);
            }
            result = true;
        }
        else
            animation_capture_warning("objects:animation_capture: failed to open the capture file '%s' for writing", file_name);
    }
    else
        animation_capture_warning("objects:animation_capture: failed to create the capture file '%s' for writing", file_name);
    return result;
}

void object_animation_capture_record_frame(void)
{
    bool result = false;
    if (animation_capture_currently_recording)
    {
        object_datum const * object = static_cast<object_datum const *>(object_try_and_get(animation_capture_target_object_index));
        if (object)
        {
            c_animation_manager const * animation_manager = static_cast<c_animation_manager const *>(object_header_block_get(animation_capture_target_object_index, &object->object.animation));
            if (animation_manager)
            {
                c_model_animation_graph const * graph = animation_manager->get_graph();
                if (graph)
                {
                    long node_count = 0;
                    real_matrix4x3 const * node_matrices = static_cast<real_matrix4x3 const *>(object_header_block_get_with_count(
                        animation_capture_target_object_index, &object->object.node_matrices, sizeof(real_matrix4x3), &node_count));
                    if (node_count == animation_manager->get_node_count())
                    {
                        long const k_maximum_node_size = 128;
                        long const k_maximum_frame_size = k_maximum_node_size * 255;
                        long frame_offset = 0;
                        char buffer[k_maximum_frame_size];
                        memset(buffer, 0, sizeof(buffer));

                        bool valid_origin = true;
                        real_point3d capture_origin = *global_origin3d;
                        if (animation_capture_origin_object_index != NONE)
                            object_get_origin(animation_capture_origin_object_index, &capture_origin);
                        else if (animation_capture_origin_cutscene_flag_index != NONE)
                            valid_origin = object_animation_capture_get_cutscene_flag_origin(&capture_origin);

                        if (valid_origin)
                        {
                            for (long node_index = 0; node_index < animation_manager->get_node_count(); ++node_index)
                            {
                                char node_string[k_maximum_node_size];
                                memset(node_string, 0, sizeof(node_string));
                                real_orientation node_transform;
                                matrix4x3_to_orientation(&node_matrices[node_index], &node_transform);
                                node_transform.translation.x -= capture_origin.x;
                                node_transform.translation.y -= capture_origin.y;
                                node_transform.translation.z -= capture_origin.z;
                                csnzprintf(node_string, sizeof(node_string), "%f\t%f\t%f\n%f\t%f\t%f\t%f\n%f\n",
                                    node_transform.translation.x * 100.0f, node_transform.translation.y * 100.0f, node_transform.translation.z * 100.0f,
                                    node_transform.rotation.v.i, node_transform.rotation.v.j, node_transform.rotation.v.k, node_transform.rotation.w,
                                    node_transform.scale);
                                long node_string_length = strlen(node_string);
                                csnzprintf(buffer + frame_offset, sizeof(node_string), "%s", node_string);
                                frame_offset += node_string_length;
                            }
                            file_write(&animation_capture_file, strlen(buffer), buffer);
                            ++animation_capture_current_frame;
                            result = true;
                        }
                        else
                            animation_capture_warning("objects:animation_capture: failed to determine an origin for animation capture");
                    }
                    else
                        animation_capture_warning("objects:animation_capture: mismatch between node matrix count and animation graph node count in object (%s). stopping capture", object_describe(animation_capture_target_object_index));
                }
                else
                    animation_capture_warning("objects:animation_capture: failed to get an animation graph for object '%s' to write out capture", object_describe(animation_capture_target_object_index));
            }
            else
                animation_capture_warning("objects:animation_capture: tried to capture a frame from an object (%s) with no animation manager. stopping capture", object_describe(animation_capture_target_object_index));
        }
        else
            animation_capture_warning("objects:animation_capture: tried to capture from an object that is no longer valid. stopping capture");

        if (!result)
        {
            animation_capture_warning("objects:animation_capture: an error occured while trying to capture animation, cancelling the capture session");
            object_animation_capture_stop_recording();
        }
    }
}

bool object_animation_capture_get_cutscene_flag_origin(real_point3d * out_flag_origin)
{
    assert_tag_debug_untracked_jul_11_2011(373, out_flag_origin);
    bool found_origin = false;
    long origin_name = animation_capture_origin_name;
    if (VALID_INDEX(animation_capture_origin_cutscene_flag_index, global_scenario_get()->cutscene_flags.count))
    {
        scenario_cutscene_flag const * flag = static_cast<scenario_cutscene_flag const *>(tag_block_get_element_with_size(
            &global_scenario_get()->cutscene_flags, animation_capture_origin_cutscene_flag_index, sizeof(scenario_cutscene_flag)));
        if (flag->name == animation_capture_origin_name)
        {
            found_origin = true;
            *out_flag_origin = flag->position;
        }
    }

    if (!found_origin)
    {
        object_animation_capture_set_origin_name(animation_capture_origin_name);
        if (VALID_INDEX(animation_capture_origin_cutscene_flag_index, global_scenario_get()->cutscene_flags.count))
        {
            scenario_cutscene_flag const * flag = static_cast<scenario_cutscene_flag const *>(tag_block_get_element_with_size(
                &global_scenario_get()->cutscene_flags, animation_capture_origin_cutscene_flag_index, sizeof(scenario_cutscene_flag)));
            if (flag->name == animation_capture_origin_name)
            {
                found_origin = true;
                *out_flag_origin = flag->position;
            }
        }
    }

    if (!found_origin)
        animation_capture_warning("objects:animation_capture: capture origin was set to a cutscene flag '%s' that has since been removed", string_id_get(origin_name));
    return found_origin;
}

void object_animation_capture_stop_recording(void)
{
    if (animation_capture_currently_recording)
    {
        object_datum const * object = static_cast<object_datum const *>(object_try_and_get(animation_capture_target_object_index));
        if (object)
        {
            c_animation_manager const * animation_manager = static_cast<c_animation_manager const *>(object_header_block_get(animation_capture_target_object_index, &object->object.animation));
            if (animation_manager)
            {
                c_model_animation_graph const * graph = animation_manager->get_graph();
                if (graph)
                    object_animation_capture_end_file();
                else
                    animation_capture_warning("objects:animation_capture: failed to get an animation graph for object '%s' to write out capture", object_describe(animation_capture_target_object_index));
            }
            else
                animation_capture_warning("objects:animation_capture: failed to get an animation manager for object '%s' to write out capture", object_describe(animation_capture_target_object_index));
        }
        else
            animation_capture_warning("objects:animation_capture: failed to retrieve object index (%d) to write out capture", animation_capture_target_object_index);

        animation_capture_currently_recording = false;
    }
    else
        animation_capture_warning("objects:animation_capture: tried to stop a recording session when none were active");
}

void object_animation_capture_end_file(void)
{
    object_datum const * object = static_cast<object_datum const *>(object_get(animation_capture_target_object_index));
    c_animation_manager const * animation_manager = static_cast<c_animation_manager const *>(object_header_block_get(animation_capture_target_object_index, &object->object.animation));
    assert_tag_debug_untracked_jul_11_2011(673, animation_manager);
    c_model_animation_graph const * graph = animation_manager->get_graph();
    assert_tag_debug_untracked_jul_11_2011(675, graph);

    if (file_set_position(&animation_capture_file, animation_capture_frame_count_file_position, false))
        file_printf(&animation_capture_file, "%d", animation_capture_current_frame);
    else
        animation_capture_warning("objects:animation_capture: failed to set the frame count position when trying to close out the capture session");
    file_close(&animation_capture_file);
}

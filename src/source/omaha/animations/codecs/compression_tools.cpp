#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\codecs\\compression_tools.cpp"

/* ---------- headers */

#include <string.h>

#include "omaha\animations\codecs\compression_tools.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\animations\animation_compute_orientations.h"
#include "omaha\animations\animation_data.h"
#include "omaha\animations\animation_definitions.h"
#include "omaha\animations\animation_graph.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\matrix_math.h"
#include "omaha\shell\shell.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

const float k_minimum_node_tolerance = 0.001f;
const float k_maximum_node_tolerance = 0.05f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

float compute_tolerance_scale_for_animation(c_model_animation const * animation)
{
	float tolerance_scale = 1.0f;

	if (animation->get_animation_type() == _animation_type_overlay)
	{
		tolerance_scale = 0.85f;
	}

	if (animation->get_frame_info_type() == _animation_frame_info_type_none)
	{
		tolerance_scale = 0.75f;
		char const * animation_name = animation->get_name_string();
		char const * idle = string_id_get_string_const(_string_id_idle);

		if (strstr(animation_name, idle))
		{
			tolerance_scale = 0.5f;
		}
	}

	return tolerance_scale;
}

void resursive_compute_world_orientations(c_model_animation_graph const * graph, long node_index, real_orientation const * local, real_orientation * world)
{
	assert_tag_debug_untracked_jul_11_2011(86, graph);
	assert_tag_debug_untracked_jul_11_2011(87, local);
	assert_tag_debug_untracked_jul_11_2011(88, world);

	s_animation_graph_node const * this_node = graph->get_node(node_index);
	compute_world_orientation(graph, node_index, local, world);

	long child_index = this_node->first_child_node_index;
	while (child_index != NONE)
	{
		resursive_compute_world_orientations(graph, child_index, local, world);
		s_animation_graph_node const * child_node = graph->get_node(child_index);
		child_index = child_node->next_sibling_node_index;
	}
}

void compute_world_orientation(c_model_animation_graph const * graph, long node_index, real_orientation const * local, real_orientation * world)
{
	s_animation_graph_node const * this_node = graph->get_node(node_index);
	long parent_index = this_node->parent_node_index;

	if (parent_index != NONE)
	{
		orientations_multiply(&world[parent_index], &local[node_index], &world[node_index]);
		quaternion_normalize(&world[node_index].rotation);
	}
	else
	{
		world[node_index] = local[node_index];
	}
}

void enforce_shortest_arc_quaternions_in_workspace(c_model_animation_graph const * graph, c_model_animation const * animation, long node_index, s_compression_frame_set * compression_frame_set)
{
	assert_tag_debug_untracked_jul_11_2011(112, compression_frame_set);

	long frame_count = animation->get_frame_count();

	for (long index = 1; index < frame_count; index++)
	{
		real32_quaternion * previous_quaternion = &compression_frame_set->local_orientations[index - 1][node_index].rotation;
		real32_quaternion * current_quaternion = &compression_frame_set->local_orientations[index][node_index].rotation;
		float quaternion_dot = quaternions_dot(previous_quaternion, current_quaternion);

		if (quaternion_dot < 0.0f)
		{
			current_quaternion->v.i = -current_quaternion->v.i;
			current_quaternion->v.j = -current_quaternion->v.j;
			current_quaternion->v.k = -current_quaternion->v.k;
			current_quaternion->w = -current_quaternion->w;
		}
	}
}

s_compression_workspace * allocate_compression_workspace(c_model_animation_graph const * graph, c_model_animation const * animation)
{
	assert_tag_debug_untracked_jul_11_2011(135, graph);
	assert_tag_debug_untracked_jul_11_2011(136, animation);

	long total_nodes = graph->get_node_count();
	long frame_count = animation->get_frame_count();
	s_compression_workspace * workspace = new s_compression_workspace;
	real_orientation * node_orientations;
	long frame_index;
	long node_index;

	workspace->node_orientations = new real_orientation[frame_count];
	workspace->frame_tolerances = new float[frame_count];
	workspace->reference.local_orientations = new real_orientation *[frame_count];
	workspace->compressed.local_orientations = new real_orientation *[frame_count];
	workspace->reference.world_orientations = new real_orientation *[frame_count];
	workspace->compressed.world_orientations = new real_orientation *[frame_count];

	for (frame_index = 0; frame_index < frame_count; frame_index++)
	{
		workspace->reference.local_orientations[frame_index] = new real_orientation[total_nodes];
		workspace->compressed.local_orientations[frame_index] = new real_orientation[total_nodes];
		workspace->reference.world_orientations[frame_index] = new real_orientation[total_nodes];
		workspace->compressed.world_orientations[frame_index] = new real_orientation[total_nodes];
	}

	for (frame_index = 0; frame_index < frame_count; frame_index++)
	{
		node_orientations = workspace->reference.local_orientations[frame_index];

		for (node_index = 0; node_index < total_nodes; node_index++)
		{
			s_additional_node_data const * node_additional_data = graph->get_additional_node_data(node_index);

			if (node_additional_data)
			{
				node_orientations[node_index] = node_additional_data->default_orientation;
			}
			else
			{
				node_orientations[node_index] = *global_identity_orientation;
			}
		}

		c_animation_data local_animation_data;

		if (graph->get_local_animation_data(animation, &local_animation_data))
		{
			if (local_animation_data.get_data_sizes()->contains_data(_data_type_default))
			{
				compute_default_node_orientations_from_buffer(
					animation,
					&local_animation_data,
					(s_animation_codec_header const *)local_animation_data.get_data(_data_type_default),
					frame_index,
					total_nodes,
					node_orientations);
			}

			if (local_animation_data.get_data_sizes()->contains_data(_data_type_uncompressed))
			{
				compute_base_node_orientations_from_buffer(
					animation,
					&local_animation_data,
					(s_animation_codec_header const *)local_animation_data.get_data(_data_type_uncompressed),
					frame_index,
					total_nodes,
					node_orientations);
			}
		}
	}

	for (node_index = 0; node_index < total_nodes; node_index++)
	{
		enforce_shortest_arc_quaternions_in_workspace(graph, animation, node_index, &workspace->reference);
	}

	for (frame_index = 0; frame_index < frame_count; frame_index++)
	{
		resursive_compute_world_orientations(graph, 0, workspace->reference.local_orientations[frame_index], workspace->reference.world_orientations[frame_index]);
	}

	for (frame_index = 0; frame_index < frame_count; frame_index++)
	{
		for (node_index = 0; node_index < total_nodes; node_index++)
		{
			workspace->compressed.local_orientations[frame_index][node_index] = workspace->reference.local_orientations[frame_index][node_index];
			workspace->compressed.world_orientations[frame_index][node_index] = workspace->reference.world_orientations[frame_index][node_index];
		}
	}

	return workspace;
}

void free_compression_workspace(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace)
{
	assert_tag_debug_untracked_jul_11_2011(249, graph);
	assert_tag_debug_untracked_jul_11_2011(250, animation);
	assert_tag_debug_untracked_jul_11_2011(251, workspace);

	long frame_count = animation->get_frame_count();

	for (long frame_index = 0; frame_index < frame_count; frame_index++)
	{
		delete[] workspace->reference.local_orientations[frame_index];
		delete[] workspace->compressed.local_orientations[frame_index];
		delete[] workspace->reference.world_orientations[frame_index];
		delete[] workspace->compressed.world_orientations[frame_index];
	}

	delete[] workspace->reference.local_orientations;
	delete[] workspace->compressed.local_orientations;
	delete[] workspace->reference.world_orientations;
	delete[] workspace->compressed.world_orientations;
	delete[] workspace->node_orientations;
	delete[] workspace->frame_tolerances;
}

float compute_max_error_between_orientations(c_model_animation_graph const * graph, long node_index, real_orientation const * world, real_orientation const * reference)
{
	s_additional_node_data const * additional_node = graph->get_additional_node_data(node_index);
	real_matrix4x3 matrix_a;
	real_matrix4x3 matrix_b;
	real_point3d test_points[k_node_bounds_corner_count];
	real_point3d transformed_world_points[k_node_bounds_corner_count];
	real_point3d transformed_reference_points[k_node_bounds_corner_count];

	if (additional_node)
	{
		set_real_point3d(&test_points[0], additional_node->minimum_bounds.x, additional_node->minimum_bounds.y, additional_node->minimum_bounds.z);
		set_real_point3d(&test_points[1], additional_node->minimum_bounds.x, additional_node->minimum_bounds.y, additional_node->maximum_bounds.z);
		set_real_point3d(&test_points[2], additional_node->minimum_bounds.x, additional_node->maximum_bounds.y, additional_node->minimum_bounds.z);
		set_real_point3d(&test_points[3], additional_node->minimum_bounds.x, additional_node->maximum_bounds.y, additional_node->maximum_bounds.z);
		set_real_point3d(&test_points[4], additional_node->maximum_bounds.x, additional_node->minimum_bounds.y, additional_node->minimum_bounds.z);
		set_real_point3d(&test_points[5], additional_node->maximum_bounds.x, additional_node->minimum_bounds.y, additional_node->maximum_bounds.z);
		set_real_point3d(&test_points[6], additional_node->maximum_bounds.x, additional_node->maximum_bounds.y, additional_node->minimum_bounds.z);
		set_real_point3d(&test_points[7], additional_node->maximum_bounds.x, additional_node->maximum_bounds.y, additional_node->maximum_bounds.z);
	}
	else
	{
		set_real_point3d(&test_points[0], -0.5f, -0.5f, -0.5f);
		set_real_point3d(&test_points[1], -0.5f, -0.5f, 0.5f);
		set_real_point3d(&test_points[2], -0.5f, 0.5f, -0.5f);
		set_real_point3d(&test_points[3], -0.5f, 0.5f, 0.5f);
		set_real_point3d(&test_points[4], 0.5f, -0.5f, -0.5f);
		set_real_point3d(&test_points[5], 0.5f, -0.5f, 0.5f);
		set_real_point3d(&test_points[6], 0.5f, 0.5f, -0.5f);
		set_real_point3d(&test_points[7], 0.5f, 0.5f, 0.5f);
	}

	float max_error = 0.0f;

	matrix4x3_from_orientation(&matrix_a, world);
	matrix4x3_from_orientation(&matrix_b, reference);

	for (long point_index = 0; point_index < k_node_bounds_corner_count; point_index++)
	{
		matrix4x3_transform_point(&matrix_a, &test_points[point_index], &transformed_world_points[point_index]);
		matrix4x3_transform_point(&matrix_b, &test_points[point_index], &transformed_reference_points[point_index]);

		float squared_error = distance_squared3d(&transformed_world_points[point_index], &transformed_reference_points[point_index]);
		max_error = MAX(max_error, squared_error);
	}

	return max_error;
}

bool validate_key_range_in_compression_workspace(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index, long first_key, long last_key)
{
	assert_tag_debug_untracked_jul_11_2011(372, graph);
	assert_tag_debug_untracked_jul_11_2011(373, animation);
	assert_tag_debug_untracked_jul_11_2011(374, workspace);

	bool adjacent_keys = first_key + 1 == last_key;
	bool is_valid = true;

	if (!adjacent_keys)
	{
		for (long frame_index = first_key + 1; is_valid && frame_index <= last_key; frame_index++)
		{
			resursive_compute_world_orientations(graph, node_index, workspace->compressed.local_orientations[frame_index], workspace->compressed.world_orientations[frame_index]);

			if (!adjacent_keys)
			{
				float largest_error = resursive_compute_max_error_between_orientations(graph, node_index, workspace->compressed.world_orientations[frame_index], workspace->reference.world_orientations[frame_index]);

				if (largest_error > workspace->frame_tolerances[frame_index])
				{
					is_valid = false;
				}
			}
		}
	}

	return adjacent_keys || is_valid;
}

float resursive_compute_max_error_between_orientations(c_model_animation_graph const * graph, long node_index, real_orientation const * world, real_orientation const * reference)
{
	assert_tag_debug_untracked_jul_11_2011(331, graph);
	assert_tag_debug_untracked_jul_11_2011(332, world);
	assert_tag_debug_untracked_jul_11_2011(333, reference);

	s_animation_graph_node const * this_node = graph->get_node(node_index);
	long child_index = this_node->first_child_node_index;
	float max_error = 0.0f;

	if (child_index == NONE)
	{
		max_error = compute_max_error_between_orientations(graph, node_index, &world[node_index], &reference[node_index]);
	}
	else
	{
		while (child_index != NONE)
		{
			float subtree_error = resursive_compute_max_error_between_orientations(graph, child_index, world, reference);
			max_error = MAX(max_error, subtree_error);

			s_animation_graph_node const * next_child_node = graph->get_node(child_index);
			child_index = next_child_node->next_sibling_node_index;
		}
	}

	return max_error;
}

float find_average_motion_of_point_over_time(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index, real_point3d const * test_point)
{
	assert_tag_debug_untracked_jul_11_2011(848, test_point);

	float total_distance = 0.0f;
	float average_velocity = 0.0f;
	long frame_count = animation->get_frame_count();

	if (frame_count != 0)
	{
		real_matrix4x3 frame_matrix;
		real_point3d previous_world_position;
		real_point3d current_world_position;

		matrix4x3_from_orientation(&frame_matrix, &workspace->reference.world_orientations[0][node_index]);
		matrix4x3_transform_point(&frame_matrix, test_point, &previous_world_position);

		for (long frame_index = 1; frame_index < frame_count; frame_index++)
		{
			matrix4x3_from_orientation(&frame_matrix, &workspace->reference.world_orientations[frame_index][node_index]);
			matrix4x3_transform_point(&frame_matrix, test_point, &current_world_position);

			float frame_displacement_squared = distance_squared3d(&previous_world_position, &current_world_position);

			if (frame_displacement_squared > k_real_epsilon * k_real_epsilon)
			{
				total_distance += sqrt(frame_displacement_squared);
			}

			previous_world_position = current_world_position;
		}

		average_velocity = total_distance / (float)frame_count;
	}

	return average_velocity;
}

float find_average_node_displacement(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index)
{
	float maximum_displacement = 0.0f;
	s_additional_node_data const * additional_node_data = graph->get_additional_node_data(node_index);

	if (additional_node_data)
	{
		real_point3d test_points[k_node_bounds_corner_count];

		set_real_point3d(&test_points[0], additional_node_data->minimum_bounds.x, additional_node_data->minimum_bounds.y, additional_node_data->minimum_bounds.z);
		set_real_point3d(&test_points[1], additional_node_data->minimum_bounds.x, additional_node_data->minimum_bounds.y, additional_node_data->maximum_bounds.z);
		set_real_point3d(&test_points[2], additional_node_data->minimum_bounds.x, additional_node_data->maximum_bounds.y, additional_node_data->minimum_bounds.z);
		set_real_point3d(&test_points[3], additional_node_data->minimum_bounds.x, additional_node_data->maximum_bounds.y, additional_node_data->maximum_bounds.z);
		set_real_point3d(&test_points[4], additional_node_data->maximum_bounds.x, additional_node_data->minimum_bounds.y, additional_node_data->minimum_bounds.z);
		set_real_point3d(&test_points[5], additional_node_data->maximum_bounds.x, additional_node_data->minimum_bounds.y, additional_node_data->maximum_bounds.z);
		set_real_point3d(&test_points[6], additional_node_data->maximum_bounds.x, additional_node_data->maximum_bounds.y, additional_node_data->minimum_bounds.z);
		set_real_point3d(&test_points[7], additional_node_data->maximum_bounds.x, additional_node_data->maximum_bounds.y, additional_node_data->maximum_bounds.z);

		for (long point_index = 0; point_index < k_node_bounds_corner_count; point_index++)
		{
			maximum_displacement = MAX(maximum_displacement, find_average_motion_of_point_over_time(graph, animation, workspace, node_index, &test_points[point_index]));
		}
	}
	else
	{
		maximum_displacement = find_average_motion_of_point_over_time(graph, animation, workspace, node_index, global_origin3d);
	}

	return maximum_displacement;
}

void prepare_compression_workspace(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index, float tolerance_scale, long retarget_flags)
{
	assert_tag_debug_untracked_jul_11_2011(1057, graph);
	assert_tag_debug_untracked_jul_11_2011(1058, animation);
	assert_tag_debug_untracked_jul_11_2011(1059, workspace);

	long frame_count = animation->get_frame_count();
	c_animation_data animation_data;

	if (graph->get_local_animation_data(animation, &animation_data))
	{
		long frame_index;

		if (retarget_flags != 0 && node_index > 0)
		{
			if (TEST_BIT(retarget_flags, _compression_retarget_rotation_bit))
			{
				for (frame_index = 0; frame_index < frame_count; frame_index++)
				{
					resursive_retarget_node_rotation(graph, &animation_data, workspace, frame_index, node_index, node_index);
				}

				enforce_shortest_arc_quaternions_in_workspace(graph, animation, node_index, &workspace->compressed);
			}

			if (TEST_BIT(retarget_flags, _compression_retarget_translation_bit))
			{
				for (frame_index = 0; frame_index < frame_count; frame_index++)
				{
					resursive_retarget_node_translation(graph, &animation_data, workspace, frame_index, node_index, node_index);
				}
			}

			if (TEST_BIT(retarget_flags, _compression_retarget_scale_bit))
			{
				for (frame_index = 0; frame_index < frame_count; frame_index++)
				{
					resursive_retarget_node_scale(graph, &animation_data, workspace, frame_index, node_index, node_index);
				}
			}
		}

		for (frame_index = 0; frame_index < frame_count; frame_index++)
		{
			workspace->node_orientations[frame_index] = workspace->compressed.local_orientations[frame_index][node_index];
		}

		workspace->frame_tolerances[0] = 0.0f;

		for (frame_index = 1; frame_index < frame_count; frame_index++)
		{
			workspace->frame_tolerances[frame_index] = k_real_max;
			recursive_build_list_of_node_displacements(graph, animation, workspace, node_index, frame_index);
			workspace->frame_tolerances[frame_index] *= tolerance_scale;
			workspace->frame_tolerances[frame_index] = PIN(workspace->frame_tolerances[frame_index], k_minimum_node_tolerance, k_maximum_node_tolerance);
			workspace->frame_tolerances[frame_index] = workspace->frame_tolerances[frame_index] * workspace->frame_tolerances[frame_index];
		}
	}
}

/* ---------- private code */

void resursive_retarget_node_rotation(c_model_animation_graph const * graph, c_animation_data const * animation_data, s_compression_workspace * workspace, long frame_index, long root_node_index, long node_index)
{
	assert_tag_debug_untracked_jul_11_2011(638, graph);
	assert_tag_debug_untracked_jul_11_2011(639, animation_data);
	assert_tag_debug_untracked_jul_11_2011(640, workspace);

	if (count_immediate_children_of_node(graph, node_index) != 1)
	{
		retarget_node_using_ik(graph, animation_data, workspace, frame_index, root_node_index, node_index);
	}
	else
	{
		s_animation_graph_node const * this_node = graph->get_node(node_index);
		long child_index = this_node->first_child_node_index;

		if (child_index != NONE)
		{
			while (child_index != NONE)
			{
				resursive_retarget_node_rotation(graph, animation_data, workspace, frame_index, root_node_index, child_index);
				s_animation_graph_node const * child_node = graph->get_node(child_index);
				child_index = child_node->next_sibling_node_index;
			}
		}
	}
}

long count_immediate_children_of_node(c_model_animation_graph const * graph, long node_index)
{
	long immediate_child_count = 0;
	s_animation_graph_node const * this_node = graph->get_node(node_index);
	long child_index = this_node->first_child_node_index;

	while (child_index != NONE)
	{
		immediate_child_count++;
		this_node = graph->get_node(child_index);
		child_index = this_node->next_sibling_node_index;
	}

	return immediate_child_count;
}

bool retarget_node_using_ik(c_model_animation_graph const * graph, c_animation_data const * animation_data, s_compression_workspace * workspace, long frame_index, long root_node_index, long node_index)
{
	real_point3d target_position = workspace->reference.world_orientations[frame_index][node_index].translation;
	bool retargeted = false;
	bool ik_solved = ik_retarget_chain_of_nodes(
		graph,
		animation_data,
		root_node_index,
		node_index,
		&target_position,
		workspace->compressed.local_orientations[frame_index],
		workspace->compressed.world_orientations[frame_index]);

	if (ik_solved && animation_data->node_contains_animated_rotation_data((short)node_index))
	{
		workspace->compressed.local_orientations[frame_index][node_index].rotation = workspace->reference.local_orientations[frame_index][node_index].rotation;
		resursive_compute_world_orientations(graph, node_index, workspace->compressed.local_orientations[frame_index], workspace->compressed.world_orientations[frame_index]);
		retargeted = true;
	}

	return ik_solved;
}

bool ik_retarget_chain_of_nodes(c_model_animation_graph const * graph, c_animation_data const * animation_data, long root_node_index, long effector_node_index, real_point3d * target, real_orientation * local, real_orientation * world)
{
	bool ik_solved = false;
	long iteration = 0;
	long node_index = effector_node_index;

	while (!ik_solved && iteration < k_maximum_ik_retarget_iterations)
	{
		long next_parent_index = find_next_parent_ik_point(graph, animation_data, node_index);

		if (next_parent_index != NONE && next_parent_index >= root_node_index && next_parent_index != effector_node_index)
		{
			node_index = next_parent_index;
			ik_solved = ik_retarget_pivot_node_to_effector(graph, animation_data, next_parent_index, effector_node_index, target, local, world);
		}
		else
		{
			node_index = effector_node_index;
			iteration++;
		}
	}

	return ik_solved;
}

bool ik_retarget_pivot_node_to_effector(c_model_animation_graph const * graph, c_animation_data const * animation_data, long pivot_node_index, long effector_node_index, real_point3d * target, real_orientation * local, real_orientation * world)
{
	bool ik_solved = false;
	real_point3d effector_point = world[effector_node_index].translation;
	real_matrix4x3 world_node_matrix;
	real_point3d local_target_position;
	real_point3d local_effector;

	matrix4x3_from_orientation(&world_node_matrix, &world[pivot_node_index]);
	matrix4x3_inverse_transform_point(&world_node_matrix, target, &local_target_position);
	matrix4x3_inverse_transform_point(&world_node_matrix, &effector_point, &local_effector);

	float error_squared = distance_squared3d(&local_target_position, &local_effector);

	if (error_squared > k_real_epsilon * k_real_epsilon)
	{
		vector3d effector_direction;
		vector3d direction_to_target;

		set_real_vector3d(&effector_direction, local_effector.x, local_effector.y, local_effector.z);
		set_real_vector3d(&direction_to_target, local_target_position.x, local_target_position.y, local_target_position.z);

		if (magnitude_squared3d(&effector_direction) > 0.0f && magnitude_squared3d(&direction_to_target) > 0.0f)
		{
			normalize3d(&effector_direction);
			normalize3d(&direction_to_target);

			float cosine = dot_product3d(&effector_direction, &direction_to_target);

			if (cosine > -1.0f && cosine < 1.0f)
			{
				float pivot_rotation_angle = arccosine(cosine);

				if (pivot_rotation_angle > k_real_epsilon)
				{
					vector3d perpendicular_axis;
					real32_quaternion adjustment_quaternion;

					pivot_rotation_angle = PIN(pivot_rotation_angle, -0.25f, 0.25f);
					cross_product3d(&effector_direction, &direction_to_target, &perpendicular_axis);
					normalize3d(&perpendicular_axis);
					quaternion_from_angle_and_vector(&adjustment_quaternion, pivot_rotation_angle, &perpendicular_axis);
					quaternions_multiply(&local[pivot_node_index].rotation, &adjustment_quaternion, &local[pivot_node_index].rotation);
					resursive_compute_world_orientations(graph, pivot_node_index, local, world);
				}
			}
		}
	}
	else
	{
		ik_solved = true;
	}

	return ik_solved;
}

long find_next_parent_ik_point(c_model_animation_graph const * graph, c_animation_data const * animation_data, long node_index)
{
	long ik_parent_index = NONE;
	s_animation_graph_node const * this_node = graph->get_node(node_index);

	while (this_node->parent_node_index != NONE)
	{
		if (count_immediate_children_of_node(graph, this_node->parent_node_index) > 1)
		{
			return NONE;
		}

		if (animation_data->node_contains_animated_rotation_data(this_node->parent_node_index))
		{
			return this_node->parent_node_index;
		}

		this_node = graph->get_node(this_node->parent_node_index);
	}

	return ik_parent_index;
}

void resursive_retarget_node_translation(c_model_animation_graph const * graph, c_animation_data const * animation_data, s_compression_workspace * workspace, long frame_index, long root_node_index, long node_index)
{
	assert_tag_debug_untracked_jul_11_2011(673, graph);
	assert_tag_debug_untracked_jul_11_2011(674, animation_data);
	assert_tag_debug_untracked_jul_11_2011(675, workspace);

	s_animation_graph_node const * this_node = graph->get_node(node_index);

	if (animation_data->node_contains_animated_translation_data((short)node_index))
	{
		real_point3d translation = workspace->reference.world_orientations[frame_index][node_index].translation;

		if (this_node->parent_node_index == NONE)
		{
			workspace->compressed.local_orientations[frame_index][node_index].translation = translation;
		}
		else
		{
			real_matrix4x3 matrix;

			matrix4x3_from_orientation(&matrix, &workspace->compressed.world_orientations[frame_index][this_node->parent_node_index]);
			matrix4x3_inverse_transform_point(&matrix, &translation, &translation);
			workspace->compressed.local_orientations[frame_index][node_index].translation = translation;
		}
	}

	long child_index = this_node->first_child_node_index;

	if (child_index != NONE)
	{
		while (child_index != NONE)
		{
			resursive_retarget_node_translation(graph, animation_data, workspace, frame_index, root_node_index, child_index);
			s_animation_graph_node const * next_child_node = graph->get_node(child_index);
			child_index = next_child_node->next_sibling_node_index;
		}
	}
}

bool resursive_retarget_node_scale(c_model_animation_graph const * graph, c_animation_data const * animation_data, s_compression_workspace * workspace, long frame_index, long root_node_index, long node_index)
{
	assert_tag_debug_untracked_jul_11_2011(721, graph);
	assert_tag_debug_untracked_jul_11_2011(722, animation_data);
	assert_tag_debug_untracked_jul_11_2011(723, workspace);

	s_animation_graph_node const * this_node = graph->get_node(node_index);
	bool has_scale = false;

	if (animation_data->node_contains_animated_scale_data((short)node_index))
	{
		has_scale = true;
	}

	long child_index = this_node->first_child_node_index;

	if (child_index != NONE)
	{
		bool child_has_scale = true;

		while (child_index != NONE)
		{
			child_has_scale &= resursive_retarget_node_scale(graph, animation_data, workspace, frame_index, root_node_index, child_index);
			s_animation_graph_node const * next_child_node = graph->get_node(child_index);
			child_index = next_child_node->next_sibling_node_index;
		}

		has_scale |= child_has_scale;
	}

	return has_scale;
}

void recursive_build_list_of_node_displacements(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index, long frame_index)
{
	assert_tag_debug_untracked_jul_11_2011(1025, graph);
	assert_tag_debug_untracked_jul_11_2011(1026, animation);
	assert_tag_debug_untracked_jul_11_2011(1027, workspace);

	s_animation_graph_node const * this_node = graph->get_node(node_index);
	long child_index = this_node->first_child_node_index;

	if (child_index == NONE)
	{
		build_list_of_node_displacements(graph, animation, workspace, node_index, frame_index);
	}
	else
	{
		while (child_index != NONE)
		{
			recursive_build_list_of_node_displacements(graph, animation, workspace, child_index, frame_index);
			s_animation_graph_node const * child_node = graph->get_node(child_index);
			child_index = child_node->next_sibling_node_index;
		}
	}
}

void build_list_of_node_displacements(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index, long frame_index)
{
	assert_tag_debug_untracked_jul_11_2011(958, frame_index>0);

	real_point3d bounding_points[k_node_bounds_corner_count + 1];
	real_matrix4x3 previous_matrix;
	real_matrix4x3 current_matrix;
	real_point3d previous_world_position;
	real_point3d current_world_position;
	long point_count = NUMBEROF(bounding_points);
	s_additional_node_data const * additional_data = graph->get_additional_node_data(node_index);

	if (additional_data)
	{
		set_real_point3d(&bounding_points[0], additional_data->minimum_bounds.x, additional_data->minimum_bounds.y, additional_data->minimum_bounds.z);
		set_real_point3d(&bounding_points[1], additional_data->minimum_bounds.x, additional_data->minimum_bounds.y, additional_data->maximum_bounds.z);
		set_real_point3d(&bounding_points[2], additional_data->minimum_bounds.x, additional_data->maximum_bounds.y, additional_data->minimum_bounds.z);
		set_real_point3d(&bounding_points[3], additional_data->minimum_bounds.x, additional_data->maximum_bounds.y, additional_data->maximum_bounds.z);
		set_real_point3d(&bounding_points[4], additional_data->maximum_bounds.x, additional_data->minimum_bounds.y, additional_data->minimum_bounds.z);
		set_real_point3d(&bounding_points[5], additional_data->maximum_bounds.x, additional_data->minimum_bounds.y, additional_data->maximum_bounds.z);
		set_real_point3d(&bounding_points[6], additional_data->maximum_bounds.x, additional_data->maximum_bounds.y, additional_data->minimum_bounds.z);
		set_real_point3d(&bounding_points[7], additional_data->maximum_bounds.x, additional_data->maximum_bounds.y, additional_data->maximum_bounds.z);
		memcpy(&bounding_points[8], global_origin3d, sizeof(real_point3d));
		point_count = NUMBEROF(bounding_points);
	}
	else
	{
		memcpy(&bounding_points[0], global_origin3d, sizeof(real_point3d));
		point_count = 1;
	}

	matrix4x3_from_orientation(&previous_matrix, &workspace->reference.world_orientations[frame_index - 1][node_index]);
	matrix4x3_from_orientation(&current_matrix, &workspace->reference.world_orientations[frame_index][node_index]);

	float max_distance_squared = 0.0f;

	for (long point_index = 0; point_index < point_count; point_index++)
	{
		matrix4x3_transform_point(&previous_matrix, &bounding_points[point_index], &previous_world_position);
		matrix4x3_transform_point(&current_matrix, &bounding_points[point_index], &current_world_position);

		float frame_displacement_squared = distance_squared3d(&previous_world_position, &current_world_position);
		max_distance_squared = MAX(max_distance_squared, frame_displacement_squared);
	}

	float distance = 0.0f;

	if (max_distance_squared > k_real_epsilon * k_real_epsilon)
	{
		distance = square_root(max_distance_squared);
	}

	workspace->frame_tolerances[frame_index] = workspace->frame_tolerances[frame_index] > distance ? distance : workspace->frame_tolerances[frame_index];
}

/* ---------- reverse engineering */

// float const *const g_aligned_w_negator; // "?g_aligned_w_negator@@3PBMB"
// float const *const g_aligned_high_bits; // "?g_aligned_high_bits@@3PBMB"

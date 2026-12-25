#pragma once
#ifndef __COMPRESSION_TOOLS_H__
#define __COMPRESSION_TOOLS_H__

/* ---------- headers */

#include "omaha\animations\animation_compute_orientations_interface.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
	_compression_retarget_rotation_bit = 0,
	_compression_retarget_translation_bit,
	_compression_retarget_scale_bit
};

enum
{
	k_node_bounds_corner_count = 8,
	k_maximum_ik_retarget_iterations = 16
};

/* ---------- definitions */

class c_animation_data;
class c_model_animation;
class c_model_animation_graph;

struct s_fullframe_codec_header :
	public s_animation_codec_header
{
	unsigned long rotation_stride;
	unsigned long translation_stride;
	unsigned long scale_stride;
};

struct s_compression_frame_set
{
	real_orientation ** local_orientations;
	real_orientation ** world_orientations;
};

struct s_compression_workspace
{
	s_compression_frame_set compressed;
	s_compression_frame_set reference;
	real_orientation * node_orientations;
	float * frame_tolerances;
};

/* ---------- prototypes */

extern float compute_tolerance_scale_for_animation(c_model_animation const * animation);
extern void resursive_compute_world_orientations(c_model_animation_graph const * graph, long node_index, real_orientation const * local, real_orientation * world);
extern void compute_world_orientation(c_model_animation_graph const * graph, long node_index, real_orientation const * local, real_orientation * world);
extern void enforce_shortest_arc_quaternions_in_workspace(c_model_animation_graph const * graph, c_model_animation const * animation, long node_index, s_compression_frame_set * compression_frame_set);
extern s_compression_workspace * allocate_compression_workspace(c_model_animation_graph const * graph, c_model_animation const * animation);
extern void free_compression_workspace(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace);
extern float compute_max_error_between_orientations(c_model_animation_graph const * graph, long node_index, real_orientation const * world, real_orientation const * reference);
extern bool validate_key_range_in_compression_workspace(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index, long first_key, long last_key);
extern float resursive_compute_max_error_between_orientations(c_model_animation_graph const * graph, long node_index, real_orientation const * world, real_orientation const * reference);
extern float find_average_motion_of_point_over_time(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index, real_point3d const * test_point);
extern float find_average_node_displacement(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index);
extern void prepare_compression_workspace(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index, float tolerance_scale, long retarget_flags);
extern void resursive_retarget_node_rotation(c_model_animation_graph const * graph, c_animation_data const * animation_data, s_compression_workspace * workspace, long frame_index, long root_node_index, long node_index);
extern long count_immediate_children_of_node(c_model_animation_graph const * graph, long node_index);
extern bool retarget_node_using_ik(c_model_animation_graph const * graph, c_animation_data const * animation_data, s_compression_workspace * workspace, long frame_index, long root_node_index, long node_index);
extern bool ik_retarget_chain_of_nodes(c_model_animation_graph const * graph, c_animation_data const * animation_data, long root_node_index, long effector_node_index, real_point3d * target, real_orientation * local, real_orientation * world);
extern bool ik_retarget_pivot_node_to_effector(c_model_animation_graph const * graph, c_animation_data const * animation_data, long pivot_node_index, long effector_node_index, real_point3d * target, real_orientation * local, real_orientation * world);
extern long find_next_parent_ik_point(c_model_animation_graph const * graph, c_animation_data const * animation_data, long node_index);
extern void resursive_retarget_node_translation(c_model_animation_graph const * graph, c_animation_data const * animation_data, s_compression_workspace * workspace, long frame_index, long root_node_index, long node_index);
extern bool resursive_retarget_node_scale(c_model_animation_graph const * graph, c_animation_data const * animation_data, s_compression_workspace * workspace, long frame_index, long root_node_index, long node_index);
extern void recursive_build_list_of_node_displacements(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index, long frame_index);
extern void build_list_of_node_displacements(c_model_animation_graph const * graph, c_model_animation const * animation, s_compression_workspace * workspace, long node_index, long frame_index);

/* ---------- globals */

/* ---------- public code */

#endif // __COMPRESSION_TOOLS_H__

#pragma once
#ifndef __ANIMATION_COMPUTE_ORIENTATIONS_H__
#define __ANIMATION_COMPUTE_ORIENTATIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_animation_data;
class c_model_animation;
struct s_animation_codec_header;
struct s_animation_inheritance;
struct animation_aiming_screen_bounds;
class c_animation_id;

/* ---------- prototypes */

#include "omaha/animations/animation_graph.h"

extern void compute_node_orientations_from_blend_screen(
    long graph_index,
    c_animation_id animation_id,
    long node_orientations_count,
    float yaw,
    float pitch,
    animation_aiming_screen_bounds const * const aiming_bounds,
    float weight,
    c_big_flags_typed_no_init<long, 256> const * node_mask,
    real_orientation * out_node_orientations);

extern void compute_default_node_orientations_from_buffer(c_model_animation const * animation, c_animation_data const * animation_data, s_animation_codec_header const * data_header, unsigned long frame_index, unsigned long node_count, real_orientation * orientations);
extern bool combine_node_flag_masks(c_big_flags_typed_no_init<long, 256> const * __restrict node_process_mask_0, c_big_flags_typed_no_init<long, 256> const * __restrict node_process_mask_1, c_big_flags_typed_no_init<long, 256> * __restrict result);
extern void compute_node_orientations_from_blend_screen_with_object_space_override(long object_index, long graph_index, s_animation_inheritance const * remap_data, c_animation_id animation_id, long node_orientations_count, real_orientation const * base_orientations, long output_node_orientations_count, float yaw, float pitch, animation_aiming_screen_bounds const * const blend_screen, float weight, bool use_object_space_override, c_big_flags_typed_no_init<long, 256> const * node_mask, real_orientation * out_node_orientations);
extern void compute_base_node_orientations_from_buffer(c_model_animation const * animation, c_animation_data const * animation_data, s_animation_codec_header const * data_header, unsigned long frame_index, unsigned long node_count, real_orientation * orientations);

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_COMPUTE_ORIENTATIONS_H__


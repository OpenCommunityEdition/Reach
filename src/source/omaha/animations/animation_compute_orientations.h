#pragma once
#ifndef __ANIMATION_COMPUTE_ORIENTATIONS_H__
#define __ANIMATION_COMPUTE_ORIENTATIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_animation_data;
class c_model_animation;
struct s_animation_codec_header;

/* ---------- prototypes */

extern void compute_default_node_orientations_from_buffer(c_model_animation const * animation, c_animation_data const * animation_data, s_animation_codec_header const * data_header, unsigned long frame_index, unsigned long node_count, real_orientation * orientations);
extern void compute_base_node_orientations_from_buffer(c_model_animation const * animation, c_animation_data const * animation_data, s_animation_codec_header const * data_header, unsigned long frame_index, unsigned long node_count, real_orientation * orientations);

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_COMPUTE_ORIENTATIONS_H__


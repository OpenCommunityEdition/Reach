#ifndef __ANIMATED_STREAM_PACKER_H__
#define __ANIMATED_STREAM_PACKER_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_packed_quaternion;
struct s_packed_quaternion_range;
struct s_packed_translation;
struct s_packed_translation_range;
struct s_packed_scale;
struct s_packed_scale_range;

template<typename t_type, typename t_packed_type, typename t_packed_range_type, long k_component_count, long k_signature>
class t_packed_animation_stream_header
{
public:
    static bool byte_swap(unsigned char * data, bool swapping_to_native_endian_format);
    static bool interpolate_sample(unsigned char const * data, long frame_index, t_type * out_value);
};

typedef t_packed_animation_stream_header<real32_quaternion, s_packed_quaternion, s_packed_quaternion_range, 4, 'R'> t_packed_rotation_stream_header;
typedef t_packed_animation_stream_header<real_point3d, s_packed_translation, s_packed_translation_range, 3, 'T'> t_packed_translation_stream_header;
typedef t_packed_animation_stream_header<real, s_packed_scale, s_packed_scale_range, 1, 'S'> t_packed_scale_stream_header;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATED_STREAM_PACKER_H__


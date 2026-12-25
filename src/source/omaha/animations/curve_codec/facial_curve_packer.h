#pragma once
#ifndef __FACIAL_CURVE_PACKER_H__
#define __FACIAL_CURVE_PACKER_H__

/* ---------- headers */

/* ---------- constants */

long const MAX_FACIAL_ANIMATION_KEY_SPAWN_TIME_IN_FRAME = 127;

/* ---------- definitions */

class s_animation_byte_pool;

struct s_raw_facial_animation_key
{
	float time;
	float value;
	float slope_in;
	float slope_out;
};

struct s_facial_animation_stream_header
{
public:
	static bool byte_swap(unsigned char * buffer, bool swapping_to_native_endian_format);
	static long pack(long key_count, s_raw_facial_animation_key const * facial_keys, s_animation_byte_pool * output_pool);
	static bool interpolate(unsigned char const * buffer, float search_time, float * out_value);

	short m_key_count;
	short m_start_time_in_frame;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FACIAL_CURVE_PACKER_H__


#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\curve_codec\\facial_curve_packer.cpp"

/* ---------- headers */

#include "omaha\animations\curve_codec\facial_curve_packer.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\animations\curve_codec\animated_parameter_packer.h"
#include "omaha\animations\curve_codec\catmull_spline.h"
#include "omaha\memory\byte_swapping.h"

/* ---------- constants */

#undef TEST_BIT
#define TEST_BIT(flags, bit) (((flags) & FLAG(bit)) != 0)

float const k_facial_animation_frames_per_second = 30.0f;
float const k_facial_animation_weight_scale = 255.0f;
long const k_facial_animation_key_has_no_weight_bit = 7;

/* ---------- definitions */

/* ---------- prototypes */

long convert_time_to_frame(float time);
long add_one_key(long spawn_time_in_frame, float weight, s_animation_byte_pool * pool, long * inout_key_count);
long pack_time_and_weight(long spawn_time_in_frame, float weight, unsigned char * out_buffer);
unsigned char pack_weight(float weight);
long unpack_time_and_weight(unsigned char const * pool, long * out_spawn_time_in_frame, float * out_weight);
float unpack_weight(unsigned char packed_weight);

/* ---------- globals */

/* ---------- public code */

bool s_facial_animation_stream_header::byte_swap(unsigned char * buffer, bool swapping_to_native_endian_format)
{
	assert_tag_debug_untracked_jul_11_2011(109, buffer);

	s_facial_animation_stream_header * header = reinterpret_cast<s_facial_animation_stream_header *>(buffer);

	if (swapping_to_native_endian_format)
	{
		byte_swap_type(&header->m_key_count, 1);
		byte_swap_type(&header->m_start_time_in_frame, 1);
	}

	if (!swapping_to_native_endian_format)
	{
		byte_swap_type(&header->m_key_count, 1);
		byte_swap_type(&header->m_start_time_in_frame, 1);
	}

	return true;
}

long s_facial_animation_stream_header::pack(long key_count, s_raw_facial_animation_key const * facial_keys, s_animation_byte_pool * output_pool)
{
	assert_tag_debug_untracked_jul_11_2011(156, facial_keys && output_pool);

	s_animation_byte_pool local_pool;
	s_facial_animation_stream_header header;
	local_pool.append_allocation(sizeof(header));

	long final_key_count = 0;
	long prev_key_time_in_frame = -10000;

	for (long key_index = 0; key_index < key_count; key_index++)
	{
		s_raw_facial_animation_key const * facial_key = &facial_keys[key_index];
		long key_time_in_frame = convert_time_to_frame(facial_key->time);

		if (key_index == 0)
		{
			header.m_start_time_in_frame = static_cast<short>(key_time_in_frame);
			add_one_key(0, facial_key->value, &local_pool, &final_key_count);
			prev_key_time_in_frame = key_time_in_frame;
		}
		else
		{
			assert_tag_debug_untracked_jul_11_2011(181, -10000 != prev_key_time_in_frame);

			long delta_in_frames = key_time_in_frame - prev_key_time_in_frame;
			if (delta_in_frames <= MAX_FACIAL_ANIMATION_KEY_SPAWN_TIME_IN_FRAME)
			{
				add_one_key(delta_in_frames, facial_key->value, &local_pool, &final_key_count);
			}
			else
			{
				assert_tag_debug_untracked_jul_11_2011(189, key_index > 0);

				s_raw_facial_animation_key const * prev_key = &facial_keys[key_index - 1];
				long new_key_time_in_frame = prev_key_time_in_frame;

				while (new_key_time_in_frame < key_time_in_frame)
				{
					long step = MIN(key_time_in_frame - new_key_time_in_frame, MAX_FACIAL_ANIMATION_KEY_SPAWN_TIME_IN_FRAME);
					new_key_time_in_frame += step;

					float ratio = static_cast<float>(new_key_time_in_frame - prev_key_time_in_frame) / static_cast<float>(key_time_in_frame - prev_key_time_in_frame);
					assert_tag_debug_untracked_jul_11_2011(200, ratio >= 0 && ratio <= 1);

					float weight = prev_key->value * (1.0f - ratio) + facial_key->value * ratio;
					add_one_key(step, weight, &local_pool, &final_key_count);
				}

				assert_tag_debug_untracked_jul_11_2011(205, key_time_in_frame == new_key_time_in_frame);
			}

			prev_key_time_in_frame = key_time_in_frame;
		}
	}

	assert_tag_debug_untracked_jul_11_2011(211, final_key_count >= key_count);

	header.m_key_count = static_cast<short>(final_key_count);
	local_pool.write(0, &header, 1);

	long pool_size = local_pool.size();
	output_pool->append_pool(&local_pool);

	return pool_size;
}

/* ---------- private code */

long convert_time_to_frame(float time)
{
	long frame = static_cast<long>(time * k_facial_animation_frames_per_second);
	return frame;
}

long add_one_key(long spawn_time_in_frame, float weight, s_animation_byte_pool * pool, long * inout_key_count)
{
	unsigned char buffer[2];
	long packed_size = pack_time_and_weight(spawn_time_in_frame, weight, buffer);

	for (long byte_index = 0; byte_index < packed_size; byte_index++)
	{
		pool->append(&buffer[byte_index], 1);
	}

	(*inout_key_count)++;

	return packed_size;
}

long pack_time_and_weight(long spawn_time_in_frame, float weight, unsigned char * out_buffer)
{
	assert_tag_debug_untracked_jul_11_2011(55, spawn_time_in_frame >= 0);
	assert_tag_debug_untracked_jul_11_2011(56, spawn_time_in_frame <= MAX_FACIAL_ANIMATION_KEY_SPAWN_TIME_IN_FRAME);

	long byte_count;
	unsigned char time_in_byte = static_cast<unsigned char>(spawn_time_in_frame);
	unsigned char weight_in_byte = pack_weight(weight);

	assert_tag_debug_untracked_jul_11_2011(62, false == TEST_BIT(time_in_byte, 7));

	if (weight_in_byte == 0)
	{
		SET_FLAG(time_in_byte, k_facial_animation_key_has_no_weight_bit, true);
		out_buffer[0] = time_in_byte;
		byte_count = 1;
	}
	else
	{
		out_buffer[0] = time_in_byte;
		out_buffer[1] = weight_in_byte;
		byte_count = 2;
	}

	return byte_count;
}

unsigned char pack_weight(float weight)
{
	unsigned char result = static_cast<unsigned char>(PIN(weight, 0.0f, 1.0f) * k_facial_animation_weight_scale);
	return result;
}

bool s_facial_animation_stream_header::interpolate(unsigned char const * buffer, float search_time, float * out_value)
{
	bool success = false;
	*out_value = 0.0f;

	assert_tag_debug_untracked_jul_11_2011(232, buffer && out_value);

	s_facial_animation_stream_header const * header = reinterpret_cast<s_facial_animation_stream_header const *>(buffer);
	if (header->m_key_count == 0)
	{
		goto finish;
	}

	assert_tag_debug_untracked_jul_11_2011(242, header->m_key_count >= 1);

	long key_time_a;
	float last_weight;
	long const header_size = sizeof(s_facial_animation_stream_header);
	unsigned char const * packed_keys = buffer + header_size;
	long search_time_in_frame = convert_time_to_frame(search_time);
	long stream_position = unpack_time_and_weight(packed_keys, &key_time_a, &last_weight);

	key_time_a += header->m_start_time_in_frame;
	if (key_time_a > search_time_in_frame)
	{
		*out_value = 0.0f;
		success = true;
		goto finish;
	}

	for (long key_index = 1; key_index < header->m_key_count; key_index++)
	{
		long key_delta_time;
		float key_weight_b;
		long key_size_b = unpack_time_and_weight(&packed_keys[stream_position], &key_delta_time, &key_weight_b);
		long key_time_b = key_time_a + key_delta_time;

		assert_tag_debug_untracked_jul_11_2011(271, key_time_a <= search_time_in_frame);

		if (key_time_a <= search_time_in_frame && search_time_in_frame <= key_time_b)
		{
			if (key_time_b == key_time_a)
			{
				*out_value = last_weight;
				success = true;
			}
			else if (key_time_b > key_time_a)
			{
				s_catmull_spline spline;
				spline.p0 = last_weight;
				spline.p1 = key_weight_b;
				spline.m0 = 0.0f;
				spline.m1 = 0.0f;

				float t = static_cast<float>(search_time_in_frame - key_time_a) / static_cast<float>(key_time_b - key_time_a);
				assert_tag_debug_untracked_jul_11_2011(287, t>=0 && t<= 1);

				*out_value = spline.interpolate_by_time(t);
				success = true;
			}
			else
			{
				halt_tag_debug_untracked_jul_11_2011(292, "false");
			}
		}
		else
		{
			assert_tag_debug_untracked_jul_11_2011(296, search_time_in_frame > key_time_b);

			key_time_a = key_time_b;
			last_weight = key_weight_b;
			stream_position += key_size_b;
		}

		if (success)
		{
			goto finish;
		}
	}

	if (!success)
	{
		assert_tag_debug_untracked_jul_11_2011(308, search_time_in_frame >= key_time_a);

		*out_value = last_weight;
	}

finish:
	return success;
}

long unpack_time_and_weight(unsigned char const * pool, long * out_spawn_time_in_frame, float * out_weight)
{
	assert_tag_debug_untracked_jul_11_2011(85, pool);

	long byte_count;
	if (pool[0] & FLAG(k_facial_animation_key_has_no_weight_bit))
	{
		*out_spawn_time_in_frame = pool[0] & MAX_FACIAL_ANIMATION_KEY_SPAWN_TIME_IN_FRAME;
		*out_weight = 0.0f;
		byte_count = 1;
	}
	else
	{
		*out_spawn_time_in_frame = pool[0];
		*out_weight = unpack_weight(pool[1]);
		byte_count = 2;
	}

	return byte_count;
}

float unpack_weight(unsigned char packed_weight)
{
	return static_cast<float>(packed_weight) / k_facial_animation_weight_scale;
}

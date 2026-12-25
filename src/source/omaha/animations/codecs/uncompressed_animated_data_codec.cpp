#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\codecs\\uncompressed_animated_data_codec.cpp"

/* ---------- headers */

#include "omaha\animations\codecs\uncompressed_animated_data_codec.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\animations\animation_compute_orientations_interface.h"
#include "omaha\animations\animation_debug.h"
#include "omaha\animations\codecs\compression_tools.h"
#include "omaha\memory\byte_swapping.h"

/* ---------- constants */

/* ---------- definitions */

typedef real_quaternion R;
typedef real_point3d T;
typedef real S;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private code */

static inline real_quaternion const * get_node_rotation_list(s_animation_codec_header const * header, long node)
{
	assert_tag_debug_untracked_jul_11_2011(18, VALID_INDEX(node, header->total_rotated_nodes));

	s_fullframe_codec_header const * local_header = reinterpret_cast<s_fullframe_codec_header const *>(header);
	return reinterpret_cast<real_quaternion const *>(reinterpret_cast<char const *>(local_header + 1) + static_cast<unsigned long>(node) * local_header->rotation_stride);
}

static inline real_point3d const * get_node_translation_list(s_animation_codec_header const * header, long node)
{
	assert_tag_debug_untracked_jul_11_2011(27, VALID_INDEX(node, header->total_translated_nodes));

	s_fullframe_codec_header const * local_header = reinterpret_cast<s_fullframe_codec_header const *>(header);
	return reinterpret_cast<real_point3d const *>((reinterpret_cast<char const *>(local_header) + local_header->translation_offset) + static_cast<unsigned long>(node) * local_header->translation_stride);
}

static inline float const * get_node_scale_list(s_animation_codec_header const * header, long node)
{
	assert_tag_debug_untracked_jul_11_2011(36, VALID_INDEX(node, header->total_scaled_nodes));

	s_fullframe_codec_header const * local_header = reinterpret_cast<s_fullframe_codec_header const *>(header);
	return reinterpret_cast<float const *>((reinterpret_cast<char const *>(local_header) + local_header->scale_offset) + static_cast<unsigned long>(node) * local_header->scale_stride);
}

/* ---------- public code */

void c_uncompressed_animated_data_codec::decompress_rotation(
	s_animation_codec_header const * __restrict data_header,
	long node_index,
	long frame_index_a,
	long frame_index_b,
	float blend_t,
	float blend_v,
	real_orientation * __restrict output)
{
	assert_tag_debug_untracked_jul_11_2011(53, VALID_INDEX(node_index, data_header->total_rotated_nodes));

	real_quaternion const * rotation_list = get_node_rotation_list(data_header, node_index);
	output->rotation = rotation_list[frame_index_a];

	if (is_debug_animation_solving_enabled())
	{
		assert_tag_debug_untracked_jul_11_2011(56, valid_real_quaternion(&output->rotation));
	}
}

void c_uncompressed_animated_data_codec::fast_decompress_rotation(
	s_animation_codec_header const * __restrict data_header,
	long node_index,
	long frame_index_a,
	long frame_index_b,
	float blend_t,
	float blend_v,
	real_orientation * __restrict output)
{
	assert_tag_debug_untracked_jul_11_2011(68, VALID_INDEX(node_index, data_header->total_rotated_nodes));

	real_quaternion const * rotation_list = get_node_rotation_list(data_header, node_index);
	output->rotation = rotation_list[frame_index_a];

	if (is_debug_animation_solving_enabled())
	{
		assert_tag_debug_untracked_jul_11_2011(71, valid_real_quaternion(&output->rotation));
	}
}

void c_uncompressed_animated_data_codec::decompress_translation(
	s_animation_codec_header const * __restrict data_header,
	long node_index,
	long frame_index_a,
	long frame_index_b,
	float blend_t,
	float blend_v,
	real_orientation * __restrict output)
{
	assert_tag_debug_untracked_jul_11_2011(83, VALID_INDEX(node_index, data_header->total_translated_nodes));

	real_point3d const * translation_list = get_node_translation_list(data_header, node_index);
	output->translation = translation_list[frame_index_a];

	if (is_debug_animation_solving_enabled())
	{
		assert_tag_debug_untracked_jul_11_2011(86, valid_real_point3d(&output->translation));
	}
}

void c_uncompressed_animated_data_codec::fast_decompress_translation(
	s_animation_codec_header const * __restrict data_header,
	long node_index,
	long frame_index_a,
	long frame_index_b,
	float blend_t,
	float blend_v,
	real_orientation * __restrict output)
{
	assert_tag_debug_untracked_jul_11_2011(98, VALID_INDEX(node_index, data_header->total_translated_nodes));

	real_point3d const * translation_list = get_node_translation_list(data_header, node_index);
	output->translation = translation_list[frame_index_a];

	if (is_debug_animation_solving_enabled())
	{
		assert_tag_debug_untracked_jul_11_2011(101, valid_real_point3d(&output->translation));
	}
}

void c_uncompressed_animated_data_codec::decompress_scale(
	s_animation_codec_header const * __restrict data_header,
	long node_index,
	long frame_index_a,
	long frame_index_b,
	float blend_t,
	float blend_v,
	real_orientation * __restrict output)
{
	assert_tag_debug_untracked_jul_11_2011(113, VALID_INDEX(node_index, data_header->total_scaled_nodes));

	float const * scale_list = get_node_scale_list(data_header, node_index);
	output->scale = scale_list[frame_index_a];

	if (is_debug_animation_solving_enabled())
	{
		assert_tag_debug_untracked_jul_11_2011(116, valid_real(output->scale));
	}
}

void c_uncompressed_animated_data_codec::fast_decompress_scale(
	s_animation_codec_header const * __restrict data_header,
	long node_index,
	long frame_index_a,
	long frame_index_b,
	float blend_t,
	float blend_v,
	real_orientation * __restrict output)
{
	assert_tag_debug_untracked_jul_11_2011(128, VALID_INDEX(node_index, data_header->total_scaled_nodes));

	float const * scale_list = get_node_scale_list(data_header, node_index);
	output->scale = scale_list[frame_index_a];

	if (is_debug_animation_solving_enabled())
	{
		assert_tag_debug_untracked_jul_11_2011(131, valid_real(output->scale));
	}
}

void c_uncompressed_animated_data_codec::byteswap_animation(
	s_animation_codec_header * header,
	long animation_data_size,
	bool swapping_to_native_endian_format)
{
	s_fullframe_codec_header * actual_header = reinterpret_cast<s_fullframe_codec_header *>(header);

	if (swapping_to_native_endian_format)
	{
		byte_swap_type(actual_header, 1);
	}

	assert_tag_debug_untracked_jul_11_2011(152, actual_header->rotation_stride%sizeof(R)==0);
	assert_tag_debug_untracked_jul_11_2011(153, actual_header->translation_stride%sizeof(T)==0);
	assert_tag_debug_untracked_jul_11_2011(154, actual_header->scale_stride%sizeof(S)==0);

	long rotation_count = (actual_header->rotation_stride / sizeof(R)) * header->total_rotated_nodes;
	long translation_count = (actual_header->translation_stride / sizeof(T)) * header->total_translated_nodes;
	long scale_count = (actual_header->scale_stride / sizeof(S)) * header->total_scaled_nodes;

	if (rotation_count)
	{
		byte_swap_type(const_cast<R *>(get_node_rotation_list(header, 0)), rotation_count);
	}
	if (translation_count)
	{
		byte_swap_type(const_cast<T *>(get_node_translation_list(header, 0)), translation_count);
	}
	if (scale_count)
	{
		byte_swap_type(const_cast<S *>(get_node_scale_list(header, 0)), scale_count);
	}

	if (!swapping_to_native_endian_format)
	{
		byte_swap_type(actual_header, 1);
	}
}

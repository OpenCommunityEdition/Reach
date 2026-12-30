#ifndef __ANIMATION_DATA_H__
#define __ANIMATION_DATA_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\animations\animation_constants.h"
#include "omaha\animations\curve_codec\animated_stream_packer.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\memory\static_arrays.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\animation_data.h"

/* ---------- constants */

enum e_internal_data_type
{
    _data_type_default = 0,
    _data_type_compressed,
    _data_type_static_node_flags,
    _data_type_animated_node_flags,
    _data_type_movement,
    _data_type_pill_offset,
    _data_type_uncompressed,
    _data_type_blend_screen,
    _data_type_object_space_offset,
    _data_type_ik_chain_event,
    _data_type_ik_chain_control,
    _data_type_ik_chain_proxy,
    _data_type_ik_chain_pole_vector,
    _data_type_uncompressed_object_space,
    _data_type_fik_anchor,
    _data_type_uncompressed_object_space_node_flags,
    _data_type_compressed_event_curve,
    k_internal_data_type_count,
};

enum e_blend_screen_type
{
    _blend_screen_type_linear = 0,
    _blend_screen_type_delaunay,
    _blend_screen_type_sample_sphere,
    k_blend_screen_type_count,
};

enum e_extended_block_codec
{
    _extended_block_codec_uncompressed = 0,
    _extended_block_codec_curve,
    k_extended_block_codec_count,
    _extended_block_codec_none = 255,
};

enum
{
    k_total_orientation_components = 3,
};

static unsigned long const k_fik_anchor_data_signature = 'FI';

/* ---------- definitions */

typedef unsigned long dword;

struct animation_frame_info_xy_translation
{
    vector2d offset;
};

struct animation_frame_info_xy_translation_yaw_rotation
{
    vector2d offset;
    real yaw;
};

struct animation_frame_info_xyz_translation_yaw_rotation
{
    vector3d offset;
    real yaw;
};

struct animation_frame_info_xyz_translation_angle_axis_rotation
{
    vector3d offset;
    vector3d rotation;
};

struct s_blend_screen_data
{
    unsigned char type;
    unsigned char sample_count;
    unsigned char triangle_count;
    unsigned char unused;
    unsigned long samples_offset;
    unsigned long triangles_offset;
};

struct s_blend_screen_linear_segment
{
    unsigned char sample_indices[2];
    unsigned char neighbor_indices[2];
};

struct s_blend_screen_delaunay_triangle
{
    unsigned char sample_indices[3];
    unsigned char neighbor_indices[3];
    unsigned char unused[2];
};

struct s_blend_screen_sample_sphere_triangle
{
    unsigned char sample_indices[3];
    unsigned char neighbor_indices[3];
    unsigned char unused[2];
};

struct s_object_space_offset_data
{
    unsigned char node_count;
    unsigned char unused[3];
    unsigned long node_indices_offset;
    unsigned long orientations_offset;
};

struct s_fik_anchor_data_header
{
    short anchor_count;
    short version;
    unsigned short signature;
    short anchors_offset;
};

struct s_fik_anchor_data_entry
{
    short node_index;
    short rotation_stream_offset;
    short translation_stream_offset;
};

struct s_extended_block_data_header
{
    unsigned char codec_type;
    unsigned char entry_count;
    unsigned char unused[2];
    unsigned long value_counts_offset;
    unsigned long value_offsets_offset;
};

class c_model_animation_graph;

class c_animation_data_sizes
{
public:
    long get_data_size(e_internal_data_type data_type) const;
    long get_data_offset(e_internal_data_type data_type) const;
    long total_size(void) const;
    bool contains_data(e_internal_data_type data_type) const;

private:
    long m_sizes[k_internal_data_type_count];
};

class c_animation_data
{
public:
    c_animation_data(void);
    ~c_animation_data(void);
    void setup(unsigned char const * data_address, long node_count, long movement_data_type, long frame_count, c_animation_data_sizes const * data_sizes);
    bool valid(void) const;
    unsigned char const * get_data(e_internal_data_type data_type) const;
    unsigned char const * base_address(void) const;
    unsigned char const * get_flag_data(long offset, long size, long component) const;
    unsigned long const * get_static_rotation_flags(void) const;
    unsigned long const * get_static_translation_flags(void) const;
    unsigned long const * get_static_scale_flags(void) const;
    unsigned long const * get_animated_translation_flags(void) const;
    unsigned long const * get_animated_scale_flags(void) const;
    c_animation_data_sizes const * get_data_sizes(void) const;
    bool node_contains_animated_rotation_data(short node_index) const;
    bool node_contains_animated_translation_data(short node_index) const;
    bool node_contains_animated_scale_data(short node_index) const;
    void * get_frame_info(short frame_index, short type_size) const;
    animation_frame_info_xy_translation const * get_frame_xy_translation(short frame_index) const;
    animation_frame_info_xy_translation_yaw_rotation const * get_frame_xy_translation_yaw_rotation(short frame_index) const;
    animation_frame_info_xyz_translation_yaw_rotation const * get_frame_xyz_translation_yaw_rotation(short frame_index) const;
    animation_frame_info_xyz_translation_angle_axis_rotation const * get_frame_xyz_translation_angle_axis_rotation(short frame_index) const;
    long get_animation_compression_codec(void) const;
    float get_animation_compression_rate(void) const;
    float get_animation_compression_error(void) const;
    void get_motion_data_for_frame_range(float start_frame, float end_frame, bool allow_looping, vector3d * out_translation_offset, vector3d * out_rotation_offset) const;
    void get_motion_data_for_frame(long frame_index, vector3d * out_translation_offset, vector3d * out_rotation_offset) const;
    void get_frame_xy_translation(short frame_index, vector2d * translation) const;
    void get_frame_xy_translation_yaw_rotation(short frame_index, vector2d * translation, float * yaw) const;
    void get_frame_xyz_translation_yaw_rotation(short frame_index, vector3d * translation, float * yaw) const;
    void get_frame_xyz_translation_angle_axis_rotation(short frame_index, vector3d * translation, vector3d * rotation) const;
    void get_pill_offset_for_frame(long frame_index, real_point3d * position, vector3d * position_delta) const;
    void flag_nodes_used_by_animation(c_big_flags_typed_no_init<long, 256> * nodes_touched) const;
    void flag_nodes_moved_by_animation(c_big_flags_typed_no_init<long, 256> * nodes_touched) const;
    void byte_swap(bool swapping_to_native_endian_format);
    long get_frame_count(void) const;
    long get_node_count(void) const;
    unsigned long const * get_animated_rotation_flags(void) const;
    bool node_or_any_parent_contains_animated_translation_data(c_model_animation_graph const * graph, short node_index) const;

private:
    unsigned char const * m_data;
    c_animation_data_sizes const * m_data_sizes;
    unsigned char m_node_count;
    unsigned char m_movement_data_type;
    short m_frame_count;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename t_type>
void byte_swap_entries(bool swapping_to_native_endian_format, long const * value_offsets, long entry_count, unsigned char * block_address);

template<>
inline void byte_swap_entries<real_orientation>(bool swapping_to_native_endian_format, long const * value_offsets, long entry_count, unsigned char * block_address)
{
    assert_tag_debug_untracked_jul_11_2011(156, entry_count%k_total_orientation_components==0);

    for (long entry_index = 0; entry_index < entry_count; entry_index += k_total_orientation_components)
    {
        unsigned char * stream = NULL;

        stream = block_address + value_offsets[entry_index];
        t_packed_rotation_stream_header::byte_swap(stream, swapping_to_native_endian_format);

        stream = block_address + value_offsets[entry_index + 1];
        t_packed_translation_stream_header::byte_swap(stream, swapping_to_native_endian_format);

        stream = block_address + value_offsets[entry_index + 2];
        t_packed_scale_stream_header::byte_swap(stream, swapping_to_native_endian_format);
    }
}

template<>
inline void byte_swap_entries<real_point3d>(bool swapping_to_native_endian_format, long const * value_offsets, long entry_count, unsigned char * block_address)
{
    for (long entry_index = 0; entry_index < entry_count; entry_index++)
    {
        unsigned char * stream = block_address + value_offsets[entry_index];
        t_packed_translation_stream_header::byte_swap(stream, swapping_to_native_endian_format);
    }
}

template<>
inline void byte_swap_entries<float>(bool swapping_to_native_endian_format, long const * value_offsets, long entry_count, unsigned char * block_address)
{
    for (long entry_index = 0; entry_index < entry_count; entry_index++)
    {
        unsigned char * stream = block_address + value_offsets[entry_index];
        t_packed_scale_stream_header::byte_swap(stream, swapping_to_native_endian_format);
    }
}

template<typename t_type>
void byte_swap_extended_block_data(bool swapping_to_native_endian_format, s_extended_block_data_header * header, bool force_curve_codec)
{
    assert_tag_debug_untracked_jul_11_2011(207, header);

    unsigned char * block_address = reinterpret_cast<unsigned char *>(header);

    if (swapping_to_native_endian_format)
    {
        byte_swap_type(header, 1);
    }

    long entry_count = header->entry_count;
    short * value_counts = reinterpret_cast<short *>(block_address + header->value_counts_offset);
    long * value_offsets = reinterpret_cast<long *>(block_address + header->value_offsets_offset);
    unsigned char codec_type = header->codec_type;

    if (swapping_to_native_endian_format)
    {
        byte_swap_type(value_counts, entry_count);
        byte_swap_type(value_offsets, entry_count);
    }

    if (force_curve_codec)
    {
        codec_type = _extended_block_codec_curve;
    }

    switch (static_cast<e_extended_block_codec>(codec_type))
    {
    case _extended_block_codec_uncompressed:
    case _extended_block_codec_none:
        for (long index = 0; index < entry_count; index++)
        {
            t_type * data = reinterpret_cast<t_type *>(block_address + value_offsets[index]);
            short value_count = value_counts[index];
            byte_swap_type(data, value_count);
        }
        break;
    case _extended_block_codec_curve:
        byte_swap_entries<t_type>(swapping_to_native_endian_format, value_offsets, entry_count, block_address);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(255, "unreachable");
        break;
    }

    if (!swapping_to_native_endian_format)
    {
        byte_swap_type(header, 1);
        byte_swap_type(value_counts, entry_count);
        byte_swap_type(value_offsets, entry_count);
    }
}

inline void * c_animation_data::get_frame_info(short frame_index, short type_size) const
{
    assert_tag_debug_untracked_jul_11_2011(697, frame_index>=0 && frame_index<m_frame_count);
    assert_tag_debug_untracked_jul_11_2011(698, (frame_index*type_size)+type_size <= m_data_sizes->get_data_size(_data_type_movement));

    unsigned char const * movement_data = get_data(_data_type_movement);
    return const_cast<unsigned char *>(&movement_data[frame_index * type_size]);
}

inline long c_animation_data::get_node_count(void) const
{
    return m_node_count;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ANIMATION_DATA_H__


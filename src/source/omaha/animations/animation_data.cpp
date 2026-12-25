#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\animation_data.cpp"

/* ---------- headers */

#include <math.h>

#include "omaha\animations\animation_data.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\animations\animation_compute_orientations_interface.h"
#include "omaha\animations\animation_constants.h"
#include "omaha\animations\animation_definitions.h"
#include "omaha\animations\animation_graph.h"
#include "omaha\animations\codecs\animation_codecs.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\byte_swapping.h"

/* ---------- constants */

enum
{
    UNSIGNED_CHAR_MAX = 0xFF,
    SHORT_MAX = 0x7FFF,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_animation_data::setup(unsigned char const * data_address, long node_count, long movement_data_type, long frame_count, c_animation_data_sizes const * data_sizes)
{
    assert_tag_debug_untracked_jul_11_2011(26, data_sizes);
    assert_tag_debug_untracked_jul_11_2011(27, node_count>0 && node_count<UNSIGNED_CHAR_MAX);
    assert_tag_debug_untracked_jul_11_2011(28, movement_data_type>=0 && movement_data_type<UNSIGNED_CHAR_MAX);
    assert_tag_debug_untracked_jul_11_2011(29, frame_count>0 && frame_count<SHORT_MAX);

    m_data = data_address;

    if (m_data)
    {
        m_node_count = static_cast<unsigned char>(node_count);
        m_movement_data_type = static_cast<unsigned char>(movement_data_type);
        m_frame_count = static_cast<short>(frame_count);
        m_data_sizes = data_sizes;
    }
    else
    {
        m_node_count = 0;
        m_movement_data_type = 0;
        m_frame_count = 0;
        m_data_sizes = data_sizes;
    }
}

animation_frame_info_xy_translation const * c_animation_data::get_frame_xy_translation(short frame_index) const
{
    return static_cast<animation_frame_info_xy_translation const *>(get_frame_info(frame_index, sizeof(animation_frame_info_xy_translation)));
}

animation_frame_info_xy_translation_yaw_rotation const * c_animation_data::get_frame_xy_translation_yaw_rotation(short frame_index) const
{
    return static_cast<animation_frame_info_xy_translation_yaw_rotation const *>(get_frame_info(frame_index, sizeof(animation_frame_info_xy_translation_yaw_rotation)));
}

animation_frame_info_xyz_translation_yaw_rotation const * c_animation_data::get_frame_xyz_translation_yaw_rotation(short frame_index) const
{
    return static_cast<animation_frame_info_xyz_translation_yaw_rotation const *>(get_frame_info(frame_index, sizeof(animation_frame_info_xyz_translation_yaw_rotation)));
}

animation_frame_info_xyz_translation_angle_axis_rotation const * c_animation_data::get_frame_xyz_translation_angle_axis_rotation(short frame_index) const
{
    return static_cast<animation_frame_info_xyz_translation_angle_axis_rotation const *>(get_frame_info(frame_index, sizeof(animation_frame_info_xyz_translation_angle_axis_rotation)));
}

long c_animation_data::get_animation_compression_codec(void) const
{
    assert_tag_debug_untracked_jul_11_2011(74, valid());

    long result = 0;

    if (m_data_sizes->contains_data(_data_type_compressed))
    {
        s_animation_codec_header const * compressed_data = reinterpret_cast<s_animation_codec_header const *>(get_data(_data_type_compressed));
        result = compressed_data->compression_type;
    }

    return result;
}

float c_animation_data::get_animation_compression_rate(void) const
{
    assert_tag_debug_untracked_jul_11_2011(87, valid());

    float result = 0.0f;

    if (m_data_sizes->contains_data(_data_type_compressed))
    {
        s_animation_codec_header const * compressed_data = reinterpret_cast<s_animation_codec_header const *>(get_data(_data_type_compressed));
        result = compressed_data->compression_rate;
    }

    return result;
}

float c_animation_data::get_animation_compression_error(void) const
{
    assert_tag_debug_untracked_jul_11_2011(99, valid());

    float result = 0.0f;

    if (m_data_sizes->contains_data(_data_type_compressed))
    {
        s_animation_codec_header const * compressed_data = reinterpret_cast<s_animation_codec_header const *>(get_data(_data_type_compressed));
        result = compressed_data->error_value;
    }

    return result;
}

void c_animation_data::get_motion_data_for_frame_range(float start_frame, float end_frame, bool allow_looping, vector3d * out_translation_offset, vector3d * out_rotation_offset) const
{
    assert_tag_debug_untracked_jul_11_2011(116, out_translation_offset);
    assert_tag_debug_untracked_jul_11_2011(117, out_rotation_offset);
    assert_tag_debug_untracked_jul_11_2011(118, valid());
    assert_tag_debug_untracked_jul_11_2011(119, start_frame>=0.f);
    assert_tag_debug_untracked_jul_11_2011(120, end_frame>=0.0f);

    float pinned_end_frame = end_frame;
    long start_frame_index = static_cast<long>(start_frame);
    long clamped_end_frame_index = static_cast<long>(ceil(end_frame) + real_sgn(ceil(end_frame)) * 0.5f);

    if (!allow_looping && pinned_end_frame > static_cast<float>(m_frame_count))
    {
        pinned_end_frame = static_cast<float>(m_frame_count);
        clamped_end_frame_index = m_frame_count;
    }

    if (clamped_end_frame_index == start_frame_index + 1)
    {
        vector3d frame_translation;
        vector3d frame_rotation;
        float offset_scale = (1.0f - (start_frame - static_cast<float>(start_frame_index))) - (static_cast<float>(clamped_end_frame_index) - pinned_end_frame);

        get_motion_data_for_frame(start_frame_index, &frame_translation, &frame_rotation);
        scale_vector3d(&frame_translation, offset_scale, out_translation_offset);
        scale_vector3d(&frame_rotation, offset_scale, out_rotation_offset);
    }
    else
    {
        vector3d accumulated_translation = { 0.0f, 0.0f, 0.0f };
        vector3d accumulated_rotation = { 0.0f, 0.0f, 0.0f };
        float real_frame_index = static_cast<float>(start_frame_index);

        for (long frame_index = start_frame_index; frame_index < clamped_end_frame_index; frame_index++, real_frame_index += 1.0f)
        {
            assert_tag_debug_untracked_jul_11_2011(159, frame_index<k_animation_maximum_frames);

            float first_weight = 1.0f - (start_frame - real_frame_index);
            float last_weight = pinned_end_frame - real_frame_index;
            vector3d frame_translation;
            vector3d frame_rotation;

            get_motion_data_for_frame(frame_index % m_frame_count, &frame_translation, &frame_rotation);

            if (frame_index == start_frame_index)
            {
                scale_vector3d(&frame_translation, first_weight, &frame_translation);
                scale_vector3d(&frame_rotation, first_weight, &frame_rotation);
            }
            else if (frame_index == clamped_end_frame_index - 1)
            {
                scale_vector3d(&frame_translation, last_weight, &frame_translation);
                scale_vector3d(&frame_rotation, last_weight, &frame_rotation);
            }

            add_vectors3d(&accumulated_translation, &frame_translation, &accumulated_translation);
            add_vectors3d(&accumulated_rotation, &frame_rotation, &accumulated_rotation);
        }

        *out_translation_offset = accumulated_translation;
        *out_rotation_offset = accumulated_rotation;
    }
}

void c_animation_data::get_motion_data_for_frame(long frame_index, vector3d * out_translation_offset, vector3d * out_rotation_offset) const
{
    assert_tag_debug_untracked_jul_11_2011(195, out_translation_offset);
    assert_tag_debug_untracked_jul_11_2011(196, out_rotation_offset);
    assert_tag_debug_untracked_jul_11_2011(197, VALID_INDEX(frame_index, m_frame_count));
    assert_tag_debug_untracked_jul_11_2011(198, valid());
    assert_tag_debug_untracked_jul_11_2011(201, m_movement_data_type>_animation_frame_info_type_none==m_data_sizes->contains_data(_data_type_movement));

    switch (m_movement_data_type)
    {
    case _animation_frame_info_type_none:
        out_translation_offset->i = 0.0f;
        out_translation_offset->j = 0.0f;
        out_translation_offset->k = 0.0f;
        out_rotation_offset->i = 0.0f;
        out_rotation_offset->j = 0.0f;
        out_rotation_offset->k = 0.0f;
        break;
    case _animation_frame_info_type_xy_translation:
        get_frame_xy_translation(static_cast<short>(frame_index), reinterpret_cast<vector2d *>(out_translation_offset));
        out_translation_offset->k = 0.0f;
        out_rotation_offset->i = 0.0f;
        out_rotation_offset->j = 0.0f;
        out_rotation_offset->k = 0.0f;
        break;
    case _animation_frame_info_type_xy_translation_yaw_rotation:
        get_frame_xy_translation_yaw_rotation(static_cast<short>(frame_index), reinterpret_cast<vector2d *>(out_translation_offset), &out_rotation_offset->k);
        out_translation_offset->k = 0.0f;
        out_rotation_offset->i = 0.0f;
        out_rotation_offset->j = 0.0f;
        break;
    case _animation_frame_info_type_xyz_translation_yaw_rotation:
        get_frame_xyz_translation_yaw_rotation(static_cast<short>(frame_index), out_translation_offset, &out_rotation_offset->k);
        out_rotation_offset->i = 0.0f;
        out_rotation_offset->j = 0.0f;
        break;
    case _animation_frame_info_type_xyz_translation_angle_axis_rotation:
        get_frame_xyz_translation_angle_axis_rotation(static_cast<short>(frame_index), out_translation_offset, out_rotation_offset);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(251, "unreachable");
        break;
    }
}

void c_animation_data::get_frame_xy_translation(short frame_index, vector2d * translation) const
{
    animation_frame_info_xy_translation const * info = static_cast<animation_frame_info_xy_translation const *>(get_frame_info(frame_index, sizeof(animation_frame_info_xy_translation)));

    translation->i = info->offset.i;
    translation->j = info->offset.j;
}

void c_animation_data::get_frame_xy_translation_yaw_rotation(short frame_index, vector2d * translation, float * yaw) const
{
    animation_frame_info_xy_translation_yaw_rotation const * info = static_cast<animation_frame_info_xy_translation_yaw_rotation const *>(get_frame_info(frame_index, sizeof(animation_frame_info_xy_translation_yaw_rotation)));

    translation->i = info->offset.i;
    translation->j = info->offset.j;
    *yaw = info->yaw;
}

void c_animation_data::get_frame_xyz_translation_yaw_rotation(short frame_index, vector3d * translation, float * yaw) const
{
    animation_frame_info_xyz_translation_yaw_rotation const * info = static_cast<animation_frame_info_xyz_translation_yaw_rotation const *>(get_frame_info(frame_index, sizeof(animation_frame_info_xyz_translation_yaw_rotation)));

    translation->i = info->offset.i;
    translation->j = info->offset.j;
    translation->k = info->offset.k;
    *yaw = info->yaw;
}

void c_animation_data::get_frame_xyz_translation_angle_axis_rotation(short frame_index, vector3d * translation, vector3d * rotation) const
{
    animation_frame_info_xyz_translation_angle_axis_rotation const * info = static_cast<animation_frame_info_xyz_translation_angle_axis_rotation const *>(get_frame_info(frame_index, sizeof(animation_frame_info_xyz_translation_angle_axis_rotation)));

    translation->i = info->offset.i;
    translation->j = info->offset.j;
    translation->k = info->offset.k;
    rotation->i = info->rotation.i;
    rotation->j = info->rotation.j;
    rotation->k = info->rotation.k;
}

void c_animation_data::get_pill_offset_for_frame(long frame_index, real_point3d * position, vector3d * position_delta) const
{
    assert_tag_debug_untracked_jul_11_2011(262, frame_index>=0 && frame_index<m_frame_count);
    assert_tag_debug_untracked_jul_11_2011(263, position);
    assert_tag_debug_untracked_jul_11_2011(264, position_delta);
    assert_tag_debug_untracked_jul_11_2011(265, valid());

    *position = *global_origin3d;
    *position_delta = *global_zero_vector3d;

    if (m_data_sizes->contains_data(_data_type_pill_offset))
    {
        real_point3d const * offset_data = reinterpret_cast<real_point3d const *>(get_data(_data_type_pill_offset));

        *position = offset_data[frame_index];

        if (frame_index + 1 < m_frame_count)
        {
            vector_from_points3d(&offset_data[frame_index], &offset_data[frame_index + 1], position_delta);
        }
    }
}

void c_animation_data::flag_nodes_used_by_animation(c_big_flags_typed_no_init<long, 256> * nodes_touched) const
{
    assert_tag_debug_untracked_jul_11_2011(288, nodes_touched);

    long total_size = m_data_sizes->get_data_size(_data_type_animated_node_flags);

    if (total_size)
    {
        unsigned char const * flags = get_data(_data_type_animated_node_flags);
        unsigned char * source = reinterpret_cast<unsigned char *>(nodes_touched->get_writeable_bits_direct());
        long component_size = total_size / 3;

        for (long i = 0; i < component_size; i++)
        {
            source[i] |= flags[i];
            source[i] |= flags[i + component_size];
            source[i] |= flags[i + component_size + component_size];
        }
    }

    total_size = m_data_sizes->get_data_size(_data_type_static_node_flags);

    if (total_size && m_data_sizes->contains_data(_data_type_default))
    {
        unsigned char const * flags = get_data(_data_type_static_node_flags);
        unsigned char * source = reinterpret_cast<unsigned char *>(nodes_touched->get_writeable_bits_direct());
        long component_size = total_size / 3;

        for (long i = 0; i < component_size; i++)
        {
            source[i] |= flags[i];
            source[i] |= flags[i + component_size];
            source[i] |= flags[i + component_size + component_size];
        }
    }
}

void c_animation_data::flag_nodes_moved_by_animation(c_big_flags_typed_no_init<long, 256> * nodes_touched) const
{
    assert_tag_debug_untracked_jul_11_2011(324, nodes_touched);

    long total_size = m_data_sizes->get_data_size(_data_type_animated_node_flags);

    if (total_size)
    {
        unsigned char const * flags = get_data(_data_type_animated_node_flags);
        unsigned char * source = reinterpret_cast<unsigned char *>(nodes_touched->get_writeable_bits_direct());
        long component_size = total_size / 3;

        for (long i = 0; i < component_size; i++)
        {
            source[i] |= flags[i];
            source[i] |= flags[i + component_size];
            source[i] |= flags[i + component_size + component_size];
        }
    }
}

#line 343
BYTE_SWAP_DEFINITION(real_point3d, 3, _4byte);

#line 350
BYTE_SWAP_DEFINITION(real_orientation, 1, EXTERN_BYTE_SWAP_CODE(real32_quaternion), EXTERN_BYTE_SWAP_CODE(real_point3d), _4byte);

#line 359
BYTE_SWAP_DEFINITION(animation_frame_info_xy_translation, 1, _4byte, _4byte);

#line 366
BYTE_SWAP_DEFINITION(animation_frame_info_xy_translation_yaw_rotation, 1, _4byte, _4byte, _4byte);

#line 374
BYTE_SWAP_DEFINITION(animation_frame_info_xyz_translation_yaw_rotation, 1, _4byte, _4byte, _4byte, _4byte);

#line 382
BYTE_SWAP_DEFINITION(animation_frame_info_xyz_translation_angle_axis_rotation, 1, _4byte, _4byte, _4byte, _4byte, _4byte, _4byte);

#line 390
BYTE_SWAP_DEFINITION(s_blend_screen_data, 1, _1byte, _1byte, _1byte, _1byte, _4byte, _4byte);

#line 402
BYTE_SWAP_DEFINITION(s_blend_screen_sample_sphere_triangle, 1, _1byte, _1byte, _1byte, _1byte, _1byte, _1byte, _1byte, _1byte);

#line 416
BYTE_SWAP_DEFINITION(s_blend_screen_delaunay_triangle, 1, _1byte, _1byte, _1byte, _1byte, _1byte, _1byte, _1byte, _1byte);

#line 430
BYTE_SWAP_DEFINITION(s_blend_screen_linear_segment, 1, _1byte, _1byte, _1byte, _1byte);

#line 440
BYTE_SWAP_DEFINITION(s_object_space_offset_data, 1, _1byte, _1byte, _1byte, _1byte, _4byte, _4byte);

#line 452
BYTE_SWAP_DEFINITION(s_extended_block_data_header, 1, _1byte, _1byte, _1byte, _1byte, _4byte, _4byte);

void c_animation_data::byte_swap(bool swapping_to_native_endian_format)
{
    if (m_data_sizes->contains_data(_data_type_compressed))
    {
        s_animation_codec_header * compressed_data = reinterpret_cast<s_animation_codec_header *>(const_cast<unsigned char *>(get_data(_data_type_compressed)));
        s_animation_codec_header compressed_header = *compressed_data;

        if (swapping_to_native_endian_format)
        {
            byte_swap_type(&compressed_header, 1);
        }

        if (get_codec_description(compressed_header.compression_type)->byteswapper)
        {
            get_codec_description(compressed_header.compression_type)->byteswapper(compressed_data, m_data_sizes->get_data_size(_data_type_compressed), swapping_to_native_endian_format);
        }
    }

    if (m_data_sizes->contains_data(_data_type_uncompressed))
    {
        s_animation_codec_header * uncompressed_data = reinterpret_cast<s_animation_codec_header *>(const_cast<unsigned char *>(get_data(_data_type_uncompressed)));
        s_animation_codec_header native_header = *uncompressed_data;

        if (swapping_to_native_endian_format)
        {
            byte_swap_type(&native_header, 1);
        }

        if (get_codec_description(native_header.compression_type)->byteswapper)
        {
            get_codec_description(native_header.compression_type)->byteswapper(uncompressed_data, m_data_sizes->get_data_size(_data_type_uncompressed), swapping_to_native_endian_format);
        }
    }

    if (m_data_sizes->contains_data(_data_type_default))
    {
        s_animation_codec_header * default_data = reinterpret_cast<s_animation_codec_header *>(const_cast<unsigned char *>(get_data(_data_type_default)));
        s_animation_codec_header default_header = *default_data;

        if (swapping_to_native_endian_format)
        {
            byte_swap_type(&default_header, 1);
        }

        if (get_codec_description(default_header.compression_type)->byteswapper)
        {
            get_codec_description(default_header.compression_type)->byteswapper(default_data, m_data_sizes->get_data_size(_data_type_default), swapping_to_native_endian_format);
        }
    }

    if (m_data_sizes->contains_data(_data_type_movement))
    {
        switch (m_movement_data_type)
        {
        case _animation_frame_info_type_none:
            break;
        case _animation_frame_info_type_xy_translation:
            get_frame_xy_translation(static_cast<short>(m_frame_count - 1));
            byte_swap_type(const_cast<animation_frame_info_xy_translation *>(get_frame_xy_translation(0)), m_frame_count);
            break;
        case _animation_frame_info_type_xy_translation_yaw_rotation:
            get_frame_xy_translation_yaw_rotation(static_cast<short>(m_frame_count - 1));
            byte_swap_type(const_cast<animation_frame_info_xy_translation_yaw_rotation *>(get_frame_xy_translation_yaw_rotation(0)), m_frame_count);
            break;
        case _animation_frame_info_type_xyz_translation_yaw_rotation:
            get_frame_xyz_translation_yaw_rotation(static_cast<short>(m_frame_count - 1));
            byte_swap_type(const_cast<animation_frame_info_xyz_translation_yaw_rotation *>(get_frame_xyz_translation_yaw_rotation(0)), m_frame_count);
            break;
        case _animation_frame_info_type_xyz_translation_angle_axis_rotation:
            get_frame_xyz_translation_angle_axis_rotation(static_cast<short>(m_frame_count - 1));
            byte_swap_type(const_cast<animation_frame_info_xyz_translation_angle_axis_rotation *>(get_frame_xyz_translation_angle_axis_rotation(0)), m_frame_count);
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(556, "unreachable");
            break;
        }
    }

    if (m_data_sizes->contains_data(_data_type_pill_offset))
    {
        real_point3d * pill_offsets = reinterpret_cast<real_point3d *>(const_cast<unsigned char *>(get_data(_data_type_pill_offset)));
        assert_tag_debug_untracked_jul_11_2011(565, m_data_sizes->get_data_size(_data_type_pill_offset)%sizeof(real_point3d)==0);
        byte_swap_type(pill_offsets, m_data_sizes->get_data_size(_data_type_pill_offset) / sizeof(real_point3d));
    }

    if (m_data_sizes->contains_data(_data_type_animated_node_flags))
    {
        dword * animated_node_flags = reinterpret_cast<dword *>(const_cast<unsigned char *>(get_data(_data_type_animated_node_flags)));
        assert_tag_debug_untracked_jul_11_2011(572, m_data_sizes->get_data_size(_data_type_animated_node_flags)%sizeof(dword)==0);
        byte_swap_type(animated_node_flags, m_data_sizes->get_data_size(_data_type_animated_node_flags) / sizeof(dword));
    }

    if (m_data_sizes->contains_data(_data_type_static_node_flags))
    {
        dword * static_node_flags = reinterpret_cast<dword *>(const_cast<unsigned char *>(get_data(_data_type_static_node_flags)));
        assert_tag_debug_untracked_jul_11_2011(579, m_data_sizes->get_data_size(_data_type_static_node_flags)%sizeof(dword)==0);
        byte_swap_type(static_node_flags, m_data_sizes->get_data_size(_data_type_static_node_flags) / sizeof(dword));
    }

    if (m_data_sizes->contains_data(_data_type_blend_screen))
    {
        unsigned char * base_address = const_cast<unsigned char *>(get_data(_data_type_blend_screen));
        s_blend_screen_data * block_header = reinterpret_cast<s_blend_screen_data *>(base_address);

        if (swapping_to_native_endian_format)
        {
            byte_swap_type(block_header, 1);
        }

        unsigned char type = block_header->type;
        vector2d * samples = reinterpret_cast<vector2d *>(base_address + block_header->samples_offset);
        unsigned char * primitive_data = base_address + block_header->triangles_offset;
        long number_of_samples = block_header->sample_count;
        long triangle_count = block_header->triangle_count;

        if (!swapping_to_native_endian_format)
        {
            byte_swap_type(block_header, 1);
        }

        byte_swap_type(samples, number_of_samples);

        if (type == _blend_screen_type_linear)
        {
            byte_swap_type(reinterpret_cast<s_blend_screen_linear_segment *>(primitive_data), triangle_count);
        }
        else if (type == _blend_screen_type_delaunay)
        {
            byte_swap_type(reinterpret_cast<s_blend_screen_delaunay_triangle *>(primitive_data), triangle_count);
        }
        else if (type == _blend_screen_type_sample_sphere)
        {
            byte_swap_type(reinterpret_cast<s_blend_screen_sample_sphere_triangle *>(primitive_data), triangle_count);
        }
    }

    if (m_data_sizes->contains_data(_data_type_object_space_offset))
    {
        unsigned char * base_address = const_cast<unsigned char *>(get_data(_data_type_object_space_offset));
        s_object_space_offset_data * offset_data = reinterpret_cast<s_object_space_offset_data *>(base_address);

        if (swapping_to_native_endian_format)
        {
            byte_swap_type(offset_data, 1);
        }

        unsigned char object_space_offset_node_count = offset_data->node_count;
        assert_tag_debug_untracked_jul_11_2011(635, object_space_offset_node_count<k_max_object_space_offset_node_count);

        short * node_indices = reinterpret_cast<short *>(base_address + offset_data->node_indices_offset);
        real_orientation * orientations = reinterpret_cast<real_orientation *>(base_address + offset_data->orientations_offset);

        if (!swapping_to_native_endian_format)
        {
            byte_swap_type(offset_data, 1);
        }

        byte_swap_type(node_indices, object_space_offset_node_count);
        byte_swap_type(orientations, object_space_offset_node_count * get_frame_count());
    }

    if (m_data_sizes->contains_data(_data_type_fik_anchor))
    {
        unsigned char * base = const_cast<unsigned char *>(get_data(_data_type_fik_anchor));
        s_fik_anchor_data_header * anchor_header = reinterpret_cast<s_fik_anchor_data_header *>(base);

        if (swapping_to_native_endian_format)
        {
            byte_swap_type(&anchor_header->anchor_count, 1);
            byte_swap_type(&anchor_header->version, 1);
            byte_swap_type(reinterpret_cast<short *>(&anchor_header->signature), 1);
            byte_swap_type(&anchor_header->anchors_offset, 1);
        }

        if (anchor_header->signature == k_fik_anchor_data_signature)
        {
            s_fik_anchor_data_entry * anchors = reinterpret_cast<s_fik_anchor_data_entry *>(base + anchor_header->anchors_offset);

            for (long anchor_index = 0; anchor_index < anchor_header->anchor_count; anchor_index++)
            {
                s_fik_anchor_data_entry * entry = &anchors[anchor_index];

                if (swapping_to_native_endian_format)
                {
                    byte_swap_type(&entry->node_index, 1);
                    byte_swap_type(&entry->rotation_stream_offset, 1);
                    byte_swap_type(&entry->translation_stream_offset, 1);
                }

                unsigned char * rotation_address = base + entry->rotation_stream_offset;
                bool success = t_packed_rotation_stream_header::byte_swap(rotation_address, swapping_to_native_endian_format);
                assert_tag_debug_untracked_jul_11_2011(681, success);

                unsigned char * translation_address = base + entry->translation_stream_offset;
                success = t_packed_translation_stream_header::byte_swap(translation_address, swapping_to_native_endian_format);
                assert_tag_debug_untracked_jul_11_2011(685, success);

                if (!swapping_to_native_endian_format)
                {
                    byte_swap_type(&entry->node_index, 1);
                    byte_swap_type(&entry->rotation_stream_offset, 1);
                    byte_swap_type(&entry->translation_stream_offset, 1);
                }
            }
        }

        if (!swapping_to_native_endian_format)
        {
            byte_swap_type(&anchor_header->anchor_count, 1);
            byte_swap_type(&anchor_header->version, 1);
            byte_swap_type(reinterpret_cast<short *>(&anchor_header->signature), 1);
            byte_swap_type(&anchor_header->anchors_offset, 1);
        }
    }

    if (m_data_sizes->contains_data(_data_type_ik_chain_event))
    {
        s_extended_block_data_header * event_data = reinterpret_cast<s_extended_block_data_header *>(const_cast<unsigned char *>(get_data(_data_type_ik_chain_event)));
        byte_swap_extended_block_data<real_orientation>(swapping_to_native_endian_format, event_data, false);
    }

    if (m_data_sizes->contains_data(_data_type_ik_chain_control))
    {
        s_extended_block_data_header * control_data = reinterpret_cast<s_extended_block_data_header *>(const_cast<unsigned char *>(get_data(_data_type_ik_chain_control)));
        byte_swap_extended_block_data<float>(swapping_to_native_endian_format, control_data, false);
    }

    if (m_data_sizes->contains_data(_data_type_ik_chain_proxy))
    {
        s_extended_block_data_header * proxy_data = reinterpret_cast<s_extended_block_data_header *>(const_cast<unsigned char *>(get_data(_data_type_ik_chain_proxy)));
        byte_swap_extended_block_data<real_orientation>(swapping_to_native_endian_format, proxy_data, false);
    }

    if (m_data_sizes->contains_data(_data_type_ik_chain_pole_vector))
    {
        s_extended_block_data_header * pole_vector_data = reinterpret_cast<s_extended_block_data_header *>(const_cast<unsigned char *>(get_data(_data_type_ik_chain_pole_vector)));
        byte_swap_extended_block_data<real_point3d>(swapping_to_native_endian_format, pole_vector_data, false);
    }

    if (m_data_sizes->contains_data(_data_type_compressed_event_curve))
    {
        s_extended_block_data_header * event_curve_data = reinterpret_cast<s_extended_block_data_header *>(const_cast<unsigned char *>(get_data(_data_type_compressed_event_curve)));
        byte_swap_extended_block_data<float>(swapping_to_native_endian_format, event_curve_data, true);
    }
}

long c_animation_data::get_frame_count(void) const
{
    return m_frame_count;
}

bool c_animation_data::node_or_any_parent_contains_animated_translation_data(c_model_animation_graph const * graph, short node_index) const
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(746, graph);

    s_animation_graph_node const * node = graph->get_node(node_index);
    assert_tag_debug_untracked_jul_11_2011(748, node);

    if (node->parent_node_index != NONE)
    {
        while (node->parent_node_index != NONE)
        {
            result = result || node_contains_animated_translation_data(node->parent_node_index);

            if (result)
            {
                break;
            }

            node = graph->get_node(node->parent_node_index);
        }
    }
    else
    {
        result = node_contains_animated_translation_data(node_index);
    }

    return result;
}

/* ---------- private code */

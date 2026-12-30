/* ---------- headers */

#include <string.h>
#include <vectorintrinsics.h>

#include "omaha\animations\animation_bit_counts.h"

#include "omaha\animations\animation_compute_orientations.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\scratchpad.h"
#include "omaha\animations\animation.h"
#include "omaha\animations\animation_compute_orientations_interface.h"
#include "omaha\animations\animation_data.h"
#include "omaha\animations\animation_debug.h"
#include "omaha\animations\animation_definitions.h"
#include "omaha\animations\animation_graph.h"
#include "omaha\animations\animation_id.h"
#include "omaha\animations\codecs\animation_codecs.h"
#include "omaha\animations\curve_codec\animated_stream_packer.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\models\model_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\profiler\profiler.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\animation_compute_orientations.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- external declarations */

extern "C" float floorf(float x);
extern "C" float ceilf(float x);
extern void prefetch_block(void const * address, long size);
extern void quaternion_inverse(real32_quaternion * q);
extern void animation_debug_object_offset_draw_selected_frames(
    long object_index,
    c_model_animation_graph const * graph,
    c_animation_id animation_id,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    long const * frame_indices,
    long frame_count,
    long base_node_count,
    real_orientation const * base_orientations);
extern c_codec_description g_codec_descriptions[];
void internal_compute_node_orientations_new(
    long graph_index,
    s_animation_inheritance const * inheritance,
    c_animation_id animation_id,
    long destination_node_count,
    float frame_position,
    float frame_weight,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    real_orientation * orientation_list,
    c_flags<e_animation_computation_flags, unsigned long, 3> computation_flags,
    long multi_frame_count,
    float * multi_frame_positions,
    float * multi_frame_weights);
void compute_node_orientations_from_blend_screen_with_object_space_override(
    long object_index,
    long graph_index,
    s_animation_inheritance const * inheritance,
    c_animation_id animation_id,
    long base_node_count,
    real_orientation const * base_orientations,
    long destination_node_count,
    float yaw,
    float pitch,
    animation_aiming_screen_bounds const bounds[],
    float weight,
    bool piecewise,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    real_orientation * orientation_list);

/* ---------- helpers */

template<typename t_type>
void prefetch(t_type const * object)
{
    prefetch_block(object, sizeof(t_type));
}

template<typename t_type>
void poison_array(t_type * elements, long count)
{
    unsigned long * words = reinterpret_cast<unsigned long *>(elements);
    long word_count = (count * sizeof(t_type)) / sizeof(unsigned long);
    for (long i = 0; i < word_count; i++)
    {
        words[i] = 0x7F800000;
    }
}

/* ---------- globals */

bool enable_animation_decompression_cache = true;
bool g_enable_debug_animation_solving = false;
bool debug_animation_fik_correction_enable = true;
bool debug_animation_fik_subframe_precision_enable = true;
bool debug_animation_snap_nearest_pose_blend = false;
bool debug_animation_object_space_offset_disable = false;
bool debug_animation_object_space_offset_draw = false;
bool debug_animation_force_subframe_on_loop = false;

static c_scratchpad<s_base_orientation_workspace, 6> base_workspace_pad;
__declspec(thread) s_animation_solver_workspace * anim_workspace_tlsptr = NULL;
__declspec(thread) s_base_orientation_workspace * base_workspace_tlsptr = NULL;

/* ---------- code */

s_animation_solver_workspace * get_anim_workspace(void)
{
    return anim_workspace_tlsptr;
}

s_base_orientation_workspace * get_base_workspace(void)
{
    if (base_workspace_tlsptr == NULL)
    {
        base_workspace_tlsptr = base_workspace_pad.get_scratchpad();
    }
    return base_workspace_tlsptr;
}

s_animation_solver_workspace * get_animation_solver_workspace_workspace_for_current_thread(void)
{
    s_animation_solver_workspace * workspace = get_anim_workspace();
#line 146
    vassert_tag_debug_untracked_jul_11_2011(146, workspace != NULL, c_assert_string("animation solver workspace requested outside of scoped initialization"));
    if (workspace != NULL && is_debug_animation_solving_enabled())
    {
        long const word_count = sizeof(s_static_array<real_orientation, 255>) / sizeof(unsigned long);
        unsigned long * words = reinterpret_cast<unsigned long *>(workspace->intermediate_orientations.m_elements);
        for (long i = 0; i < word_count; i++)
        {
            words[i] = 0x7F800000;
        }
        words = reinterpret_cast<unsigned long *>(workspace->temp_orientations_b.m_elements);
        for (long i = 0; i < word_count; i++)
        {
            words[i] = 0x7F800000;
        }
    }
    return workspace;
}

void clear_base_node_orientations(void)
{
    s_base_orientation_workspace * base_workspace = get_base_workspace();
    long const word_count = sizeof(s_static_array<real_orientation, 255>) / sizeof(unsigned long);
    unsigned long * words = reinterpret_cast<unsigned long *>(base_workspace->base_orientations.m_elements);
    for (long i = 0; i < word_count; i++)
    {
        words[i] = 0x7F800000;
    }
}

void store_base_node_orientations(unsigned long total_orientations, real_orientation * orientations)
{
    s_base_orientation_workspace * base_workspace = get_base_workspace();
#line 195
    assert_tag_debug_untracked_jul_11_2011(195, total_orientations<=base_workspace->base_orientations.get_count());
    memcpy(base_workspace->base_orientations.get_elements(), orientations, total_orientations * sizeof(real_orientation));
}

unsigned char const * c_animation_data::base_address(void) const
{
    return m_data;
}

unsigned long const * c_animation_data::get_static_rotation_flags(void) const
{
    return reinterpret_cast<unsigned long const *>(
        get_flag_data(
            m_data_sizes->get_data_offset(_data_type_static_node_flags),
            m_data_sizes->get_data_size(_data_type_static_node_flags),
            0));
}

unsigned long const * c_animation_data::get_static_translation_flags(void) const
{
    return reinterpret_cast<unsigned long const *>(
        get_flag_data(
            m_data_sizes->get_data_offset(_data_type_static_node_flags),
            m_data_sizes->get_data_size(_data_type_static_node_flags),
            1));
}

unsigned long const * c_animation_data::get_static_scale_flags(void) const
{
    return reinterpret_cast<unsigned long const *>(
        get_flag_data(
            m_data_sizes->get_data_offset(_data_type_static_node_flags),
            m_data_sizes->get_data_size(_data_type_static_node_flags),
            2));
}

c_scoped_animation_workspace::c_scoped_animation_workspace(void)
{
#line 128
    assert_tag_debug_untracked_jul_11_2011(128, anim_workspace_tlsptr == NULL);
    anim_workspace_tlsptr = this;
}

c_scoped_animation_workspace::~c_scoped_animation_workspace(void)
{
    anim_workspace_tlsptr = NULL;
}

bool convert_node_flags_to_array(
    long node_count,
    long dword_count,
    c_big_flags_typed_no_init<long, 256> const * __restrict codec_node_masks,
    c_big_flags_typed_no_init<long, 256> const * __restrict combined_node_masks,
    s_payload_node_codec_pairs_array * __restrict out_node_array)
{
    static long profile_id = profiler_add_new_definition("convert_node_flags_to_array", 2, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 787);
    c_profile_instance byte_val(profile_id);
    if (g_profiler_collection_enabled)
    {
        byte_val.begin();
    }

    prefetch(out_node_array);
    prefetch(codec_node_masks);
    prefetch(combined_node_masks);

    long const codec_bits = 8;
#line 795
    assert_tag_debug_untracked_jul_11_2011(795, codec_node_masks && combined_node_masks && out_node_array);

    long temp = 0;
    long local_pairs = 0;
    long override_val = 0;
    unsigned long const * combined_bits = combined_node_masks->get_bits_direct();
    unsigned long const * entry_ptr = codec_node_masks->get_bits_direct();

    for (long dword_index = 0; dword_index < dword_count; dword_index++)
    {
        unsigned long combined_word = combined_bits[dword_index];
        unsigned long codec_word = entry_ptr[dword_index];

        for (long byte_index = 0; byte_index < 4; byte_index++)
        {
            char alpha = static_cast<char>(combined_word & 0xFF);
            char anim = static_cast<char>(codec_word & 0xFF);

            if (alpha)
            {
                for (long bit = 0; bit < codec_bits; bit++)
                {
                    if (alpha)
                    {
                        if (alpha & 1)
                        {
                            unsigned char * pair = &out_node_array->pairs[override_val].target_node;
                            pair[0] = static_cast<unsigned char>(temp);
                            pair[1] = static_cast<unsigned char>(local_pairs);
                            override_val++;
                        }
                        alpha >>= 1;
                    }
                    else if (!anim)
                    {
                        temp += codec_bits - bit;
                        break;
                    }
                    local_pairs += (anim & 1);
                    temp++;
                    anim >>= 1;
                }
                combined_word >>= codec_bits;
                codec_word >>= codec_bits;
            }
            else
            {
                if (anim)
                {
                    for (long bit = 0; bit < codec_bits; bit++)
                    {
                        if (!anim)
                        {
                            break;
                        }
                        local_pairs += (anim & 1);
                        anim >>= 1;
                    }
                }
                codec_word >>= codec_bits;
                combined_word >>= codec_bits;
                temp += codec_bits;
            }
        }
    }

    out_node_array->count = static_cast<short>(override_val);
    return true;
}

void internal_compute_node_orientations_from_data(
    s_animation_codec_header const * __restrict data_header,
    long node_count,
    long frame_index_a,
    long frame_index_b,
    float blend_t,
    float blend_v,
    bool subframe,
    bool force_subframe,
    s_payload_node_codec_pairs_array * rotation_pairs,
    s_payload_node_codec_pairs_array * translation_pairs,
    s_payload_node_codec_pairs_array * scale_pairs,
    real_orientation * __restrict output)
{
    static long profile_id = profiler_add_new_definition("internal_compute_node_orientations_from_data", 2, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1071);
    c_profile_instance profile(profile_id);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

#line 1073
    assert_tag_debug_untracked_jul_11_2011(1073, data_header);

    if ((data_header->compression_type >= 0 && data_header->compression_type < k_animation_codec_count) == false)
    {
        return;
    }

    codec_runtime_orientation_solver solver = subframe
        ? g_codec_descriptions[data_header->compression_type].runtime_sub_frame_orientation_solver
        : g_codec_descriptions[data_header->compression_type].runtime_whole_frame_orientation_solver;

    if (solver)
    {
        solver(data_header, frame_index_a, frame_index_b, blend_t, blend_v, rotation_pairs, translation_pairs, scale_pairs, output);
    }
}

void decodec_fik_nodes(
    unsigned char const * base_address,
    long rotation_offset,
    long translation_offset,
    long frame_index,
    real_orientation * out_orientation)
{
    unsigned char const * rotation_stream = base_address + rotation_offset;
    unsigned char const * offset_stream;
    bool success;

    success = t_packed_rotation_stream_header::interpolate_sample(rotation_stream, frame_index, &out_orientation->rotation);
#line 1327
    assert_tag_debug_untracked_jul_11_2011(1327, success);

    offset_stream = base_address + translation_offset;
    success = t_packed_translation_stream_header::interpolate_sample(offset_stream, frame_index, &out_orientation->translation);
#line 1333
    assert_tag_debug_untracked_jul_11_2011(1333, success);

    out_orientation->scale = 1.0f;
}

bool test_node_flags_with_default(c_big_flags_typed_no_init<long, 256> const * node_flags, long node_index)
{
    if (node_flags != NULL)
    {
        return node_flags->test(node_index);
    }
    else
    {
        return true;
    }
}

bool combine_node_flag_masks(
    c_big_flags_typed_no_init<long, 256> const * __restrict a,
    c_big_flags_typed_no_init<long, 256> const * __restrict b,
    c_big_flags_typed_no_init<long, 256> * __restrict result)
{
    bool non_empty = true;
#line 2205
    assert_tag_debug_untracked_jul_11_2011(2205, result);

    if (a && b && a != b)
    {
        *result = *a;
        *result &= *b;
    }
    else if (a)
    {
        *result = *a;
    }
    else if (b)
    {
        *result = *b;
    }
    else
    {
        result->clear();
        non_empty = false;
    }
    return non_empty;
}

void compute_node_orientations(
    long graph_index,
    c_animation_id animation_id,
    long frame_index,
    float frame_position,
    float playback_ratio,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    real_orientation * orientation_list,
    c_flags<e_animation_computation_flags, unsigned long, 3> computation_flags)
{
#line 2243
    assert_tag_debug_untracked_jul_11_2011(2243, graph_index != NONE);
#line 2244
    assert_tag_debug_untracked_jul_11_2011(2244, animation_id.valid());
#line 2245
    assert_tag_debug_untracked_jul_11_2011(2245, orientation_list);

    if (frame_index != 0)
    {
        internal_compute_node_orientations_new(
            graph_index,
            NULL,
            animation_id,
            frame_index,
            frame_position,
            playback_ratio,
            node_flags,
            orientation_list,
            computation_flags,
            0,
            NULL,
            NULL);
    }
}

void compute_base_node_orientations_from_buffer(
    c_model_animation const * animation,
    c_animation_data const * animation_data,
    s_animation_codec_header const * data_header,
    unsigned long frame_index,
    unsigned long node_count,
    real_orientation * orientation_list)
{
#line 3442
    assert_tag_debug_untracked_jul_11_2011(3442, animation);
#line 3443
    assert_tag_debug_untracked_jul_11_2011(3443, animation_data);
#line 3444
    assert_tag_debug_untracked_jul_11_2011(3444, data_header);
#line 3445
    assert_tag_debug_untracked_jul_11_2011(3445, orientation_list);

    if (node_count != 0)
    {
        s_payload_node_codec_pairs_array r_pairs;
        s_payload_node_codec_pairs_array trans_list;
        s_payload_node_codec_pairs_array scale_pairs;
        c_node_component_flags comp_flags;
        long ratio = animation_data->get_node_count();

        comp_flags.rotation.set_bits_direct_destructive(ratio, animation_data->get_animated_rotation_flags());
        comp_flags.rotation.set_range(ratio, 255, false);

        comp_flags.translation.set_bits_direct_destructive(ratio, animation_data->get_animated_translation_flags());
        comp_flags.translation.set_range(ratio, 255, false);

        comp_flags.scale.set_bits_direct_destructive(ratio, animation_data->get_animated_scale_flags());
        comp_flags.scale.set_range(ratio, 255, false);

        long num = ((node_count + 31) >> 5) > 8 ? 8 : ((node_count + 31) >> 5);

        convert_node_flags_to_array(node_count, num, &comp_flags.rotation, &comp_flags.rotation, &r_pairs);
        convert_node_flags_to_array(node_count, num, &comp_flags.translation, &comp_flags.translation, &trans_list);
        convert_node_flags_to_array(node_count, num, &comp_flags.scale, &comp_flags.scale, &scale_pairs);

        internal_compute_node_orientations_from_data(
            data_header,
            node_count,
            frame_index,
            frame_index,
            0.0f,
            1.0f,
            false,
            false,
            &r_pairs,
            &trans_list,
            &scale_pairs,
            orientation_list);
    }
}

void compute_default_node_orientations_from_buffer(
    c_model_animation const * animation,
    c_animation_data const * animation_data,
    s_animation_codec_header const * data_header,
    unsigned long frame_index,
    unsigned long node_count,
    real_orientation * orientation_list)
{
#line 3495
    assert_tag_debug_untracked_jul_11_2011(3495, animation);
#line 3496
    assert_tag_debug_untracked_jul_11_2011(3496, animation_data);
#line 3497
    assert_tag_debug_untracked_jul_11_2011(3497, data_header);
#line 3498
    assert_tag_debug_untracked_jul_11_2011(3498, orientation_list);

    if (node_count != 0)
    {
        s_payload_node_codec_pairs_array r_pairs;
        s_payload_node_codec_pairs_array trans_list;
        s_payload_node_codec_pairs_array scale_pairs;
        c_node_component_flags comp_flags;
        long ratio = animation_data->get_node_count();

        comp_flags.rotation.set_bits_direct_destructive(ratio, animation_data->get_static_rotation_flags());
        comp_flags.rotation.set_range(ratio, 255, false);

        comp_flags.translation.set_bits_direct_destructive(ratio, animation_data->get_static_translation_flags());
        comp_flags.translation.set_range(ratio, 255, false);

        comp_flags.scale.set_bits_direct_destructive(ratio, animation_data->get_static_scale_flags());
        comp_flags.scale.set_range(ratio, 255, false);

        long num = ((node_count + 31) >> 5) > 8 ? 8 : ((node_count + 31) >> 5);

        convert_node_flags_to_array(node_count, num, &comp_flags.rotation, &comp_flags.rotation, &r_pairs);
        convert_node_flags_to_array(node_count, num, &comp_flags.translation, &comp_flags.translation, &trans_list);
        convert_node_flags_to_array(node_count, num, &comp_flags.scale, &comp_flags.scale, &scale_pairs);

        internal_compute_node_orientations_from_data(
            data_header,
            node_count,
            frame_index,
            frame_index,
            0.0f,
            1.0f,
            false,
            false,
            &r_pairs,
            &trans_list,
            &scale_pairs,
            orientation_list);
    }
}

void orientations_difference(
    real_orientation const * a,
    real_orientation const * b,
    bool diff_rotation,
    bool diff_translation,
    bool diff_scale,
    real_orientation * result)
{
    real_orientation out = *global_identity_orientation;

    if (diff_rotation)
    {
        real32_quaternion b_inv = b->rotation;
        quaternion_inverse(&b_inv);
        quaternions_multiply(&b_inv, &a->rotation, &out.rotation);
    }
    else
    {
        out.rotation = a->rotation;
    }

    if (diff_translation)
    {
        out.translation.x = a->translation.x - b->translation.x;
        out.translation.y = a->translation.y - b->translation.y;
        out.translation.z = a->translation.z - b->translation.z;
    }
    else
    {
        out.translation = a->translation;
    }

    if (diff_scale)
    {
        out.scale = a->scale / b->scale;
    }
    else
    {
        out.scale = a->scale;
    }

    *result = out;
}

bool valid_real_vector4d(vector4d const * v)
{
    return valid_real(v->n[0]) && valid_real(v->n[1]) && valid_real(v->n[2]) && valid_real(v->n[3]);
}

/* ---------- fast quaternion & blender templates */

void fast_quaternion_interpolate_and_normalize(
    real32_quaternion const * __restrict q0,
    real32_quaternion const * __restrict q1,
    float t,
    real32_quaternion * __restrict out)
{
    __vector4 quat_y = __vspltisw(0);
    __vector4 lane_x = __vspltisw(-1);
    __vector4 vec_vec = __vspltisw(0);
    __vector4 vec_dst = __lvx(q0, 0);
    __vector4 lane_tmp = __lvx(q1, 0);
    __vector4 sum_a = __lvlx(&t, 0);
    vec_vec = __vrlimi(vec_vec, sum_a, 8, 0);
    __vector4 perm_out = __vmsum4fp(vec_dst, lane_tmp);
    __vector4 vec_src = __vcmpgefp(perm_out, quat_y);
    __vector4 lane_w;
    __vector4 diff_z = __vslw(lane_x, lane_x);
    lane_w = __vxor(lane_tmp, diff_z);
    __vector4 perm_src = __vsel(lane_w, lane_tmp, vec_src);
    __vector4 sum_vec = __vspltw(vec_vec, 0);
    __vector4 vec_d = __vsubfp(perm_src, vec_dst);
    __vector4 quat_vec = __vmaddfp(vec_d, sum_vec, vec_dst);
    __vector4 vec_out = __vmsum4fp(quat_vec, quat_vec);
    __vector4 sum_dst = __vrsqrtefp(vec_out);
    __vector4 prod_c = __vmulfp(quat_vec, sum_dst);
    __stvx(prod_c, out, 0);
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\codecs\\compression_tools.h"
void fast_quaternion_multiply(
    real32_quaternion const * __restrict q0,
    real32_quaternion const * __restrict q1,
    real32_quaternion * __restrict result)
{
#line 522
    assert_tag_debug_untracked_jul_11_2011(522, q0);
#line 523
    assert_tag_debug_untracked_jul_11_2011(523, q1);
#line 524
    assert_tag_debug_untracked_jul_11_2011(524, result);

    __vector4 sum_c = __lvx(q0, 0);
    __vector4 quat_tmp = __lvx(q1, 0);

    __vector4 vec = __vpermwi(sum_c, VPERMWI_CONST(0, 1, 2, 0));
    __vector4 diff_dst = __vpermwi(sum_c, VPERMWI_CONST(1, 2, 0, 1));
    __vector4 vec_tmp = __vpermwi(sum_c, VPERMWI_CONST(2, 0, 1, 2));
    __vector4 sum_val = __vspltw(sum_c, 3);

    __vector4 vec_y = __vpermwi(quat_tmp, VPERMWI_CONST(3, 3, 3, 0));
    __vector4 diff_c = __vpermwi(quat_tmp, VPERMWI_CONST(2, 0, 1, 1));
    __vector4 lane_out = __vpermwi(quat_tmp, VPERMWI_CONST(1, 2, 0, 2));

    static __vector4 const signs = { 1.0f, 1.0f, 1.0f, -1.0f };
    __vector4 lane_val = __vmulfp(vec, signs);
    __vector4 sum_b = __vmulfp(diff_dst, signs);
    __vector4 lane = __vmulfp(sum_val, quat_tmp);
    __vector4 diff_tmp = __vmulfp(vec_tmp, lane_out);
    __vector4 vec_c = __vmaddfp(lane_val, vec_y, lane);
    __vector4 sum_d = __vmaddfp(sum_b, diff_c, vec_c);
    __vector4 diff_b = __vsubfp(sum_d, diff_tmp);
    __stvx(diff_b, result, 0);
}
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

template<long BLEND_METHOD>
void rotation_blender(
    real_orientation const * __restrict source_orientation,
    long node_index,
    c_big_flags_typed_no_init<long, 256> const * __restrict correction_mask,
    real_orientation const * __restrict correction_orientation,
    real_orientation * __restrict target_orientation,
    float blend_weight,
    float unused)
{
    if (is_debug_animation_solving_enabled())
    {
#line 241
        assert_tag_debug_untracked_jul_11_2011(241, valid_real_vector4d((real_vector4d*)&source_orientation->rotation));
    }
    if (is_debug_animation_solving_enabled())
    {
#line 242
        assert_tag_debug_untracked_jul_11_2011(242, valid_real_vector4d((real_vector4d*)&target_orientation->rotation));
    }

    if (BLEND_METHOD == 5)
    {
        real32_quaternion blended;
        if (correction_mask->test(node_index))
        {
            if (is_debug_animation_solving_enabled())
            {
#line 250
                assert_tag_debug_untracked_jul_11_2011(250, valid_real_vector4d((real_vector4d*)&correction_orientation->rotation));
            }
            fast_quaternion_multiply(&source_orientation->rotation, &correction_orientation->rotation, &blended);
        }
        else
        {
            __vector4 tmp = __lvx(&source_orientation->rotation, 0);
            __stvx(tmp, &blended, 0);
        }
        fast_quaternion_interpolate_and_normalize(&target_orientation->rotation, &blended, blend_weight, &target_orientation->rotation);
    }
    else if (BLEND_METHOD == 4)
    {
        if (correction_mask->test(node_index))
        {
            if (is_debug_animation_solving_enabled())
            {
#line 269
                assert_tag_debug_untracked_jul_11_2011(269, valid_real_vector4d((real_vector4d*)&correction_orientation->rotation));
            }
            fast_quaternion_multiply(&source_orientation->rotation, &correction_orientation->rotation, &target_orientation->rotation);
        }
        else
        {
            __vector4 tmp = __lvx(&source_orientation->rotation, 0);
            __stvx(tmp, &target_orientation->rotation, 0);
        }
    }
    else if (BLEND_METHOD == 3)
    {
        __vector4 perm_dst = __lvx(&target_orientation->rotation, 0);
        __vector4 quat_b = __lvx(&source_orientation->rotation, 0);
        __vector4 lane_dst = __lvlx(&blend_weight, 0);
        lane_dst = __vspltw(lane_dst, 0);
        static __vector4 const k_sign_w = { 0.0f, 0.0f, 0.0f, -0.0f };
        static __vector4 const k_identity = { 0.0f, 0.0f, 0.0f, 1.0f };
        static __vector4 const signs = { 1.0f, 1.0f, 1.0f, -1.0f };
        __vector4 perm_v = __vsel(k_identity, quat_b, k_sign_w);
        quat_b = __vsubfp(quat_b, perm_v);
        quat_b = __vmaddfp(quat_b, lane_dst, perm_v);
        __vector4 vec_val = __vpermwi(perm_dst, VPERMWI_CONST(0, 1, 2, 0));
        __vector4 perm_q = __vpermwi(perm_dst, VPERMWI_CONST(1, 2, 0, 1));
        __vector4 perm = __vpermwi(perm_dst, VPERMWI_CONST(2, 0, 1, 2));
        __vector4 prod_v = __vspltw(perm_dst, 3);
        __vector4 quat_x = __vpermwi(quat_b, VPERMWI_CONST(3, 3, 3, 0));
        __vector4 quat_z = __vpermwi(quat_b, VPERMWI_CONST(2, 0, 1, 1));
        __vector4 diff_a = __vpermwi(quat_b, VPERMWI_CONST(1, 2, 0, 2));
        __vector4 diff_d = __vmulfp(vec_val, signs);
        __vector4 perm_w = __vmulfp(perm_q, signs);
        __vector4 prod_w = __vmulfp(prod_v, quat_b);
        __vector4 diff_y = __vmulfp(perm, diff_a);
        __vector4 vec_z = __vmaddfp(diff_d, quat_x, prod_w);
        __vector4 prod_b = __vmaddfp(perm_w, quat_z, vec_z);
        __vector4 sum_y = __vsubfp(prod_b, diff_y);
        __stvx(sum_y, &target_orientation->rotation, 0);
    }
    else if (BLEND_METHOD == 2)
    {
        fast_quaternion_multiply(&target_orientation->rotation, &source_orientation->rotation, &target_orientation->rotation);
    }
    else if (BLEND_METHOD == 1)
    {
        fast_quaternion_interpolate_and_normalize(&target_orientation->rotation, &source_orientation->rotation, blend_weight, &target_orientation->rotation);
    }
    else
    {
#line 349
        halt_tag_debug_untracked_jul_11_2011(349, "unreachable");
    }

    if (is_debug_animation_solving_enabled())
    {
#line 352
        assert_tag_debug_untracked_jul_11_2011(352, valid_real_vector4d((real_vector4d*)&target_orientation->rotation));
    }
}

template<long BLEND_METHOD>
void translation_blender(
    real_orientation const * __restrict source_orientation,
    long node_index,
    c_big_flags_typed_no_init<long, 256> const * __restrict correction_mask,
    real_orientation const * __restrict correction_orientation,
    real_orientation * __restrict target_orientation,
    float blend_weight,
    float unused)
{
    if (is_debug_animation_solving_enabled())
    {
#line 365
        assert_tag_debug_untracked_jul_11_2011(365, valid_real_point3d(&source_orientation->translation));
    }
    if (is_debug_animation_solving_enabled())
    {
#line 366
        assert_tag_debug_untracked_jul_11_2011(366, valid_real_point3d(&target_orientation->translation));
    }

    if (BLEND_METHOD == 5)
    {
        real_point3d blended;
        if (correction_mask->test(node_index))
        {
            if (is_debug_animation_solving_enabled())
            {
#line 374
                assert_tag_debug_untracked_jul_11_2011(374, valid_real_point3d(&correction_orientation->translation));
            }
            blended.x = source_orientation->translation.x + correction_orientation->translation.x;
            blended.y = source_orientation->translation.y + correction_orientation->translation.y;
            blended.z = source_orientation->translation.z + correction_orientation->translation.z;
        }
        else
        {
            XMemCpy(&blended, &source_orientation->translation, sizeof(real_point3d));
        }
        target_orientation->translation.x += blend_weight * (blended.x - target_orientation->translation.x);
        target_orientation->translation.y += blend_weight * (blended.y - target_orientation->translation.y);
        target_orientation->translation.z += blend_weight * (blended.z - target_orientation->translation.z);
    }
    else if (BLEND_METHOD == 4)
    {
        if (correction_mask->test(node_index))
        {
            if (is_debug_animation_solving_enabled())
            {
#line 396
                assert_tag_debug_untracked_jul_11_2011(396, valid_real_point3d(&correction_orientation->translation));
            }
            target_orientation->translation.x = source_orientation->translation.x + correction_orientation->translation.x;
            target_orientation->translation.y = source_orientation->translation.y + correction_orientation->translation.y;
            target_orientation->translation.z = source_orientation->translation.z + correction_orientation->translation.z;
        }
        else
        {
            XMemCpy(&target_orientation->translation, &source_orientation->translation, sizeof(real_point3d));
        }
    }
    else if (BLEND_METHOD == 3)
    {
        target_orientation->translation.x += blend_weight * source_orientation->translation.x;
        target_orientation->translation.y += blend_weight * source_orientation->translation.y;
        target_orientation->translation.z += blend_weight * source_orientation->translation.z;
    }
    else if (BLEND_METHOD == 2)
    {
        target_orientation->translation.x += source_orientation->translation.x;
        target_orientation->translation.y += source_orientation->translation.y;
        target_orientation->translation.z += source_orientation->translation.z;
    }
    else if (BLEND_METHOD == 1)
    {
        target_orientation->translation.x += blend_weight * (source_orientation->translation.x - target_orientation->translation.x);
        target_orientation->translation.y += blend_weight * (source_orientation->translation.y - target_orientation->translation.y);
        target_orientation->translation.z += blend_weight * (source_orientation->translation.z - target_orientation->translation.z);
    }
    else
    {
#line 435
        halt_tag_debug_untracked_jul_11_2011(435, "unreachable");
    }

    if (is_debug_animation_solving_enabled())
    {
#line 438
        assert_tag_debug_untracked_jul_11_2011(438, valid_real_point3d(&target_orientation->translation));
    }
}

template<long BLEND_METHOD>
void scale_blender(
    real_orientation const * __restrict source_orientation,
    long node_index,
    c_big_flags_typed_no_init<long, 256> const * __restrict correction_mask,
    real_orientation const * __restrict correction_orientation,
    real_orientation * __restrict target_orientation,
    float blend_weight,
    float unused)
{
    if (is_debug_animation_solving_enabled())
    {
#line 451
        assert_tag_debug_untracked_jul_11_2011(451, valid_real(source_orientation->scale));
    }
    if (is_debug_animation_solving_enabled())
    {
#line 452
        assert_tag_debug_untracked_jul_11_2011(452, valid_real(target_orientation->scale));
    }

    if (BLEND_METHOD == 5)
    {
        float scale;
        if (correction_mask->test(node_index))
        {
            if (is_debug_animation_solving_enabled())
            {
#line 461
                assert_tag_debug_untracked_jul_11_2011(461, valid_real(correction_orientation->scale));
            }
            scale = source_orientation->scale * correction_orientation->scale;
        }
        else
        {
            scale = source_orientation->scale;
        }
        target_orientation->scale += blend_weight * (scale - target_orientation->scale);
    }
    else if (BLEND_METHOD == 4)
    {
        if (correction_mask->test(node_index))
        {
            if (is_debug_animation_solving_enabled())
            {
#line 475
                assert_tag_debug_untracked_jul_11_2011(475, valid_real(correction_orientation->scale));
            }
            target_orientation->scale = source_orientation->scale * correction_orientation->scale;
        }
        else
        {
            target_orientation->scale = source_orientation->scale;
        }
    }
    else if (BLEND_METHOD == 3)
    {
        float s = 1.0f + blend_weight * (source_orientation->scale - 1.0f);
        target_orientation->scale *= s;
    }
    else if (BLEND_METHOD == 2)
    {
        target_orientation->scale *= source_orientation->scale;
    }
    else if (BLEND_METHOD == 1)
    {
        target_orientation->scale += blend_weight * (source_orientation->scale - target_orientation->scale);
    }
    else
    {
#line 500
        halt_tag_debug_untracked_jul_11_2011(500, "unreachable");
    }

    if (is_debug_animation_solving_enabled())
    {
#line 503
        assert_tag_debug_untracked_jul_11_2011(503, valid_real(target_orientation->scale));
    }
}

/* ---------- remap_and_blend_unpacked_data_to_target */

template<long BLEND_METHOD, long REMAP_NODES>
void remap_and_blend_unpacked_data_to_target(
    long total_source_nodes,
    s_animation_inheritance const * node_remap_data,
    c_node_component_flags const * __restrict correction_mask,
    s_static_array<real_orientation, 255> const * __restrict correction_buffer,
    c_node_component_flags const * __restrict node_flags,
    s_static_array<real_orientation, 255> const * __restrict source_buffer,
    long target_node_count,
    real_orientation * __restrict target_buffer,
    float blend_weight,
    float blend_weight_2)
{
#line 520
    assert_tag_debug_untracked_jul_11_2011(520, BLEND_METHOD != k_no_blend || REMAP_NODES != k_no_remapping);
#line 521
    assert_tag_debug_untracked_jul_11_2011(521, REMAP_NODES == k_no_remapping || node_remap_data);
#line 522
    assert_tag_debug_untracked_jul_11_2011(522, REMAP_NODES == k_no_remapping || node_remap_data->node_remap.address);
#line 523
    assert_tag_debug_untracked_jul_11_2011(523, REMAP_NODES == k_no_remapping || node_remap_data->node_remap.count >= total_source_nodes);
#line 524
    assert_tag_debug_untracked_jul_11_2011(524, correction_mask || (BLEND_METHOD != k_retargeted_replacement_blend && BLEND_METHOD != k_weighted_retargeted_replacement_blend));
#line 525
    assert_tag_debug_untracked_jul_11_2011(525, correction_buffer || (BLEND_METHOD != k_retargeted_replacement_blend && BLEND_METHOD != k_weighted_retargeted_replacement_blend));
#line 526
    assert_tag_debug_untracked_jul_11_2011(526, node_flags);
#line 527
    assert_tag_debug_untracked_jul_11_2011(527, source_buffer);
#line 528
    assert_tag_debug_untracked_jul_11_2011(528, target_buffer);

    long const chunk_count = 8;

    if (!node_flags->rotation.is_clear())
    {
        unsigned long const * bits_ptr = node_flags->rotation.get_bits_direct();
        for (long dword_index = 0; dword_index < chunk_count; dword_index++)
        {
            unsigned long bits = bits_ptr[dword_index];
            if (bits != 0)
            {
                long current_bit = 0;
                long base_node_index = dword_index * 32;
                while (current_bit < 32)
                {
                    long set_bits = count_consecutive_low_bits_set(bits);
                    for (long i = 0; i < set_bits; i++)
                    {
                        long source_node_index = base_node_index + current_bit;
                        if (is_debug_animation_solving_enabled())
                        {
#line 557
                            vassert_tag_debug_untracked_jul_11_2011(557, source_node_index >= 0 && source_node_index < total_source_nodes, c_string_builder("index %i out of range(%i) flags@0x%x", source_node_index, total_source_nodes, node_flags));
                        }
                        long target_index;
                        if (REMAP_NODES)
                        {
                            target_index = *static_cast<short const *>(tag_block_get_element_with_size(&node_remap_data->node_remap, source_node_index, sizeof(short)));
                            if (is_debug_animation_solving_enabled())
                            {
#line 562
                                vassert_tag_debug_untracked_jul_11_2011(562, target_index >= 0 && target_index < target_node_count, c_string_builder("index %i out of range(%i), flags@0x%x, remap-table@0x%x", target_index, target_node_count, node_flags, node_remap_data));
                            }
                        }
                        else
                        {
                            target_index = source_node_index;
                        }
                        if (REMAP_NODES == k_no_remapping || target_index != NONE)
                        {
                            if (is_debug_animation_solving_enabled())
                            {
#line 571
                                vassert_tag_debug_untracked_jul_11_2011(571, target_index >= 0 && target_index < target_node_count, c_string_builder("index %i out of range(%i) flags@0x%x", target_index, target_node_count, node_flags));
                            }

                            if (BLEND_METHOD)
                            {
                                rotation_blender<BLEND_METHOD>(&source_buffer->element(source_node_index), source_node_index, &correction_mask->rotation, &correction_buffer->element(source_node_index), &target_buffer[target_index], blend_weight, blend_weight_2);
                            }
                            else
                            {
                                __vector4 tmp = __lvx(&source_buffer->element(source_node_index), 0);
                                __stvx(tmp, &target_buffer[target_index], 0);
                            }
                        }
                        current_bit++;
                        bits >>= 1;
                    }
                    long clear_count = count_consecutive_low_bits_clear(bits);
                    current_bit += clear_count;
                    bits >>= clear_count;
                }
            }
        }
    }

    if (!node_flags->translation.is_clear())
    {
        unsigned long const * bits_ptr = node_flags->translation.get_bits_direct();
        for (long dword_index = 0; dword_index < chunk_count; dword_index++)
        {
            unsigned long bits = bits_ptr[dword_index];
            if (bits != 0)
            {
                long current_bit = 0;
                long base_node_index = dword_index * 32;
                while (current_bit < 32)
                {
                    long set_bits = count_consecutive_low_bits_set(bits);
                    for (long i = 0; i < set_bits; i++)
                    {
                        long source_node_index = base_node_index + current_bit;
                        if (is_debug_animation_solving_enabled())
                        {
#line 635
                            vassert_tag_debug_untracked_jul_11_2011(635, source_node_index >= 0 && source_node_index < total_source_nodes, c_string_builder("index %i out of range(%i) flags@0x%x", source_node_index, total_source_nodes, node_flags));
                        }
                        long target_index;
                        if (REMAP_NODES)
                        {
                            target_index = *static_cast<short const *>(tag_block_get_element_with_size(&node_remap_data->node_remap, source_node_index, sizeof(short)));
                        }
                        else
                        {
                            target_index = source_node_index;
                        }
                        if (REMAP_NODES == k_no_remapping || target_index != NONE)
                        {
                            if (is_debug_animation_solving_enabled())
                            {
#line 648
                                vassert_tag_debug_untracked_jul_11_2011(648, target_index >= 0 && target_index < target_node_count, c_string_builder("index %i out of range(%i), flags@0x%x, remap-table@0x%x", target_index, target_node_count, node_flags, node_remap_data));
                            }

                            if (BLEND_METHOD)
                            {
                                translation_blender<BLEND_METHOD>(&source_buffer->element(source_node_index), source_node_index, &correction_mask->translation, &correction_buffer->element(source_node_index), &target_buffer[target_index], blend_weight, blend_weight_2);
                            }
                            else
                            {
                                XMemCpy(&target_buffer[target_index].translation, &source_buffer->element(source_node_index).translation, sizeof(real_point3d));
                            }
                        }
                        current_bit++;
                        bits >>= 1;
                    }
                    long clear_count = count_consecutive_low_bits_clear(bits);
                    current_bit += clear_count;
                    bits >>= clear_count;
                }
            }
        }
    }

    if (!node_flags->scale.is_clear())
    {
        unsigned long const * bits_ptr = node_flags->scale.get_bits_direct();
        for (long dword_index = 0; dword_index < chunk_count; dword_index++)
        {
            unsigned long bits = bits_ptr[dword_index];
            if (bits != 0)
            {
                long current_bit = 0;
                long base_node_index = dword_index * 32;
                while (current_bit < 32)
                {
                    long set_bits = count_consecutive_low_bits_set(bits);
                    for (long i = 0; i < set_bits; i++)
                    {
                        long source_node_index = base_node_index + current_bit;
                        if (is_debug_animation_solving_enabled())
                        {
#line 711
                            vassert_tag_debug_untracked_jul_11_2011(711, source_node_index >= 0 && source_node_index < total_source_nodes, c_string_builder("index %i out of range(%i) flags@0x%x", source_node_index, total_source_nodes, node_flags));
                        }
                        long target_index;
                        if (REMAP_NODES)
                        {
                            target_index = *static_cast<short const *>(tag_block_get_element_with_size(&node_remap_data->node_remap, source_node_index, sizeof(short)));
                            if (is_debug_animation_solving_enabled())
                            {
#line 716
                                vassert_tag_debug_untracked_jul_11_2011(716, target_index >= 0 && target_index < target_node_count, c_string_builder("index %i out of range(%i), flags@0x%x, remap-table@0x%x", target_index, target_node_count, node_flags, node_remap_data));
                            }
                        }
                        else
                        {
                            target_index = source_node_index;
                        }
                        if (REMAP_NODES == k_no_remapping || target_index != NONE)
                        {
                            if (is_debug_animation_solving_enabled())
                            {
#line 725
                                vassert_tag_debug_untracked_jul_11_2011(725, target_index >= 0 && target_index < target_node_count, c_string_builder("index %i out of range(%i) flags@0x%x", target_index, target_node_count, node_flags));
                            }

                            if (BLEND_METHOD)
                            {
                                scale_blender<BLEND_METHOD>(&source_buffer->element(source_node_index), source_node_index, &correction_mask->scale, &correction_buffer->element(source_node_index), &target_buffer[target_index], blend_weight, blend_weight_2);
                            }
                            else
                            {
                                target_buffer[target_index].scale = source_buffer->element(source_node_index).scale;
                            }
                            current_bit++;
                            bits >>= 1;
                        }
                    }
                    long clear_count = count_consecutive_low_bits_clear(bits);
                    current_bit += clear_count;
                    bits >>= clear_count;
                }
            }
        }
    }
}

/* ---------- blend screen & space conversion functions */

void barycentric_coordinates_to_interpolation_weights(
    float u,
    float v,
    float w,
    float * out_w0,
    float * out_w1,
    float * out_w2)
{
    *out_w0 = u;
    *out_w1 = v;
    *out_w2 = w;
    float sum = u + v;
    if (fabs(sum) > 1e-4f)
    {
        *out_w0 = u / sum;
        *out_w1 = v / sum;
    }
}

bool compute_weights_from_raw_triangulation(
    float x,
    float y,
    real_point2d const * points,
    long point_count,
    s_blend_screen_delaunay_triangle const * triangles,
    long triangle_count,
    c_enum<e_triangulation_blend_weight_type, char, 0, 2> weight_type,
    long max_weights,
    float * out_weights,
    long * out_indices)
{
    bool global = false;
    for (long i = 0; i < max_weights; i++)
    {
        out_weights[i] = 0.0f;
    }

    if (max_weights >= 3)
    {
        real_point2d p;
        p.x = (fabs(x) < 1e-4f) ? 0.0f : x;
        p.y = (fabs(y) < 1e-4f) ? 0.0f : y;

        for (long tri_index = 0; tri_index != triangle_count; tri_index++)
        {
            s_blend_screen_delaunay_triangle const * candidate = &triangles[tri_index];
            float u, v;
            if (point_in_triangle2d(&p, &points[candidate->sample_indices[0]], &points[candidate->sample_indices[1]], &points[candidate->sample_indices[2]], &u, &v))
            {
                switch (weight_type)
                {
                case _triangulation_blend_weight_type_1:
                    barycentric_coordinates2d(&p, &points[candidate->sample_indices[0]], &points[candidate->sample_indices[1]], &points[candidate->sample_indices[2]], &out_weights[0], &out_weights[1], &out_weights[2]);
                    break;
                case _triangulation_blend_weight_type_0:
                    {
                        float out_flags[3];
                        barycentric_coordinates2d(&p, &points[candidate->sample_indices[0]], &points[candidate->sample_indices[1]], &points[candidate->sample_indices[2]], &out_flags[2], &out_flags[1], &out_flags[0]);
                        barycentric_coordinates_to_interpolation_weights(out_flags[2], out_flags[1], out_flags[0], &out_weights[0], &out_weights[1], &out_weights[2]);
                    }
                    break;
                default:
#line 2332
                    halt_tag_debug_untracked_jul_11_2011(2332, "unreachable");
                    break;
                }
                for (long i = 0; i < 3; i++)
                {
                    out_indices[i] = candidate->sample_indices[i];
                }
                global = true;
                break;
            }
        }

        if (!global)
        {
            long base_ptr = NONE;
            long context = NONE;
            float lookup = 3.4028234663852886e+38f;

            for (long tri_index = 0; tri_index != triangle_count; tri_index++)
            {
                s_blend_screen_delaunay_triangle const * candidate = &triangles[tri_index];
                for (long edge = 0; edge < 3; edge++)
                {
                    if (candidate->neighbor_indices[edge] == NONE)
                    {
                        vector2d shift;
                        vector_from_points2d(&points[candidate->sample_indices[edge]], &points[candidate->sample_indices[(edge + 1) % 3]], &shift);
                        float flag = point_to_line_distance_squared2d(&p, &points[candidate->sample_indices[edge]], &shift);
                        if (flag < lookup)
                        {
                            lookup = flag;
                            base_ptr = tri_index;
                            context = edge;
                        }
                    }
                }
            }

            if (base_ptr != NONE)
            {
                float t = 0.0f;
                real_point2d a = points[triangles[base_ptr].sample_indices[context]];
                vector2d shift;
                vector_from_points2d(&a, &points[triangles[base_ptr].sample_indices[(context + 1) % 3]], &shift);
                closest_point_on_line2d(&p, &a, &shift, &p, &t);
                t = (t > 0.0f ? t : 0.0f) < 1.0f ? (t > 0.0f ? t : 0.0f) : 1.0f;
                out_weights[(context + 1) % 3] = t;
                out_weights[context] = 1.0f - t;
                {
                    s_blend_screen_delaunay_triangle const * candidate = &triangles[base_ptr];
                    for (long i = 0; i < 3; i++)
                    {
                        out_indices[i] = candidate->sample_indices[i];
                    }
                }
                global = true;
            }
        }
    }

    return global;
}

bool compute_frame_weights_from_sample_sphere_triangulation(
    float yaw,
    float pitch,
    s_blend_screen_data const * blend_screen_data,
    long max_weights,
    float * out_frame_weights,
    long * out_frame_indices,
    long * out_break_interpolate_blend_index)
{
#line 2418
    assert_tag_debug_untracked_jul_11_2011(2418, blend_screen_data);
#line 2419
    assert_tag_debug_untracked_jul_11_2011(2419, out_frame_weights);
#line 2420
    assert_tag_debug_untracked_jul_11_2011(2420, out_frame_indices);
#line 2421
    assert_tag_debug_untracked_jul_11_2011(2421, out_break_interpolate_blend_index);

    static long profile_id = profiler_add_new_definition("weights_from_sphere_triangulation", 2, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2423);
    c_profile_instance plane_off(profile_id);
    if (g_profiler_collection_enabled)
    {
        plane_off.begin();
    }

    bool ratio_p = false;
    if (max_weights >= 3)
    {
        euler_angles2d weight_cnt;
        weight_cnt.yaw = yaw;
        weight_cnt.pitch = pitch;
        vector3d axis_v;
        vector3d_from_euler_angles2d(&axis_v, &weight_cnt);

        unsigned char const * axis = reinterpret_cast<unsigned char const *>(blend_screen_data);
        long pitch_max = blend_screen_data->sample_count;
        real_point2d const * screen_max = reinterpret_cast<real_point2d const *>(axis + blend_screen_data->samples_offset);
        long plane_v = blend_screen_data->triangle_count;
        s_blend_screen_sample_sphere_triangle const * blend_sq = reinterpret_cast<s_blend_screen_sample_sphere_triangle const *>(axis + blend_screen_data->triangles_offset);

        if (pitch_max >= 4)
        {
            float blend_val = 3.4028234663852886e+38f;
            short blend_num = NONE;
            float node_p[3];
            long aim[3];
            real_point3d bound_sq[3];

            for (long frame_out = 0; frame_out != plane_v; frame_out++)
            {
                *out_break_interpolate_blend_index = NONE;
                s_blend_screen_sample_sphere_triangle const * pitch_dir = &blend_sq[frame_out];
                long pitch_only_point_index = NONE;
                long ratio_pos[3];

                for (long i = 0; i < 3; i++)
                {
                    ratio_pos[i] = pitch_dir->sample_indices[i];
                    real_point2d const * sample = &screen_max[pitch_dir->sample_indices[i]];
                    if (fabs(sample->x) < k_real_epsilon && fabs(sample->y) > k_real_epsilon)
                    {
                        if (pitch_only_point_index == NONE)
                        {
                            pitch_only_point_index = i;
                            blend_num = pitch_dir->sample_indices[i];
                        }
                        else
                        {
                            pitch_only_point_index = NONE;
                            blend_num = NONE;
                        }
                    }
                }

                if (pitch_only_point_index != NONE)
                {
#line 2484
                    assert_tag_debug_untracked_jul_11_2011(2484, VALID_INDEX(pitch_only_point_index, 3));
                    if (pitch_only_point_index < 2)
                    {
                        long tmp = ratio_pos[2];
                        ratio_pos[2] = ratio_pos[pitch_only_point_index];
                        ratio_pos[pitch_only_point_index] = tmp;
                    }
                    *out_break_interpolate_blend_index = 2;
                }

                real_point3d plane_vec[3];
                for (long i = 0; i < 3; i++)
                {
                    vector3d_from_euler_angles2d(reinterpret_cast<vector3d *>(&plane_vec[i]), reinterpret_cast<euler_angles2d const *>(&screen_max[ratio_pos[i]]));
                }

                float point_out[3];
                plane3d scale_w;
                plane3d_from_points(&scale_w, &plane_vec[0], &plane_vec[1], &plane_vec[2]);

                float plane_b;
                bool point_pos = vector_intersect_plane3d(global_origin3d, &axis_v, &scale_w, k_real_epsilon, 0.0f, &plane_b);
                if (point_pos && plane_b > 0.0f)
                {
                    real_point3d intersection;
                    point_from_line3d(global_origin3d, &axis_v, plane_b, &intersection);
                    barycentric_coordinates3d(&intersection, &plane_vec[0], &plane_vec[1], &plane_vec[2], &point_out[0], &point_out[1], &point_out[2]);

                    if (point_out[0] >= -k_real_epsilon && point_out[1] >= -k_real_epsilon && point_out[2] >= -k_real_epsilon)
                    {
                        ratio_p = true;
                        float weights[3];
                        barycentric_coordinates_to_interpolation_weights(point_out[0], point_out[1], point_out[2], &weights[0], &weights[1], &weights[2]);
                        for (long i = 0; i < 3; i++)
                        {
                            out_frame_weights[i] = weights[i];
                            out_frame_indices[i] = ratio_pos[i];
                        }
                        break;
                    }
                    else if (plane_b < blend_val)
                    {
                        blend_val = plane_b;
                        for (long i = 0; i < 3; i++)
                        {
                            node_p[i] = point_out[i];
                            aim[i] = pitch_dir->sample_indices[i];
                            bound_sq[i] = plane_vec[i];
                        }
                    }
                }
            }

            if (ratio_p && blend_num != NONE && fabs(screen_max[blend_num].y - 0.0f) >= k_real_epsilon)
            {
                out_frame_weights[2] = pitch / screen_max[blend_num].y;
                out_frame_weights[2] = (out_frame_weights[2] > 0.0f ? out_frame_weights[2] : 0.0f) < 1.0f ? (out_frame_weights[2] > 0.0f ? out_frame_weights[2] : 0.0f) : 1.0f;
            }

            if (!ratio_p && blend_val < 3.4028234663852886e+38f)
            {
                real_point3d blend_off;
                point_from_line3d(global_origin3d, &axis_v, blend_val, &blend_off);
                long edge_p[3] = { 0, 1, 2 };
                for (long i = 2; i > 0; i--)
                {
                    for (long j = 1; j <= i; j++)
                    {
                        long idx_b = edge_p[j - 1];
                        long idx_a = edge_p[j];
                        if (node_p[idx_a] > node_p[idx_b])
                        {
                            long tmp = edge_p[j - 1];
                            edge_p[j - 1] = edge_p[j];
                            edge_p[j] = tmp;
                        }
                    }
                }

                real_point3d * frame_t = &bound_sq[edge_p[0]];
                real_point3d * screen_hi = &bound_sq[edge_p[1]];
                vector3d line_a = *global_zero_vector3d;
                vector_from_points3d(frame_t, screen_hi, &line_a);
                float axis_sq = 0.0f;
                real_point3d point_sq = *global_origin3d;
                closest_point_on_line3d(&blend_off, frame_t, &line_a, &point_sq, &axis_sq);
                axis_sq = (axis_sq > 0.0f ? axis_sq : 0.0f) < 1.0f ? (axis_sq > 0.0f ? axis_sq : 0.0f) : 1.0f;
                out_frame_weights[0] = 1.0f - axis_sq;
                out_frame_indices[0] = aim[edge_p[0]];
                out_frame_weights[1] = axis_sq;
                out_frame_indices[1] = aim[edge_p[1]];
                out_frame_weights[2] = 0.0f;
                out_frame_indices[2] = aim[edge_p[2]];
                ratio_p = true;
            }
        }
    }

    return ratio_p;
}

bool compute_frame_weights_from_triangulation(
    float yaw,
    float pitch,
    s_blend_screen_data const * blend_screen_data,
    long max_weights,
    float * out_frame_weights,
    long * out_frame_indices)
{
    static long profile_id = profiler_add_new_definition("weights_from_triangulation", 2, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2652);
    c_profile_instance profile(profile_id);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

#line 2654
    assert_tag_debug_untracked_jul_11_2011(2654, blend_screen_data);
#line 2655
    assert_tag_debug_untracked_jul_11_2011(2655, out_frame_weights);
#line 2656
    assert_tag_debug_untracked_jul_11_2011(2656, out_frame_indices);

    bool section = false;
    if (max_weights >= 3)
    {
        unsigned char const * base = reinterpret_cast<unsigned char const *>(blend_screen_data);
        real_point2d const * cluster = reinterpret_cast<real_point2d const *>(base + blend_screen_data->samples_offset);
        s_blend_screen_delaunay_triangle const * triangles = reinterpret_cast<s_blend_screen_delaunay_triangle const *>(base + blend_screen_data->triangles_offset);
        section = compute_weights_from_raw_triangulation(
            yaw,
            pitch,
            cluster,
            blend_screen_data->sample_count,
            triangles,
            blend_screen_data->triangle_count,
            _triangulation_blend_weight_type_0,
            max_weights,
            out_frame_weights,
            out_frame_indices);
    }
    return section;
}

bool compute_frame_weights_from_linear_segments(
    float yaw,
    float pitch,
    s_blend_screen_data const * blend_screen_data,
    long max_weights,
    float * out_frame_weights,
    long * out_frame_indices)
{
#line 2690
    assert_tag_debug_untracked_jul_11_2011(2690, blend_screen_data);
#line 2691
    assert_tag_debug_untracked_jul_11_2011(2691, out_frame_weights);
#line 2692
    assert_tag_debug_untracked_jul_11_2011(2692, out_frame_indices);

    bool params = false;
    if (max_weights >= 2)
    {
        if (blend_screen_data->sample_count == 1)
        {
            params = true;
            out_frame_weights[0] = 1.0f;
            out_frame_indices[0] = 0;
        }
        else if (blend_screen_data->sample_count >= 2)
        {
            unsigned char const * seg_t = reinterpret_cast<unsigned char const *>(blend_screen_data);
            real_point2d const * seg = reinterpret_cast<real_point2d const *>(seg_t + blend_screen_data->samples_offset);
            s_blend_screen_linear_segment const * seg_sq = reinterpret_cast<s_blend_screen_linear_segment const *>(seg_t + blend_screen_data->triangles_offset);

            real_point2d p;
            p.x = (fabs(yaw) < 1e-4f) ? 0.0f : yaw;
            p.y = (fabs(pitch) < 1e-4f) ? 0.0f : pitch;

            long end_v = NONE;
            real_point2d last_p = seg[seg_sq[0].sample_indices[0]];
            real_point2d near_a = seg[seg_sq[blend_screen_data->triangle_count - 1].sample_indices[1]];
            vector2d line_val;
            vector_from_points2d(&last_p, &near_a, &line_val);
            real_point2d last_ptr;
            closest_point_on_line2d(&p, &last_p, &line_val, &last_ptr, NULL);
            float last_a = distance_squared2d(&last_p, &last_ptr);

            for (long span = 0; span < blend_screen_data->triangle_count; span++)
            {
                s_blend_screen_linear_segment const * map = &seg_sq[span];
                float active_flags = distance_squared2d(&last_p, &seg[map->sample_indices[0]]);
                float chunk = distance_squared2d(&last_p, &seg[map->sample_indices[1]]);
                if (last_a >= active_flags && last_a <= chunk)
                {
                    end_v = span;
                    break;
                }
            }

            if (end_v != NONE)
            {
                params = true;
                s_blend_screen_linear_segment const * map = &seg_sq[end_v];
                real_point2d const * t = &seg[map->sample_indices[0]];
                real_point2d const * data_ptr = &seg[map->sample_indices[1]];
                float codes = distance2d(t, data_ptr);
                float outer = distance2d(t, &p);
                float rot_stream = 0.0f;
                if (codes > 1e-4f)
                {
                    rot_stream = outer / codes;
                }
                out_frame_weights[0] = 1.0f - rot_stream;
                out_frame_weights[1] = rot_stream;
                out_frame_indices[0] = map->sample_indices[0];
                out_frame_indices[1] = map->sample_indices[1];
            }
        }
    }
    return params;
}

bool compute_frame_weights_from_blend_screen_data(
    float yaw,
    float pitch,
    s_blend_screen_data const * blend_screen_data,
    long max_weights,
    float * out_frame_weights,
    long * out_frame_indices,
    long * out_break_interpolate_blend_index)
{
    bool found = false;
    switch (blend_screen_data->type)
    {
    case 2:
        found = compute_frame_weights_from_sample_sphere_triangulation(yaw, pitch, blend_screen_data, max_weights, out_frame_weights, out_frame_indices, out_break_interpolate_blend_index);
        break;
    case 1:
        found = compute_frame_weights_from_triangulation(yaw, pitch, blend_screen_data, max_weights, out_frame_weights, out_frame_indices);
        break;
    case 0:
        found = compute_frame_weights_from_linear_segments(yaw, pitch, blend_screen_data, max_weights, out_frame_weights, out_frame_indices);
        break;
    }

    if (debug_animation_snap_nearest_pose_blend && found && out_frame_weights)
    {
        long best_index = NONE;
        float best_weight = -3.4028234663852886e+38f;
        for (long i = max_weights - 1; i >= 0; i--)
        {
            if (out_frame_weights[i] > 0.5f)
            {
                best_index = i;
                best_weight = out_frame_weights[i];
                break;
            }
        }
        memset(out_frame_weights, 0, max_weights * sizeof(float));
        out_frame_weights[best_index] = 1.0f;
    }
    return found;
}

void convert_local_space_offsets_to_mixed_space(
    c_model_animation_graph const * graph,
    c_animation_id animation_id,
    long frame_index,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    c_node_component_flags * combined_static_mask,
    c_node_component_flags * combined_dynamic_mask,
    real_orientation * output_buffer)
{
#line 2906
    assert_tag_debug_untracked_jul_11_2011(2906, graph);
#line 2907
    assert_tag_debug_untracked_jul_11_2011(2907, combined_static_mask);
#line 2908
    assert_tag_debug_untracked_jul_11_2011(2908, combined_dynamic_mask);
#line 2909
    assert_tag_debug_untracked_jul_11_2011(2909, output_buffer);

    if (animation_id.valid())
    {
        // The target constructs and destroys the animation data for this entire scope.
        c_animation_data anim_data;
        if (graph->animation_contains_data(animation_id, _data_type_object_space_offset))
        {
            c_model_animation const * header = graph->get_animation(animation_id);
            graph->get_animation_data(animation_id, &anim_data);
            unsigned char const * node_indices = anim_data.get_data(_data_type_object_space_offset);
            s_object_space_offset_data const * raw = reinterpret_cast<s_object_space_offset_data const *>(node_indices);
            short const * animation = reinterpret_cast<short const *>(node_indices + raw->node_indices_offset);
            for (long i = 0; i < raw->node_count; i++)
            {
                real_orientation const * sample = &reinterpret_cast<real_orientation const *>(node_indices + raw->orientations_offset)[i * header->get_frame_count()];
                long node_index = animation[i];
                if (node_index != NONE && ((node_flags && node_flags->test(node_index)) || !node_flags))
                {
                    combined_static_mask->rotation.set(node_index, false);
                    combined_static_mask->translation.set(node_index, false);
                    combined_dynamic_mask->rotation.set(node_index, true);
                    combined_dynamic_mask->translation.set(node_index, true);
                    output_buffer[node_index] = sample[frame_index];
                }
            }
        }
    }
}

void compute_node_orientations_from_blend_screen(
    long graph_index,
    c_animation_id animation_id,
    long frame_index,
    float yaw,
    float pitch,
    animation_aiming_screen_bounds const bounds[],
    float weight,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    real_orientation * orientation_list)
{
    compute_node_orientations_from_blend_screen_with_object_space_override(
        NONE,
        graph_index,
        NULL,
        animation_id,
        0,
        NULL,
        frame_index,
        yaw,
        pitch,
        bounds,
        weight,
        false,
        node_flags,
        orientation_list);
}

void convert_local_space_orientations_to_mixed_space(
    c_model_animation_graph const * graph,
    c_animation_id animation_id,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    long object_space_base_orientations_count,
    real_orientation const * object_space_base_orientations,
    long local_space_orientations_count,
    real_orientation * out_local_space_orientations,
    c_big_flags_typed_no_init<long, 256> * out_object_space_node_flags)
{
#line 2859
    assert_tag_debug_untracked_jul_11_2011(2859, graph);
#line 2860
    assert_tag_debug_untracked_jul_11_2011(2860, object_space_base_orientations);
#line 2861
    vassert_tag_debug_untracked_jul_11_2011(2861, object_space_base_orientations_count <= local_space_orientations_count, c_assert_string("%d > %d", object_space_base_orientations_count, local_space_orientations_count));
#line 2862
    assert_tag_debug_untracked_jul_11_2011(2862, out_local_space_orientations);
#line 2863
    assert_tag_debug_untracked_jul_11_2011(2863, out_object_space_node_flags);

    if (animation_id.valid() && object_space_base_orientations_count <= local_space_orientations_count)
    {
        c_animation_data input;
        if (graph->animation_contains_data(animation_id, _data_type_object_space_offset))
        {
            graph->get_animation_data(animation_id, &input);
            unsigned char const * raw = input.get_data(_data_type_object_space_offset);
            s_object_space_offset_data const * idx = reinterpret_cast<s_object_space_offset_data const *>(raw);
            short const * inner = reinterpret_cast<short const *>(raw + idx->node_indices_offset);
            for (long i = 0; i < idx->node_count; i++)
            {
                long target_node_index = inner[i];
                if (target_node_index != NONE && ((node_flags && node_flags->test(target_node_index)) || !node_flags))
                {
#line 2882
                    assert_tag_debug_untracked_jul_11_2011(2882, VALID_INDEX(target_node_index, local_space_orientations_count));
#line 2883
                    assert_tag_debug_untracked_jul_11_2011(2883, VALID_INDEX(target_node_index, object_space_base_orientations_count));
                    out_local_space_orientations[target_node_index] = object_space_base_orientations[target_node_index];
                    out_object_space_node_flags->set(target_node_index, true);
                }
            }
        }
    }
}

void recover_local_space_orientations_from_mixed_space(
    c_model_animation_graph const * graph,
    c_animation_id animation_id,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    c_big_flags_typed_no_init<long, 256> const * object_space_node_flags,
    long object_space_base_orientations_count,
    real_orientation const * object_space_base_orientations,
    long mixed_space_node_count,
    real_orientation * out_mixed_space_orientations)
{
#line 2958
    assert_tag_debug_untracked_jul_11_2011(2958, graph);
#line 2959
    assert_tag_debug_untracked_jul_11_2011(2959, object_space_node_flags);
#line 2960
    assert_tag_debug_untracked_jul_11_2011(2960, object_space_base_orientations);
#line 2961
    assert_tag_debug_untracked_jul_11_2011(2961, mixed_space_node_count<=object_space_base_orientations_count);
#line 2962
    assert_tag_debug_untracked_jul_11_2011(2962, out_mixed_space_orientations);

    if (animation_id.valid())
    {
        // The target constructs and destroys the animation data for this entire scope.
        c_animation_data anim_data;
        if (graph->animation_contains_data(animation_id, _data_type_object_space_offset) && mixed_space_node_count > 0)
        {
            real_orientation temp_orientations[255];
            temp_orientations[0] = object_space_base_orientations[0];
            if (mixed_space_node_count > 1)
            {
                for (long node_index = 1; node_index < mixed_space_node_count; node_index++)
                {
                    s_animation_graph_node * node = graph->get_node(node_index);
                    if (object_space_node_flags->test(node_index) && ((node_flags && node_flags->test(node_index)) || !node_flags))
                    {
                        temp_orientations[node_index] = out_mixed_space_orientations[node_index];
                        real_orientation parent_inv;
                        orientation_inverse(&temp_orientations[node->parent_node_index], &parent_inv);
                        orientations_multiply(&parent_inv, &out_mixed_space_orientations[node_index], &out_mixed_space_orientations[node_index]);
                    }
                    else
                    {
#line 2996
                        assert_tag_debug_untracked_jul_11_2011(2996, node->parent_node_index>=0 && node->parent_node_index<node_index);
                        orientations_multiply(&temp_orientations[node->parent_node_index], &out_mixed_space_orientations[node_index], &temp_orientations[node_index]);
                    }
                }
            }
        }
    }
}

void compute_node_orientations_at_playback_ratio(
    long graph_index,
    c_animation_id animation_id,
    long frame_index,
    float playback_ratio,
    float blend_weight,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    real_orientation * orientation_list)
{
#line 3401
    assert_tag_debug_untracked_jul_11_2011(3401, graph_index != NONE);
#line 3402
    assert_tag_debug_untracked_jul_11_2011(3402, animation_id.valid());
#line 3403
    assert_tag_debug_untracked_jul_11_2011(3403, orientation_list);

    if (frame_index != 0)
    {
        c_flags<e_animation_computation_flags, unsigned long, 3> first;
        first.set(_animation_computation_flag_0, true);
        c_model_animation_graph const * area = c_model_animation_graph::get(graph_index);
        c_model_animation const * buffer = area->get_animation(animation_id);
        float raw_bytes = buffer->get_frame_position_from_playback_ratio(playback_ratio);
        internal_compute_node_orientations_new(
            graph_index,
            NULL,
            animation_id,
            frame_index,
            raw_bytes,
            blend_weight,
            node_flags,
            orientation_list,
            first,
            0,
            NULL,
            NULL);
    }
}

bool build_replacement_correction_data(
    c_model_animation_graph const * __restrict graph,
    c_model_animation const * __restrict animation,
    long destination_node_count,
    s_static_array<real_orientation, 255> const * __restrict base_list,
    real_orientation const * __restrict orientation_list,
    real_orientation const * __restrict replacement_list,
    c_node_component_flags * __restrict out_correction_flags,
    s_static_array<real_orientation, 255> * __restrict out_correction_orientations)
{
    bool slot = false;

#line 3642
    assert_tag_debug_untracked_jul_11_2011(3642, graph);
#line 3643
    assert_tag_debug_untracked_jul_11_2011(3643, animation);
#line 3644
    assert_tag_debug_untracked_jul_11_2011(3644, base_list);
#line 3645
    assert_tag_debug_untracked_jul_11_2011(3645, orientation_list);
#line 3646
    assert_tag_debug_untracked_jul_11_2011(3646, replacement_list);
#line 3647
    assert_tag_debug_untracked_jul_11_2011(3647, destination_node_count<=k_max_nodes_per_animation);
#line 3648
    assert_tag_debug_untracked_jul_11_2011(3648, destination_node_count<=graph->get_node_count());
#line 3649
    assert_tag_debug_untracked_jul_11_2011(3649, destination_node_count>0);
#line 3650
    assert_tag_debug_untracked_jul_11_2011(3650, out_correction_flags);
#line 3651
    assert_tag_debug_untracked_jul_11_2011(3651, out_correction_orientations);

    for (long i = 0; i < animation->get_object_space_nodes().count; i++)
    {
        s_object_space_node_data * raw_data = static_cast<s_object_space_node_data *>(
            tag_block_get_element_with_size(&animation->get_object_space_nodes(), i, 28));
        long node_index = raw_data->node_index;
        if (node_index >= 0 && node_index < destination_node_count)
        {
            if (raw_data->flags.test(_object_space_node_flag_3) && raw_data->flags.test(_object_space_node_flag_0))
            {
                s_animation_graph_node * pool = graph->get_node(node_index);
                long parent_node_index = pool->parent_node_index;
                real_orientation local_node = *global_identity_orientation;
                while (parent_node_index != NONE)
                {
#line 3677
                    assert_tag_debug_untracked_jul_11_2011(3677, VALID_INDEX(parent_node_index, destination_node_count));
                    orientations_multiply(&orientation_list[parent_node_index], &local_node, &local_node);
                    s_animation_graph_node * anim_ptr = graph->get_node(parent_node_index);
                    parent_node_index = anim_ptr->parent_node_index;
                }

                real_orientation translation_map = replacement_list[node_index];
                real_orientation parent_inverse;
                orientation_inverse(&local_node, &parent_inverse);

                real_orientation anchor;
                raw_data->orientation.decompress(&anchor);

                real32_quaternion front;
                quaternions_multiply(&anchor.rotation, &translation_map.rotation, &front);

                real32_quaternion left;
                quaternions_multiply(&parent_inverse.rotation, &front, &left);

                real32_quaternion diff_q = translation_map.rotation;
                quaternion_inverse(&diff_q);

                real32_quaternion final_q;
                quaternions_multiply(&diff_q, &left, &final_q);

                real_orientation options = orientation_list[node_index];
                real_orientation layer = base_list->element(node_index);
                real_orientation config;
                orientations_difference(&options, &layer, true, false, false, &config);

                quaternions_multiply(&final_q, &config.rotation, &final_q);

                out_correction_flags->rotation.set(node_index, true);
                out_correction_orientations->element(node_index).rotation = final_q;
                slot = true;
            }
            else
            {
                real_orientation options = orientation_list[node_index];
                real_orientation layer = base_list->element(node_index);
                bool norm = raw_data->flags.test(_object_space_node_flag_0);
                bool list = raw_data->flags.test(_object_space_node_flag_1);
                bool server = raw_data->flags.test(_object_space_node_flag_2);
                real_orientation anchor;
                orientations_difference(&options, &layer, norm, list, server, &anchor);

                out_correction_orientations->element(node_index) = anchor;
                out_correction_flags->rotation.set(node_index, norm);
                out_correction_flags->translation.set(node_index, list);
                out_correction_flags->scale.set(node_index, server);
                slot = true;
            }
        }
    }

    return slot;
}

void local_apply_fik_correction_for_one_chain(
    long anchor_node_index,
    real_orientation const * anchor_orientation,
    c_model_animation_graph const * graph,
    c_model_animation const * animation,
    real_orientation * orientations,
    c_big_flags_typed_no_init<long, 256> * processed_nodes)
{
    real_orientation blended_obj_space[255];
    real_orientation obj_space_corrected[255];
    float total_distance;

    {
        long chain_length = 0;
        real_orientation final_orientations[255];
        real_orientation corrected_orientations[255];
        float chain_distance[255];
        long node_indices_in_chain[255];
        total_distance = 0.0f;

        {
            long current_node_index = anchor_node_index;

            while (current_node_index != NONE)
            {
                if (current_node_index != anchor_node_index)
                {
                    total_distance += magnitude3d(reinterpret_cast<vector3d const *>(&orientations[current_node_index].translation));
                }
                chain_distance[chain_length] = total_distance;
                node_indices_in_chain[chain_length] = current_node_index;
                chain_length++;
                s_animation_graph_node const * node = graph->get_node(current_node_index);
                current_node_index = node->parent_node_index;
            }
        }

#line 1224
        assert_tag_debug_untracked_jul_11_2011(1224, chain_length>=2);
#line 1225
        assert_tag_debug_untracked_jul_11_2011(1225, node_indices_in_chain[chain_length-1] == MODEL_ROOT_NODE_INDEX);

        blended_obj_space[0] = orientations[0];
        for (long i = chain_length - 2; i >= 0; i--)
        {
            long node_index = node_indices_in_chain[i];
            long parent_node_index = node_indices_in_chain[i + 1];
            orientations_multiply(&blended_obj_space[parent_node_index], &orientations[node_index], &blended_obj_space[node_index]);
        }

        for (long i = 0; i < chain_length; i++)
        {
            long node_index = node_indices_in_chain[i];
            if (i == 0)
            {
                obj_space_corrected[node_index] = *anchor_orientation;
            }
            else
            {
                long child_node_index = node_indices_in_chain[i - 1];
                real_orientation inv_child;
                orientation_inverse(&orientations[child_node_index], &inv_child);
                orientations_multiply(&obj_space_corrected[child_node_index], &inv_child, &obj_space_corrected[node_index]);
            }
        }

        for (long i = 0; i < chain_length; i++)
        {
            long node_index = node_indices_in_chain[i];
            float weight = chain_distance[i] / ((total_distance > k_real_epsilon) ? total_distance : k_real_epsilon);
            if (processed_nodes->test(node_index))
            {
                final_orientations[node_index] = blended_obj_space[node_index];
            }
            else
            {
                orientations_interpolate(&obj_space_corrected[node_index], &blended_obj_space[node_index], weight, &final_orientations[node_index]);
                processed_nodes->set(node_index, true);
            }
        }

        for (long i = 0; i < chain_length - 1; i++)
        {
            long node_index = node_indices_in_chain[i];
            long parent_node_index = node_indices_in_chain[i + 1];
            real_orientation inverse_parent_orientation;
            orientation_inverse(&final_orientations[parent_node_index], &inverse_parent_orientation);
            orientations_multiply(&inverse_parent_orientation, &final_orientations[node_index], &corrected_orientations[node_index]);
        }

        for (long i = 0; i < chain_length - 1; i++)
        {
            long node_index = node_indices_in_chain[i];
            orientations[node_index] = corrected_orientations[node_index];
        }
    }
}

void local_apply_fik_correction(
    c_model_animation_graph const * graph,
    c_animation_id animation_id,
    long node_count,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    long frame_index_a,
    long frame_index_b,
    float subframe_t,
    float subframe_v,
    bool subframe,
    real_orientation * orientations)
{
    c_model_animation const * scale_list = graph->get_animation(animation_id);
    if (graph->animation_contains_data(animation_id, _data_type_fik_anchor) &&
        scale_list->get_current_compression_setting() != _animation_compression_uncompressed)
    {
        long frame_count = scale_list->get_frame_count();
#line 1365
        assert_tag_debug_untracked_jul_11_2011(1365, VALID_INDEX(frame_index_a, frame_count));
#line 1366
        assert_tag_debug_untracked_jul_11_2011(1366, VALID_INDEX(frame_index_b, frame_count));

        c_animation_data node_map;
        graph->get_animation_data(animation_id, &node_map);
        unsigned char const * raw = node_map.get_data(_data_type_fik_anchor);
        s_fik_anchor_data_header const * region = reinterpret_cast<s_fik_anchor_data_header const *>(raw);
        if (region->signature == k_fik_anchor_data_signature && region->version == 3)
        {
            long num_fik = region->anchor_count;
            s_fik_anchor_data_entry const * best = reinterpret_cast<s_fik_anchor_data_entry const *>(raw + region->anchors_offset);
            c_big_flags_typed_no_init<long, 256> stream;
            c_big_flags_typed_no_init<long, 256> processed_nodes;
            real_orientation curr[255];

            stream.clear();
            for (long i = 0; i < num_fik; i++)
            {
                s_fik_anchor_data_entry const * node_index = &best[i];
                long bottom = node_index->node_index;
                if (bottom >= 0 && bottom < node_count && test_node_flags_with_default(node_flags, bottom))
                {
                    long parent_node_index = bottom;
                    while (parent_node_index != NONE &&
                           parent_node_index >= 0 &&
                           parent_node_index < node_count &&
                           test_node_flags_with_default(node_flags, parent_node_index))
                    {
                        s_animation_graph_node * local_flags = graph->get_node(parent_node_index);
                        parent_node_index = local_flags->parent_node_index;
                    }

                    if (parent_node_index == NONE)
                    {
                        stream.set(bottom, true);
                        real_orientation * node_idx = &curr[bottom];
                        if (subframe && debug_animation_fik_subframe_precision_enable)
                        {
                            real_orientation status;
                            real_orientation len;
                            decodec_fik_nodes(raw, node_index->rotation_stream_offset, node_index->translation_stream_offset, frame_index_a, &status);
                            decodec_fik_nodes(raw, node_index->rotation_stream_offset, node_index->translation_stream_offset, frame_index_b, &len);
#line 1423
                            assert_tag_debug_untracked_jul_11_2011(1423, fabs(subframe_t + subframe_v - 1.0f) < k_real_epsilon);
                            orientations_interpolate(&status, &len, subframe_t, node_idx);
                        }
                        else
                        {
                            decodec_fik_nodes(raw, node_index->rotation_stream_offset, node_index->translation_stream_offset, frame_index_a, node_idx);
                        }
                    }
                }
            }

            processed_nodes.clear();
            for (long node_index = 0; node_index < node_count; node_index++)
            {
                if (stream.test(node_index))
                {
                    local_apply_fik_correction_for_one_chain(
                        node_index,
                        &curr[node_index],
                        graph,
                        scale_list,
                        orientations,
                        &processed_nodes);
                }
            }
        }
    }
}

void compute_node_orientations_from_blend_screen_with_object_space_override(
    long object_index,
    long graph_index,
    s_animation_inheritance const * inheritance,
    c_animation_id animation_id,
    long base_node_count,
    real_orientation const * base_orientations,
    long destination_node_count,
    float yaw,
    float pitch,
    animation_aiming_screen_bounds const bounds[],
    float weight,
    bool piecewise,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    real_orientation * orientation_list)
{
#line 3051
    assert_tag_debug_untracked_jul_11_2011(3051, graph_index != NONE);
#line 3052
    assert_tag_debug_untracked_jul_11_2011(3052, animation_id.valid());
#line 3053
    assert_tag_debug_untracked_jul_11_2011(3053, orientation_list);

    c_model_animation_graph const * graph = c_model_animation_graph::get(graph_index);
    if (graph->uses_data_driven_mixing_board())
    {
        if (graph->animation_contains_data(animation_id, _data_type_blend_screen))
        {
            c_animation_data anim_data;
            if (graph->get_animation_data(animation_id, &anim_data))
        {
            s_blend_screen_data const * blend_screen_data = reinterpret_cast<s_blend_screen_data const *>(
                anim_data.get_data(_data_type_blend_screen));
            long const frame_count = 3;
            float frame_weights[3];
            long frame_indices[3];
            for (long i = 0; i < 3; i++)
            {
                frame_weights[i] = -1.0f;
                frame_indices[i] = NONE;
            }
            long pitch_only_index = NONE;
            if (compute_frame_weights_from_blend_screen_data(
                    yaw,
                    pitch,
                    blend_screen_data,
                    frame_count,
                    frame_weights,
                    frame_indices,
                    &pitch_only_index))
            {
                if (debug_animation_object_space_offset_draw && base_node_count > 0 && base_orientations != NULL)
                {
                    animation_debug_object_offset_draw_selected_frames(
                        object_index,
                        graph,
                        animation_id,
                        node_flags,
                        frame_indices,
                        3,
                        base_node_count,
                        base_orientations);
                }

                c_big_flags_typed_no_init<long, 256> object_space_node_flags;
                object_space_node_flags.clear();
                if (!debug_animation_object_space_offset_disable && base_node_count > 0 && base_orientations != NULL)
                {
                    convert_local_space_orientations_to_mixed_space(
                        graph,
                        animation_id,
                        node_flags,
                        base_node_count,
                        base_orientations,
                        destination_node_count,
                        orientation_list,
                        &object_space_node_flags);
                }

                float frame_c = -1.0f;
                long real_frame_count = 0;
                float plane_ptr[2];
                float tri_a[2];

                for (long i = 0; i < 3; i++)
                {
                    if (i == pitch_only_index)
                    {
                        break;
                    }
                    if (frame_weights[i] > k_real_epsilon)
                    {
                        if (frame_c < 0.0f)
                        {
                            frame_c = static_cast<float>(frame_indices[i]);
                        }
                        else
                        {
#line 3154
                            assert_tag_debug_untracked_jul_11_2011(3154, real_frame_count<frame_count-1);
                            plane_ptr[real_frame_count] = static_cast<float>(frame_indices[i]);
                            tri_a[real_frame_count] = frame_weights[i];
                            real_frame_count++;
                        }
                    }
                }

                c_flags<e_animation_computation_flags, unsigned long, 3> bound_min;
                bound_min.clear();

                if (pitch_only_index == NONE)
                {
                    if (piecewise)
                    {
                        static volatile long x_event_category_index = -1;
                        s_event_properties properties = { _event_error, 0, x_event_category_index };
                        if (event_query(&properties))
                        {
                            long event_id = event_process(
                                &properties,
                                "animation:blend_screens: '%s' tried piecewise blending on '%s' but a pitch only pose was not found",
                                object_describe(object_index),
                                graph->get_animation(animation_id)->get_name_string());
                            if (properties.category_index == -1)
                            {
                                event_store_category(event_id, &x_event_category_index);
                            }
                        }
                    }
                    internal_compute_node_orientations_new(
                        graph_index,
                        inheritance,
                        animation_id,
                        destination_node_count,
                        frame_c,
                        weight,
                        node_flags,
                        orientation_list,
                        bound_min,
                        real_frame_count,
                        plane_ptr,
                        tri_a);
                }
                else
                {
                    float frame_lo = -1.0f;
                    long secondary_real_frame_count = 0;
                    float node_val = 0.0f;
                    float yaw_cnt[2];
                    float axis_max[2];

                    for (long i = pitch_only_index; i < 3; i++)
                    {
                        if (frame_weights[i] > k_real_epsilon)
                        {
                            if (frame_lo < 0.0f)
                            {
                                frame_lo = static_cast<float>(frame_indices[i]);
                                node_val = frame_weights[i];
                            }
                            else
                            {
#line 3211
                                assert_tag_debug_untracked_jul_11_2011(3211, secondary_real_frame_count<frame_count-1);
                                yaw_cnt[secondary_real_frame_count] = static_cast<float>(frame_indices[i]);
                                axis_max[secondary_real_frame_count] = frame_weights[i];
                                secondary_real_frame_count++;
                            }
                        }
                    }

                    float pitch_vec = weight;
                    if (!piecewise)
                    {
                        pitch_vec = (1.0f - node_val) * weight;
                    }

                    internal_compute_node_orientations_new(
                        graph_index,
                        inheritance,
                        animation_id,
                        destination_node_count,
                        frame_c,
                        pitch_vec,
                        node_flags,
                        orientation_list,
                        bound_min,
                        real_frame_count,
                        plane_ptr,
                        tri_a);

                    if (node_val > k_real_epsilon)
                    {
                        c_flags<e_animation_computation_flags, unsigned long, 3> secondary_flags;
                        secondary_flags.clear();
                        internal_compute_node_orientations_new(
                            graph_index,
                            inheritance,
                            animation_id,
                            destination_node_count,
                            frame_lo,
                            node_val * weight,
                            node_flags,
                            orientation_list,
                            secondary_flags,
                            secondary_real_frame_count,
                            yaw_cnt,
                            axis_max);
                    }
                }

                if (!debug_animation_object_space_offset_disable && base_node_count > 0 && base_orientations != NULL)
                {
                    recover_local_space_orientations_from_mixed_space(
                        graph,
                        animation_id,
                        node_flags,
                        &object_space_node_flags,
                        base_node_count,
                        base_orientations,
                        object_space_node_flags.get_highest_bit_set() + 1,
                        orientation_list);
                }
            }
        }
        }
    }
    else if (destination_node_count != 0 && bounds != NULL)
    {
        long yaw_frame_count = bounds->left_frame_count + bounds->right_frame_count + 1;
        long pitch_frame_count = bounds->up_pitch_frame_count + bounds->down_pitch_frame_count + 1;

        float screen_vec = (yaw < 0.0f) ? bounds->right_yaw_per_frame : bounds->left_yaw_per_frame;
        float real_yaw_index = (screen_vec < k_real_epsilon) ? 0.0f : (yaw / screen_vec);
        real_yaw_index = PIN(real_yaw_index, static_cast<float>(-bounds->right_frame_count), static_cast<float>(bounds->left_frame_count));
        real_yaw_index += static_cast<float>(bounds->right_frame_count);

        float ray_v = (pitch < 0.0f) ? bounds->down_pitch_per_frame : bounds->up_pitch_per_frame;
        float real_pitch_index = (ray_v < k_real_epsilon) ? 0.0f : (pitch / ray_v);
        real_pitch_index = PIN(real_pitch_index, static_cast<float>(-bounds->down_pitch_frame_count), static_cast<float>(bounds->up_pitch_frame_count));
        real_pitch_index += static_cast<float>(bounds->down_pitch_frame_count);

#line 3313
        assert_tag_debug_untracked_jul_11_2011(3313, (real_yaw_index >= 0.0f) && (real_yaw_index <= yaw_frame_count-1));
#line 3314
        assert_tag_debug_untracked_jul_11_2011(3314, (real_pitch_index >= 0.0f) && (real_pitch_index <= pitch_frame_count-1));

        float edge_pos = floorf(real_pitch_index);
        float edge_min = ceilf(real_pitch_index);
        edge_pos = PIN(edge_pos, 0.0f, static_cast<float>(pitch_frame_count - 1));
        edge_min = PIN(edge_min, 0.0f, static_cast<float>(pitch_frame_count - 1));

        float axis_ptr = edge_pos * static_cast<float>(yaw_frame_count) + real_yaw_index;
        float yaw_lo = edge_min * static_cast<float>(yaw_frame_count) + real_yaw_index;
        float tri_t = edge_min - real_pitch_index;
        float axis_hi = real_pitch_index - edge_pos;

        c_flags<e_animation_computation_flags, unsigned long, 3> frame_ptr;
        frame_ptr.clear();
        frame_ptr.set(_animation_computation_flag_0, true);

        if (axis_hi < k_real_epsilon)
        {
            internal_compute_node_orientations_new(
                graph_index,
                NULL,
                animation_id,
                destination_node_count,
                axis_ptr,
                weight,
                node_flags,
                orientation_list,
                frame_ptr,
                0,
                NULL,
                NULL);
        }
        else if (tri_t < k_real_epsilon)
        {
            internal_compute_node_orientations_new(
                graph_index,
                NULL,
                animation_id,
                destination_node_count,
                yaw_lo,
                weight,
                node_flags,
                orientation_list,
                frame_ptr,
                0,
                NULL,
                NULL);
        }
        else
        {
            internal_compute_node_orientations_new(
                graph_index,
                NULL,
                animation_id,
                destination_node_count,
                axis_ptr,
                weight,
                node_flags,
                orientation_list,
                frame_ptr,
                1,
                &yaw_lo,
                &axis_hi);
        }
    }
}

void internal_compute_node_orientations_new(
    long graph_index,
    s_animation_inheritance const * inheritance,
    c_animation_id animation_id,
    long destination_node_count,
    float frame_position,
    float frame_weight,
    c_big_flags_typed_no_init<long, 256> const * node_flags,
    real_orientation * orientation_list,
    c_flags<e_animation_computation_flags, unsigned long, 3> computation_flags,
    long multi_frame_count,
    float * multi_frame_positions,
    float * multi_frame_weights)
{
    c_scoped_animation_workspace scoped_workspace;
    static long profile_id = profiler_add_new_definition("internal_compute_node_orientations_new", 2, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1478);
    c_profile_instance profile(profile_id);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

#line 1479
    assert_tag_debug_untracked_jul_11_2011(1479, graph_index != NONE);
#line 1480
    assert_tag_debug_untracked_jul_11_2011(1480, animation_id.valid());

    if (frame_weight > k_real_epsilon)
    {
        c_model_animation_graph const * graph = c_model_animation_graph::get(graph_index);
        c_model_animation const * animation = graph->get_animation(animation_id);
        if (graph && animation)
        {
            c_animation_data anim_data;
            if (graph->get_animation_data(animation_id, &anim_data))
            {
                s_animation_solver_workspace * animation_solver_workspace = get_animation_solver_workspace_workspace_for_current_thread();
                long total_source_orientations = animation->get_node_count();
                long total_destination_orientations = destination_node_count;

#line 1502
                assert_tag_debug_untracked_jul_11_2011(1502, total_source_orientations>= 0 && total_source_orientations<= c_node_flags::k_maximum_count);
#line 1503
                assert_tag_debug_untracked_jul_11_2011(1503, total_destination_orientations>= 0 && total_destination_orientations<= c_node_flags::k_maximum_count);

                unsigned char const * pose_t = anim_data.base_address();
                long weight_off = (anim_data.get_data_sizes()->total_size() > 1024) ? 1024 : anim_data.get_data_sizes()->total_size();
                prefetch_block(pose_t, weight_off);

    c_node_component_flags plane_max;
    long tri_off = 0;
    s_animation_inheritance const * dir_out = NULL;
    if (inheritance != NULL)
    {
        dir_out = inheritance;
    }
    else
    {
        dir_out = graph->get_node_remap_data_for_animation(graph_index, animation_id);
    }
    bool plane = animation->get_user_flags().test(static_cast<e_animation_user_flags>(12));
    s_animation_inheritance const * applied_remap_data = NULL;
    c_big_flags_typed_no_init<long, 256> range_hi;
    range_hi.clear();

    if (dir_out != NULL)
    {
        plane |= ((dir_out->inheritance_flags & 1) != 0);
        if (dir_out->node_remap.count != 0 &&
            dir_out->node_remap_flags.count != 0 &&
            dir_out->node_remap_flags.address != NULL &&
            // Both address checks are present in the target.
            dir_out->node_remap_flags.address != NULL)
        {
            tri_off = 1;
            applied_remap_data = dir_out;
            unsigned long const * remap_flag_bits = reinterpret_cast<unsigned long const *>(applied_remap_data->node_remap_flags.address);
            short const * node_remap = reinterpret_cast<short const *>(applied_remap_data->node_remap.address);
            if (node_flags != NULL)
            {
                for (long i = 0; i < total_source_orientations; i++)
                {
                    if (remap_flag_bits[i >> 5] & (1u << (i & 31)))
                    {
                        long target_index = node_remap[i];
                        if (target_index >= 0 && target_index < total_destination_orientations)
                        {
                            range_hi.set(i, node_flags->test(target_index));
                        }
                    }
                }
            }
            else
            {
                for (long i = 0; i < total_source_orientations; i++)
                {
                    if (remap_flag_bits[i >> 5] & (1u << (i & 31)))
                    {
                        long target_index = node_remap[i];
                        if (target_index >= 0 && target_index < total_destination_orientations)
                        {
                            range_hi.set(i, true);
                        }
                    }
                }
            }
        }
    }

    long yaw_sq = 0;
    if (!tri_off)
    {
        yaw_sq = (total_destination_orientations > total_source_orientations) ? total_source_orientations : total_destination_orientations;
        if (node_flags != NULL)
        {
            range_hi = *node_flags;
            range_hi.set_range(yaw_sq, 255, false);
        }
        else
        {
            range_hi.set_range(0, yaw_sq - 1, true);
        }
    }
    else
    {
        long highest_plus_one = range_hi.get_highest_bit_set() + 1;
        yaw_sq = PIN(highest_plus_one, 0, total_source_orientations);
        range_hi.set_range(yaw_sq, 255, false);

#line 1616
        assert_tag_debug_untracked_jul_11_2011(1616, applied_remap_data);
#line 1617
        assert_tag_debug_untracked_jul_11_2011(1617, applied_remap_data->node_remap_flags.address);
#line 1618
        assert_tag_debug_untracked_jul_11_2011(1618, applied_remap_data->node_remap_flags.count >= BIT_VECTOR_SIZE_IN_LONGS(animation->get_node_count()));
#line 1619
        assert_tag_debug_untracked_jul_11_2011(1619, applied_remap_data->node_remap.count == 0 || applied_remap_data->node_remap.count >= animation->get_node_count());
    }

    long line_sq = static_cast<long>(frame_position);
    long step_pos = animation->get_frame_count() - 1;
    long point_idx = PIN(line_sq, 0, step_pos);
    long mask_num = point_idx;
    float ratio_out = 0.0f;

    bool plane_num = computation_flags.test(_animation_computation_flag_0);
    bool weight_num = computation_flags.test(_animation_computation_flag_2);

    if (multi_frame_count != 0)
    {
        if (plane_num)
        {
            mask_num = PIN(point_idx + 1, 0, step_pos);
            ratio_out = frame_position - static_cast<float>(point_idx);
        }
    }
    else if (plane_num)
    {
        if (point_idx == step_pos)
        {
            if (weight_num || debug_animation_force_subframe_on_loop)
            {
                mask_num = animation->get_loop_frame_index();
                mask_num = PIN(mask_num, 0, step_pos);
                ratio_out = frame_position - static_cast<float>(point_idx);
                if (ratio_out < k_real_epsilon)
                {
                    ratio_out = 0.0f;
                    plane_num = false;
                }
                else if (ratio_out > (1.0f - k_real_epsilon))
                {
                    point_idx++;
                    if (point_idx > step_pos)
                    {
                        point_idx = animation->get_loop_frame_index();
                    }
                    ratio_out = 0.0f;
                    plane_num = false;
                }
            }
            else
            {
                plane_num = false;
            }
        }
        else
        {
            mask_num = PIN(point_idx + 1, 0, step_pos);
            ratio_out = frame_position - static_cast<float>(point_idx);
            if (ratio_out < k_real_epsilon)
            {
                ratio_out = 0.0f;
                plane_num = false;
            }
            else if (ratio_out > (1.0f - k_real_epsilon))
            {
                point_idx++;
                ratio_out = 0.0f;
                plane_num = false;
            }
        }
    }

    long screen_sq = k_no_blend;
    bool scale_dir = (frame_weight > (1.0f - k_real_epsilon));
    if (animation->get_animation_type() == _animation_type_replacement)
    {
        screen_sq = scale_dir ? k_overlay_blend : k_weighted_overlay_blend;
        frame_weight = frame_weight;
    }
    else if (!scale_dir)
    {
        screen_sq = k_weighted_replacement_blend;
        frame_weight = frame_weight;
    }

    if (computation_flags.test(_animation_computation_flag_1))
    {
        screen_sq = k_no_blend;
    }

    if (animation->get_animation_type() == _animation_type_world_relative)
    {
#line 1720
        assert_tag_debug_untracked_jul_11_2011(1720, multi_frame_count==0);
        screen_sq = scale_dir ? k_retargeted_replacement_blend : k_weighted_retargeted_replacement_blend;
    }

    real_orientation * output_buffer = orientation_list;
    if (screen_sq != k_no_blend || tri_off)
    {
        output_buffer = animation_solver_workspace->intermediate_orientations.get_elements();
    }

    c_node_component_flags rate_num;
    float axis_dir = PIN(ratio_out, 0.0f, 1.0f);
    float step_hi = 1.0f - axis_dir;

    if (animation->get_animation_type() == _animation_type_overlay &&
        anim_data.get_data_sizes()->contains_data(_data_type_default))
    {
        s_payload_node_codec_pairs_array pose_val;
        s_payload_node_codec_pairs_array point_min;
        s_payload_node_codec_pairs_array aim_sq;
        s_animation_codec_header const * bound_max = reinterpret_cast<s_animation_codec_header const *>(
            anim_data.get_data(_data_type_default));

        c_node_component_flags tri_val;
        tri_val.rotation.set_bits_direct_destructive(yaw_sq, anim_data.get_static_rotation_flags());
        tri_val.rotation.set_range(yaw_sq, 255, false);
        tri_val.translation.set_bits_direct_destructive(yaw_sq, anim_data.get_static_translation_flags());
        tri_val.translation.set_range(yaw_sq, 255, false);
        tri_val.scale.set_bits_direct_destructive(yaw_sq, anim_data.get_static_scale_flags());
        tri_val.scale.set_range(yaw_sq, 255, false);

        rate_num.copy(&tri_val);
        rate_num.and(&range_hi);
        if (plane)
        {
            rate_num.translation.set_range(4, 255, false);
            rate_num.scale.set_range(4, 255, false);
        }

        long vec_w = (static_cast<unsigned long>((yaw_sq + 31) >> 5) > 8u) ? 8 : ((yaw_sq + 31) >> 5);
        convert_node_flags_to_array(yaw_sq, vec_w, &tri_val.rotation, &rate_num.rotation, &pose_val);
        convert_node_flags_to_array(yaw_sq, vec_w, &tri_val.translation, &rate_num.translation, &point_min);
        convert_node_flags_to_array(yaw_sq, vec_w, &tri_val.scale, &rate_num.scale, &aim_sq);

        internal_compute_node_orientations_from_data(
            bound_max,
            yaw_sq,
            point_idx,
            0,
            1.0f,
            0.0f,
            false,
            plane,
            &pose_val,
            &point_min,
            &aim_sq,
            output_buffer);
    }

    c_node_component_flags scale_c;
    if (anim_data.get_data_sizes()->contains_data(_data_type_compressed))
    {
        s_payload_node_codec_pairs_array node_pos;
        s_payload_node_codec_pairs_array plane_q;
        s_payload_node_codec_pairs_array anim_w;
        s_animation_codec_header const * bound_out = reinterpret_cast<s_animation_codec_header const *>(
            anim_data.get_data(_data_type_compressed));

        c_node_component_flags tri_cnt;
        tri_cnt.rotation.set_bits_direct_destructive(yaw_sq, anim_data.get_animated_rotation_flags());
        tri_cnt.rotation.set_range(yaw_sq, 255, false);
        tri_cnt.translation.set_bits_direct_destructive(yaw_sq, anim_data.get_animated_translation_flags());
        tri_cnt.translation.set_range(yaw_sq, 255, false);
        tri_cnt.scale.set_bits_direct_destructive(yaw_sq, anim_data.get_animated_scale_flags());
        tri_cnt.scale.set_range(yaw_sq, 255, false);

        scale_c.copy(&tri_cnt);
        scale_c.and(&range_hi);
        if (plane)
        {
            scale_c.translation.set_range(4, 255, false);
            scale_c.scale.set_range(4, 255, false);
        }

        long dir_ptr = (static_cast<unsigned long>((yaw_sq + 31) >> 5) > 8u) ? 8 : ((yaw_sq + 31) >> 5);
        convert_node_flags_to_array(yaw_sq, dir_ptr, &tri_cnt.rotation, &scale_c.rotation, &node_pos);
        convert_node_flags_to_array(yaw_sq, dir_ptr, &tri_cnt.translation, &scale_c.translation, &plane_q);
        convert_node_flags_to_array(yaw_sq, dir_ptr, &tri_cnt.scale, &scale_c.scale, &anim_w);

        internal_compute_node_orientations_from_data(
            bound_out,
            yaw_sq,
            point_idx,
            mask_num,
            axis_dir,
            step_hi,
            plane_num,
            plane,
            &node_pos,
            &plane_q,
            &anim_w,
            output_buffer);

        if (animation->get_animation_type() == _animation_type_overlay && debug_animation_fik_correction_enable)
        {
            local_apply_fik_correction(
                graph,
                animation_id,
                yaw_sq,
                node_flags,
                point_idx,
                mask_num,
                axis_dir,
                step_hi,
                plane_num,
                output_buffer);
        }

        if (screen_sq == k_retargeted_replacement_blend || screen_sq == k_weighted_retargeted_replacement_blend)
        {
#line 1867
            assert_tag_debug_untracked_jul_11_2011(1867, multi_frame_count==0);
            build_replacement_correction_data(
                graph,
                animation,
                destination_node_count,
                &get_base_workspace()->base_orientations,
                orientation_list,
                output_buffer,
                &plane_max,
                &animation_solver_workspace->temp_orientations_b);
        }

        if (!debug_animation_object_space_offset_disable)
        {
            convert_local_space_offsets_to_mixed_space(
                graph,
                animation_id,
                point_idx,
                node_flags,
                &rate_num,
                &scale_c,
                output_buffer);
        }

        if (multi_frame_count != 0)
        {
#line 1906
            assert_tag_debug_untracked_jul_11_2011(1906, multi_frame_count>0);
#line 1910
            assert_tag_debug_untracked_jul_11_2011(1910, output_buffer==animation_solver_workspace->intermediate_orientations.get_elements());

            for (long i = 0; i < multi_frame_count; i++)
            {
                float edge_ptr = multi_frame_positions[i];
                long pitch_t = static_cast<long>(edge_ptr);
                long bound_hi = pitch_t;
                float span_ptr = 0.0f;

                if (plane_num)
                {
                    long weight_t = static_cast<long>(edge_ptr);
                    pitch_t = PIN(weight_t, 0, step_pos);
                    bound_hi = PIN(weight_t + 1, 0, step_pos);
                    span_ptr = edge_ptr - static_cast<float>(pitch_t);
                }

                internal_compute_node_orientations_from_data(
                    bound_out,
                    yaw_sq,
                    pitch_t,
                    bound_hi,
                    span_ptr,
                    1.0f - span_ptr,
                    plane_num,
                    plane,
                    &node_pos,
                    &plane_q,
                    &anim_w,
                    animation_solver_workspace->temp_orientations_b.get_elements());

                if (!debug_animation_object_space_offset_disable)
                {
                    convert_local_space_offsets_to_mixed_space(
                        graph,
                        animation_id,
                        pitch_t,
                        node_flags,
                        &rate_num,
                        &scale_c,
                        animation_solver_workspace->temp_orientations_b.get_elements());
                }

                remap_and_blend_unpacked_data_to_target<k_weighted_replacement_blend, k_no_remapping>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    NULL,
                    &scale_c,
                    &animation_solver_workspace->temp_orientations_b,
                    yaw_sq,
                    output_buffer,
                    multi_frame_weights[i],
                    1.0f - multi_frame_weights[i]);
            }
        }
    }

    if (screen_sq != k_no_blend || tri_off)
    {
        c_node_component_flags bound_cnt(&rate_num);
        bound_cnt.or(&scale_c);

        float pose_lo = PIN(frame_weight, 0.0f, 1.0f);
        float step_num = 1.0f - pose_lo;

        if (!tri_off)
        {
            switch (screen_sq)
            {
            case k_no_blend:
                remap_and_blend_unpacked_data_to_target<k_no_blend, k_no_remapping>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            case k_weighted_replacement_blend:
                remap_and_blend_unpacked_data_to_target<k_weighted_replacement_blend, k_no_remapping>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            case k_overlay_blend:
                remap_and_blend_unpacked_data_to_target<k_overlay_blend, k_no_remapping>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            case k_weighted_overlay_blend:
                remap_and_blend_unpacked_data_to_target<k_weighted_overlay_blend, k_no_remapping>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            case k_retargeted_replacement_blend:
                remap_and_blend_unpacked_data_to_target<k_retargeted_replacement_blend, k_no_remapping>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            case k_weighted_retargeted_replacement_blend:
                remap_and_blend_unpacked_data_to_target<k_weighted_retargeted_replacement_blend, k_no_remapping>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            default:
#line 2088
                halt_tag_debug_untracked_jul_11_2011(2088, "unreachable");
                break;
            }
        }
        else
        {
            switch (screen_sq)
            {
            case k_no_blend:
                remap_and_blend_unpacked_data_to_target<k_no_blend, k_remap_nodes>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            case k_weighted_replacement_blend:
                remap_and_blend_unpacked_data_to_target<k_weighted_replacement_blend, k_remap_nodes>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            case k_overlay_blend:
                remap_and_blend_unpacked_data_to_target<k_overlay_blend, k_remap_nodes>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            case k_weighted_overlay_blend:
                remap_and_blend_unpacked_data_to_target<k_weighted_overlay_blend, k_remap_nodes>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            case k_retargeted_replacement_blend:
                remap_and_blend_unpacked_data_to_target<k_retargeted_replacement_blend, k_remap_nodes>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            case k_weighted_retargeted_replacement_blend:
                remap_and_blend_unpacked_data_to_target<k_weighted_retargeted_replacement_blend, k_remap_nodes>(
                    yaw_sq,
                    applied_remap_data,
                    &plane_max,
                    &animation_solver_workspace->temp_orientations_b,
                    &bound_cnt,
                    &animation_solver_workspace->intermediate_orientations,
                    total_destination_orientations,
                    orientation_list,
                    pose_lo,
                    step_num);
                break;
            default:
#line 2180
                halt_tag_debug_untracked_jul_11_2011(2180, "unreachable");
                break;
            }
        }
    }
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

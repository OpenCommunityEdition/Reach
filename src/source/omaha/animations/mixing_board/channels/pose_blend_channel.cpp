/* ---------- headers */

#include "omaha\animations\mixing_board\channels\pose_blend_channel.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\animations\animation.h"
#include "omaha\animations\animation_compute_orientations.h"
#include "omaha\animations\animation_data.h"
#include "omaha\animations\animation_definitions.h"
#include "omaha\animations\animation_graph.h"
#include "omaha\animations\animation_inline.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\animations\codecs\quantized_data_types.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\profiler\profiler.h"
#include "omaha\profiler\profiler_stopwatch.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\mixing_board\\channels\\pose_blend_channel.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float k_aim_vector_snap_tolerance = 0.95f;
float k_pose_interpolation_large_yaw_rate = 0.4f;
float k_weight_interpolation_stop_delta = 0.0f;
float k_weight_interpolation_start_delta = 0.0f;
bool debug_pose_overlay_force_interpolation_across_sphere = false;

float k_pose_interpolation_stop_delta = k_degrees_to_radians * 0.0f;
float k_pose_interpolation_start_delta = k_degrees_to_radians * 0.0f;
float k_through_sphere_interpolation_threshold = 60.0f * k_degrees_to_radians;
float k_pose_interpolation_large_yaw_delta = k_pi;

/* ---------- public code */

c_pose_blend_channel::c_pose_blend_channel(void)
{
    initialize();
}

c_pose_blend_channel::~c_pose_blend_channel(void)
{
    initialize();
}

void c_pose_blend_channel::initialize(void)
{
    c_channel_base::initialize();
    reset();
}

void c_pose_blend_channel::reset(void)
{
    assert_tag_debug_untracked_jul_11_2011(53, initialized());
    c_channel_base::reset();
    m_angles.yaw = 0.0f;
    m_angles.pitch = 0.0f;
    m_target_angles.yaw = 0.0f;
    m_target_angles.pitch = 0.0f;
    m_weight = 0.0f;
    m_target_weight = 0.0f;
    m_bounds.x0 = 0.0f;
    m_bounds.x1 = 0.0f;
    m_bounds.y0 = 0.0f;
    m_bounds.y1 = 0.0f;
    m_interpolation_rate = 0.0f;
    m_interpolation_type = _pose_overlay_interpolation_across_sphere;
    m_flags.clear();
    internal_compute_aim_target(&m_angles, m_weight, &m_aim_vector);
    internal_compute_aim_target(&m_target_angles, m_target_weight, &m_target_aim_vector);
    m_blend_screen_index = NONE;
    m_node_mask_index = NONE;
    m_ultimate_parent_node_index = NONE;
}

void c_pose_blend_channel::append_debug_string(char const * prefix, char const * suffix, char * debug_string, int string_size) const
{
    if (valid())
    {
        c_model_animation const * current_anim = get_animation();
        csnzappendf(debug_string, string_size, "%s= %s (y%4.02f, p%4.02f) %s", prefix, current_anim->get_name_string(), m_angles.yaw, m_angles.pitch, suffix);
    }
}

bool c_pose_blend_channel::get_object_space_parent_orientation_is_valid(short node_index)
{
    assert_tag_debug_untracked_jul_11_2011(96, valid());
    bool result = false;
    c_model_animation_graph const * graph = get_graph();
    if (graph != NULL)
    {
        if (node_index != NONE && m_blend_screen_index != NONE)
        {
            s_new_animation_blend_screen const * blend_screen = static_cast<s_new_animation_blend_screen const *>(
                tag_block_get_element_with_size(&graph->definitions.dda_blend_screens, m_blend_screen_index, sizeof(s_new_animation_blend_screen)));
            if (reinterpret_cast<c_animation_blend_screen_flags const *>(&blend_screen->flags)->test(_animation_blend_screen_flag_has_object_space_parent_nodes))
            {
                c_model_animation * animation = get_writable_animation();
                for (long i = 0; i < animation->get_object_space_nodes().count; i++)
                {
                    s_object_space_node_data const * node_data = static_cast<s_object_space_node_data const *>(
                        tag_block_get_element_with_size(&animation->get_object_space_nodes(), i, sizeof(s_object_space_node_data)));
                    if (static_cast<unsigned int>(static_cast<unsigned short>(node_data->node_index)) == static_cast<unsigned int>(static_cast<unsigned short>(node_index)))
                    {
                        result = true;
                    }
                }
            }
        }
    }
    return result;
}

void c_pose_blend_channel::get_object_space_parent_orientation(short node_index, real_orientation * out_base_object_space_parent_orientation)
{
    assert_tag_debug_untracked_jul_11_2011(128, out_base_object_space_parent_orientation);
    assert_tag_debug_untracked_jul_11_2011(129, valid());
    if (node_index != NONE)
    {
        c_model_animation * animation = get_writable_animation();
        for (long i = 0; i < animation->get_object_space_nodes().count; i++)
        {
            s_object_space_node_data const * node_data = static_cast<s_object_space_node_data const *>(
                tag_block_get_element_with_size(&animation->get_object_space_nodes(), i, sizeof(s_object_space_node_data)));
            if (static_cast<unsigned int>(static_cast<unsigned short>(node_data->node_index)) == static_cast<unsigned int>(static_cast<unsigned short>(node_index)))
            {
                node_data->orientation.decompress(out_base_object_space_parent_orientation);
            }
        }
    }
}

void c_pose_blend_channel::apply_node_orientations(
    long object_index,
    render_model_definition const * model,
    float weight,
    c_big_flags_typed_no_init<long, 256> const * node_mask,
    long node_orientations_count,
    real_orientation const * base_orientations,
    long output_node_orientations_count,
    real_orientation * out_node_orientations,
    void (*profile_callback)(long, c_model_animation_graph const *, c_animation_id, unsigned long const *, float),
    long profile_user_data)
{
    static long x_profile_definition_index = profiler_add_new_definition(
        "pose_blend_channel_apply_orientations",
        2,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        159);
    c_profile_instance record(x_profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        record.begin();
    }
    assert_tag_debug_untracked_jul_11_2011(160, valid());
    animation_aiming_screen_bounds const * const aim_bounds = get_aiming_screen_bounds();
    if (weight > k_real_epsilon)
    {
        c_big_flags_typed_no_init<long, 256> const * data = prepare_node_mask_flags(NULL, output_node_orientations_count);
        c_big_flags_typed_no_init<long, 256> combined_mask;
        combined_mask.clear();
        bool left = combine_node_flag_masks(data, node_mask, &combined_mask);
        bool tail = false;
        c_model_animation_graph const * end = get_graph();
        if (end != NULL)
        {
            if (m_blend_screen_index != NONE)
            {
                s_new_animation_blend_screen const * stream = static_cast<s_new_animation_blend_screen const *>(
                    tag_block_get_element_with_size(&end->definitions.dda_blend_screens, m_blend_screen_index, sizeof(s_new_animation_blend_screen)));
                tail = reinterpret_cast<c_animation_blend_screen_flags const *>(&stream->flags)->test(_animation_blend_screen_flag_use_object_space_override);
            }
            if (static_cast<unsigned short>(m_node_mask_index) < 0x8000u && m_node_mask_index < reinterpret_cast<s_tag_block const *>(end->definitions.pad_00 + 0x24)->count)
            {
                c_big_flags_typed_no_init<long, 256> area = combined_mask;
                s_animation_node_mask const * secondary = static_cast<s_animation_node_mask const *>(
                    tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(end->definitions.pad_00 + 0x24), m_node_mask_index, sizeof(s_animation_node_mask)));
                left |= combine_node_flag_masks(
                    &secondary->node_flags,
                    left ? &area : NULL,
                    &combined_mask);
            }
        }
        {
            c_stop_watch layer;
            long table = get_graph_index();
            c_animation_id extent = get_animation_id();
            s_animation_inheritance const * primary = NULL;
            if (object_index != NONE)
            {
                object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
                c_animation_manager const * stack = static_cast<c_animation_manager const *>(object_header_block_get(object_index, &object->object.animation));
                c_model_animation_graph const * object_graph = stack->get_graph();
                primary = object_graph->get_node_remap_data_for_graph(table);
            }
            compute_node_orientations_from_blend_screen_with_object_space_override(
                object_index,
                table,
                primary,
                extent,
                node_orientations_count,
                base_orientations,
                output_node_orientations_count,
                m_angles.yaw,
                m_angles.pitch,
                aim_bounds,
                weight,
                tail,
                left ? &combined_mask : NULL,
                out_node_orientations);
            if (profile_callback != NULL)
            {
                float config = layer.total_elapsed_time_in_seconds() * 1000.0f;
                profile_callback(profile_user_data, get_graph(), get_animation_id(), combined_mask.get_bits_direct(), config);
            }
        }
    }
}

bool c_pose_blend_channel::is_currently_interpolating(void) const
{
    bool result = false;
    switch (get_interpolation_type())
    {
    case _pose_overlay_interpolation_across_sphere:
        result = !realcmp(m_target_angles.yaw, m_angles.yaw) ||
            !realcmp(m_target_angles.pitch, m_angles.pitch) ||
            !realcmp(m_target_weight, m_weight);
        break;
    case _pose_overlay_interpolation_through_sphere:
        result = !realcmp(m_target_aim_vector.i, m_aim_vector.i) ||
            !realcmp(m_target_aim_vector.j, m_aim_vector.j) ||
            !realcmp(m_target_aim_vector.k, m_aim_vector.k);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(262, "unreachable");
        break;
    }
    return result;
}

void c_pose_blend_channel::set_euler_angles(euler_angles2d const & angles)
{
    assert_tag_debug_untracked_jul_11_2011(272, valid());
    if (m_flags.test(_pose_blend_channel_flag_angles_valid))
    {
        internal_set_target_yaw(angles.yaw);
        internal_set_target_pitch(angles.pitch);
    }
    else
    {
        m_flags.set(_pose_blend_channel_flag_angles_valid, true);
        m_target_angles.yaw = m_angles.yaw = PIN(angles.yaw, m_bounds.x0, m_bounds.x1);
        m_target_angles.pitch = m_angles.pitch = PIN(angles.pitch, m_bounds.y0, m_bounds.y1);
    }
    if (get_interpolation_type() == _pose_overlay_interpolation_through_sphere)
    {
        internal_compute_aim_target(&m_target_angles, m_target_weight, &m_target_aim_vector);
    }
}

void c_pose_blend_channel::set_weight(float weight)
{
    if (m_flags.test(_pose_blend_channel_flag_weight_valid))
    {
        internal_set_target_weight(weight);
    }
    else
    {
        m_flags.set(_pose_blend_channel_flag_weight_valid, true);
        m_weight = weight;
        m_target_weight = weight;
    }
}

void c_pose_blend_channel::set_euler_angles_and_weight(euler_angles2d const & angles, float weight)
{
    assert_tag_debug_untracked_jul_11_2011(316, valid());
    if (m_flags.test(_pose_blend_channel_flag_angles_valid))
    {
        internal_set_target_yaw(angles.yaw);
        internal_set_target_pitch(angles.pitch);
    }
    else
    {
        m_flags.set(_pose_blend_channel_flag_angles_valid, true);
        m_target_angles.yaw = m_angles.yaw = PIN(angles.yaw, m_bounds.x0, m_bounds.x1);
        m_target_angles.pitch = m_angles.pitch = PIN(angles.pitch, m_bounds.y0, m_bounds.y1);
    }
    set_weight(weight);
    if (get_interpolation_type() == _pose_overlay_interpolation_through_sphere)
    {
        internal_compute_aim_target(&m_target_angles, m_target_weight, &m_target_aim_vector);
    }
}

void c_pose_blend_channel::internal_set_target_yaw(float yaw)
{
    assert_tag_debug_untracked_jul_11_2011(344, valid());
    float low;
    float options;
    float section;

    options = PIN(yaw, m_bounds.x0, m_bounds.x1);
    section = fabs(m_angles.yaw - options);

    low = yaw - k_2pi;
    if (low >= m_bounds.x0 && low <= m_bounds.x1)
    {
        float list = (m_angles.yaw - low) * (m_angles.yaw - low);
        if (list < section)
        {
            options = low;
            section = list;
        }
    }

    low = yaw + k_2pi;
    if (low >= m_bounds.x0 && low <= m_bounds.x1)
    {
        float list = (m_angles.yaw - low) * (m_angles.yaw - low);
        if (list < section)
        {
            options = low;
            section = list;
        }
    }

    m_target_angles.yaw = options;
    if (fabs(m_target_angles.yaw - m_angles.yaw) > k_pose_interpolation_large_yaw_delta &&
        m_interpolation_type == _pose_overlay_interpolation_across_sphere)
    {
        m_flags.set(_pose_blend_channel_flag_large_yaw_delta, true);
    }

    if (!m_flags.test(_pose_blend_channel_flag_disable_interpolation) ||
        m_flags.test(_pose_blend_channel_flag_large_yaw_delta))
    {
        bool group = is_currently_interpolating();
        if (group)
        {
            if (section < k_pose_interpolation_stop_delta)
            {
                m_angles.yaw = options;
                m_flags.set(_pose_blend_channel_flag_large_yaw_delta, false);
            }
        }
        else if (section < k_pose_interpolation_start_delta)
        {
            m_angles.yaw = options;
            m_flags.set(_pose_blend_channel_flag_large_yaw_delta, false);
        }
    }
    else
    {
        m_angles.yaw = options;
        m_flags.set(_pose_blend_channel_flag_large_yaw_delta, false);
    }
}

void c_pose_blend_channel::internal_set_target_pitch(float pitch)
{
    assert_tag_debug_untracked_jul_11_2011(423, valid());
    float test_pitch;
    float previous;
    float best_delta;

    previous = PIN(pitch, m_bounds.y0, m_bounds.y1);
    best_delta = fabs(m_angles.pitch - previous);

    test_pitch = pitch - k_2pi;
    if (test_pitch >= m_bounds.y0 && test_pitch <= m_bounds.y1)
    {
        float test_delta = (m_angles.pitch - test_pitch) * (m_angles.pitch - test_pitch);
        if (test_delta < best_delta)
        {
            previous = test_pitch;
            best_delta = test_delta;
        }
    }

    test_pitch = pitch + k_2pi;
    if (test_pitch >= m_bounds.y0 && test_pitch <= m_bounds.y1)
    {
        float test_delta = (m_angles.pitch - test_pitch) * (m_angles.pitch - test_pitch);
        if (test_delta < best_delta)
        {
            previous = test_pitch;
            best_delta = test_delta;
        }
    }

    m_target_angles.pitch = previous;
    if (!m_flags.test(_pose_blend_channel_flag_disable_interpolation) ||
        m_flags.test(_pose_blend_channel_flag_large_yaw_delta))
    {
        bool node = is_currently_interpolating();
        if (node)
        {
            if (best_delta < k_pose_interpolation_stop_delta)
            {
                m_angles.pitch = previous;
            }
        }
        else if (best_delta < k_pose_interpolation_start_delta)
        {
            m_angles.pitch = previous;
        }
    }
    else
    {
        m_angles.pitch = previous;
    }
}

void c_pose_blend_channel::internal_set_target_weight(float weight)
{
    assert_tag_debug_untracked_jul_11_2011(496, valid());
    m_target_weight = weight;
    if (!m_flags.test(_pose_blend_channel_flag_disable_interpolation) ||
        m_flags.test(_pose_blend_channel_flag_large_yaw_delta))
    {
        float delta = fabs(m_target_weight - weight);
        bool currently_interpolating = is_currently_interpolating();
        if (currently_interpolating)
        {
            if (delta < k_weight_interpolation_stop_delta)
            {
                m_weight = m_target_weight;
            }
        }
        else if (delta < k_weight_interpolation_start_delta)
        {
            m_weight = m_target_weight;
        }
    }
    else
    {
        m_weight = weight;
    }
}

animation_aiming_screen_bounds const * c_pose_blend_channel::get_aiming_screen_bounds(void) const
{
    assert_tag_debug_untracked_jul_11_2011(538, initialized());
    animation_aiming_screen_bounds const * result = NULL;
    if (valid())
    {
        c_model_animation_graph const * graph = get_graph();
        result = graph->get_blend_screen_bounds(get_animation_id());
    }
    return result;
}

void c_pose_blend_channel::get_channel_settings(c_pose_blend_channel_settings * settings) const
{
    assert_tag_debug_untracked_jul_11_2011(553, valid());
    assert_tag_debug_untracked_jul_11_2011(554, settings);
    c_channel_base::get_base_channel_settings(settings);
    settings->interpolation_rate = m_interpolation_rate;
    settings->angles = m_angles;
    settings->angles_are_valid = true;
    settings->blend_screen_index = m_blend_screen_index;
    settings->node_mask_index = m_node_mask_index;
}

void c_pose_blend_channel::set_bounds_override(real_rectangle2d const * bounds)
{
    if (bounds->x0 < m_bounds.x0 || bounds->x1 > m_bounds.x1 ||
        bounds->y0 < m_bounds.y0 || bounds->y1 > m_bounds.y1)
    {
        generate_event(_event_error, "animation: Attempt to set bigger bounds on pose blend channel than sample space allows. Have you specified turret aiming limits that are beyond the aim screen poses of the turret?");
    }
    m_bounds = *bounds;
}

bool c_pose_blend_channel::setup_channel(c_pose_blend_channel_settings const * settings)
{
    assert_tag_debug_untracked_jul_11_2011(577, initialized());
    assert_tag_debug_untracked_jul_11_2011(578, settings);
    reset();
    if (setup_channel_base(settings))
    {
        c_model_animation_graph const * next = c_model_animation_graph::get(settings->graph_index);
        bool first = false;
        m_bounds.x0 = REAL_MAX;
        m_bounds.x1 = REAL_MIN;
        m_bounds.y0 = REAL_MAX;
        m_bounds.y1 = REAL_MIN;
        if (next->animation_contains_data(settings->primary_animation_id, _data_type_blend_screen))
        {
            c_animation_data mask;
            if (next->get_animation_data(settings->primary_animation_id, &mask))
            {
                s_blend_screen_data const * dist = reinterpret_cast<s_blend_screen_data const *>(
                    mask.get_data(_data_type_blend_screen));
                if (dist->type == _blend_screen_type_sample_sphere)
                {
                    first = true;
                    m_bounds.x0 = -k_pi - k_valid_real_epsilon;
                    m_bounds.x1 = k_pi + k_valid_real_epsilon;
                    m_bounds.y0 = -k_pi - k_valid_real_epsilon;
                    m_bounds.y1 = k_pi + k_valid_real_epsilon;
                    m_flags.set(_pose_blend_channel_flag_sample_sphere, true);
                    m_interpolation_type = _pose_overlay_interpolation_through_sphere;
                }
                else
                {
                    euler_angles2d const * samples = reinterpret_cast<euler_angles2d const *>(
                        reinterpret_cast<unsigned char const *>(dist) + dist->samples_offset);
                    if (dist->sample_count > 0)
                    {
                        first = true;
                        for (long i = 0; i < dist->sample_count; i++)
                        {
                            m_bounds.x0 = CEILING(m_bounds.x0, samples[i].yaw);
                            m_bounds.x1 = MAX(m_bounds.x1, samples[i].yaw);
                            m_bounds.y0 = CEILING(m_bounds.y0, samples[i].pitch);
                            m_bounds.y1 = MAX(m_bounds.y1, samples[i].pitch);
                        }
                    }
                }
            }
        }
        if (!first)
        {
            m_bounds.x0 = -k_half_pi;
            m_bounds.x1 = k_half_pi;
            m_bounds.y0 = -k_half_pi;
            m_bounds.y1 = k_half_pi;
        }
        m_blend_screen_index = settings->blend_screen_index;
        m_node_mask_index = settings->node_mask_index;
        assert_tag_debug_untracked_jul_11_2011(647, settings->interpolation_rate >= 0.f && settings->interpolation_rate <= 1.f);
        if (settings->interpolation_rate >= 0.0f && settings->interpolation_rate <= 1.0f)
        {
            m_interpolation_rate = settings->interpolation_rate;
        }
        else
        {
            m_interpolation_rate = 0.0f;
        }
        m_flags.set(_pose_blend_channel_flag_disable_interpolation, settings->disable_interpolation || realcmp(m_interpolation_rate, 0.0f));
        assert_tag_debug_untracked_jul_11_2011(659, m_blend_screen_index!=NONE);
        if (settings->angles_are_valid)
        {
            m_flags.set(_pose_blend_channel_flag_angles_valid, true);
            m_target_angles.yaw = m_angles.yaw = PIN(settings->angles.yaw, m_bounds.x0, m_bounds.x1);
            m_target_angles.pitch = m_angles.pitch = PIN(settings->angles.pitch, m_bounds.y0, m_bounds.y1);
        }
        if (settings->weight_is_valid)
        {
            m_flags.set(_pose_blend_channel_flag_weight_valid, true);
            m_target_weight = m_weight = PIN(settings->weight, 0.0f, 1.0f);
        }
        get_channel_slider()->snap_to_position(m_weight);
        internal_compute_aim_target(&m_angles, m_weight, &m_aim_vector);
        internal_compute_aim_target(&m_target_angles, m_target_weight, &m_target_aim_vector);
        internal_compute_ultimate_parent_node_index();
    }
    return valid();
}

bool c_pose_blend_channel::update(void)
{
    assert_tag_debug_untracked_jul_11_2011(688, initialized());
    bool channel_updated = false;
    switch (get_interpolation_type())
    {
    case _pose_overlay_interpolation_across_sphere:
        channel_updated = internal_interpolate_across_sphere();
        break;
    case _pose_overlay_interpolation_through_sphere:
        channel_updated = internal_interpolate_through_sphere();
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(705, "unreachable");
        break;
    }
    return channel_updated;
}

void c_pose_blend_channel::internal_compute_ultimate_parent_node_index(void)
{
    c_animation_data animation_data;
    c_model_animation_graph const * graph = get_graph();
    if (get_animation_data(&animation_data))
    {
        if (graph->animation_contains_data(get_animation_id(), _data_type_animated_node_flags))
        {
            long outer;
            long status;
            unsigned long const * animated_flags;
            c_big_flags_typed_no_init<long, 256> node_flags;
            animated_flags = animation_data.get_animated_rotation_flags();
            node_flags.set_bits_direct_destructive(255, animated_flags);
            node_flags.set_range(animation_data.get_node_count(), 255, false);
            outer = graph->find_node_by_usage(static_cast<e_animation_node_usage>(5));
            status = graph->find_node_by_usage(static_cast<e_animation_node_usage>(6));
            if (outer != NONE)
            {
                node_flags.set(outer, false);
            }
            if (status != NONE)
            {
                node_flags.set(status, false);
            }
            m_ultimate_parent_node_index = static_cast<short>(node_flags.get_lowest_bit_set());
        }
    }
}

bool c_pose_blend_channel::internal_interpolate_across_sphere(void)
{
    bool channel_updated = false;
    float rate = m_interpolation_rate;
    if (m_flags.test(_pose_blend_channel_flag_large_yaw_delta) &&
        (k_pose_interpolation_large_yaw_rate < rate || m_flags.test(_pose_blend_channel_flag_disable_interpolation)))
    {
        rate = k_pose_interpolation_large_yaw_rate;
    }

    float yaw_delta = m_target_angles.yaw - m_angles.yaw;
    if (!realcmp(yaw_delta, 0.0f) &&
        (!m_flags.test(_pose_blend_channel_flag_disable_interpolation) || m_flags.test(_pose_blend_channel_flag_large_yaw_delta)))
    {
        channel_updated = true;
        if (m_flags.test(_pose_blend_channel_flag_sample_sphere) && fabs(yaw_delta) > k_pi)
        {
            float target_yaw = m_target_angles.yaw + k_pi;
            float current_yaw = m_angles.yaw + k_pi;
            if (target_yaw > k_pi)
            {
                target_yaw -= 2.0f * k_pi;
            }
            if (current_yaw > k_pi)
            {
                current_yaw -= 2.0f * k_pi;
            }
            yaw_delta = target_yaw - current_yaw;
            assert_tag_debug_untracked_jul_11_2011(780, fabs(yaw_delta)<k_pi);
            current_yaw += yaw_delta * rate;
            m_angles.yaw = current_yaw - k_pi;
            if (fabs(m_angles.yaw) > k_pi)
            {
                m_angles.yaw += 2.0f * k_pi;
            }
        }
        else
        {
            m_angles.yaw += yaw_delta * rate;
        }
    }
    else
    {
        m_flags.set(_pose_blend_channel_flag_large_yaw_delta, false);
        m_angles.yaw = m_target_angles.yaw;
    }

    float pitch_delta = m_target_angles.pitch - m_angles.pitch;
    if (!realcmp(pitch_delta, 0.0f) &&
        (!m_flags.test(_pose_blend_channel_flag_disable_interpolation) || m_flags.test(_pose_blend_channel_flag_large_yaw_delta)))
    {
        channel_updated = true;
        if (m_flags.test(_pose_blend_channel_flag_sample_sphere) && fabs(pitch_delta) > k_pi)
        {
            float target_pitch = m_target_angles.pitch + k_pi;
            float current_pitch = m_angles.pitch + k_pi;
            if (target_pitch > k_pi)
            {
                target_pitch -= 2.0f * k_pi;
            }
            if (current_pitch > k_pi)
            {
                current_pitch -= 2.0f * k_pi;
            }
            pitch_delta = target_pitch - current_pitch;
            assert_tag_debug_untracked_jul_11_2011(830, fabs(pitch_delta)<k_pi);
            current_pitch += pitch_delta * rate;
            // Preserves retail bug: assigns yaw instead of pitch during wrapped pitch interpolation
            m_angles.yaw = current_pitch - k_pi;
            if (fabs(m_angles.pitch) > k_pi)
            {
                m_angles.pitch += 2.0f * k_pi;
            }
        }
        else
        {
            m_angles.pitch += pitch_delta * rate;
        }
    }
    else
    {
        m_angles.pitch = m_target_angles.pitch;
    }

    float weight_delta = m_target_weight - m_weight;
    if (!realcmp(weight_delta, 0.0f) &&
        (!m_flags.test(_pose_blend_channel_flag_disable_interpolation) || m_flags.test(_pose_blend_channel_flag_large_yaw_delta)))
    {
        channel_updated = true;
        m_weight += weight_delta * rate;
    }
    else
    {
        m_weight = m_target_weight;
    }

    return channel_updated;
}

bool c_pose_blend_channel::internal_interpolate_through_sphere(void)
{
    bool channel_updated = false;
    vector3d delta;
    subtract_vectors3d(&m_target_aim_vector, &m_aim_vector, &delta);
    if ((!realcmp(delta.i, global_zero_vector3d->i) ||
         !realcmp(delta.j, global_zero_vector3d->j) ||
         !realcmp(delta.k, global_zero_vector3d->k)) &&
        !m_flags.test(_pose_blend_channel_flag_disable_interpolation))
    {
        channel_updated = true;
        point_from_line3d(reinterpret_cast<real_point3d const *>(&m_aim_vector), &delta, m_interpolation_rate, reinterpret_cast<real_point3d *>(&m_aim_vector));
        m_weight = magnitude3d(&m_aim_vector);
        m_weight = PIN(m_weight, 0.0f, 1.0f);
        if (!realcmp(m_weight, 0.0f))
        {
            euler_angles2d_from_vector3d(&m_angles, &m_aim_vector);
        }
        else
        {
            m_aim_vector = *global_zero_vector3d;
            m_angles = *global_zero_angles2d;
            m_weight = 0.0f;
        }
    }
    return channel_updated;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

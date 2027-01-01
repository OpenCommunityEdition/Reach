/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\mixing_board\\channels\\aiming_channel.cpp"

#include "omaha\animations\mixing_board\channels\aiming_channel.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\animations\animation_compute_orientations.h"
#include "omaha\animations\animation_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\profiler\profiler.h"
#include "omaha\profiler\profiler_stopwatch.h"

/* ---------- constants */

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

#ifndef CLAMP
#define CLAMP(v, lo, hi) MIN(MAX(v, lo), hi)
#endif

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float k_aiming_interpolation_stop_delta = k_degrees_to_radians * 5.0f;
float k_aiming_interpolation_start_delta = k_degrees_to_radians * 75.0f;
float k_aiming_interpolation_rate = 0.333f;

/* ---------- private variables */

/* ---------- public code */

c_aiming_channel::c_aiming_channel(void)
{
    initialize();
}

c_aiming_channel::~c_aiming_channel(void)
{
    initialize();
}

void c_aiming_channel::initialize(void)
{
    c_channel_base::initialize();
    reset();
}

void c_aiming_channel::reset(void)
{
    assert_tag_debug_untracked_jul_11_2011(42, initialized());
    c_channel_base::reset();
    m_angles.yaw = 0.0f;
    m_angles.pitch = 0.0f;
    m_target_angles.yaw = 0.0f;
    m_target_angles.pitch = 0.0f;
    m_bounds.x0 = 0.0f;
    m_bounds.x1 = 0.0f;
    m_bounds.y0 = 0.0f;
    m_bounds.y1 = 0.0f;
}

void c_aiming_channel::append_debug_string(char const * prefix, char const * suffix, char * debug_string, int string_size) const
{
    if (valid())
    {
        c_model_animation const * current_anim = get_animation();
        csnzappendf(debug_string, static_cast<size_t>(string_size), "%s= %s (y%4.02f, p%4.02f) %s", prefix, current_anim->get_name_string(), m_angles.yaw, m_angles.pitch, suffix);
    }
}

void c_aiming_channel::apply_node_orientations(
    render_model_definition const * model,
    float weight,
    c_big_flags_typed_no_init<long, 256> const * node_mask,
    long node_orientations_count,
    real_orientation * out_node_orientations,
    void (*profile_callback)(long, c_model_animation_graph const *, c_animation_id, unsigned long const *, float),
    long profile_user_data)
{
    (void)model;

    static long profile_index = profiler_add_new_definition("aim_channel_apply_orientations", 2, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 79);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    assert_tag_debug_untracked_jul_11_2011(80, valid());
    assert_tag_debug_untracked_jul_11_2011(81, node_orientations_count<=get_node_count());

    animation_aiming_screen_bounds const * const screen_bounds = get_aiming_screen_bounds();
    if (screen_bounds != 0)
    {
        assert_tag_debug_untracked_jul_11_2011(91, node_orientations_count<=get_node_count());
        c_big_flags_typed_no_init<long, 256> const * local_masks = prepare_node_mask_flags(0, node_orientations_count);
        c_big_flags_typed_no_init<long, 256> combined_mask;
        bool use_combined_mask = combine_node_flag_masks(local_masks, node_mask, &combined_mask);
        {
            c_stop_watch animation_timer;
            c_animation_id animation_id = get_animation_id();
            compute_node_orientations_from_blend_screen(
                get_graph_index(),
                animation_id,
                node_orientations_count,
                m_angles.yaw,
                m_angles.pitch,
                screen_bounds,
                weight,
                use_combined_mask ? &combined_mask : 0,
                out_node_orientations);
            if (profile_callback != 0)
            {
                float time_msec = animation_timer.total_elapsed_time_in_seconds() * 1000.0f;
                profile_callback(profile_user_data, get_graph(), get_animation_id(), combined_mask.get_bits_direct(), time_msec);
            }
        }
    }
}

void c_aiming_channel::set_euler_angles(euler_angles2d const & src)
{
    assert_tag_debug_untracked_jul_11_2011(134, valid());
    set_yaw(src.yaw);
    set_pitch(src.pitch);
}

void c_aiming_channel::set_yaw(float yaw)
{
    assert_tag_debug_untracked_jul_11_2011(141, valid());
    float best_yaw = CLAMP(yaw, m_bounds.x0, m_bounds.x1);
    if (realcmp(m_bounds.x1 - m_bounds.x0, k_2pi))
    {
        m_target_angles.yaw = best_yaw;
        m_angles.yaw = best_yaw;
    }
    else
    {
        float best_delta = fabs(m_angles.yaw - best_yaw);
        float test_yaw = yaw - k_2pi;
        if (test_yaw >= m_bounds.x0 && test_yaw <= m_bounds.x1)
        {
            float test_delta = (m_angles.yaw - test_yaw) * (m_angles.yaw - test_yaw);
            if (test_delta < best_delta)
            {
                best_yaw = test_yaw;
                best_delta = test_delta;
            }
        }
        test_yaw = yaw + k_2pi;
        if (test_yaw >= m_bounds.x0 && test_yaw <= m_bounds.x1)
        {
            float test_delta = (m_angles.yaw - test_yaw) * (m_angles.yaw - test_yaw);
            if (test_delta < best_delta)
            {
                best_yaw = test_yaw;
                best_delta = test_delta;
            }
        }
        bool currently_interpolating = !realcmp(m_target_angles.yaw, m_angles.yaw);
        m_target_angles.yaw = best_yaw;
        if (currently_interpolating)
        {
            if (best_delta < k_aiming_interpolation_stop_delta)
            {
                m_angles.yaw = best_yaw;
            }
        }
        else if (best_delta < k_aiming_interpolation_start_delta)
        {
            m_angles.yaw = best_yaw;
        }
    }
}

void c_aiming_channel::set_pitch(float pitch)
{
    assert_tag_debug_untracked_jul_11_2011(209, valid());
    float best_pitch = CLAMP(pitch, m_bounds.y0, m_bounds.y1);
    if (realcmp(m_bounds.y1 - m_bounds.y0, k_2pi))
    {
        m_target_angles.pitch = best_pitch;
        m_angles.pitch = best_pitch;
    }
    else
    {
        float best_delta = fabs(m_angles.pitch - best_pitch);
        float test_pitch = pitch - k_2pi;
        if (test_pitch >= m_bounds.y0 && test_pitch <= m_bounds.y1)
        {
            float test_delta = (m_angles.pitch - test_pitch) * (m_angles.pitch - test_pitch);
            if (test_delta < best_delta)
            {
                best_pitch = test_pitch;
                best_delta = test_delta;
            }
        }
        test_pitch = pitch + k_2pi;
        if (test_pitch >= m_bounds.y0 && test_pitch <= m_bounds.y1)
        {
            float test_delta = (m_angles.pitch - test_pitch) * (m_angles.pitch - test_pitch);
            if (test_delta < best_delta)
            {
                best_pitch = test_pitch;
                best_delta = test_delta;
            }
        }
        bool currently_interpolating = !realcmp(m_target_angles.pitch, m_angles.pitch);
        m_target_angles.pitch = best_pitch;
        if (currently_interpolating)
        {
            if (best_delta < k_aiming_interpolation_stop_delta)
            {
                m_angles.pitch = best_pitch;
            }
        }
        else if (best_delta < k_aiming_interpolation_start_delta)
        {
            m_angles.pitch = best_pitch;
        }
    }
}

animation_aiming_screen_bounds const * c_aiming_channel::get_aiming_screen_bounds(void) const
{
    assert_tag_debug_untracked_jul_11_2011(278, initialized());
    animation_aiming_screen_bounds const * result = 0;
    if (valid())
    {
        c_model_animation_graph const * graph = get_graph();
        result = graph->get_blend_screen_bounds(get_animation_id());
    }
    return result;
}

void c_aiming_channel::get_channel_settings(c_aiming_channel_settings * settings) const
{
    assert_tag_debug_untracked_jul_11_2011(293, valid());
    assert_tag_debug_untracked_jul_11_2011(294, settings);
    c_channel_base::get_base_channel_settings(settings);
    settings->angles = m_angles;
    settings->angles_are_valid = true;
}

bool c_aiming_channel::setup_channel(c_aiming_channel_settings const * settings)
{
    assert_tag_debug_untracked_jul_11_2011(303, initialized());
    assert_tag_debug_untracked_jul_11_2011(304, settings);
    reset();
    if (setup_channel_base(settings))
    {
        animation_aiming_screen_bounds const * const aim_bounds = get_aiming_screen_bounds();
        if (aim_bounds != 0)
        {
            m_bounds.x0 = -aim_bounds->right_yaw_per_frame * static_cast<float>(aim_bounds->right_frame_count);
            m_bounds.x1 = aim_bounds->left_yaw_per_frame * static_cast<float>(aim_bounds->left_frame_count);
            m_bounds.y0 = -aim_bounds->down_pitch_per_frame * static_cast<float>(aim_bounds->down_pitch_frame_count);
            m_bounds.y1 = aim_bounds->up_pitch_per_frame * static_cast<float>(aim_bounds->up_pitch_frame_count);
        }
        if (settings->angles_are_valid)
        {
            m_target_angles.yaw = m_angles.yaw = CLAMP(settings->angles.yaw, m_bounds.x0, m_bounds.x1);
            m_target_angles.pitch = m_angles.pitch = CLAMP(settings->angles.pitch, m_bounds.y0, m_bounds.y1);
        }
    }
    return valid();
}

bool c_aiming_channel::update(void)
{
    assert_tag_debug_untracked_jul_11_2011(331, initialized());
    bool channel_updated = false;
    float yaw_delta = m_target_angles.yaw - m_angles.yaw;
    if (!realcmp(yaw_delta, 0.0f))
    {
        channel_updated = true;
        m_angles.yaw = m_angles.yaw + yaw_delta * k_aiming_interpolation_rate;
    }
    else
    {
        m_angles.yaw = m_target_angles.yaw;
    }
    float pitch_delta = m_target_angles.pitch - m_angles.pitch;
    if (!realcmp(pitch_delta, 0.0f))
    {
        channel_updated = true;
        m_angles.pitch = m_angles.pitch + pitch_delta * k_aiming_interpolation_rate;
    }
    else
    {
        m_angles.pitch = m_target_angles.pitch;
    }
    return channel_updated;
}

/* ---------- private code */

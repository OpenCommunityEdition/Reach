#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\mixing_board\\channels\\auxilary_channel.cpp"

/* ---------- headers */

#include "omaha\animations\mixing_board\channels\auxilary_channel.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\animations\animation_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\profiler\profiler.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_auxilary_channel::c_auxilary_channel(void)
{
    initialize();
}

c_auxilary_channel::~c_auxilary_channel(void)
{
    initialize();
}

void c_auxilary_channel::initialize(void)
{
    c_channel_base::initialize();
    m_frame_time = 0.0f;
}

void c_auxilary_channel::reset(void)
{
    c_channel_base::reset();
    m_frame_time = 0.0f;
}

void c_auxilary_channel::set_frame_time_to_last_frame(void)
{
    assert_tag_debug_untracked_jul_11_2011(41, valid());

    c_model_animation const * animation = get_animation();
    assert_tag_debug_untracked_jul_11_2011(44, animation);

    m_frame_time = animation->get_frame_position_from_playback_ratio(1.0f);
}

void c_auxilary_channel::set_frame_position(float frame_time)
{
    assert_tag_debug_untracked_jul_11_2011(51, valid());

    c_model_animation const * animation = get_animation();
    assert_tag_debug_untracked_jul_11_2011(54, animation);

    m_frame_time = int_pin(frame_time, 0.0f, animation->get_frame_count() - k_real_epsilon);
}

void c_auxilary_channel::set_frame_position_from_authored_time(float animation_time)
{
    assert_tag_debug_untracked_jul_11_2011(62, valid());

    set_frame_position(animation_time * k_animation_frames_per_second);
}

void c_auxilary_channel::set_frame_position_from_playback_ratio(float playback_ratio)
{
    assert_tag_debug_untracked_jul_11_2011(70, valid());

    c_model_animation const * animation = get_animation();
    assert_tag_debug_untracked_jul_11_2011(73, animation);

    float frame_time = animation->get_frame_position_from_playback_ratio(playback_ratio);
    set_frame_position(frame_time);
}

float c_auxilary_channel::get_playback_ratio(void) const
{
    float playback_ratio = 0.0f;

    if (valid())
    {
        c_model_animation const * animation = get_animation();
        assert_tag_debug_untracked_jul_11_2011(89, animation);

        float number_of_frames = animation->get_frame_count();
        if (number_of_frames > 0.0f)
        {
            playback_ratio = m_frame_time / number_of_frames;
            playback_ratio = PIN(playback_ratio, 0.0f, 1.0f);
        }
    }

    return playback_ratio;
}

float c_auxilary_channel::get_authored_time(void) const
{
    return convert_animation_frame_value_to_time_signature(m_frame_time, get_authored_rate());
}

void c_auxilary_channel::append_debug_string(char const * prefix, char const * suffix, char * debug_string, int string_size) const
{
    if (valid())
    {
        c_model_animation const * animation = get_animation();
        csnzappendf(debug_string, string_size, "%s= %s (%.02f) %s", prefix, animation->get_name_string(), get_frame_time(), suffix);
    }
}

float c_auxilary_channel::get_frame_time(void) const
{
    return m_frame_time;
}

void c_auxilary_channel::apply_node_orientations(render_model_definition const * model, float weight, c_big_flags_typed_no_init<long, 256> const * node_mask, long node_orientations_count, real_orientation * out_node_orientations, void (*profile_callback)(long, c_model_animation_graph const *, c_animation_id, unsigned long const *, float), long profile_user_data)
{
    static long profile_index = profiler_add_new_definition("aux_channel_apply_orientations", 2, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 133);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (valid())
    {
        if (!get_playback_flags().test(_animation_playback_acceleration_screen_bit) || !(fabs(get_playback_ratio() - 0.5f) < k_real_epsilon))
        {
            internal_apply_weighted_node_orientations(get_animation_id(), m_frame_time, model, weight, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data, false);
        }
    }
}

void c_auxilary_channel::get_channel_settings(c_auxilary_channel_settings * settings) const
{
    assert_tag_debug_untracked_jul_11_2011(158, settings);

    get_base_channel_settings(settings);
    settings->frame_position = m_frame_time;
}

/* ---------- private code */

bool c_auxilary_channel::setup_channel(c_auxilary_channel_settings const * settings)
{
    assert_tag_debug_untracked_jul_11_2011(166, initialized());
    assert_tag_debug_untracked_jul_11_2011(167, settings);

    reset();

    if (setup_channel_base(settings))
    {
        m_frame_time = settings->frame_position;
    }

    return valid();
}

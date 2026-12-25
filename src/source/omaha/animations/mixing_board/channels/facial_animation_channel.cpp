#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\mixing_board\\channels\\facial_animation_channel.cpp"

/* ---------- headers */

#include "omaha\animations\mixing_board\channels\facial_animation_channel.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\animations\animation_data.h"
#include "omaha\animations\animation_graph.h"
#include "omaha\animations\curve_codec\facial_curve_packer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_time.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\profiler\profiler.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_definitions.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float g_facial_animation_cinematic_decrease_rate = 0.8f;
float g_facial_animation_active_increase_rate = 0.3f;
float g_facial_animation_active_decrease_rate = 0.15f;
float g_facial_animation_noise_head_scale = 0.2f;
float g_facial_animation_noise_eyes_scale = 0.5f;
float g_facial_animation_noise_brow_scale = 0.8f;
float g_facial_animation_noise_mouth_scale = 1.0f;
float g_facial_animation_base_speed = 0.17f;
float g_facial_animation_mod_speed = 0.21f;
float g_facial_animation_offset_speed = 0.31f;
float g_facial_animation_base_scale = 1.0f;
float g_facial_animation_mod_scale = 0.75f;
float g_facial_animation_offset_scale = 0.25f;

float g_sine_wave[64] =
{
    0.0f, 0.0995f, 0.1981f, 0.2947f, 0.3883f, 0.4781f, 0.5632f, 0.6426f,
    0.7157f, 0.7817f, 0.8399f, 0.8897f, 0.9307f, 0.9625f, 0.9847f, 0.9972f,
    0.9997f, 0.9923f, 0.975f, 0.9481f, 0.9118f, 0.8663f, 0.8123f, 0.7502f,
    0.6807f, 0.6044f, 0.5221f, 0.4346f, 0.3428f, 0.2476f, 0.1499f, 0.0508f,
    -0.0489f, -0.1481f, -0.2458f, -0.341f, -0.4329f, -0.5205f, -0.6029f, -0.6793f,
    -0.749f, -0.8112f, -0.8654f, -0.911f, -0.9475f, -0.9746f, -0.9921f, -0.9997f,
    -0.9973f, -0.9851f, -0.963f, -0.9314f, -0.8906f, -0.8409f, -0.7828f, -0.717f,
    -0.6441f, -0.5647f, -0.4798f, -0.3901f, -0.2965f, -0.1999f, -0.1014f, -0.0019f,
};

float g_blink_weights[10] =
{
    0.0f, 0.02f, 0.1f, 0.4f, 1.0f, 0.99f, 0.97f, 0.8f, 0.5f, 0.0f
};

bool g_enable_facial_animation = true;
bool g_enable_facial_animation_emotion = true;
bool g_enable_facial_animation_lipsync = true;
bool g_enable_facial_animation_gestures = true;

char const * g_facial_animation_track_names[k_facial_animation_track_count] =
{
    "Silence",
    "Eat",
    "Earth",
    "If",
    "Ox",
    "Oat",
    "Wet",
    "Size",
    "Church",
    "Fave",
    "Though",
    "Told",
    "Bump",
    "New",
    "Roar",
    "Cage",
    "Eyebrow_Raise",
    "Blink",
    "Orientation_Head_Pitch",
    "Orientation_Head_Roll",
    "Orientation_Head_Yaw",
    "Emphasis_Head_Pitch",
    "Emphasis_Head_Roll",
    "Emphasis_Head_Yaw",
    "Gaze_Eye_Pitch",
    "Gaze_Eye_Yaw",
    "happy",
    "sad",
    "angry",
    "disgusted",
    "scared",
    "surprised",
    "pain",
    "shout",
};

bool g_enable_facial_animation_noise = false;

static float const k_min_cinematic_scale = 0.1f;
static float const k_min_eyebrow_negative_scale = -0.2f;

static c_short_fixed k_blink_duration = 85;
static c_short_fixed k_blink_inv_count = 25;

static long const g_facial_animation_emotion_names[k_facial_animation_emotion_count] =
{
    0x3E9, // neutral
    0x3EA, // happy
    0x3EB, // sad
    0x3EC, // angry
    0x3ED, // disgusted
    0x3EE, // scared
    0x3EF, // surprised
    0x3F0, // pain
    0x3F1, // shout
};

static s_facial_animation_lipsync_mapping const g_facial_animation_lipsync_frame_mapping[k_lipsync_frame_count] =
{
    { k_facial_animation_track_silence, 1.0f },
    { k_facial_animation_track_eat, 1.0f },
    { k_facial_animation_track_earth, 1.0f },
    { k_facial_animation_track_if, 1.0f },
    { k_facial_animation_track_ox, 1.0f },
    { k_facial_animation_track_oat, 1.0f },
    { k_facial_animation_track_wet, 1.0f },
    { k_facial_animation_track_size, 1.0f },
    { k_facial_animation_track_church, 1.0f },
    { k_facial_animation_track_fave, 1.0f },
    { k_facial_animation_track_though, 1.0f },
    { k_facial_animation_track_told, 1.0f },
    { k_facial_animation_track_bump, 1.0f },
    { k_facial_animation_track_new, 1.0f },
    { k_facial_animation_track_roar, 1.0f },
    { k_facial_animation_track_cage, 1.0f },
    { NONE, 0.0f },
    { k_facial_animation_track_eyebrow_raise, 1.0f },
    { k_facial_animation_track_eyebrow_raise, -1.0f },
    { k_facial_animation_track_blink, 1.0f },
};

static long const g_facial_animation_lipsync_frame_offsets[k_facial_animation_emotion_count] =
{
    4,
    24,
    44,
    64,
    84,
    104,
    124,
    144,
    164,
};

/* ---------- public code */

char const * get_facial_animation_track_name(long index)
{
    char const * result = NULL;
    if (VALID_INDEX(index, k_facial_animation_track_count))
    {
        result = g_facial_animation_track_names[index];
    }
    return result;
}

char const * get_facial_animation_emotion_name(long index)
{
    char const * result = "unknown";
    if (VALID_INDEX(index, k_facial_animation_emotion_count))
    {
        result = string_id_get_string_const(g_facial_animation_emotion_names[index]);
    }
    return result;
}

long facial_animation_get_lipsync_frame_offset(long emotion_index)
{
    assert_tag_debug_untracked_jul_11_2011(235, emotion_index>=0 && emotion_index<k_facial_animation_emotion_count);
    return g_facial_animation_lipsync_frame_offsets[emotion_index];
}

c_facial_animation_channel::c_facial_animation_channel(void)
{
    initialize();
}

c_facial_animation_channel::~c_facial_animation_channel(void)
{
    initialize();
}

void c_facial_animation_channel::initialize(void)
{
    c_channel_base::initialize();
    reset();
}

void c_facial_animation_channel::reset(void)
{
    assert_tag_debug_untracked_jul_11_2011(270, initialized());
    c_channel_base::reset();
    memset(m_emotions, 0, sizeof(m_emotions));
    m_sound_definition_index = NONE;
    m_permutation_info_index = NONE;
    m_time_position = 0.0f;
    m_blink_countdown = 0;
    m_blink_countdown_limit = 0;
    m_blink_weight = 0;
    m_state_flags.clear();
    m_settings_flags.clear();
    m_base_animation.clear();
    m_cinematic_base_animation.clear();
    m_speaking_scale = 0.0f;
    m_cinematic_scale = 1.0f;
}

void c_facial_animation_channel::update_track_weights_from_audio(s_track_weights & track_weights)
{
    assert_tag_debug_untracked_jul_11_2011(294, initialized());
    bool success = false;
    if (!m_state_flags.test(k_facial_animation_state_ignore_english_cinematic_bit) || !english_cinematic_in_progress())
    {
        if (m_sound_definition_index != NONE && m_permutation_info_index != NONE)
        {
            XMemSet(&track_weights, 0, sizeof(track_weights));
            sound_definition * sound = static_cast<sound_definition *>(tag_get('snd!', m_sound_definition_index));
            s_facial_animation const * facial_animation = sound_definition_get_facial_animation(sound);
            s_facial_animation_permutation const * facial_animation_permutation = sound_definition_try_and_get_facial_animation_permutation(facial_animation, m_permutation_info_index);
            if (facial_animation_permutation != NULL)
            {
                float track_weight = 0.0f;
                float time = m_time_position;
                long curve_count = facial_animation_permutation->curves.count;
                for (long curve_index = 0; curve_index < curve_count; curve_index++)
                {
                    s_facial_animation_curve const * curve = sound_definition_get_facial_animation_curve(facial_animation_permutation, curve_index);
                    unsigned char const * curve_data = sound_definition_get_facial_animation_curve_data(facial_animation, curve);
                    if (curve_data != NULL)
                    {
                        bool valid_sample = s_facial_animation_stream_header::interpolate(curve_data, time, &track_weight);
                        if (valid_sample)
                        {
                            track_weights.track[curve->track] = track_weight;
                        }
                    }
                    else
                    {
                        generate_event(_event_warning, "animation:facial_animation: data is not available to play a facial animation for sound '%s'", tag_get_name(m_sound_definition_index));
                    }
                }
            }
            else
            {
                generate_event(_event_error, "animation:facial_animation: permutation %d's facial animtation does not exist for sound '%s'", m_permutation_info_index, tag_get_name(m_sound_definition_index));
            }
            success = true;
        }
        if (!success)
        {
            memset(&track_weights, 0, sizeof(track_weights));
        }
    }
}

bool english_cinematic_in_progress(void)
{
    return cinematic_in_progress() && get_map_language() == _language_english;
}

void c_facial_animation_channel::update_facial_animation_lipsync(long sound_definition_index, long permutation_info_index, float time_position)
{
    assert_tag_debug_untracked_jul_11_2011(355, initialized());
    if (g_enable_facial_animation && g_enable_facial_animation_lipsync)
    {
        m_sound_definition_index = sound_definition_index;
        m_permutation_info_index = permutation_info_index;
        m_time_position = time_position;
        m_state_flags.set(k_facial_animation_state_switching_on_bit, true);
    }
}

void c_facial_animation_channel::end_facial_animation_lipsync(long sound_definition_index)
{
    assert_tag_debug_untracked_jul_11_2011(371, initialized());
    if (m_sound_definition_index == sound_definition_index)
    {
        m_state_flags.set(k_facial_animation_state_switching_on_bit, false);
        if (!m_state_flags.test(k_facial_animation_state_cinematic_bit))
        {
            m_sound_definition_index = NONE;
            m_permutation_info_index = NONE;
            m_time_position = 0.0f;
        }
    }
}

bool c_facial_animation_channel::update(void)
{
    assert_tag_debug_untracked_jul_11_2011(388, initialized());
    if (g_enable_facial_animation)
    {
        c_short_fixed elapsed_seconds;
        elapsed_seconds.import_real(game_tick_length());
        bool active = false;
        m_blink_countdown -= elapsed_seconds;
        if (m_blink_countdown < 0)
        {
            m_blink_countdown = _random_range(get_random_seed_address(), "blink", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 399, static_cast<short>(k_blink_duration.raw_bits * 8), static_cast<short>(k_blink_duration.raw_bits * 16));
            m_blink_weight = 0;
        }
        else if (m_blink_countdown < k_blink_duration)
        {
            active = true;
            float blink_position = m_blink_countdown.export_real();
            float blink_duration = k_blink_duration.export_real();
            blink_position = blink_position / blink_duration * static_cast<float>(NUMBEROF(g_blink_weights));
            long blink_index = MIN(static_cast<unsigned long>(MAX(static_cast<long>(blink_position), 0)), NUMBEROF(g_blink_weights) - 1);
            float blink_weight = g_blink_weights[blink_index];
            m_blink_weight = real_to_short_fixed(blink_weight);
        }

        bool emotion_tracks_nonzero = false;
        float elapsed_time = game_tick_length();
        short elapsed_fixed_time = real_to_short_fixed(elapsed_time);
        for (long emotion_index = 0; emotion_index < k_facial_animation_emotion_count; emotion_index++)
        {
            c_facial_animation_emotion * emotion = &m_emotions[emotion_index];
            short short_fixed_transition_time = emotion->get_short_fixed_transition();
            if (short_fixed_transition_time > elapsed_fixed_time)
            {
                float transition_time_remaining = emotion->get_transition();
                float scale = PIN(elapsed_time / transition_time_remaining, 0.0f, 1.0f);
                float current_weight = emotion->get_weight();
                float weight_delta = emotion->get_target() - current_weight;
                current_weight = current_weight + weight_delta * scale;
                emotion->set_weight(current_weight);
                emotion->set_short_fixed_transition(static_cast<short>((short_fixed_transition_time - elapsed_fixed_time) < 0 ? 0 : (short_fixed_transition_time - elapsed_fixed_time)));
            }
            else if (short_fixed_transition_time != 0)
            {
                emotion->snap_to_target();
            }
            else if (elapsed_fixed_time > 0 && !m_state_flags.test(k_facial_animation_state_cinematic_bit))
            {
                emotion->set_target(0.0f);
                emotion->set_transition(10.0f);
            }
            if (emotion->weight_non_zero())
            {
                emotion_tracks_nonzero = g_enable_facial_animation_emotion;
            }
        }
        m_state_flags.set(k_facial_animation_state_emotion_weights_nonzero_bit, emotion_tracks_nonzero);

        if (m_state_flags.test(k_facial_animation_state_switching_on_bit))
        {
            m_speaking_scale = PIN(m_speaking_scale, 0.0f, 1.0f);
            float scale_delta = 1.0f - m_speaking_scale;
            m_speaking_scale = PIN(m_speaking_scale + scale_delta * g_facial_animation_active_increase_rate, 0.0f, 1.0f);
        }
        else if (!m_state_flags.test(k_facial_animation_state_cinematic_bit))
        {
            m_speaking_scale = PIN(m_speaking_scale, 0.0f, 1.0f);
            float scale_delta = -m_speaking_scale;
            m_speaking_scale = PIN(m_speaking_scale + scale_delta * g_facial_animation_active_decrease_rate, 0.0f, 1.0f);
        }

        if (m_state_flags.test(k_facial_animation_state_cinematic_bit))
        {
            m_cinematic_scale = PIN(m_cinematic_scale, k_min_cinematic_scale, 1.0f);
            float scale_delta = 1.0f - m_cinematic_scale;
            m_cinematic_scale = PIN(m_cinematic_scale + scale_delta * g_facial_animation_active_increase_rate, k_min_cinematic_scale, 1.0f);
        }
        else
        {
            float scale = MAX(m_cinematic_scale, k_real_epsilon);
            m_cinematic_scale = PIN(scale + scale * g_facial_animation_cinematic_decrease_rate, k_min_cinematic_scale, 1.0f);
        }
    }
    return false;
}

void c_facial_animation_channel::append_debug_string(char const * prefix, char const * suffix, char * debug_string, int string_size) const
{
    assert_tag_debug_untracked_jul_11_2011(516, initialized());
    if (valid())
    {
        if (m_sound_definition_index != NONE)
        {
            csnzappendf(debug_string, string_size, "LIPSYNC: ON");
        }
        else
        {
            csnzappendf(debug_string, string_size, "LIPSYNC: OFF");
        }
        csnzappendf(debug_string, string_size, "%s", suffix);
    }
}

void c_facial_animation_channel::apply_gesture_orientations(render_model_definition const * model, float weight, long pos_frame, long neg_frame, c_big_flags_typed_no_init<long, 256> const * node_mask, long node_orientations_count, real_orientation * out_node_orientations, void (* profile_callback)(long, c_model_animation_graph const *, c_animation_id, unsigned long const *, float), long profile_user_data)
{
    assert_tag_debug_untracked_jul_11_2011(544, initialized());
    if (valid() && g_enable_facial_animation)
    {
        if (weight > k_real_epsilon)
        {
            internal_apply_weighted_node_orientations(get_animation_id(), static_cast<float>(pos_frame), model, weight, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data, false);
        }
        else if (weight < -k_real_epsilon)
        {
            internal_apply_weighted_node_orientations(get_animation_id(), static_cast<float>(neg_frame), model, MAX(-weight, 0.0f), node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data, false);
        }
    }
}

void c_facial_animation_channel::apply_node_orientations(render_model_definition const * model, float weight, c_big_flags_typed_no_init<long, 256> const * node_mask, long node_orientations_count, real_orientation * out_node_orientations, void (* profile_callback)(long, c_model_animation_graph const *, c_animation_id, unsigned long const *, float), long profile_user_data)
{
    if (!m_state_flags.test(k_facial_animation_state_ignore_english_cinematic_bit) || !english_cinematic_in_progress())
    {
        assert_tag_debug_untracked_jul_11_2011(589, initialized());
        static long x_profile_index = profiler_add_new_definition("facial_animation_apply_node_orientations", 2, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 590);
        c_profile_instance profile_scope(x_profile_index);
        if (g_profiler_collection_enabled)
        {
            profile_scope.begin();
        }

        if (valid() && g_enable_facial_animation)
        {
            bool using_cinematic_mode = m_state_flags.test(k_facial_animation_state_cinematic_bit);
            c_animation_id desired_base_animation = m_base_animation;
            if (using_cinematic_mode)
            {
                desired_base_animation = m_cinematic_base_animation;
            }
            if (desired_base_animation.valid())
            {
                assert_tag_debug_untracked_jul_11_2011(605, node_orientations_count<=get_node_count());
                c_animation_id animation_id = get_animation_id();
                float head_pitch = 0.0f;
                float head_roll = 0.0f;
                float head_yaw = 0.0f;
                float eye_pitch = 0.0f;
                float eye_yaw = 0.0f;
                float eyebrow_raise_left = 0.0f;
                float eyebrow_raise_right = 0.0f;
                float mouth_close = 0.0f;
                if (facial_animation_in_progress())
                {
                    if (!using_cinematic_mode &&
                        !m_state_flags.test(k_facial_animation_state_lipsync_weights_nonzero_bit) &&
                        !m_state_flags.test(k_facial_animation_state_emotion_weights_nonzero_bit) &&
                        m_sound_definition_index == NONE &&
                        m_blink_weight > 0)
                    {
                        float blink_weight = m_blink_weight.export_real();
                        internal_apply_weighted_node_orientations(get_animation_id(), 3.0f, model, blink_weight, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data, false);
                    }
                    else
                    {
                        s_track_weights track_weights;
                        update_track_weights_from_audio(track_weights);
                        float total_emotional_weight = 0.0f;
                        float emotional_weight[k_facial_animation_emotion_count];
                        for (long emotion_index = 0; emotion_index < k_facial_animation_emotion_count; emotion_index++)
                        {
                            c_facial_animation_emotion const * emotion = &m_emotions[emotion_index];
                            emotional_weight[emotion_index] = emotion->get_weight();
                            if (emotion_index != k_facial_animation_emotion_neutral)
                            {
                                emotional_weight[emotion_index] = MAX(emotional_weight[emotion_index], track_weights.track[emotion_index + k_facial_animation_first_emotion_track - 1]);
                            }
                            total_emotional_weight += emotional_weight[emotion_index];
                        }
                        if (total_emotional_weight <= 1.0f)
                        {
                            emotional_weight[k_facial_animation_emotion_neutral] = PIN(emotional_weight[k_facial_animation_emotion_neutral] + (1.0f - total_emotional_weight), 0.0f, 1.0f);
                        }
                        else
                        {
                            float scale = 1.0f / total_emotional_weight;
                            for (long emotion_index = 0; emotion_index < k_facial_animation_emotion_count; emotion_index++)
                            {
                                emotional_weight[emotion_index] = emotional_weight[emotion_index] * scale;
                            }
                        }
                        float base_weight = m_speaking_scale;
                        if (m_state_flags.test(k_facial_animation_state_emotion_weights_nonzero_bit))
                        {
                            base_weight = 1.0f;
                        }
                        internal_apply_weighted_node_orientations(desired_base_animation, 0.0f, model, base_weight, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data, false);
                        c_big_flags_typed_no_init<long, 256> lipsync_node_mask;
                        lipsync_node_mask.clear();
                        c_model_animation_graph const * graph = get_graph();
                        if (graph != NULL)
                        {
                            c_animation_data animation_data;
                            if (graph->get_animation_data(desired_base_animation, &animation_data) && animation_data.valid())
                            {
                                animation_data.flag_nodes_moved_by_animation(&lipsync_node_mask);
                            }
                        }
                        if (node_mask != NULL)
                        {
                            lipsync_node_mask &= *node_mask;
                        }
                        for (long emotion = 0; emotion < k_facial_animation_emotion_count; emotion++)
                        {
                            if (emotional_weight[emotion] > 0.0f)
                            {
                                long frame_index = g_facial_animation_lipsync_frame_offsets[emotion];
                                internal_apply_weighted_node_orientations(get_animation_id(), static_cast<float>(frame_index), model, emotional_weight[emotion] * base_weight, &lipsync_node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data, false);
                            }
                        }
                        if (g_enable_facial_animation_lipsync)
                        {
                            for (long frame = 1; frame < k_lipsync_frame_count; frame++)
                            {
                                long track = g_facial_animation_lipsync_frame_mapping[frame].track_index;
                                float scale = g_facial_animation_lipsync_frame_mapping[frame].scale;
                                if (track != NONE)
                                {
                                    assert_tag_debug_untracked_jul_11_2011(754, track >= k_facial_animation_first_lipsync_track && track <= k_facial_animation_last_lipsync_track);
                                    float lipsync_track_weight = track_weights.track[track] * scale;
                                    if (track == k_facial_animation_track_blink)
                                    {
                                        lipsync_track_weight = MAX(lipsync_track_weight, m_blink_weight.export_real());
                                    }
                                    else
                                    {
                                        lipsync_track_weight = lipsync_track_weight * m_speaking_scale;
                                    }
                                    if (lipsync_track_weight > k_real_epsilon)
                                    {
                                        for (long emotion = 0; emotion < k_facial_animation_emotion_count; emotion++)
                                        {
                                            if (emotional_weight[emotion] > 0.0f)
                                            {
                                                long frame_index = g_facial_animation_lipsync_frame_offsets[emotion] + frame;
                                                internal_apply_weighted_node_orientations(get_animation_id(), static_cast<float>(frame_index), model, lipsync_track_weight * emotional_weight[emotion], &lipsync_node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data, false);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if (g_enable_facial_animation_gestures)
                        {
                            head_pitch = track_weights.track[k_facial_animation_track_orientation_head_pitch] + track_weights.track[k_facial_animation_track_emphasis_head_pitch];
                            head_roll = track_weights.track[k_facial_animation_track_orientation_head_roll] + track_weights.track[k_facial_animation_track_emphasis_head_roll];
                            head_yaw = track_weights.track[k_facial_animation_track_orientation_head_yaw] + track_weights.track[k_facial_animation_track_emphasis_head_yaw];
                            eye_pitch = track_weights.track[k_facial_animation_track_eyes_pitch] - head_pitch;
                            eye_yaw = track_weights.track[k_facial_animation_track_eyes_yaw] - head_yaw;
                        }
                    }
                }
                head_pitch = PIN(head_pitch * m_cinematic_scale, -1.0f, 1.0f);
                head_roll = PIN(head_roll * m_cinematic_scale, -1.0f, 1.0f);
                head_yaw = PIN(head_yaw * m_cinematic_scale, -1.0f, 1.0f);
                eye_pitch = PIN(eye_pitch * m_cinematic_scale, -1.0f, 1.0f);
                eye_yaw = PIN(eye_yaw * m_cinematic_scale, -1.0f, 1.0f);
                eyebrow_raise_left = PIN(eyebrow_raise_left * m_cinematic_scale, k_min_eyebrow_negative_scale, 1.0f);
                eyebrow_raise_right = PIN(eyebrow_raise_right * m_cinematic_scale, k_min_eyebrow_negative_scale, 1.0f);
                mouth_close = PIN(mouth_close * m_cinematic_scale, 0.0f, 1.0f);
                {
                    apply_gesture_orientations(model, head_pitch, k_gesture_frame_head_pitch_pos, k_gesture_frame_head_pitch_neg, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data);
                    apply_gesture_orientations(model, head_roll, k_gesture_frame_head_roll_pos, k_gesture_frame_head_roll_neg, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data);
                    apply_gesture_orientations(model, head_yaw, k_gesture_frame_head_yaw_pos, k_gesture_frame_head_yaw_neg, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data);
                    apply_gesture_orientations(model, eye_pitch, k_gesture_frame_eye_pitch_pos, k_gesture_frame_eye_pitch_neg, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data);
                    apply_gesture_orientations(model, eye_yaw, k_gesture_frame_eye_yaw_pos, k_gesture_frame_eye_yaw_neg, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data);
                    apply_gesture_orientations(model, eyebrow_raise_left, k_gesture_frame_eyebrow_raise_left, k_gesture_frame_eyebrow_lower_left, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data);
                    apply_gesture_orientations(model, eyebrow_raise_right, k_gesture_frame_eyebrow_raise_right, k_gesture_frame_eyebrow_lower_right, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data);
                    long mouth_close_frame = g_facial_animation_lipsync_frame_offsets[k_facial_animation_emotion_neutral];
                    float mouth_close_weight = mouth_close * m_emotions[k_facial_animation_emotion_neutral].get_weight();
                    internal_apply_weighted_node_orientations(get_animation_id(), static_cast<float>(mouth_close_frame), model, mouth_close_weight, node_mask, node_orientations_count, out_node_orientations, profile_callback, profile_user_data, false);
                }
            }
        }
    }
}

bool c_facial_animation_channel::setup_channel(c_facial_animation_channel_settings const * settings)
{
    assert_tag_debug_untracked_jul_11_2011(967, initialized());
    reset();
    bool result = false;
    if (setup_channel_base(settings))
    {
        m_base_animation = settings->base_animation;
        m_cinematic_base_animation = settings->cinematic_base_animation;
        result = true;
    }
    return result;
}

void c_facial_animation_channel::set_target_emotion(long emotion_index, float input_weight, float input_seconds)
{
    assert_tag_debug_untracked_jul_11_2011(987, initialized());
    if (g_enable_facial_animation && g_enable_facial_animation_emotion && VALID_INDEX(emotion_index, k_facial_animation_emotion_count))
    {
        m_emotions[emotion_index].set_target(input_weight);
        m_emotions[emotion_index].set_transition(input_seconds);
    }
}

void c_facial_animation_channel::set_target_emotion_by_name(long emotion_name, float input_weight, float input_seconds)
{
    assert_tag_debug_untracked_jul_11_2011(1004, initialized());
    if (g_enable_facial_animation && g_enable_facial_animation_emotion)
    {
        for (long emotion_index = 0; emotion_index < k_facial_animation_emotion_count; emotion_index++)
        {
            if (emotion_name == g_facial_animation_emotion_names[emotion_index])
            {
                m_emotions[emotion_index].set_target(input_weight);
                m_emotions[emotion_index].set_transition(input_seconds);
                break;
            }
        }
    }
}

void c_facial_animation_channel::get_channel_settings(c_facial_animation_channel_settings * settings) const
{
    assert_tag_debug_untracked_jul_11_2011(1023, settings);
    get_base_channel_settings(settings);
    settings->base_animation = m_base_animation;
    settings->cinematic_base_animation = m_cinematic_base_animation;
}

void c_facial_animation_channel::get_nodes_moved_by_animation(c_big_flags_typed_no_init<long, 256> * node_flags) const
{
    assert_tag_debug_untracked_jul_11_2011(1032, initialized());
    assert_tag_debug_untracked_jul_11_2011(1033, node_flags);
    if (valid() && g_enable_facial_animation)
    {
        bool using_cinematic_mode = m_state_flags.test(k_facial_animation_state_cinematic_bit);
        c_animation_id desired_base_animation = m_base_animation;
        if (using_cinematic_mode)
        {
            desired_base_animation = m_cinematic_base_animation;
        }
        if (desired_base_animation.valid())
        {
            c_model_animation_graph const * graph = get_graph();
            if (graph != NULL)
            {
                c_animation_data animation_data;
                if (graph->get_animation_data(desired_base_animation, &animation_data) && animation_data.valid())
                {
                    animation_data.flag_nodes_moved_by_animation(node_flags);
                }
            }
        }
    }
}

bool c_facial_animation_channel::facial_animation_in_progress(void) const
{
    assert_tag_debug_untracked_jul_11_2011(1066, initialized());
    bool facial_animation_requested = false;
    if (g_enable_facial_animation)
    {
        bool lipsync_in_progress = g_enable_facial_animation_lipsync && m_state_flags.test(k_facial_animation_state_lipsync_weights_nonzero_bit);
        bool emotion_in_progress = g_enable_facial_animation_emotion && m_state_flags.test(k_facial_animation_state_emotion_weights_nonzero_bit);
        facial_animation_requested = lipsync_in_progress || emotion_in_progress || m_blink_weight > 0 || m_sound_definition_index != NONE || m_speaking_scale > k_real_epsilon;
    }
    return facial_animation_requested;
}

/* ---------- private code */

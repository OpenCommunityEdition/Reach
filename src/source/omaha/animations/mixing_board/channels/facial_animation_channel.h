#pragma once
#ifndef __FACIAL_ANIMATION_CHANNEL_H__
#define __FACIAL_ANIMATION_CHANNEL_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\animations\mixing_board\channels\channel_base.h"
#include "omaha\animations\mixing_board\channels\facial_animation_tracks.h"
#include "omaha\math\fixed_point_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_facial_animation_emotions
{
    k_facial_animation_emotion_neutral = 0,
    k_facial_animation_emotion_happy,
    k_facial_animation_emotion_sad,
    k_facial_animation_emotion_angry,
    k_facial_animation_emotion_disgusted,
    k_facial_animation_emotion_scared,
    k_facial_animation_emotion_surprised,
    k_facial_animation_emotion_pain,
    k_facial_animation_emotion_shout,
    k_facial_animation_emotion_count,
};

enum e_facial_animation_gesture_frame_list
{
    k_gesture_frame_head_pitch_pos = 185,
    k_gesture_frame_head_pitch_neg = 186,
    k_gesture_frame_head_roll_pos = 187,
    k_gesture_frame_head_roll_neg = 188,
    k_gesture_frame_head_yaw_pos = 189,
    k_gesture_frame_head_yaw_neg = 190,
    k_gesture_frame_eye_pitch_pos = 191,
    k_gesture_frame_eye_pitch_neg = 192,
    k_gesture_frame_eye_yaw_pos = 193,
    k_gesture_frame_eye_yaw_neg = 194,
    k_gesture_frame_eyebrow_raise_left = 195,
    k_gesture_frame_eyebrow_lower_left = 196,
    k_gesture_frame_eyebrow_raise_right = 197,
    k_gesture_frame_eyebrow_lower_right = 198,
    k_gesture_frame_count = 199,
};

enum e_facial_animation_lipsync_frame_indices
{
    k_lipsync_frame_silence = 0,
    k_lipsync_frame_eat,
    k_lipsync_frame_earth,
    k_lipsync_frame_if,
    k_lipsync_frame_ox,
    k_lipsync_frame_oat,
    k_lipsync_frame_wet,
    k_lipsync_frame_size,
    k_lipsync_frame_church,
    k_lipsync_frame_fave,
    k_lipsync_frame_though,
    k_lipsync_frame_told,
    k_lipsync_frame_bump,
    k_lipsync_frame_new,
    k_lipsync_frame_roar,
    k_lipsync_frame_cage,
    k_lipsync_frame_UNUSED,
    k_lipsync_frame_eyebrow_raise,
    k_lipsync_frame_eyebrow_lower,
    k_lipsync_frame_eyebrow_blink,
    k_lipsync_frame_count,
};

enum e_facial_animation_settings_flags
{
    k_facial_animation_settings_ignore_lipsync_emotion_bit = 0,
    k_facial_animation_settings_ignore_lipsync_gestures_bit,
    k_facial_animation_settings_ignore_requested_emotion_bit,
    k_number_of_facial_animation_setting_bits,
};

enum e_facial_animation_state_flags
{
    k_facial_animation_state_lipsync_weights_nonzero_bit = 0,
    k_facial_animation_state_emotion_weights_nonzero_bit,
    k_facial_animation_state_switching_on_bit,
    k_facial_animation_state_cinematic_bit,
    k_facial_animation_state_ignore_english_cinematic_bit,
    k_number_of_facial_animation_state_bits,
};

/* ---------- definitions */

typedef c_flags<e_facial_animation_settings_flags, unsigned char, k_number_of_facial_animation_setting_bits> c_facial_animation_settings_flags;
typedef c_flags<e_facial_animation_state_flags, unsigned char, k_number_of_facial_animation_state_bits> c_facial_animation_state_flags;

class c_facial_animation_emotion
{
public:
    c_facial_animation_emotion(void);
    ~c_facial_animation_emotion(void);
    void set_weight(float input);
    float get_weight(void) const;
    bool weight_non_zero(void) const;
    void set_target(float input);
    float get_target(void) const;
    void set_transition(float input);
    float get_transition(void) const;
    void set_short_fixed_transition(short input);
    short get_short_fixed_transition(void) const;
    void snap_to_target(void);

private:
    short m_transition;
    char m_weight;
    char m_target;
};

struct s_track_weights
{
    float track[k_facial_animation_track_count];
};

struct s_facial_animation_lipsync_mapping
{
    long track_index;
    float scale;
};

class c_facial_animation_channel_settings :
    public c_base_channel_settings
{
public:
    c_animation_id base_animation;
    c_animation_id cinematic_base_animation;
};

class c_facial_animation_channel :
    public c_channel_base
{
public:
    c_facial_animation_channel(void);
    ~c_facial_animation_channel(void);
    void initialize(void);
    void reset(void);
    bool setup_channel(c_facial_animation_channel_settings const * settings);
    void set_target_emotion(long emotion_index, float input_weight, float input_seconds);
    void set_target_emotion_by_name(long emotion_name, float input_weight, float input_seconds);
    void get_channel_settings(c_facial_animation_channel_settings * settings) const;
    bool facial_animation_in_progress(void) const;
    void suppress_lipsync_for_english(bool suppress);

protected:
    bool update(void);
    void update_facial_animation_lipsync(long sound_definition_index, long permutation_info_index, float time_position);
    void end_facial_animation_lipsync(long sound_definition_index);
    void update_track_weights_from_audio(s_track_weights & track_weights);
    void apply_node_orientations(render_model_definition const * model, float weight, c_big_flags_typed_no_init<long, 256> const * node_mask, long node_orientations_count, real_orientation * out_node_orientations, void (* profile_callback)(long, c_model_animation_graph const *, c_animation_id, unsigned long const *, float), long profile_user_data);
    void apply_gesture_orientations(render_model_definition const * model, float weight, long pos_frame, long neg_frame, c_big_flags_typed_no_init<long, 256> const * node_mask, long node_orientations_count, real_orientation * out_node_orientations, void (* profile_callback)(long, c_model_animation_graph const *, c_animation_id, unsigned long const *, float), long profile_user_data);
    void get_nodes_moved_by_animation(c_big_flags_typed_no_init<long, 256> * node_flags) const;
    void append_debug_string(char const * prefix, char const * suffix, char * debug_string, int string_size) const;

private:
    c_animation_id m_base_animation;
    c_animation_id m_cinematic_base_animation;
    c_facial_animation_emotion m_emotions[k_facial_animation_emotion_count];
    long m_sound_definition_index;
    long m_permutation_info_index;
    float m_time_position;
    float m_speaking_scale;
    float m_cinematic_scale;
    c_short_fixed m_blink_countdown;
    c_short_fixed m_blink_countdown_limit;
    c_short_fixed m_blink_weight;
    c_facial_animation_settings_flags m_settings_flags;
    c_facial_animation_state_flags m_state_flags;
};

/* ---------- prototypes */

extern char const * get_facial_animation_track_name(long index);
extern char const * get_facial_animation_emotion_name(long index);
extern long facial_animation_get_lipsync_frame_offset(long emotion_index);
extern bool english_cinematic_in_progress(void);

/* ---------- globals */

extern float g_facial_animation_active_decrease_rate;
extern float g_facial_animation_cinematic_decrease_rate;
extern float g_facial_animation_active_increase_rate;
extern float g_facial_animation_noise_head_scale;
extern float g_facial_animation_noise_eyes_scale;
extern float g_facial_animation_noise_brow_scale;
extern float g_facial_animation_noise_mouth_scale;
extern float g_facial_animation_base_speed;
extern float g_facial_animation_mod_speed;
extern float g_facial_animation_offset_speed;
extern float g_facial_animation_base_scale;
extern float g_facial_animation_mod_scale;
extern float g_facial_animation_offset_scale;
extern float g_sine_wave[64];
extern float g_blink_weights[10];
extern bool g_enable_facial_animation;
extern bool g_enable_facial_animation_emotion;
extern bool g_enable_facial_animation_lipsync;
extern bool g_enable_facial_animation_gestures;
extern bool g_enable_facial_animation_noise;
extern char const * g_facial_animation_track_names[34];

/* ---------- public code */

inline c_facial_animation_emotion::c_facial_animation_emotion(void) :
    m_transition(0),
    m_weight(0),
    m_target(0)
{
}

inline c_facial_animation_emotion::~c_facial_animation_emotion(void)
{
}

inline void c_facial_animation_emotion::set_weight(float input)
{
    m_weight = static_cast<char>(static_cast<long>(PIN(input * 127.0f, -127.0f, 127.0f)));
}

inline float c_facial_animation_emotion::get_weight(void) const
{
    return m_weight / 127.0f;
}

inline bool c_facial_animation_emotion::weight_non_zero(void) const
{
    return m_weight > 0;
}

inline void c_facial_animation_emotion::set_target(float input)
{
    m_target = static_cast<char>(static_cast<long>(PIN(input * 127.0f, -127.0f, 127.0f)));
}

inline float c_facial_animation_emotion::get_target(void) const
{
    return m_target / 127.0f;
}

inline void c_facial_animation_emotion::set_transition(float input)
{
    m_transition = real_to_short_fixed(input);
}

inline float c_facial_animation_emotion::get_transition(void) const
{
    return short_fixed_to_real(m_transition);
}

inline void c_facial_animation_emotion::set_short_fixed_transition(short input)
{
    m_transition = input;
}

inline short c_facial_animation_emotion::get_short_fixed_transition(void) const
{
    return m_transition;
}

inline void c_facial_animation_emotion::snap_to_target(void)
{
    m_weight = m_target;
    m_transition = 0;
}

#endif // __FACIAL_ANIMATION_CHANNEL_H__

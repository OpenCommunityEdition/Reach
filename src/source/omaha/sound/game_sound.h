#pragma once
#ifndef __GAME_SOUND_H__
#define __GAME_SOUND_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\cseries\location.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_sound_class_gain_modifier
{
    _sound_class_gain_modifier_ui_fade = 3
};

/* ---------- definitions */

struct s_sound_azimuth_image
{
    float start_angle;
    float end_angle;
    float scale;
    float unused;
};

static s_sound_azimuth_image const k_indentity_azimuth_image =
{
    0.0f,
    k_2pi,
    1.0f,
    0.0f
};

struct s_game_sound_deterministic_permutation
{
    s_game_sound_deterministic_permutation(void);

    c_enum<long, char, -1, 12> pitch_range_index;
    c_enum<long, char, -1, 32> permutation_index;
};

struct s_game_sound_impulse_datum
{
    long sound_definition_index;
    long start_time;
    union
    {
        long sound_impulse_index;
        long attached_to_object_index;
    };
    short deterministic_permutation;
    bool fake_cinematic_lipsync;
    unsigned char pad;
};

class c_game_sound_impulse_parameters
{
public:
    c_game_sound_impulse_parameters(long sound_definition_index, float scale);
    c_game_sound_impulse_parameters & set_playback_label(long playback_label);
    c_game_sound_impulse_parameters & set_deterministic_permutation(s_game_sound_deterministic_permutation const * deterministic_permutation);
    long submit_attached_sound_from_marker(long object_index, long marker_name);

private:
    long m_playback_label;
    long m_sound_definition_index;
    float m_scale;
    s_game_sound_deterministic_permutation const * m_deterministic_permutation;
};

/* ---------- prototypes */

extern void game_sound_clear(long game_state_proc_flags);
extern void game_sound_cleanup(long game_state_proc_flags);
extern void game_sound_restore(long game_state_proc_flags);
extern void game_sound_handle_tag_reloads(void);
extern void unspatialized_untracked_impulse_sound_new(long sound_definition_index, float scale);
extern long unspatialized_impulse_sound_new(long sound_definition_index, float scale);
extern long unattached_impulse_sound_new(long sound_definition_index, struct s_sound_location const * sound_location, float scale);
extern long unattached_looping_sound_start(long looping_sound_definition_index, long source_object_index, float scale);
extern void unattached_looping_sound_stop(long looping_sound_index);

extern float game_sound_get_door_occlusion(long structure_bsp_index, long game_portal_index);
extern float game_sound_get_cluster_distance(s_cluster_reference start_cluster_reference, s_cluster_reference end_cluster_reference);
extern s_portal_reference game_sound_find_closest_portal(real_point3d const * point, s_cluster_reference cluster_reference, float * out_portal_distance);

extern long object_impulse_sound_new(long object_index, long sound_definition_index, short node_index, real_point3d const * position, vector3d const * direction, float scale);
extern void game_looping_sound_set_alternate(long looping_sound_index, bool alternate);
extern bool game_looping_sound_get_alternate(long looping_sound_index);

/* ---------- globals */

/* ---------- public code */

enum e_campaign_unspatialized_sound
{
    _campaign_unspatialized_sound_0 = 0,
    _campaign_unspatialized_sound_1 = 1,
    _campaign_unspatialized_sound_2 = 2,
    _campaign_unspatialized_sound_3 = 3,
};

extern long unspatialized_campaign_impulse_sound_new(e_campaign_unspatialized_sound sound, float volume);
extern void game_sound_class_set_gain_modifier_queue(float gain, e_sound_class_gain_modifier modifier);

extern void scripted_sound_new(long sound_index, long object_index, float scale);
extern void scripted_looping_sound_start(long looping_sound_index, long object_index, float scale);
extern void scripted_looping_sound_stop(long looping_sound_index);
extern void untracked_scripted_sound_new_with_effect_id(long sound_index, long object_index, float scale, long effect_id, float * out_duration);

extern void scripted_sound_stop(long sound_index);

extern void scripted_sound_new_with_effect_id(long sound_index, long object_index, float scale, long effect_id, float * out_duration);
extern long object_unattached_impulse_sound_new(long object_index, long sound_definition_index, struct s_sound_location const * location, float scale);

#endif // __GAME_SOUND_H__

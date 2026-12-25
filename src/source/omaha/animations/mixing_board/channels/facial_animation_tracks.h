#pragma once
#ifndef __FACIAL_ANIMATION_TRACKS_H__
#define __FACIAL_ANIMATION_TRACKS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_facial_animation_track_list
{
    k_facial_animation_first_lipsync_track = 0,
    k_facial_animation_first_phoneme_track = 0,
    k_facial_animation_track_silence = 0,
    k_facial_animation_track_eat = 1,
    k_facial_animation_track_earth = 2,
    k_facial_animation_track_if = 3,
    k_facial_animation_track_ox = 4,
    k_facial_animation_track_oat = 5,
    k_facial_animation_track_wet = 6,
    k_facial_animation_track_size = 7,
    k_facial_animation_track_church = 8,
    k_facial_animation_track_fave = 9,
    k_facial_animation_track_though = 10,
    k_facial_animation_track_told = 11,
    k_facial_animation_track_bump = 12,
    k_facial_animation_track_new = 13,
    k_facial_animation_track_roar = 14,
    k_facial_animation_track_cage = 15,
    k_facial_animation_last_phoneme_track = 15,
    k_facial_animation_track_eyebrow_raise = 16,
    k_facial_animation_track_blink = 17,
    k_facial_animation_last_lipsync_track = 17,
    k_facial_animation_first_gesture_track = 18,
    k_facial_animation_first_head_tilt_track = 18,
    k_facial_animation_track_orientation_head_pitch = 18,
    k_facial_animation_track_orientation_head_roll = 19,
    k_facial_animation_track_orientation_head_yaw = 20,
    k_facial_animation_track_emphasis_head_pitch = 21,
    k_facial_animation_track_emphasis_head_roll = 22,
    k_facial_animation_track_emphasis_head_yaw = 23,
    k_facial_animation_last_head_tilt_track = 23,
    k_facial_animation_track_eyes_pitch = 24,
    k_facial_animation_track_eyes_yaw = 25,
    k_facial_animation_last_gesture_track = 25,
    k_facial_animation_first_emotion_track = 26,
    k_facial_animation_track_happy = 26,
    k_facial_animation_track_sad = 27,
    k_facial_animation_track_angry = 28,
    k_facial_animation_track_disgusted = 29,
    k_facial_animation_track_scared = 30,
    k_facial_animation_track_surprised = 31,
    k_facial_animation_track_pain = 32,
    k_facial_animation_track_shout = 33,
    k_facial_animation_last_emotion_track = 33,
    k_facial_animation_track_count = 34,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FACIAL_ANIMATION_TRACKS_H__

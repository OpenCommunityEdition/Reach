#pragma once
#ifndef __RECORDED_ANIMATION_PLAYBACK_H__
#define __RECORDED_ANIMATION_PLAYBACK_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    _control_vector_facing_bit = 0,
    _control_vector_aiming_bit,
    _control_vector_looking_bit,
    NUMBER_OF_CONTROL_VECTORS,
};

enum
{
    _playback_nothing = 0,
    _playback_end = 1,
    _playback_animation_seat_set = 2,
    _playback_aiming_speed_set = 3,
    _playback_control_flags_set = 4,
    _playback_primary_weapon_index_set = 5,
    _playback_throttle_set = 6,
    _playback_vector_char_difference_set = 7,
    _playback_vector_short_difference_set = 15,
    _playback_secondary_weapon_index_set = 16,
    NUMBER_OF_PLAYBACK_EVENTS = 24,
};

enum
{
    _time_delta_zero = 0,
    _time_delta_one,
    _time_delta_byte,
    _time_delta_word,
    NUMBER_OF_TIME_DELTAS,
};

/* ---------- definitions */

struct unit_control_data;

struct direction_playback_controller
{
    short yaw;
    short pitch;
};

struct animation_playback_controller
{
    direction_playback_controller facing_control;
    direction_playback_controller aiming_control;
    direction_playback_controller looking_control;
};

struct animation_event_header
{
    unsigned char event_time_type : 2;
    unsigned char event_type : 6;
};

struct animation_seat_event_data
{
    char animation_seat;
};

struct aiming_speed_event_data
{
    char aiming_speed;
};

struct control_flags_event_data
{
    t_unit_control_flags_no_init control_flags;
};

struct primary_weapon_index_event_data
{
    short weapon_index;
};

struct secondary_weapon_index_event_data
{
    short weapon_index;
};

struct throttle_event_data
{
    vector2d throttle;
};

struct vector_char_difference_data
{
    char delta_yaw;
    char delta_pitch;
};

struct vector_short_difference_data
{
    short delta_yaw;
    short delta_pitch;
};

/* ---------- prototypes */

extern void recorded_animation_initialize_event_stream(animation_playback_controller * animation_state, unit_control_data * control, char const ** playback_stream, unsigned char unit_control_version);
extern void recorded_animation_initialize_event_stream_with_size(animation_playback_controller * animation_state, unit_control_data * control, char const ** playback_stream);
extern bool recorded_animation_apply_event_stream(animation_playback_controller * animation_state, unit_control_data * control, long * ticks, char const ** playback_stream);
extern void byte_swap_recording_stream(void * data, long size, unsigned char unit_control_version);

/* ---------- globals */

extern long const animation_seat_event_data_bs_codes[1];
extern long const aiming_speed_event_data_bs_codes[1];
extern long const control_flags_event_data_bs_codes[1];
extern long const primary_weapon_index_event_data_bs_codes[1];
extern long const secondary_weapon_index_event_data_bs_codes[1];
extern long const throttle_event_data_bs_codes[2];
extern long const vector_char_difference_data_bs_codes[2];
extern long const vector_short_difference_data_bs_codes[2];

/* ---------- public code */

#endif // __RECORDED_ANIMATION_PLAYBACK_H__

#pragma once
#ifndef __SOUND_MANAGER_H__
#define __SOUND_MANAGER_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\sound\game_sound_definitions.h"
#include "omaha\cseries\location.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_sound_source_bit
{
    _sound_source_dont_obstruct_bit = 0,
    k_number_of_sound_source_flags = 13,
};

enum
{
    k_number_of_sound_manager_listeners = 4,
};

enum e_sound_spatialization_mode
{
    _sound_spatialization_mode_none = 0,
    _sound_spatialization_mode_absolute = 1,
};

enum e_sound_impulse_valid_bit
{
    _sound_impulse_playback_flags_valid_bit = 0,
    _sound_impulse_internal_flags_valid_bit = 1,
    _sound_impulse_source_valid_bit = 2,
    _sound_impulse_identifier_valid_bit = 3,
    _sound_impulse_controller_valid_bit = 4,
    _sound_impulse_tracking_valid_bit = 5,
    _sound_impulse_playback_designator_valid_bit = 8,
    _sound_impulse_delay_valid_bit = 12,
    _sound_impulse_force_tracker_bit = 16,
};

enum e_sound_impulse_new_failure_reason;

enum e_sound_event_stop_reason
{
    _sound_stopped_unknown = 0,
    k_number_of_sound_event_stop_reasons = 25
};

/* ---------- definitions */

struct s_sound_tracker;

struct s_sound_impulse_definition
{
    s_sound_impulse_definition(void);

    unsigned long valid_flags;
    unsigned long sound_playback_flags;
    unsigned long sound_internal_flags;
    unsigned char source[0x70];
    long source_identifier;
    long controller_identifier;
    s_sound_tracker const * sound_tracker;
    unsigned char track_data[48];
    short track_data_size;
    short override_voice_index;
    char override_speaker_index;
    float additional_gain_db;
    long playback_designator;
    short override_pitch_range_index;
    short override_permutation_index;
    float delay_seconds;
};

struct s_sound_listener
{
    long flags; // 0x0
    s_location location; // 0x4
    real_matrix4x3 matrix; // 0x8
};

struct s_sound_source
{
    c_flags_no_init<e_sound_source_bit, unsigned short, k_number_of_sound_source_flags> flags;
    char volume_type;
    char spatialization_mode : 4;
    char default_spatialization_mode : 4;
    float scale;
    float gain_db;
    s_sound_location location;
};

/* ---------- prototypes */

extern void sound_manager_prepare_for_tag_reload(void);
extern void sound_manager_handle_tag_reload(void);
extern void sound_manager_prepare_for_language_change(void);
extern void sound_manager_handle_language_change(void);
extern s_sound_listener const * sound_manager_get_listener(e_output_user_index output_user_index);
extern float aggregate_wetmix(float wetmix_a, float wetmix_b);
extern bool sound_is_active(void);
extern long sound_impulse_new(long definition_index, long tracker_index, s_sound_impulse_definition const * definition, e_sound_impulse_new_failure_reason * out_failure_reason);
extern void render_debug_sound_at_point(e_sound_volume_type volume_type, real_point3d const * position, real32_quaternion const * orientation, float cylinder_height, float minimum_distance, float maximum_distance, float inner_cone_angle, float outer_cone_angle, union argb_color const * override_min_color, union argb_color const * override_max_color);
extern unsigned char sound_manager_get_flip_flop(void);
extern float calculate_doppler_shift_cents(e_output_user_index closest_listener_index, s_sound_location const * location);
extern bool sound_manager_allocate_hardware_voice_explicit(short hardware_voice_index);
extern void sound_manager_free_hardware_voice(short hardware_voice_index);
extern void sound_stop_all(long game_state_proc_flags);
extern void sound_idle(void);
extern void sound_render_deferred_wait(bool wait);
extern void sound_game_pause_handler(bool paused);

/* ---------- globals */

extern bool sound_enable_expensive_obstruction;
extern bool sound_enable_new_obstruction_collision;

/* ---------- public code */

#endif // __SOUND_MANAGER_H__

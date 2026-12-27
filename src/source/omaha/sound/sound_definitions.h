#ifndef __SOUND_DEFINITIONS_H__
#define __SOUND_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "omaha\animations\mixing_board\channels\facial_animation_tracks.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_sound_compression
{
    _sound_compression_none_be = 0,
    _sound_compression_xbox_adpcm = 1,
    _sound_compression_ima_adpcm = 2,
    _sound_compression_none_le = 3,
    _sound_compression_wma = 4,
    _sound_compression_endian_agnostic = 5,
    _sound_compression_xma = 6,
    _sound_compression_xma2 = 7,
    k_number_of_sound_compressions,
};

enum
{
    SOUND_DEFINITION_TAG = 'snd!',
    LOOPING_SOUND_DEFINITION_TAG = 'lsnd',
    SOUND_GLOBAL_PROPAGATION_DEFINITION_TAG = 'sgp!',
};

enum e_sound_playback_flag
{
    _sound_playback_non_directional_bit = 0,
    k_sound_playback_flag_count
};

/* ---------- definitions */

struct s_sound_definition_playback_parameters
{
    c_flags_no_init<e_sound_playback_flag, unsigned long, k_sound_playback_flag_count> flags;
    float skip_fraction;
    float maximum_bend_per_second;
    unsigned char pad_00C[0x20];
    float gain_base;
    float gain_variance;
    short random_pitch_bounds[2];
    float inner_cone_angle;
    float outer_cone_angle;
    float outer_cone_gain;
    unsigned long override_location_flags;
    float azimuth;
    float positional_gain;
    float first_person_gain;
};

struct looping_sound_definition
{
    unsigned long flags;
    float music_time[2];
    float runtime_minimum_distance;
    float runtime_maximum_distance;
    float maximum_flyby_range_distance;
    short runtime_sound_class;
    unsigned char pad_01A[2];
    long master_marker_track;
    s_tag_block tracks;
    s_tag_block detail_sounds;
};

struct looping_sound_track
{
    long name;
    unsigned short flags;
    short output_effect;
    float gain;
    s_tag_reference in;
    s_tag_reference loop;
    s_tag_reference out;
    s_tag_reference alternate_loop;
    s_tag_reference alternate_out;
    s_tag_reference alternate_transition_in;
    s_tag_reference alternate_transition_out;
    unsigned char pad_07C[0xB0 - 0x7C];
};

struct sound_definition
{
public:
    e_sound_compression get_compression(void) const;

    unsigned long flags;
    unsigned long import_flags;
    unsigned long xsync_flags;
    signed char sound_class;
    signed char sample_rate;
    signed char override_xma_compression;
    signed char import_type;
    s_sound_definition_playback_parameters playback;
};

struct s_sound_pitch_range;
struct s_sound_permutation;
struct s_sound_permutation_chunk;
struct s_tag_field;
struct s_tag_resource;
struct s_platform_sound_playback_definition;

struct s_sound_globals_definition
{
    s_tag_reference sound_classes;
    s_tag_reference sound_effect_collection;
    s_tag_reference sound_mix;
    s_tag_reference sound_combat_dialogue_constants;
    s_tag_reference sound_propagation;
    s_tag_block campaign_unspatialized_sounds;
};

struct s_facial_animation;

struct s_facial_animation_curve
{
    c_enum<e_facial_animation_track_list, long, k_facial_animation_first_lipsync_track, k_facial_animation_track_count> track;
};

struct s_facial_animation_permutation
{
    float start_time;
    float end_time;
    float blend_in;
    float blend_out;
    s_tag_block curves;
};

/* ---------- prototypes */

extern s_sound_definition_playback_parameters const * sound_definition_get_playback_parameters(sound_definition const * sound);

extern s_facial_animation * sound_definition_get_facial_animation(sound_definition * definition);
extern s_facial_animation_permutation * sound_definition_try_and_get_facial_animation_permutation(s_facial_animation const * facial_animation, long permutation_index);
extern s_facial_animation_curve * sound_definition_get_facial_animation_curve(s_facial_animation_permutation const * facial_animation_permutation, long curve_index);
extern unsigned char * sound_definition_get_facial_animation_curve_data(s_facial_animation const * facial_animation, s_facial_animation_curve const * curve);
extern char const * sound_permutation_chunk_get_debug_name(s_sound_permutation_chunk * chunk);
extern long sound_permutation_chunk_get_debug_index(s_sound_permutation_chunk * chunk);
extern s_tag_resource * sound_definition_try_and_get_facial_animation_tag_resource(sound_definition * definition);
extern s_platform_sound_playback_definition const * sound_definition_try_and_get_platform_playback(sound_definition const * sound);
extern bool convert_legacy_sound_real_field_tag(
    unsigned long group_tag,
    s_tag_field const * old_field,
    long old_count,
    long old_element_size,
    void * old_element,
    s_tag_field const * new_field,
    long new_count,
    long new_element_size,
    void * new_element);

extern s_sound_pitch_range * sound_definition_get_pitch_range(sound_definition const * definition, long pitch_range_index);
extern s_sound_permutation * sound_pitch_range_get_permutation(sound_definition const * definition, s_sound_pitch_range * pitch_range, long permutation_index);
extern long sound_permutation_get_name(sound_definition const * definition, s_sound_permutation const * permutation);
extern float sound_permutation_get_skip_fraction(sound_definition const * definition, s_sound_permutation const * permutation);

/* ---------- globals */

extern long const sound_sample_rate_samples_per_second[];

/* ---------- public code */

#endif // __SOUND_DEFINITIONS_H__


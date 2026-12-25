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

/* ---------- definitions */

struct sound_definition
{
public:
    e_sound_compression get_compression(void) const;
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

extern s_facial_animation * sound_definition_get_facial_animation(sound_definition * definition);
extern s_facial_animation_permutation * sound_definition_try_and_get_facial_animation_permutation(s_facial_animation const * facial_animation, long permutation_index);
extern s_facial_animation_curve * sound_definition_get_facial_animation_curve(s_facial_animation_permutation const * facial_animation_permutation, long curve_index);
extern unsigned char * sound_definition_get_facial_animation_curve_data(s_facial_animation const * facial_animation, s_facial_animation_curve const * curve);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_DEFINITIONS_H__


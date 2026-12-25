#ifndef __SOUND_DEFINITIONS_H__
#define __SOUND_DEFINITIONS_H__
#pragma once

/* ---------- headers */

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

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_DEFINITIONS_H__


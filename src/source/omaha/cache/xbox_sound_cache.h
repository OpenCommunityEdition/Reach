#pragma once
#ifndef __XBOX_SOUND_CACHE_H__
#define __XBOX_SOUND_CACHE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_sound_chunk_flag_bit
{
    _sound_chunk_transition_out_bit = 2,
    _sound_chunk_has_block_sample_begin_bit = 3,
    _sound_chunk_has_block_sample_end_bit = 4,
    _sound_chunk_uses_xma2_bit = 5,
};

struct s_sound_permutation_chunk
{
    bool test_flag(e_sound_chunk_flag_bit bit) const;
    long get_flags(void) const;
    long get_sample_size(void) const;

    long file_offset; // 0x0
    long flags_and_sample_size; // 0x4
    long cache_datum_index; // 0x8
    long block_sample_begin; // 0xC
    long block_sample_end; // 0x10
};

struct s_xma2_packet_info
{
    unsigned long block_sample_begin; // 0x0
    unsigned long block_sample_end; // 0x4
};

class c_sound_cache_debugger
{
public:
    void add_reference(s_sound_permutation_chunk * sound);
    void lock_sound(s_sound_permutation_chunk * permutation);
};

/* ---------- prototypes */

extern bool sound_cache_sound_add_reference(s_sound_permutation_chunk * sound);
extern void sound_cache_sound_finished(s_sound_permutation_chunk * sound);
extern bool sound_cache_sound_loaded(s_sound_permutation_chunk * permutation);
extern void * sound_cache_sound_hardware_lock(s_sound_permutation_chunk * permutation, unsigned long * out_size);
extern void sound_cache_sound_hardware_unlock(s_sound_permutation_chunk * permutation);
extern void sound_cache_sound_spit_out_error(s_sound_permutation_chunk * permutation, char const * error);
extern bool sound_cache_sound_uses_xma2(s_sound_permutation_chunk * permutation);
extern void sound_cache_sound_get_xma2_info(s_sound_permutation_chunk * permutation, s_xma2_packet_info * out_info);
extern void sound_cache_sound_get_full_xma2_info(s_sound_permutation_chunk * permutation, s_xma2_packet_info * out_info);

/* ---------- globals */

/* ---------- public code */

#endif // __XBOX_SOUND_CACHE_H__


#pragma once
#ifndef __SOUND_PLAYBACK_CONTROLLER_H__
#define __SOUND_PLAYBACK_CONTROLLER_H__

/* ---------- headers */

#include "omaha\game\players.h"

/* ---------- constants */

/* ---------- definitions */

struct s_sound_source;

class c_sound_playback_controller
{
public:
    unsigned long get_random_seed(void);
    void update(void);
    long get_identifier(void) const;
    bool matches_identifier(long controller_identifier) const;
    void update_controller_source(s_sound_source const * source, bool flip_flop);
    float get_doppler_shift(e_output_user_index listener_index) const;
    bool started_synchronized_sounds(void) const;
    bool ever_started_synchronized_sounds(void) const;
    bool can_start_synchronized_sounds(void) const;
    bool can_restart_synchronized_sound(void) const;
    char synchronized_sound_ready(char synchronized_marker);
    void add_synch_count(long additional_sounds);
    void on_synch_playback(void);

private:
    friend long sound_playback_controller_find_add_reference(long controller_identifier);
    friend long sound_playback_controller_find_or_create(long controller_identifier);
    friend void sound_playback_controller_release_reference(long controller_index);
    friend bool sound_playback_controllers_initialize(void);

    char add_reference(void);
    char release_reference(void);
    void initialize(long controller_identifier, unsigned long starting_seed, bool flip_flop);

    short m_identifier; // 0x0
    unsigned char m_reference_count : 6; // 0x2
    bool m_flip_flop : 1; // 0x2
    bool m_unused : 1; // 0x2
    unsigned char m_ready_count : 6; // 0x3
    bool m_ever_synchronized : 1; // 0x3
    bool m_synchronized_yet : 1; // 0x3
    long m_controller_identifier; // 0x4
    unsigned long m_random_seed; // 0x8
    float m_doppler_shift[4]; // 0xC
};

/* ---------- prototypes */

extern c_sound_playback_controller * sound_playback_controller_get(long index);
extern c_sound_playback_controller * sound_playback_controller_try_and_get(long index);
extern long sound_playback_controller_find_add_reference(long controller_identifier);
extern long sound_playback_controller_find_or_create(long controller_identifier);
extern long sound_playback_controller_get_identifier(long controller_index);
extern bool sound_playback_controllers_initialize(void);
extern void sound_playback_controllers_dispose_from_old_map(void);
extern void sound_playback_controllers_dispose(void);
extern void sound_playback_controller_refresh(long controller_identifier, s_sound_source const * controller_source);
extern void sound_playback_controller_release_reference(long controller_index);
extern void sound_playback_controllers_update(void);
extern void sound_playback_controllers_synch_playback(bool restart_from_pause);
extern void render_debug_sound_playback_controllers(void);

/* ---------- globals */

extern __declspec(thread) struct s_data_array * g_sound_playback_controller_data;
extern c_sound_playback_controller * g_default_playback_controller;

/* ---------- public code */

#endif // __SOUND_PLAYBACK_CONTROLLER_H__

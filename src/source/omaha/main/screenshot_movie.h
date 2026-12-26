#pragma once
#ifndef __SCREENSHOT_MOVIE_H__
#define __SCREENSHOT_MOVIE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_movie_globals
{
    volatile bool in_progress;
    volatile long recording_start_tick;
    volatile long recording_stop_tick;
    volatile long recording_frame_index;
    volatile long recording_frame_mod_index;
    volatile long recording_frame_mod_count;
    volatile float recording_dt;
    volatile bool distributed_recording;
};

/* ---------- prototypes */

extern void movie_record_distributed(short frame_rate, long seconds_to_record, short movie_screen_size_multiple, long mod_count, long mod_index);
extern void movie_record(short frame_rate, float seconds_to_record, short width, short height);
extern void movie_stop(void);
extern bool movie_recording(void);
extern bool movie_record_this_frame(void);
extern float movie_recording_timestep(void);
extern bool movie_advance_frame(void);
extern void movie_build_filename(char * filename, long max_filename_length);

/* ---------- globals */

/* ---------- public code */

#endif // __SCREENSHOT_MOVIE_H__


#pragma once
#ifndef __MT_PROFILER_STORE_H__
#define __MT_PROFILER_STORE_H__

/* ---------- headers */

#include "foundation\threadlib\multithreading\profiler\mt_profiler_context.h"

/* ---------- constants */

long const k_mtp_colors_max = 27;
long const k_mtp_name_defs_max = 1024;
long const k_mtp_global_defs_max = 1024;
long const k_profiler_frame_history_count = 240;
unsigned long const k_profiler_backing_memory_size = 0x20000;

enum e_mt_profiler_mode
{
    _mt_profiler_mode_time = 0,
    _mt_profiler_mode_1,
    _mt_profiler_mode_2,
    _mt_profiler_mode_3,
};

/* ---------- definitions */

struct s_global_def
{
    void set(unsigned short group_index, unsigned short name_index, unsigned short color_index);

    union
    {
        struct
        {
            unsigned long m_group_index : 12;
            unsigned long m_name_index : 12;
            unsigned long m_color_index : 8;
        };
        unsigned long m_value;
    };
};

struct s_mt_context_detail
{
    long color_index;
    long name_index;
};

struct s_storage_context
{
    float user_hw;
    unsigned short start;
    unsigned short end;
    unsigned short global_index;
    unsigned char thread_index;
    unsigned char depth : 6;
    unsigned char wrapped : 2;
};

struct s_storage_thread
{
    unsigned long thread_id;
    long depth;
    unsigned long hw_thread;
    long depth_offset;
};

struct s_profiler_frame_header
{
    unsigned long size;
    unsigned long context_count;
    __int64 start_time;
    __int64 end_time;
    __int64 frame_number;
    __int64 vsync_cycles;
    float user_hw_maximum;
    float frame_length;
    float hw_counters[6];
    unsigned short thread_count;
};

/* ---------- prototypes */

extern unsigned long mt_profiler_get_color_from_index(long index);
extern unsigned long mt_profiler_get_color_from_user(float value, float maximum);
extern char const * mt_profiler_get_name_from_index(long index);
extern s_mt_context_detail mt_profiler_get_context_detail(unsigned short id);
extern s_profiler_frame_header * profiler_storage_request(unsigned long context_count, unsigned long thread_count);
extern s_profiler_frame_header * mt_profiler_get_frame(long index);
extern void mt_profiler_toggle_capture(void);
extern void profiler_publish_frame(s_profiler_frame_header * frame);
extern void mt_profiler_initialize(void);
extern void mt_profiler_dispose(void);
extern void mt_profiler_set_mode(e_mt_profiler_mode mode);
extern e_mt_profiler_mode mt_profiler_get_mode(void);

/* ---------- globals */

/* ---------- public code */

#endif // __MT_PROFILER_STORE_H__

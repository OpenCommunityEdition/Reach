#pragma once
#ifndef __MT_PROFILER_STORE_H__
#define __MT_PROFILER_STORE_H__

/* ---------- headers */

/* ---------- constants */

long const k_mtp_colors_max = 27;
long const k_mtp_name_defs_max = 1024;
long const k_mtp_global_defs_max = 1024;
long const k_profiler_frame_history_count = 240;
unsigned long const k_profiler_backing_memory_size = 0x20000;
long const k_mt_profiler_hw_thread_count = 6;

enum e_mt_profiler_mode
{
    _mt_profiler_mode_time = 0,
    _mt_profiler_mode_core_misses,
    _mt_profiler_mode_total_misses,
    _mt_profiler_mode_instructions,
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
    void set_start(float time)
    {
        start_time = encode(time);
    }

    void set_end(float time)
    {
        end_time = encode(time);
    }

    float get_start(void)
    {
        return decode(start_time);
    }

    float get_end(void)
    {
        return decode(end_time);
    }

    float decode(unsigned short value)
    {
        float result = static_cast<float>(value);
        result = result / 512.0f;
        return result;
    }

    // 7.9 fixed point milliseconds
    unsigned short encode(float time)
    {
        unsigned short integer = (unsigned short)time;
        unsigned short fraction = (unsigned short)(512.0f * (time - integer));
        return (integer << 9) | fraction;
    }

    float user_hw;
    unsigned short start_time;
    unsigned short end_time;
    unsigned short profiler_index;
    unsigned char thread_index;
    unsigned char depth : 6;
    unsigned char wrapped : 2;
};

struct s_storage_thread
{
    unsigned long thread_id;
    unsigned long row;
    unsigned long hw_thread;
    unsigned long flags;
};

struct s_profiler_frame_header
{
    s_storage_context * get_context_ptr(void)
    {
        return (s_storage_context *)(this + 1);
    }

    s_storage_thread * get_thread_ptr(void)
    {
        return (s_storage_thread *)(get_context_ptr() + context_count);
    }

    unsigned long size;
    unsigned long context_count;
    __int64 start_time;
    __int64 end_time;
    __int64 frame_number;
    __int64 vsync_cycles;
    float user_hw_scale;
    float duration;
    float hw_values[k_mt_profiler_hw_thread_count];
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

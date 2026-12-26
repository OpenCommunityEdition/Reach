#pragma once
#ifndef __RENDER_FRAME_MEMORY_H__
#define __RENDER_FRAME_MEMORY_H__

/* ---------- headers */

/* ---------- constants */

enum e_render_frame_parameter
{
    _render_frame_parameter_default = 0,
    k_render_frame_parameter_count
};

/* ---------- definitions */

class c_render_memory
{
public:
    static long const k_CPU_pool_size_bits = 18;
    static long const k_CPU_pool_size = 215 * 1024;
    static long const k_CPU_pool_reserved_size = 20 * 1024;
    static long const k_CPU_pool_warning_threshold = k_CPU_pool_size - 16 * 1024;
    static long const k_CPU_pool_warning_increment = 2 * 1024;

    static unsigned char CPU_pool[k_CPU_pool_size];
    static bool initialized;
    static long CPU_pool_size;
    static long CPU_pool_max_size_reached;
    static long current_frame;
};

class c_render_frame_memory
{
public:
    static void initialize(void);
    static void reset(void);
    static long allocate(long size, e_render_frame_parameter parameter);
    static void * get(long index);
    static long bytes_remaining(e_render_frame_parameter parameter);
    static void memory_info(long * used_bytes, long * total_bytes, long * max_bytes_reached);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_FRAME_MEMORY_H__

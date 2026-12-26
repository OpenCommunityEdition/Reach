#pragma once
#ifndef __RASTERIZER_SYNCHRONIZATION_H__
#define __RASTERIZER_SYNCHRONIZATION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cpu_gpu_synchronizer
{
public:
    static void insert_fence_at_beginning_of_frame(void);
    static void wait_for_gpu_to_catch_up(void);

private:
    static unsigned long m_fence;
    static bool m_fence_is_valid;
};

/* ---------- prototypes */

/* ---------- globals */

extern bool g_enable_better_cpu_gpu_sync;
extern bool g_enable_better_cpu_gpu_sync_hs_setting;

/* ---------- public code */

#endif // __RASTERIZER_SYNCHRONIZATION_H__


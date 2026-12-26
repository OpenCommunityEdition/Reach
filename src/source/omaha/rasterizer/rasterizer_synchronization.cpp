/* ---------- headers */

#include "omaha\rasterizer\rasterizer_synchronization.h"

#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_surface_tiling.h"

/* ---------- globals */

bool g_enable_better_cpu_gpu_sync = true;
bool g_enable_better_cpu_gpu_sync_hs_setting = true;

unsigned long c_cpu_gpu_synchronizer::m_fence;
bool c_cpu_gpu_synchronizer::m_fence_is_valid;

/* ---------- public code */

void c_cpu_gpu_synchronizer::insert_fence_at_beginning_of_frame(void)
{
    g_enable_better_cpu_gpu_sync = g_enable_better_cpu_gpu_sync_hs_setting;
    if (g_enable_better_cpu_gpu_sync)
    {
        m_fence = c_rasterizer::rasterizer_insert_fence();
        m_fence_is_valid = true;
    }
}

void c_cpu_gpu_synchronizer::wait_for_gpu_to_catch_up(void)
{
    if (g_enable_better_cpu_gpu_sync && !c_surface_tiling::get_is_tiling_bracket_active() && m_fence_is_valid)
    {
        c_rasterizer::rasterizer_block_on_fence(m_fence);
    }
}

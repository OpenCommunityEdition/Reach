#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_frame_memory.cpp"

/* ---------- headers */

#include "omaha\render\render_frame_memory.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "graphicslib\render_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\data_mining\data_mining.h"

#include <string.h>

/* ---------- constants */

#define FRAME_BITS_LOOP_MASK ((1 << (32 - c_render_memory::k_CPU_pool_size_bits)) - 1)

/* ---------- definitions */

typedef unsigned long dword;

/* ---------- prototypes */

void utilization_check(void);
unsigned long construct_index_and_frame_designator(unsigned long index, unsigned long frame);
void deconstruct_index_and_frame_designator(unsigned long index_and_frame, unsigned long * out_index, unsigned long * out_frame);

/* ---------- globals */

unsigned char c_render_memory::CPU_pool[c_render_memory::k_CPU_pool_size];
bool c_render_memory::initialized;
long c_render_memory::CPU_pool_size;
long c_render_memory::CPU_pool_max_size_reached;
long c_render_memory::current_frame;

static long g_cpu_memory_pool_warning_threshold = c_render_memory::k_CPU_pool_warning_threshold;

/* ---------- public code */

void c_render_frame_memory::initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(59, !c_render_memory::initialized);

    memset(c_render_memory::CPU_pool, 0, c_render_memory::k_CPU_pool_size);
    c_render_memory::CPU_pool_max_size_reached = 0;
    c_render_memory::initialized = true;
}

void c_render_frame_memory::reset(void)
{
    assert_tag_debug_untracked_jul_11_2011(70, c_render_memory::initialized);

    c_render_memory::CPU_pool_size = 0;
    c_render_memory::current_frame = c_render_globals::get_frame_index();
}

long c_render_frame_memory::allocate(long size, e_render_frame_parameter parameter)
{
    long result = NONE;

    assert_tag_debug_untracked_jul_11_2011(82, c_render_memory::initialized);

    if (size % 4 != 0)
    {
        size += 4 - (size % 4);
    }

    if (bytes_remaining(parameter) > size)
    {
        result = construct_index_and_frame_designator(c_render_memory::CPU_pool_size, c_render_memory::current_frame);
        c_render_memory::CPU_pool_size += size;
        c_render_memory::CPU_pool_max_size_reached = (c_render_memory::CPU_pool_size > c_render_memory::CPU_pool_max_size_reached)
            ? c_render_memory::CPU_pool_size
            : c_render_memory::CPU_pool_max_size_reached;
        utilization_check();
    }

    return result;
}

void * c_render_frame_memory::get(long index)
{
    void * result = NULL;

    assert_tag_debug_untracked_jul_11_2011(112, c_render_memory::initialized);

    if (index != NONE)
    {
        unsigned long offset_in_bytes;
        unsigned long frame;
        deconstruct_index_and_frame_designator(index, &offset_in_bytes, &frame);
        assert_tag_debug_untracked_jul_11_2011(121, frame==(dword)(c_render_memory::current_frame&FRAME_BITS_LOOP_MASK));
        assert_tag_debug_untracked_jul_11_2011(122, offset_in_bytes>=0 && offset_in_bytes<c_render_memory::CPU_pool_size);
        result = &c_render_memory::CPU_pool[offset_in_bytes];
    }

    return result;
}

long c_render_frame_memory::bytes_remaining(e_render_frame_parameter parameter)
{
    long result = 0;

    assert_tag_debug_untracked_jul_11_2011(135, c_render_memory::initialized);

    result = c_render_memory::k_CPU_pool_size - c_render_memory::CPU_pool_size;
    if (parameter == _render_frame_parameter_default)
    {
        result -= c_render_memory::k_CPU_pool_reserved_size;
    }

    return result;
}

void c_render_frame_memory::memory_info(long * used_bytes, long * total_bytes, long * max_bytes_reached)
{
    *used_bytes = c_render_memory::CPU_pool_size;
    *total_bytes = c_render_memory::k_CPU_pool_size;
    *max_bytes_reached = c_render_memory::CPU_pool_max_size_reached;
}

/* ---------- private code */

void utilization_check(void)
{
    if (c_render_memory::CPU_pool_size > g_cpu_memory_pool_warning_threshold)
    {
        long passed_k = static_cast<long>(static_cast<float>(c_render_memory::CPU_pool_size) / 1024.0f);
        {
            c_datamine datamine(0, "CPU MEMORY POOL %d", 2, "rasterizer", "memory");
            datamine.add_long("passed K", passed_k);
        }
        g_cpu_memory_pool_warning_threshold = c_render_memory::CPU_pool_size + c_render_memory::k_CPU_pool_warning_increment;
    }
}

unsigned long construct_index_and_frame_designator(unsigned long index, unsigned long frame)
{
    assert_tag_debug_untracked_jul_11_2011(186, index>=0 && index<(1<<c_render_memory::k_CPU_pool_size_bits));

    frame = (frame & FRAME_BITS_LOOP_MASK) << c_render_memory::k_CPU_pool_size_bits;
    return frame | index;
}

void deconstruct_index_and_frame_designator(unsigned long index_and_frame, unsigned long * out_index, unsigned long * out_frame)
{
    *out_index = index_and_frame & ((1 << c_render_memory::k_CPU_pool_size_bits) - 1);
    *out_frame = (index_and_frame >> c_render_memory::k_CPU_pool_size_bits) & FRAME_BITS_LOOP_MASK;
}

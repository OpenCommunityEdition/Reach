#pragma once
#ifndef __RASTERIZER_XENON_MAIN_H__
#define __RASTERIZER_XENON_MAIN_H__

/* ---------- headers */

#include <xtl.h>
#include <d3d9.h>
#include <xgraphics.h>
#include "baselib\synchronized_value_windows.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_platform
{
    _platform_xenon = 0,
    _platform_pc = 1,
};

enum e_display_brightness
{
    _display_brightness_default = 0,
};

/* ---------- definitions */

struct s_model_skinning_matrix;
struct s_base_memory_information;

class c_gpu_scratch_buffer
{
public:
    bool initialize(void);
};

/* ---------- prototypes */

struct _D3DPRESENT_PARAMETERS_;
extern void get_presentation_parameters(_D3DPRESENT_PARAMETERS_ & presentation_parameters);
extern void command_buffers_initialize(Direct3D * direct3d);
extern long get_current_thread_index(void);
extern void debug_platform_memory_consumer(char const * name, char const * file, long line);
extern e_display_brightness global_preferences_get_display_brightness(void);
extern void main_loop_status_message(wchar_t const * message);
extern void rasterizer_occlusion_initialize(void);
extern void rasterizer_occlusion_dispose(void);
extern void rasterizer_set_target(short target, short source, bool resolve);
extern bool rasterizer_wait_complete(void);
extern bool rasterizer_dump_display_to_dds(char const * filename, bool downsampled);
extern unsigned short word_rgb_color_to_pixel16_565_pinned(word_rgb_color * color);
extern word_rgb_color pixel32_8_8_8_8_gamma2_to_word_rgb_color(unsigned long pixel);

/* ---------- globals */

extern c_interlocked_int32 g_thread_owning_device;
extern c_gpu_scratch_buffer g_gpu_scratch_buffer;
extern __declspec(thread) long g_registered_thread_index;

/* ---------- public code */

#endif // __RASTERIZER_XENON_MAIN_H__


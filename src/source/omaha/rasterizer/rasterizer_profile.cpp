#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_profile.cpp"

/* ---------- headers */

#include <xtl.h>
#include <pix.h>

#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\color_math.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_primitives.h"

/* ---------- constants */

static float const k_seconds_to_milliseconds = 1000.0f;

static char const * k_rasterizer_profile_element_descriptions[k_rasterizer_profile_element_count] =
{
    "total",
    "texaccum",
    "static lighting",
    "transparents",
    "lightmap shadow generate",
    "lightmap shadow apply",
    "dynamic light",
    "dynamic light shadow generate",
    "rain occlusion",
    "effects",
    "widgets",
    "game engine",
    "interface/hud",
    "occlusions",
    "debug",
    "distortions",
    "antialias",
    "patchy fog",
    "water",
    "single_pass_lighting",
};

static char const * k_rasterizer_profile_stall_descriptions[k_rasterizer_profile_stall_count] =
{
    "none",
    "primary overrun",
    "secondary overrun",
    "swap throttle",
    "block until idle",
    "block until not busy",
    "block on fence",
    "vertex shader release",
    "pixel shader release",
    "vertex buffer release",
    "vertex buffer lock",
    "index buffer release",
    "index buffer lock",
    "texture release",
    "texture lock",
    "command buffer release",
    "command buffer lock",
    "constant buffer release",
    "constant buffer lock",
};

/* ---------- definitions */

/* ---------- prototypes */

void rasterizer_profile_block_callback(unsigned long flags, D3DBLOCKTYPE block_type, float block_time, unsigned long callback_data);

/* ---------- globals */

bool g_rasterizer_profiler_single_callback_enabled = true;
static long k_auto_deactivation_frames = 30;

c_rasterizer_profile_globals g_rasterizer_profile_globals;

unsigned long g_rasterizer_profile_pix_colors[k_rasterizer_profile_element_count] =
{
    real_argb_color_to_pixel32(global_real_argb_black),
    real_argb_color_to_pixel32(global_real_argb_grey),
    real_argb_color_to_pixel32(global_real_argb_red),
    real_argb_color_to_pixel32(global_real_argb_green),
    real_argb_color_to_pixel32(global_real_argb_blue),
    real_argb_color_to_pixel32(global_real_argb_yellow),
    real_argb_color_to_pixel32(global_real_argb_cyan),
    real_argb_color_to_pixel32(global_real_argb_magenta),
    real_argb_color_to_pixel32(global_real_argb_pink),
    real_argb_color_to_pixel32(global_real_argb_lightblue),
    real_argb_color_to_pixel32(global_real_argb_orange),
    real_argb_color_to_pixel32(global_real_argb_purple),
    real_argb_color_to_pixel32(global_real_argb_aqua),
    real_argb_color_to_pixel32(global_real_argb_darkgreen),
    real_argb_color_to_pixel32(global_real_argb_salmon),
    real_argb_color_to_pixel32(global_real_argb_red),
};

/* ---------- public code */

__inline bool * c_rasterizer_profile_globals::get_frame_valid(long index)
{
    assert_tag_debug_untracked_jul_11_2011(46, index>=0&&index<k_max_cpu_frames_ahead_of_gpu);
    return &valid_frames[index];
}

void rasterizer_profile_initialize(void)
{
    g_rasterizer_profile_globals.initialize();
}

void rasterizer_profile_dispose(void)
{
}

void rasterizer_profile_initialize_for_new_map(void)
{
    g_rasterizer_profile_globals.initialize();
}

void rasterizer_profile_dispose_from_old_map(void)
{
}

void rasterizer_profile_frame_begin(void)
{
    float local_profile_element_ms[k_rasterizer_profile_element_count];

    g_rasterizer_profile_globals.increment_frame_reference();
    g_rasterizer_profile_globals.update_auto_deactivation();

    if (g_rasterizer_profile_globals.get_mode() != _rasterizer_profile_mode_none)
    {
        *g_rasterizer_profile_globals.get_frame_valid(g_rasterizer_profile_globals.get_current_frame_reference()) = false;
    }

    for (long profile_element_index = 0; profile_element_index < k_rasterizer_profile_element_count; profile_element_index++)
    {
        local_profile_element_ms[profile_element_index] = rasterizer_profile_get_element_elapsed_milliseconds(static_cast<e_rasterizer_profile_elements>(profile_element_index));

        s_gpu_time_profile * profile = c_rasterizer_profile_globals::get_element_profile(static_cast<e_rasterizer_profile_elements>(profile_element_index), g_rasterizer_profile_globals.get_current_frame_reference());
        profile->stop_watch.reset();
        profile->stop_watch.stop();
    }

    for (long block_element_index = 0; block_element_index < k_rasterizer_profile_stall_count; block_element_index++)
    {
        *c_rasterizer_profile_globals::get_element_block_time(static_cast<e_rasterizer_profile_stall_elements>(block_element_index), _block_time_stored_results_buffer_index) =
            *c_rasterizer_profile_globals::get_element_block_time(static_cast<e_rasterizer_profile_stall_elements>(block_element_index), _block_time_working_buffer_index);
        *c_rasterizer_profile_globals::get_element_block_time(static_cast<e_rasterizer_profile_stall_elements>(block_element_index), _block_time_working_buffer_index) = 0.0;
    }

    *g_rasterizer_profile_globals.get_block_time_total(_block_time_stored_results_buffer_index) =
        *g_rasterizer_profile_globals.get_block_time_total(_block_time_working_buffer_index);
    *g_rasterizer_profile_globals.get_block_time_total(_block_time_working_buffer_index) = 0.0;
}

void rasterizer_profile_frame_end(void)
{
    PIXAddNamedCounter(rasterizer_profile_get_element_elapsed_milliseconds(_rasterizer_profile_element_total), "GPU_work_ms");
}

void rasterizer_profile_update(void)
{
}

void rasterizer_profile_start_element_timer(e_rasterizer_profile_elements profile_element_index)
{
    g_rasterizer_profile_globals.toggle_element_timer(profile_element_index, static_cast<unsigned char>(g_rasterizer_profile_globals.get_current_frame_reference()), true);
}

void rasterizer_profile_stop_element_timer(e_rasterizer_profile_elements profile_element_index)
{
    g_rasterizer_profile_globals.toggle_element_timer(profile_element_index, static_cast<unsigned char>(g_rasterizer_profile_globals.get_current_frame_reference()), false);
}

void rasterizer_profile_set_mode(e_rasterizer_profile_modes mode)
{
    g_rasterizer_profile_globals.set_mode(mode);
}

float rasterizer_profile_get_element_elapsed_milliseconds(e_rasterizer_profile_elements profile_element_index)
{
    float milliseconds = 0.0f;
    s_gpu_time_profile * profile = c_rasterizer_profile_globals::get_element_profile(profile_element_index, g_rasterizer_profile_globals.get_last_frame_reference());
    milliseconds = c_stop_watch::cycles_to_seconds(profile->stop_time_cycles) * k_seconds_to_milliseconds;
    if (profile_element_index == _rasterizer_profile_element_total)
    {
        float idle_percent = (c_rasterizer::get_device()->GetCounter(D3DCOUNTER_FRAME_GPU_IDLE_PERCENT) > c_rasterizer::get_device()->GetCounter(D3DCOUNTER_FRAME_GPU_WASTED_PERCENT))
            ? c_rasterizer::get_device()->GetCounter(D3DCOUNTER_FRAME_GPU_WASTED_PERCENT)
            : c_rasterizer::get_device()->GetCounter(D3DCOUNTER_FRAME_GPU_IDLE_PERCENT);
        milliseconds -= (milliseconds * idle_percent) / 100.0f;
    }
    return milliseconds;
}

float rasterizer_profile_get_element_elapsed_block_milliseconds(e_rasterizer_profile_stall_elements profile_element_index)
{
    float milliseconds = static_cast<float>(*c_rasterizer_profile_globals::get_element_block_time(profile_element_index, _block_time_stored_results_buffer_index));
    return milliseconds;
}

float rasterizer_profile_get_block_total_time(void)
{
    return static_cast<float>(*g_rasterizer_profile_globals.get_block_time_total(_block_time_stored_results_buffer_index));
}

char const * rasterizer_profile_get_stall_name(long profile_stall_index)
{
    char const * result = "invalid";
    if (VALID_INDEX(profile_stall_index, NUMBEROF(k_rasterizer_profile_stall_descriptions)))
    {
        result = k_rasterizer_profile_stall_descriptions[profile_stall_index];
    }
    return result;
}

char const * rasterizer_profile_get_element_name(e_rasterizer_profile_elements profile_element_index)
{
    switch (g_rasterizer_profile_globals.get_mode())
    {
    case _rasterizer_profile_mode_overview:
        assert_tag_debug_untracked_jul_11_2011(320, profile_element_index>=0 && profile_element_index<k_rasterizer_profile_element_count);
        return k_rasterizer_profile_element_descriptions[profile_element_index];
        break;

    case _rasterizer_profile_mode_d3d_stalls:
        assert_tag_debug_untracked_jul_11_2011(326, profile_element_index>=0 && profile_element_index<k_rasterizer_profile_stall_count);
        return k_rasterizer_profile_stall_descriptions[profile_element_index];
        break;

    default:
        assert_tag_debug_untracked_jul_11_2011(331, !"unsupported mode");
        break;
    }

    return NULL;
}

void c_rasterizer_profile_globals::initialize(void)
{
    deactivation_countdown = 0;
    current_frame_index = 0;

    for (long profile_element_index = 0; profile_element_index < k_rasterizer_profile_element_count; profile_element_index++)
    {
        for (long frame_index = 0; frame_index < k_max_cpu_frames_ahead_of_gpu; frame_index++)
        {
            s_gpu_time_profile * profile = get_element_profile(static_cast<e_rasterizer_profile_elements>(profile_element_index), frame_index);
            profile->stop_time_cycles = 0;
            profile->stop_watch.reset();
        }
    }

    for (long frame_index = 0; frame_index < k_max_cpu_frames_ahead_of_gpu; frame_index++)
    {
        *get_frame_valid(frame_index) = true;
    }

    for (long block_element_index = 0; block_element_index < k_rasterizer_profile_stall_count; block_element_index++)
    {
        for (long buffer_index = 0; buffer_index < k_maximum_number_of_block_time_buffers; buffer_index++)
        {
            *get_element_block_time(static_cast<e_rasterizer_profile_stall_elements>(block_element_index), buffer_index) = 0.0;
        }
    }

    set_mode(_rasterizer_profile_mode_total_only);
    c_rasterizer::get_device()->SetBlockCallback(0, rasterizer_profile_block_callback);
}

s_gpu_time_profile * c_rasterizer_profile_globals::get_element_profile(e_rasterizer_profile_elements profile_element_index, long frame_reference)
{
    assert_tag_debug_untracked_jul_11_2011(385, profile_element_index>=0 && profile_element_index<k_rasterizer_profile_element_count);
    assert_tag_debug_untracked_jul_11_2011(386, frame_reference>=0 && frame_reference<k_max_cpu_frames_ahead_of_gpu);
    return &g_rasterizer_profile_globals.time_profiles[profile_element_index][frame_reference];
}

double * c_rasterizer_profile_globals::get_block_time_total(long block_buffer_index)
{
    assert_tag_debug_untracked_jul_11_2011(393, block_buffer_index>=0 && block_buffer_index<k_maximum_number_of_block_time_buffers);
    return &block_time_totals[block_buffer_index];
}

double * c_rasterizer_profile_globals::get_element_block_time(e_rasterizer_profile_stall_elements profile_element_index, long block_buffer_index)
{
    assert_tag_debug_untracked_jul_11_2011(401, profile_element_index>=0 && profile_element_index<k_rasterizer_profile_stall_count);
    assert_tag_debug_untracked_jul_11_2011(402, block_buffer_index>=0 && block_buffer_index<k_maximum_number_of_block_time_buffers);
    return &g_rasterizer_profile_globals.block_times[profile_element_index][block_buffer_index];
}

long c_rasterizer_profile_globals::get_last_frame_reference(void)
{
    bool found = false;
    long index = 0;
    assert_tag_debug_untracked_jul_11_2011(415, true);
    for (long frame_index = current_frame_index - 1 + k_max_cpu_frames_ahead_of_gpu; frame_index > current_frame_index - 1; frame_index--)
    {
        index = frame_index % k_max_cpu_frames_ahead_of_gpu;
        if (valid_frames[index])
        {
            found = true;
            break;
        }
    }

    return index;
}

e_rasterizer_profile_modes c_rasterizer_profile_globals::get_mode(void) const
{
    return profile_mode;
}

void c_rasterizer_profile_globals::set_mode(e_rasterizer_profile_modes mode)
{
    assert_tag_debug_untracked_jul_11_2011(441, mode>=0 && mode<k_rasterizer_profile_mode_count);
    profile_mode = mode;
    deactivation_countdown = k_auto_deactivation_frames;
}

long c_rasterizer_profile_globals::get_current_frame_reference(void) const
{
    return current_frame_index % k_max_cpu_frames_ahead_of_gpu;
}

void c_rasterizer_profile_globals::increment_frame_reference(void)
{
    current_frame_index = (current_frame_index + 1) % k_max_cpu_frames_ahead_of_gpu;
}

void c_rasterizer_profile_globals::update_auto_deactivation(void)
{
    if (profile_mode != _rasterizer_profile_mode_none)
    {
        if (deactivation_countdown > 0)
        {
            deactivation_countdown--;
        }
        if (deactivation_countdown == 0)
        {
            if (g_rasterizer_profiler_single_callback_enabled)
            {
                set_mode(_rasterizer_profile_mode_total_only);
            }
            else
            {
                set_mode(_rasterizer_profile_mode_none);
            }
        }
    }
}

void c_rasterizer_profile_globals::toggle_element_timer(e_rasterizer_profile_elements profile_element_index, unsigned char frame_reference, bool start_timer)
{
    if (get_mode() != _rasterizer_profile_mode_none &&
        (get_mode() != _rasterizer_profile_mode_total_only || profile_element_index == _rasterizer_profile_element_total))
    {
        assert_tag_debug_untracked_jul_11_2011(495, profile_element_index>=0 && profile_element_index<k_rasterizer_profile_element_count);

        unsigned long context = ((static_cast<long>(profile_element_index) & 0x7FFF | (start_timer ? 0x8000 : 0)) << 16) | (frame_reference & 0x7FFF);

        assert_tag_debug_untracked_jul_11_2011(498, c_rasterizer::get_device()!=NULL);

        c_rasterizer::get_device()->SetPredication(D3DPRED_ALL_Z | D3DPRED_ALL_RENDER);
        c_rasterizer::get_device()->InsertCallback(D3DCALLBACK_IDLE, frame_time_callback, context);
        c_rasterizer::get_device()->SetPredication(0);
    }
}

void c_rasterizer_profile_globals::frame_time_callback(unsigned long context)
{
    short top = static_cast<short>(context >> 16);
    short bottom = static_cast<short>(context & 0xFFFF);
    long profile_element_index = top & 0x7FFF;
    bool start_watch = TEST_BIT(top, 15) != 0;
    long frame_reference = bottom & 0x7FFF;

    s_gpu_time_profile * profile = get_element_profile(static_cast<e_rasterizer_profile_elements>(profile_element_index), frame_reference);
    if (start_watch)
    {
        profile->stop_watch.start();
    }
    else
    {
        profile->stop_time_cycles = profile->stop_watch.hold();
        *g_rasterizer_profile_globals.get_frame_valid(frame_reference) = true;
    }
}

void rasterizer_profile_block_callback(unsigned long flags, D3DBLOCKTYPE block_type, float duration, unsigned long callback_data)
{
    if (block_type >= 0 && block_type < k_rasterizer_profile_stall_count)
    {
        double * element_time = c_rasterizer_profile_globals::get_element_block_time(static_cast<e_rasterizer_profile_stall_elements>(block_type), _block_time_working_buffer_index);
        *element_time += duration;
        double * total_time = g_rasterizer_profile_globals.get_block_time_total(_block_time_working_buffer_index);
        *total_time += duration;
        profiler_notify_gpu_stall_time(block_type, duration);
    }
}

/* ---------- private code */

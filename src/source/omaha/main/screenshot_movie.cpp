/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\main\\screenshot_movie.cpp"

#include <ppcintrinsics.h>

#include "omaha\main\screenshot_movie.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\game\game_time.h"
#include "omaha\main\main_screenshot.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

static s_movie_globals movie_globals;

/* ---------- public code */

void movie_record_distributed(short frame_rate, long seconds_to_record, short movie_screen_size_multiple, long mod_count, long mod_index)
{
    movie_record(
        frame_rate,
        static_cast<float>(seconds_to_record),
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_x * movie_screen_size_multiple),
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_y * movie_screen_size_multiple));
    movie_globals.recording_frame_mod_count = MAX(mod_count, 1);
    movie_globals.recording_frame_mod_index = PIN(mod_index, 0, movie_globals.recording_frame_mod_count);
    movie_globals.distributed_recording = true;
}

void movie_record(short frame_rate, float seconds_to_record, short width, short height)
{
    assert_tag_debug_untracked_jul_11_2011(61, !movie_globals.in_progress);

    directory_create_or_delete_contents("movie");
    if (init_screenshot(width, height, ""))
    {
        movie_globals.recording_frame_index = 0;
        movie_globals.recording_dt = frame_rate == 0
            ? game_tick_length()
            : 1.0f / static_cast<float>(frame_rate);
        movie_globals.recording_start_tick = game_time_get();
        movie_globals.recording_stop_tick = game_time_get() + game_seconds_to_ticks_round(seconds_to_record);
        movie_globals.distributed_recording = false;
        __lwsync();
        movie_globals.in_progress = true;
        game_time_set_speed(1.0f);
    }
}

void movie_stop(void)
{
    movie_globals.in_progress = false;
}

bool movie_recording(void)
{
    return movie_globals.in_progress;
}

bool movie_record_this_frame(void)
{
    return movie_recording()
        && (!movie_globals.distributed_recording
            || movie_globals.recording_frame_index % movie_globals.recording_frame_mod_count == movie_globals.recording_frame_mod_index);
}

float movie_recording_timestep(void)
{
    return movie_recording() ? movie_globals.recording_dt : 0.0f;
}

bool movie_advance_frame(void)
{
    bool result = false;
    if (movie_recording())
    {
        movie_globals.recording_frame_index++;
        if (movie_globals.recording_stop_tick <= game_time_get())
        {
            movie_stop();
        }
        else
        {
            result = true;
        }
    }
    return result;
}

void movie_build_filename(char * filename, long max_filename_length)
{
    long directory_index = movie_globals.recording_frame_index / 2048 * 2048;

    c_debug_output_path debug_output_path;
    csnzprintf(
        filename,
        static_cast<size_t>(max_filename_length),
        "%s%s\\frames%06d\\frame%06d.tif",
        debug_output_path.get_root(),
        "movie",
        directory_index,
        movie_globals.recording_frame_index);
}

/* ---------- private code */

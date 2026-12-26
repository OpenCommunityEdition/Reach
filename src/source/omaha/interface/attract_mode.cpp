/* ---------- headers */

#include "omaha\interface\attract_mode.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\bink\bink_playback.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\user_interface.h"
#include "omaha\math\random_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\sound_manager.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

enum
{
    k_bink_attract_mode_refresh_rate_hertz = 60,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static unsigned long g_attract_mode_countdown_timer = 0;
static bool g_should_music_be_playing = true;

/* ---------- public code */

bool attract_mode_should_start(void)
{
    bool result = false;
    return result;
}

bool attract_mode_should_music_be_playing(void)
{
    return g_should_music_be_playing;
}

void attract_mode_set_countdown_length(long countdown_length)
{
    generate_event(_event_warning, "ui: attract_mode_set_countdown_length() no longer does anything");
}

void attract_mode_start(void)
{
    static e_movie_type last_attract_movie = k_no_movie;

    e_movie_type next_attract_movie;
    if (last_attract_movie == k_no_movie)
    {
        next_attract_movie = static_cast<e_movie_type>(_random_range(get_local_random_seed_address(), 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\attract_mode.cpp", 116, 0, k_attract_mode_movie_count));
    }
    else
    {
        long increment = _random_range(get_local_random_seed_address(), 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\attract_mode.cpp", 120, 1, k_attract_mode_movie_count);
        next_attract_movie = static_cast<e_movie_type>((last_attract_movie + increment) % k_attract_mode_movie_count);
    }

    if (next_attract_movie < _bink_attract1_movie || next_attract_movie >= k_attract_mode_movie_count)
    {
        generate_event(_event_warning, "selected invalid attract mode movie");
        next_attract_movie = _bink_attract1_movie;
    }

    last_attract_movie = next_attract_movie;

    {
        c_static_string<256> movie_path;
        if (attract_mode_get_built_in_movie_path(next_attract_movie, &movie_path))
        {
            bink_playback_start(
                movie_path,
                NONE,
                FLAG(_bink_playback_button_click_stops_movie_bit) |
                FLAG(_bink_playback_prevent_events_to_ui_bit) |
                FLAG(_bink_playback_dont_render_ui_bit) |
                FLAG(_bink_playback_full_screen_bit));
        }
    }

    if (!bink_playback_active())
    {
        attract_mode_reset_timer();
    }
}

void game_end_credits_start(void)
{
    sound_stop_all(0);

    c_static_string<256> movie_path;
    if (attract_mode_get_built_in_movie_path(_bink_outro_movie, &movie_path))
    {
        bink_playback_start(
            movie_path,
            NONE,
            FLAG(_bink_playback_button_click_stops_movie_bit) |
            FLAG(_bink_playback_prevent_events_to_ui_bit) |
            FLAG(_bink_playback_dont_render_ui_bit) |
            FLAG(_bink_playback_full_screen_bit) |
            FLAG(_bink_playback_return_to_main_menu_when_finished_bit));
    }
}

void attract_mode_reset_timer(void)
{
    g_attract_mode_countdown_timer = user_interface_milliseconds();
}

bool attract_mode_get_built_in_movie_path(e_movie_type movie, c_static_string<256> * out_fullpath)
{
    bool success = false;

    assert_decomp(movie>=0 && movie<k_bink_movie_count, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\attract_mode.cpp", 189);
    assert_decomp(out_fullpath, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\attract_mode.cpp", 190);

    switch (movie)
    {
    case _bink_intro_movie:
        success = attract_mode_get_movie_path("intro", out_fullpath);
        break;
    case _bink_outro_movie:
        success = attract_mode_get_movie_path("credits", out_fullpath);
        break;
    case _bink_story_movie:
        success = attract_mode_get_movie_path("story", out_fullpath);
        break;
    case _bink_attract1_movie:
        success = attract_mode_get_movie_path("attract_1", out_fullpath);
        break;
    case _bink_attract2_movie:
        success = attract_mode_get_movie_path("attract_2", out_fullpath);
        break;
    case _bink_attract3_movie:
        success = attract_mode_get_movie_path("attract_3", out_fullpath);
        break;
    default:
        do { if (!assert_handle("unreachable", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\attract_mode.cpp", 213)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
        break;
    }

    return success;
}

bool attract_mode_get_movie_path(char const * movie_name, c_static_string<256> * out_fullpath)
{
    assert_decomp(out_fullpath, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\attract_mode.cpp", 224);
    assert_decomp(movie_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\attract_mode.cpp", 225);

    bool success = true;
    out_fullpath->print("d:\\bink\\%s_%d.bik", movie_name, k_bink_attract_mode_refresh_rate_hertz);
    if (true)
    {
    }
    else if (success)
    {
        s_file_reference movie_file;
        if (!file_exists(file_reference_create_from_path(&movie_file, *out_fullpath, false)))
        {
            generate_event(_event_status, "bink movie '%s' does not exist", out_fullpath->get_string());
            success = false;
        }
    }

    return success;
}

/* ---------- private code */

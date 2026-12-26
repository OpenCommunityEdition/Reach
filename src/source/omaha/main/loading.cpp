/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\main\\loading.cpp"

#include "omaha\main\loading.h"

#include <math.h>
#include <string.h>

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\bink\bink_playback.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\cseries\progress.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\levels.h"
#include "omaha\main\main.h"
#include "omaha\main\main_game.h"
#include "omaha\main\main_render.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\rasterizer\rasterizer_loading_screen.h"
#include "omaha\shell\shell.h"
#include "omaha\shell\shell_xenon.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);
static float const k_longer_than_instant_event_duration = (1.0f / 30.0f) * (1.0f + k_real_epsilon);

/* ---------- definitions */

/* ---------- prototypes */

extern bool string_is_not_empty(char const * string);

static char * get_next_scenario_path(char * path, long maximum_characters);
static void main_loading_progress_new(char const * description, void * user_data);
static void main_loading_progress_update(char const * description, char const * optional_description, long progress, void * user_data);
static void main_loading_progress_done(char const * description, void * user_data);

/* ---------- globals */

bool disable_progress_screen = false;
static bool g_use_ship_loading_screen = false;
static t_tag_progress_callback g_old_tag_progress_callback = NULL;
static loading_globals_definition loading_globals;

/* ---------- public code */

void main_loading_initialize(void)
{
    progress_callbacks callbacks;
    memset(&callbacks, 0, sizeof(callbacks));

    callbacks.new_proc = &main_loading_progress_new;
    callbacks.update_proc = &main_loading_progress_update;
    callbacks.done_proc = &main_loading_progress_done;

    progress_set_default_callbacks(&callbacks);
    loading_globals.progress_valid = false;
}

void main_loading_enable_spinner(bool enable)
{
    loading_globals.spinner_enabled = enable;
}

void main_loading_idle(void)
{
}

bool main_loading_is_idle(void)
{
    bool idle = true;
    if (cache_files_copy_in_progress())
    {
        idle = false;
    }
    return idle;
}

bool cache_files_copy_in_progress(void)
{
    return false;
}

void main_loading_dispose(void)
{
    loading_globals.progress_valid = false;
    progress_set_default_callbacks(NULL);
}

bool main_load_map_with_insertion_point(short campaign_insertion_point_index, char const * map_name, enum e_map_load_type map_load_type)
{
    (void)campaign_insertion_point_index;
    (void)map_name;
    (void)map_load_type;

    bool success = true;
    return success;
}

bool main_load_map(char const * map_name, enum e_map_load_type map_load_type)
{
    return main_load_map_with_insertion_point(NONE, map_name, map_load_type);
}

enum e_map_load_status main_load_map_status_with_insertion_point(short campaign_insertion_point_index, char const * map_name)
{
    (void)campaign_insertion_point_index;
    (void)map_name;

    e_map_load_status load_status = _map_load_status_none;
    load_status = _map_load_status_loaded;
    return load_status;
}

enum e_map_load_status main_load_map_status(char const * map_name)
{
    return main_load_map_status_with_insertion_point(NONE, map_name);
}

bool main_load_next_map_loading(void)
{
    bool next_map_loading = false;
    char next_map_path[256];
    get_next_scenario_path(next_map_path, NUMBEROF(next_map_path));

    if (next_map_path[0] != '\0')
    {
        e_map_load_status map_load_status = main_load_map_status(next_map_path);
        if (map_load_status <= _map_load_status_waiting_for_load)
        {
            next_map_loading = true;
        }
        else if (map_load_status == _map_load_status_load_failed)
        {
            next_map_loading = true;
        }
        else
        {
            next_map_loading = false;
        }
    }

    return next_map_loading;
}

static char * get_next_scenario_path(char * path, long maximum_characters)
{
    s_game_options const * options = game_options_get();
    path[0] = '\0';

    if (options != NULL && options->game_mode == _game_mode_campaign)
    {
        e_campaign_id campaign_id = options->campaign_id;
        e_map_id map_id = options->map_id;

        if (campaign_id == k_campaign_id_none)
        {
            campaign_id = levels_get_campaign_id_from_path(options->scenario_path);
        }

        if (campaign_id != k_campaign_id_none)
        {
            e_map_id next_campaign_map_id = levels_get_campaign_next_map_id(campaign_id, map_id);
            if (next_campaign_map_id != NONE)
            {
                s_level_datum level_data;
                if (levels_try_and_get_campaign_map(next_campaign_map_id, &level_data))
                {
                    csstrnzcpy(path, level_data.scenario_file, maximum_characters);
                }
            }
        }
    }

    return path;
}

bool main_blocking_load_in_progress(float * out_progress)
{
    bool blocking_load_in_progress = false;

    if (out_progress != NULL)
    {
        *out_progress = 1.0f;
    }

    return blocking_load_in_progress;
}

float main_load_map_loading_progress(enum e_scenario_type scenario_type, short campaign_insertion_point_index, char const * map_name)
{
    (void)scenario_type;
    (void)campaign_insertion_point_index;
    (void)map_name;

    float loading_progress = 1.0f;
    return loading_progress;
}

void main_tag_load_begin(enum e_game_mode game_mode, long zone_set_index, char const * map_or_zone_name)
{
#line 877
    assert_tag_debug_untracked_jul_11_2011(877, map_or_zone_name);
    assert_tag_debug_untracked_jul_11_2011(878, !loading_globals.tag_load_in_progress);

    tag_load_missing_tags_reset();
    loading_globals.tag_load_in_progress = true;
    loading_globals.tag_load_start_milliseconds = system_milliseconds();

    if (game_mode != static_cast<e_game_mode>(5))
    {
        loading_globals.zone_set_index = zone_set_index;
        csstrnzcpy(loading_globals.map_or_zone_name, map_or_zone_name, NUMBEROF(loading_globals.map_or_zone_name));
        loading_globals.tag_load_progress_start_milliseconds = system_milliseconds();
        loading_globals.tag_load_progress_last_milliseconds = 0;
        g_old_tag_progress_callback = tag_set_progress_callback(&main_tag_load_progress);
    }
}

void main_tag_load_end(void)
{
#line 902
    assert_tag_debug_untracked_jul_11_2011(902, loading_globals.tag_load_in_progress);

    tag_set_progress_callback(g_old_tag_progress_callback);
    g_old_tag_progress_callback = NULL;

    if (false)
    {
        long elapsed_milliseconds = static_cast<long>(system_milliseconds() - loading_globals.tag_load_start_milliseconds);
        assert_tag_debug_untracked_jul_11_2011(910, true);
        generate_event(
            _event_warning,
            "map loaded in %d.%d%d%d seconds",
            elapsed_milliseconds / 1000,
            (elapsed_milliseconds / 100) % 10,
            (elapsed_milliseconds / 10) % 10,
            elapsed_milliseconds % 10);
    }

    if (shell_application_type() == _shell_application_tool)
    {
        tag_load_missing_tags_report();
    }

    loading_globals.tag_load_in_progress = false;
}

void main_tag_load_progress(unsigned long group_tag, char const * name)
{
    loading_globals.tag_load_progress_group_tag = group_tag;
    loading_globals.tag_load_progress_name.set(name);
    main_loop_pregame();

    if (g_old_tag_progress_callback != NULL)
    {
        g_old_tag_progress_callback(group_tag, name);
    }
}

static void main_loading_progress_new(char const * description, void * user_data)
{
    (void)user_data;

    loading_globals.progress_string.print("%s...|n", description);
    loading_globals.progress_valid = true;
    main_loop_pregame();
}

static void main_loading_progress_update(char const * description, char const * optional_description, long progress, void * user_data)
{
    (void)user_data;

    loading_globals.progress_string.print("%s... %2d%c|n", description, progress, '%');
    if (optional_description != NULL)
    {
        loading_globals.progress_string.append_print("    %s", optional_description);
    }

    loading_basic_progress_update_fraction(static_cast<float>(progress) / 100.0f);
    main_loop_pregame();
}

static void main_loading_progress_done(char const * description, void * user_data)
{
    (void)user_data;

    if (!loading_globals.progress_valid)
    {
        generate_event(_event_warning, "system: someone called main_loading_progress_done without calling main_loading_progress_start!");
    }

    loading_globals.progress_string.print("%s... done|n", description);
    main_loop_pregame();
    loading_globals.progress_valid = false;
}

bool loading_will_use_ship_loading_screen(void)
{
    return g_use_ship_loading_screen;
}

void main_tag_sync_begin(void)
{
    loading_globals.tag_sync_in_progress = true;
}

void main_tag_sync_end(void)
{
    loading_globals.tag_sync_in_progress = false;
}

enum e_main_pregame_frame main_loading_get_loading_status(class c_static_wchar_string<12288> * loading_progress_string)
{
    unsigned long frame_index;
    e_main_pregame_frame result = _main_pregame_frame_none;

    if (bink_playback_active())
    {
        result = _main_pregame_frame_normal;
    }
    else if (disable_progress_screen)
    {
        result = _main_pregame_frame_none;
    }
    else if (main_loading_actually_using_shipping_loading_screen())
    {
        result = _main_pregame_frame_loading_screen;
    }
    else if (!g_use_ship_loading_screen && (loading_globals.tag_load_in_progress || loading_globals.progress_valid || loading_globals.spinner_enabled))
    {
        wchar_t const * const k_spinner_chars[3] = { L"/", L"-", L"\\" };
        frame_index = (system_milliseconds() * 8 / 1000) % 3;
        result = _main_pregame_frame_loading_debug;

        if (result == _main_pregame_frame_loading_debug && loading_globals.tag_load_in_progress)
        {
            unsigned long now = system_milliseconds();
            if (now < loading_globals.tag_load_progress_last_milliseconds + 250 &&
                loading_globals.tag_load_progress_group_tag != 'scnr' &&
                loading_globals.tag_load_progress_group_tag != 'sbsp')
            {
                result = _main_pregame_frame_none;
            }
            else
            {
                loading_globals.tag_load_progress_last_milliseconds = now;
                frame_index = (loading_globals.spinner_frame + 1) % 3;
                loading_globals.spinner_frame = frame_index;
            }
        }

        if (result == _main_pregame_frame_loading_debug &&
            game_in_progress() &&
            !loading_globals.tag_sync_in_progress &&
            !loading_globals.tag_load_in_progress)
        {
            result = _main_pregame_frame_none;
        }

        if (result == _main_pregame_frame_loading_debug)
        {
            if (loading_progress_string != NULL)
            {
                loading_progress_string->append_print(L"%s|n", k_spinner_chars[frame_index]);
            }

            if (string_is_not_empty(loading_globals.map_or_zone_name))
            {
                if (loading_globals.zone_set_index == NONE)
                {
                    if (loading_progress_string != NULL)
                    {
                        loading_progress_string->append_print(L"loading scenario %S...", loading_globals.map_or_zone_name);
                    }
                }
                else
                {
                    if (loading_progress_string != NULL)
                    {
                        loading_progress_string->append_print(L"loading ZONE SET #%d %S...", loading_globals.zone_set_index, loading_globals.map_or_zone_name);
                    }
                }
            }

            if (loading_progress_string != NULL)
            {
                loading_progress_string->append_print(L"|n");
            }

            if (string_is_not_empty(loading_globals.tag_load_progress_name))
            {
                s_tag_group const * tag_group = tag_group_get(loading_globals.tag_load_progress_group_tag);
                if (loading_progress_string != NULL)
                {
                    loading_progress_string->append_print(
                        L"%S.%S",
                        loading_globals.tag_load_progress_name.get_string(),
                        tag_group != NULL ? tag_group->name : "<unknown>");
                }
            }

            if (loading_progress_string != NULL)
            {
                loading_progress_string->append_print(L"|n");
            }

            if (loading_globals.basic_progress_enabled)
            {
                loading_progress_string->append_print(
                    L"basic loading progress: %%%d|n",
                    static_cast<long>(loading_globals.basic_progress_fraction * 100.0f));
            }

            if (!loading_globals.status_string.is_empty())
            {
                loading_progress_string->append_print(L"%S|n", loading_globals.status_string.get_string());
            }

            if (loading_globals.progress_valid && string_is_not_empty(loading_globals.progress_string))
            {
                if (loading_progress_string != NULL)
                {
                    loading_progress_string->append_print(L"%S", loading_globals.progress_string.get_string());
                }
            }
            else
            {
                if (loading_progress_string != NULL)
                {
                    loading_progress_string->append_print(L"|n");
                }
            }

            if (loading_progress_string != NULL)
            {
                long const k_buffer_size = 2048;
                long const k_event_count = 32;
                s_static_string<k_buffer_size> recent_events;
                events_get_recent(k_event_count, recent_events.max_length(), recent_events.get_buffer());
                loading_progress_string->append_print(L"|n|n%S", recent_events.get_string());
            }
        }
    }

    return result;
}

bool main_loading_actually_using_shipping_loading_screen(void)
{
    return loading_globals.basic_progress_enabled && g_use_ship_loading_screen;
}

void loading_basic_progress_enable(char const * map_name, long zone_set_index)
{
#line 1246
    assert_tag_debug_untracked_jul_11_2011(1246, !loading_globals.basic_progress_enabled);

    loading_globals.blocking_map_name = map_name;
    loading_globals.blocking_zone_set_index = zone_set_index;
    loading_globals.basic_progress_enabled = true;
    loading_globals.basic_progress_sizes_valid = false;
    loading_globals.basic_progress_phase = _basic_loading_phase_none;
    memset(loading_globals.basic_progress_maximum_bytes, 0, sizeof(loading_globals.basic_progress_maximum_bytes));
    memset(loading_globals.basic_progress_current_bytes, 0, sizeof(loading_globals.basic_progress_current_bytes));
    loading_globals.basic_progress_fraction = 0.0f;
}

void loading_basic_progress_update_phase_sizes(void)
{
    if (loading_globals.basic_progress_enabled && !loading_globals.basic_progress_sizes_valid)
    {
        unsigned long resource_size_hdd;
        unsigned long resource_size_dvd;
        unsigned long tags_size;

        loading_globals.basic_progress_sizes_valid = cache_files_get_file_progress_sizes(
            loading_globals.blocking_map_name,
            loading_globals.blocking_zone_set_index,
            &tags_size,
            &resource_size_hdd,
            &resource_size_dvd);

        if (loading_globals.basic_progress_sizes_valid)
        {
            loading_globals.basic_progress_maximum_bytes[_basic_loading_phase_tags] = static_cast<float>(tags_size);
            loading_globals.basic_progress_current_bytes[_basic_loading_phase_tags] = static_cast<float>(tags_size);
            loading_globals.basic_progress_maximum_bytes[_basic_loading_phase_resources] = static_cast<float>(shell_has_utility_drive() ? resource_size_hdd : resource_size_dvd);
            loading_globals.basic_progress_current_bytes[_basic_loading_phase_resources] = static_cast<float>(shell_has_utility_drive() ? resource_size_hdd : resource_size_dvd);
        }
    }
}

bool cache_files_get_file_progress_sizes(char const * map_name, long zone_set_index, unsigned long * out_tag_size, unsigned long * out_resource_size_hdd, unsigned long * out_resource_size_dvd)
{
    (void)map_name;
    (void)zone_set_index;
    (void)out_tag_size;
    (void)out_resource_size_hdd;
    (void)out_resource_size_dvd;

    return false;
}

void loading_basic_progress_phase_begin(enum e_basic_loading_phase phase, unsigned long total_size)
{
    if (loading_globals.basic_progress_enabled)
    {
#line 1291
        assert_tag_debug_untracked_jul_11_2011(1291, loading_globals.basic_progress_phase==_basic_loading_phase_none);
        assert_tag_debug_untracked_jul_11_2011(1292, VALID_INDEX(phase, k_basic_loading_phase_count));

        loading_globals.basic_progress_phase = phase;
        loading_basic_progress_update_size(total_size);
    }
}

void loading_basic_progress_update_size(unsigned long bytes_remaining)
{
    loading_basic_progress_update_phase_sizes();

    if (loading_globals.basic_progress_enabled &&
        loading_globals.basic_progress_sizes_valid &&
        VALID_INDEX(loading_globals.basic_progress_phase, k_basic_loading_phase_count))
    {
        float const k_dvd_estimated_read_rate = 8.0f * 1024.0f * 1024.0f;
        float const k_hdd_estimated_read_rate = 16.0f * 1024.0f * 1024.0f;
        float const k_phase_rates[k_basic_loading_phase_count][2] =
        {
            { 0.0f, k_dvd_estimated_read_rate },
            { k_dvd_estimated_read_rate, k_hdd_estimated_read_rate },
            { k_dvd_estimated_read_rate, k_hdd_estimated_read_rate },
        };
        float estimated_total_remaining_time = 0.0f;
        float estimated_current_remaining_time = 0.0f;

        loading_globals.basic_progress_maximum_bytes[loading_globals.basic_progress_phase] = MAX(
            static_cast<float>(bytes_remaining),
            loading_globals.basic_progress_maximum_bytes[loading_globals.basic_progress_phase]);
        loading_globals.basic_progress_current_bytes[loading_globals.basic_progress_phase] = static_cast<float>(bytes_remaining);

        for (long phase_index = 0; phase_index < k_basic_loading_phase_count; phase_index++)
        {
            float phase_rate = k_phase_rates[phase_index][shell_has_utility_drive()];
            estimated_total_remaining_time += loading_globals.basic_progress_maximum_bytes[phase_index] / phase_rate;
            estimated_current_remaining_time += loading_globals.basic_progress_current_bytes[phase_index] / phase_rate;
        }

        loading_globals.basic_progress_fraction = (estimated_total_remaining_time > k_real_epsilon)
            ? (1.0f - (estimated_current_remaining_time / estimated_total_remaining_time))
            : 0.0f;
    }
}

void loading_basic_progress_update_fraction(float progress_fraction)
{
    if (loading_globals.basic_progress_enabled &&
        VALID_INDEX(loading_globals.basic_progress_phase, k_basic_loading_phase_count))
    {
#line 1348
        assert_tag_debug_untracked_jul_11_2011(1348, IN_RANGE_INCLUSIVE(progress_fraction, 0.0f, 1.0f));

        loading_basic_progress_update_size(static_cast<unsigned long>((1.0f - progress_fraction) * loading_globals.basic_progress_maximum_bytes[loading_globals.basic_progress_phase]));
    }
}

void loading_basic_progress_phase_end(void)
{
    if (loading_globals.basic_progress_enabled)
    {
#line 1361
        assert_tag_debug_untracked_jul_11_2011(1361, VALID_INDEX(loading_globals.basic_progress_phase, k_basic_loading_phase_count));

        loading_basic_progress_update_size(0);
        loading_globals.basic_progress_phase = _basic_loading_phase_none;
    }
}

void loading_basic_progress_complete(void)
{
#line 1373
    assert_tag_debug_untracked_jul_11_2011(1373, loading_globals.basic_progress_enabled);

    loading_globals.basic_progress_phase = _basic_loading_phase_none;
    memset(loading_globals.basic_progress_current_bytes, 0, sizeof(loading_globals.basic_progress_current_bytes));
    loading_globals.basic_progress_fraction = 1.0f;
}

void loading_basic_progress_disable(void)
{
#line 1385
    assert_tag_debug_untracked_jul_11_2011(1385, loading_globals.basic_progress_enabled);

    loading_globals.basic_progress_enabled = false;
    loading_globals.blocking_map_name = NULL;
}

bool loading_basic_progress_enabled(void)
{
    return loading_globals.basic_progress_enabled;
}

bool loading_basic_progress_keep_pumping(void)
{
    return (main_loading_actually_using_shipping_loading_screen() || c_rasterizer_loading_screen::active()) &&
        !c_rasterizer_loading_screen::start_or_update_fade_out(true);
}

void loading_basic_progress_force_cleanup(void)
{
    c_rasterizer_loading_screen::stop();
}

float loading_basic_progress_get(void)
{
#line 1416
    assert_tag_debug_untracked_jul_11_2011(1416, loading_globals.basic_progress_enabled);

    return loading_globals.basic_progress_fraction;
}

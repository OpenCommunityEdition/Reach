/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\camera\director.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\data_mining\data_mine_usability.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\effects\effects.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine_events.h"
#include "omaha\game\game_save.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\hs\hs_runtime.h"
#include "omaha\items\items.h"
#include "omaha\items\projectiles.h"
#include "omaha\main\main.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\render\render_debug.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_save.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void game_save(long save_priority);
static bool game_safe_to_save_internal(bool force_quiet);
static bool not_enough_time_since_last_save(void);

/* ---------- globals */

char const * g_failure_reason_strings[k_game_save_failure_reason_count] =
{
    "_game_save_failure_reason_none",
    "_not_enough_time_since_last_save",
    "_game_allegiance_betrayal_exists",
    "_ai_enemies_can_see_player",
    "_dangerous_projectiles_near_player",
    "_dangerous_items_near_player",
    "_dangerous_effects_near_player",
    "_any_unit_is_dangerous",
    "_players_any_are_in_the_air",
    "_players_any_are_near_death",
    "_players_any_are_dead",
    "_players_any_are_in_the_soft_kill_volume",
    "_game_is_lost",
    "_vehicle_moving_near_any_player",
    "_vehicle_about_to_detonate_near_any_player",
    "_player_is_reading_terminal",
    "_hs_runtime_nondeterministic_threads_running"
};

bool debug_game_save;
t_restricted_allocation_manager<1, 0, 0, &__tls_set_g_game_save_globals_allocator> g_game_save_globals_allocator;
__declspec(thread) s_game_save_globals * g_game_save_globals;

/* ---------- private variables */

static float const k_safe_to_save_retry_time = 0.33f;
static float const k_safe_to_save_maximum_time = 8.0f;
static float const k_minimum_time_between_game_saves = 10.0f;

/* ---------- public code */

void __tls_set_g_game_save_globals_allocator(void * new_address)
{
    g_game_save_globals = static_cast<s_game_save_globals *>(new_address);
}

void game_save_initialize(void)
{
    g_game_save_globals = static_cast<s_game_save_globals *>(
        g_game_save_globals_allocator.reserve_memory("game save globals", NULL, sizeof(s_game_save_globals), 0));
}

void game_save_dispose(void)
{
}

void game_save_initialize_for_new_map(void)
{
    memset(g_game_save_globals, 0, sizeof(s_game_save_globals));
    g_game_save_globals->unsafe_object_index = NONE;
    g_game_save_globals->time_of_last_game_save = NONE;
    g_game_save_globals->last_failure_reason = _game_save_failure_reason_none;
    game_save_cancel();
}

void game_save_dispose_from_old_map(void)
{
}

bool game_safe_to_save(void)
{
    bool safe = game_safe_to_save_internal(false);
    return safe;
}

bool game_safe_to_speak(void)
{
    long dangerous_object_index = NONE;

    if (!dangerous_projectiles_near_player(&dangerous_object_index)
        && !players_any_are_dead())
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool game_all_quiet(void)
{
    long dangerous_object_index = NONE;

    if (!dangerous_projectiles_near_player(&dangerous_object_index)
        && !dangerous_items_near_player(&dangerous_object_index)
        && !dangerous_effects_near_player()
        && !any_unit_is_dangerous(&dangerous_object_index)
        && !ai_enemies_can_see_player(&dangerous_object_index))
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool game_saving(void)
{
    bool game_save_pending = g_game_save_globals->save_priority != _game_save_priority_none;
    bool result = main_save_map_pending() || game_save_pending;
    return result;
}

void game_save_cancel(void)
{
    if (debug_game_save)
    {
        output_message("game save cancelled");
    }

    g_game_save_globals->save_priority = _game_save_priority_none;
}

void game_save_cinematic_skip(void)
{
    if (debug_game_save)
    {
        output_message("beginning cinematic skip game save");
    }

    game_save(_game_save_priority_cinematic_skip);
}

void game_save_immediate(void)
{
    if (debug_game_save)
    {
        output_message("beginning immediate game save");
    }

    game_save(_game_save_priority_immediate);
}

void game_save_no_timeout(void)
{
    if (debug_game_save)
    {
        output_message("beginning no-timeout game save");
    }

    game_save(_game_save_priority_no_timeout);
}

void game_save_safe(void)
{
    if (debug_game_save)
    {
        output_message("beginning safe game save");
    }

    game_save(_game_save_priority_safe);
}

void game_save_update(void)
{
    bool save_cancel_now = false;
    bool save_now = false;
    bool save_now_cinematic = false;

    {
        bool save_immediate = false;
        bool save_desired = false;

        if (cinematic_in_progress())
        {
            save_desired = g_game_save_globals->save_priority == _game_save_priority_cinematic_skip;
            save_immediate = save_desired;
            save_cancel_now = g_game_save_globals->save_priority != _game_save_priority_none
                && g_game_save_globals->save_priority != _game_save_priority_cinematic_skip;
        }
        else if (g_game_save_globals->save_priority > _game_save_priority_none)
        {
            save_desired = true;
            save_immediate = g_game_save_globals->save_priority >= _game_save_priority_immediate;
        }

        if (save_desired)
        {
            if (save_immediate)
            {
                if (game_is_lost())
                {
                    if (debug_game_save)
                    {
                        output_message("game is lost, cannot immediate-save, cancelling");
                    }

                    save_cancel_now = true;
                }
                else
                {
                    if (debug_game_save)
                    {
                        output_message("performing immediate save");
                    }

                    save_now = true;
                    save_now_cinematic = g_game_save_globals->save_priority == _game_save_priority_cinematic_skip;
                }
            }
            else
            {
                if (g_game_save_globals->ticks_until_next_save_check > 0)
                {
                    g_game_save_globals->ticks_until_next_save_check--;
                }
                else
                {
                    if (game_safe_to_save())
                    {
                        if (debug_game_save)
                        {
                            output_message("game currently safe to save");
                        }

                        g_game_save_globals->safe_interval_count++;

                        if (g_game_save_globals->safe_interval_count >= 3)
                        {
                            save_now = true;
                        }
                    }
                    else
                    {
                        if (debug_game_save)
                        {
                            output_message("game currently unsafe to save");
                        }

                        g_game_save_globals->safe_interval_count = 0;
                    }

                    g_game_save_globals->ticks_until_next_save_check = game_seconds_to_ticks_round(k_safe_to_save_retry_time);
                }

                if (!save_now && g_game_save_globals->save_priority != _game_save_priority_no_timeout)
                {
                    if (game_ticks_to_seconds(static_cast<float>(game_time_get() - g_game_save_globals->save_start_time)) >= k_safe_to_save_maximum_time)
                    {
                        if (debug_game_save)
                        {
                            output_message("timeout trying to save");
                        }

                        save_cancel_now = true;

                        c_datamine datamine(0, "game_save_attempt_timed_out", 1, "main");
                        data_mine_usability_add_basic_information(&datamine);
                        datamine.add_long("save_priority", g_game_save_globals->save_priority);
                        datamine.add_string("failure_reason", g_failure_reason_strings[g_game_save_globals->last_failure_reason]);
                    }
                }

                if (debug_game_save
                    && g_game_save_globals->unsafe_object_index != 0
                    && object_try_and_get_and_verify_type(g_game_save_globals->unsafe_object_index, 0xFFFFFFFFUL) != NULL)
                {
                    real_point3d p0;
                    real_point3d p1;

                    object_get_origin(g_game_save_globals->unsafe_object_index, &p0);

                    {
                        s_observer_result const * camera = observer_try_and_get_camera(player_mapping_first_active_output_user());

                        if (camera != NULL)
                        {
                            point_from_line3d(&camera->position, &camera->forward, 0.05f, &p1);
                        }
                        else
                        {
                            p1 = p0;
                        }
                    }

                    render_debug_line(false, &p0, &p1, global_real_argb_red);
                    render_debug_sphere(false, &p0, 0.5f, global_real_argb_red);
                    render_debug_string_at_point(
                        &p0,
                        tag_get_name(static_cast<object_datum *>(object_get_and_verify_type(g_game_save_globals->unsafe_object_index, 0xFFFFFFFFUL))->object.definition_index),
                        global_real_argb_white);
                }
            }
        }
    }

    if (save_now)
    {
        if (debug_game_save)
        {
            output_message("saving!");
        }

        g_game_save_globals->save_priority = _game_save_priority_none;

        if (save_now_cinematic)
        {
            director_reset();
        }

        main_save_map();

        g_game_save_globals->time_of_last_game_save = game_time_get();
    }
    else if (save_cancel_now)
    {
        if (debug_game_save)
        {
            output_message("canceling!");
        }

        game_save_cancel();
    }
}

long game_save_time_since_last_save(void)
{
    return (g_game_save_globals->time_of_last_game_save != NONE)
        ? (game_time_get() - g_game_save_globals->time_of_last_game_save)
        : NONE;
}

/* ---------- private code */

static void game_save(long save_priority)
{
    c_datamine datamine(0, "game_save_attempt", 1, "main");
    data_mine_usability_add_basic_information(&datamine);
    datamine.add_long("save_priority", save_priority);

    if (save_priority <= g_game_save_globals->save_priority)
    {
    }
    else if (cinematic_in_progress() && save_priority < _game_save_priority_cinematic_skip)
    {
        generate_event(_event_error, "game:save:only game_save_cinematic_skip may be called during a cinematic.");
    }
    else
    {
        g_game_save_globals->save_priority = save_priority;
        g_game_save_globals->ticks_until_next_save_check = 0;
        g_game_save_globals->save_start_time = game_time_get();
        g_game_save_globals->safe_interval_count = 0;
    }
}

static bool game_safe_to_save_internal(bool force_quiet)
{
    bool safe = true;

    g_game_save_globals->unsafe_object_index = NONE;

    if (safe && not_enough_time_since_last_save())
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"not_enough_time_since_last_save\"");
        }
        g_game_save_globals->last_failure_reason = _not_enough_time_since_last_save;
        safe = false;
    }
    if (safe && game_allegiance_betrayal_exists())
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"game_allegiance_betrayal_exists\"");
        }
        g_game_save_globals->last_failure_reason = _game_allegiance_betrayal_exists;
        safe = false;
    }
    if (safe && ai_enemies_can_see_player(&g_game_save_globals->unsafe_object_index))
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"ai_enemies_can_see_player\"");
        }
        g_game_save_globals->last_failure_reason = _ai_enemies_can_see_player;
        safe = false;
    }
    if (safe && dangerous_projectiles_near_player(&g_game_save_globals->unsafe_object_index))
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"dangerous_projectiles_near_player\"");
        }
        g_game_save_globals->last_failure_reason = _dangerous_projectiles_near_player;
        safe = false;
    }
    if (safe && dangerous_items_near_player(&g_game_save_globals->unsafe_object_index))
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"dangerous_items_near_player\"");
        }
        g_game_save_globals->last_failure_reason = _dangerous_items_near_player;
        safe = false;
    }
    if (safe && dangerous_effects_near_player())
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"dangerous_effects_near_player\"");
        }
        g_game_save_globals->last_failure_reason = _dangerous_effects_near_player;
        safe = false;
    }
    if (safe && any_unit_is_dangerous(&g_game_save_globals->unsafe_object_index))
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"any_unit_is_dangerous\"");
        }
        g_game_save_globals->last_failure_reason = _any_unit_is_dangerous;
        safe = false;
    }
    if (safe && players_any_are_in_the_air(&g_game_save_globals->unsafe_object_index))
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"players_any_are_in_the_air\"");
        }
        g_game_save_globals->last_failure_reason = _players_any_are_in_the_air;
        safe = false;
    }
    if (safe && players_any_are_near_death(&g_game_save_globals->unsafe_object_index))
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"players_any_are_near_death\"");
        }
        g_game_save_globals->last_failure_reason = _players_any_are_near_death;
        safe = false;
    }
    if (safe && players_any_are_dead())
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"players_any_are_dead\"");
        }
        g_game_save_globals->last_failure_reason = _players_any_are_dead;
        safe = false;
    }
    if (safe && game_is_lost())
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"game_is_lost\"");
        }
        g_game_save_globals->last_failure_reason = _game_is_lost;
        safe = false;
    }
    if (safe && vehicle_moving_near_any_player(&g_game_save_globals->unsafe_object_index))
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"vehicle_moving_near_any_player\"");
        }
        g_game_save_globals->last_failure_reason = _vehicle_moving_near_any_player;
        safe = false;
    }
    if (safe && vehicle_about_to_detonate_near_any_player(&g_game_save_globals->unsafe_object_index))
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"vehicle_about_to_detonate_near_any_player\"");
        }
        g_game_save_globals->last_failure_reason = _vehicle_about_to_detonate_near_any_player;
        safe = false;
    }
    if (safe && players_any_are_in_the_soft_kill_volume())
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"players_any_are_in_the_soft_kill_volume\"");
        }
        g_game_save_globals->last_failure_reason = _players_any_are_in_the_soft_kill_volume;
        safe = false;
    }
    if (safe && hs_runtime_nondeterministic_threads_running())
    {
        if (debug_game_save && !force_quiet)
        {
            output_error("not safe to save: \"hs_runtime_nondeterministic_threads_running\"");
        }
        g_game_save_globals->last_failure_reason = _hs_runtime_nondeterministic_threads_running;
        safe = false;
    }

    return safe;
}

static bool not_enough_time_since_last_save(void)
{
    bool const enough_time_since_last_save = g_game_save_globals->time_of_last_game_save == NONE
        || game_time_get() > g_game_save_globals->time_of_last_game_save + game_seconds_to_ticks_round(k_minimum_time_between_game_saves);

    assert_tag_debug_untracked_jul_11_2011(517, g_game_save_globals->time_of_last_game_save==NONE || g_game_save_globals->time_of_last_game_save<=game_time_get());

    return !enough_time_since_last_save;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

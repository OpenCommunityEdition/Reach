#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\challenges\\challenges.cpp"

/* ---------- headers */

#include "omaha\game\challenges\challenges.h"

#include "baselib\system_time_xenon.h"
#include "blamlib\player_rewards.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\campaign_metagame.h"
#include "omaha\game\challenges\challenge_definitions.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_survival.h"
#include "omaha\game\game_mode_definitions.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence.h"
#include "omaha\game\player_rewards\player_cookies.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui_screens\challenge_toast_screen\challenge_toast_screen.h"
#include "omaha\interface\user_interface_exit_experience.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\online\online_achievements.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\units\units.h"

#include <limits.h>
#include <new>
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * k_failure_reason_strings[k_progression_failure_reason_count] =
{
    "success_not_failed",
    "already_complete",
    "wrong_game_type",
    "wrong_level",
    "wrong_skulls",
    "too_many_deaths",
    "too_long_to_beat_level",
    "score_cannot_be_achieved",
    "score_not_yet_achieved",
    "completed_sets_not_yet_achieved"
};

static s_challenge_globals g_challenge_globals;

/* ---------- public code */

c_active_challenge_set_iterator::c_active_challenge_set_iterator(c_challenge_set challenge_set)
{
    m_challenge_set = challenge_set;
    m_challenge_index = NONE;
}

bool c_active_challenge_set_iterator::next(void)
{
    s_challenge_globals * globals = challenge_globals_get();
    bool valid = false;
    m_challenge_index += 1;
    if (m_challenge_index >= 0 && m_challenge_index < globals->active_challenge_sets[m_challenge_set].challenges.count())
    {
        valid = true;
    }
    return valid;
}

bool c_active_challenge_set_iterator::get(s_active_challenge * out_active_challenge) const
{
    s_challenge_globals const * globals = challenge_globals_get();
    c_active_challenge const * active_challenge = globals->active_challenge_sets[m_challenge_set].challenges.get(m_challenge_index);
    out_active_challenge->challenge_set = m_challenge_set;
    out_active_challenge->category_definition = challenge_category_definition_try_and_get(active_challenge->m_category_index);
    out_active_challenge->definition = active_challenge->get_challenge_definition();
    return out_active_challenge->definition != NULL;
}

c_active_challenge_iterator::c_active_challenge_iterator(void) :
    m_set_iterator(_challenge_set_daily)
{
}

bool c_active_challenge_iterator::next(void)
{
    bool valid = false;
    while (true)
    {
        if (m_set_iterator.next())
        {
            valid = true;
            break;
        }
        else if (m_set_iterator.m_challenge_set < k_challenge_set_count - 1)
        {
            c_challenge_set challenge_set = m_set_iterator.m_challenge_set;
            challenge_set++;
            new (&m_set_iterator) c_active_challenge_set_iterator(challenge_set);
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(302, !valid);
            break;
        }
    }
    return valid;
}

bool c_active_challenge_iterator::get(s_active_challenge * out_active_challenge) const
{
    return m_set_iterator.get(out_active_challenge);
}

e_challenge_set c_active_challenge_iterator::get_challenge_set(void) const
{
    return m_set_iterator.m_challenge_set;
}

void challenges_initialize(void)
{
    zero_and_reconstruct(&g_challenge_globals);
    controller_change_notification_register(&g_challenge_globals.controller_monitor);
}

void challenges_update(void)
{
    if (game_in_progress())
    {
        s_challenge_globals * globals = challenge_globals_get();
        if (globals->challenges_received)
        {
            for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
            {
                if (challenge_controller_signed_in(controller_index) && globals->controller_progress_pending.test(controller_index))
                {
                    challenges_inject_controller_progress_internal(controller_index, &globals->controller_progress[controller_index]);
                    globals->controller_progress_pending.set(controller_index, false);
                }
            }
        }

        challenges_update_disqualification();

        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            if (challenge_controller_signed_in(controller_index))
            {
                challenge_handle_progress_flag(controller_index, _challenge_progress_flag_auto_progress);
            }
        }
    }
}

void challenges_dispose(void)
{
    controller_change_notification_unregister(&g_challenge_globals.controller_monitor);
}

void challenges_initialize_for_new_map(void)
{
    challenges_reset_disqualification();

    c_active_challenge_iterator_internal iterator;
    while (iterator.next())
    {
        c_active_challenge * active_challenge = iterator.get_active_challenge();
        active_challenge->initialize_for_new_map();
    }
}

void challenges_dispose_from_old_map(void)
{
    challenges_reset_disqualification();
}

void challenges_notify_user_file_received(e_controller_index controller_index)
{
    s_challenge_globals * globals = challenge_globals_get();
    if (challenge_controller_signed_in(controller_index))
    {
        globals->user_files_received.set(controller_index, true);
    }
    else
    {
        generate_event(_event_error, "challenges: challenges_notify_user_file_received() for a controller who is not signed in, ignoring.");
    }
}

bool challenge_progress(e_controller_index controller_index, long challenge_name)
{
    return challenge_progress_with_warn_option(controller_index, challenge_name, false);
}

bool challenge_can_be_progressed_this_game(e_controller_index controller_index, long challenge_name)
{
    c_active_challenge * active_challenge = find_first_active_challenge(challenge_name);
    bool can_be_progressed = false;
    if (challenge_controller_signed_in(controller_index))
    {
        can_be_progressed = active_challenge && active_challenge->can_be_progressed_this_game(controller_index, NULL);
    }
    else
    {
        static unsigned long last_warning_time = 0;
        if (system_milliseconds() > last_warning_time + 1000)
        {
            generate_event(_event_message, "challenges: challenge_can_be_progressed_this_game() for a controller who is not signed in, returning false.");
            last_warning_time = system_milliseconds();
        }
    }
    return can_be_progressed;
}

bool challenge_can_be_progressed_now(e_controller_index controller_index, long challenge_name)
{
    c_active_challenge * active_challenge = find_first_active_challenge(challenge_name);
    bool can_be_progressed = false;
    if (challenge_controller_signed_in(controller_index))
    {
        can_be_progressed = active_challenge && active_challenge->can_be_progressed_now(controller_index, NULL);
    }
    else
    {
        static unsigned long last_warning_time = 0;
        if (system_milliseconds() > last_warning_time + 1000)
        {
            generate_event(_event_message, "challenges: challenge_can_be_progressed_this_game() for a controller who is not signed in, returning false.");
            last_warning_time = system_milliseconds();
        }
    }
    return can_be_progressed;
}

long challenge_get_current_progress(e_controller_index controller_index, long challenge_name)
{
    long current_progress = 0;
    c_active_challenge * active_challenge = find_first_active_challenge(challenge_name);
    if (challenge_controller_signed_in(controller_index))
    {
        if (active_challenge)
        {
            current_progress = active_challenge->get_current_progress(controller_index);
        }
    }
    else
    {
        static unsigned long last_warning_time = 0;
        if (system_milliseconds() > last_warning_time + 1000)
        {
            generate_event(_event_message, "challenges: challenge_can_be_progressed_this_game() for a controller who is not signed in, returning false.");
            last_warning_time = system_milliseconds();
        }
    }
    return current_progress;
}

long challenge_get_required_progress(long challenge_name)
{
    long required_progress = 0;
    c_active_challenge * active_challenge = find_first_active_challenge(challenge_name);
    if (active_challenge)
    {
        required_progress = active_challenge->get_challenge_definition()->required_progress_count;
    }
    return required_progress;
}

bool challenge_is_complete(e_controller_index controller_index, long challenge_name)
{
    return challenge_get_current_progress(controller_index, challenge_name) >= challenge_get_required_progress(challenge_name);
}

bool controller_has_valid_challenge_state(e_controller_index controller_index)
{
    s_challenge_globals * globals = challenge_globals_get();
    bool rewards_synced = reward_persistence_controller_has_synced_with_lsp(controller_index);
    bool received_user_file = globals->user_files_received.test(controller_index);
    return rewards_synced && received_user_file;
}

void challenge_handle_progress_flag(e_controller_index controller_index, e_challenge_progress_flag progress_flag)
{
    challenge_handle_progress_flag_internal(controller_index, progress_flag, false);
}

void challenge_handle_progress_flag_warn_on_failure(e_controller_index controller_index, e_challenge_progress_flag progress_flag)
{
    challenge_handle_progress_flag_internal(controller_index, progress_flag, true);
}

void challenges_notify_game_completed(void)
{
    c_active_challenge_iterator_internal iterator;
    while (iterator.next())
    {
        c_active_challenge * active_challenge = iterator.get_active_challenge();
        s_challenge_definition const * definition = active_challenge->get_challenge_definition();
        if (definition->flags.test(_challenge_definition_flag_progress_resets_at_end_of_game))
        {
            for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
            {
                if (challenge_controller_signed_in(controller_index) && !active_challenge->is_complete(controller_index))
                {
                    active_challenge->m_controller_states[controller_index].progress = 0;
                }
            }
        }
    }
}

__int64 challenge_get_next_delivery_time(c_challenge_set challenge_set)
{
    s_challenge_globals * globals = challenge_globals_get();
    __int64 next_delivery_time = 0;
    s_active_challenge_set * active_challenge_set = &globals->active_challenge_sets[challenge_set];
    if (globals->challenges_received)
    {
        next_delivery_time = active_challenge_set->next_delivery_time;
    }
    return next_delivery_time;
}

bool challenges_are_current(void)
{
    s_challenge_globals * globals = challenge_globals_get();
    return globals->challenges_received && !globals->new_challenges_pending;
}

void challenge_get_player_state(e_controller_index controller_index, s_player_challenge_state * out_state)
{
    memset(out_state, 0, sizeof(*out_state));
    if (challenge_controller_signed_in(controller_index))
    {
        if (challenges_are_current())
        {
            {
                c_active_challenge_set_iterator iterator(_challenge_set_daily);
                while (iterator.next() && out_state->daily_count < k_maximum_player_state_daily_challenges)
                {
                    s_active_challenge active_challenge;
                    iterator.get(&active_challenge);
                    if (challenge_is_complete(controller_index, active_challenge.definition->challenge_name))
                    {
                        out_state->daily_completed_count++;
                    }
                    out_state->daily_count++;
                }
            }

            {
                c_active_challenge_set_iterator iterator(_challenge_set_weekly);
                while (iterator.next() && out_state->weekly_count < k_maximum_player_state_weekly_challenges)
                {
                    s_active_challenge active_challenge;
                    iterator.get(&active_challenge);
                    if (challenge_is_complete(controller_index, active_challenge.definition->challenge_name))
                    {
                        out_state->weekly_completed_count++;
                    }
                    out_state->weekly_count++;
                }
            }
        }

        out_state->flags.set(_player_challenge_state_valid_bit, true);
    }
}

void challenge_player_state_encode(c_bitstream * packet, s_player_challenge_state const * state)
{
    packet->write_flags("flags", state->flags);
    if (state->flags.test(_player_challenge_state_valid_bit))
    {
        packet->write_integer("daily completed count", state->daily_completed_count, k_player_state_daily_count_bits);
        packet->write_integer("daily count", state->daily_count, k_player_state_daily_count_bits);
        packet->write_integer("weekly completed count", state->weekly_completed_count, k_player_state_weekly_count_bits);
        packet->write_integer("weekly count", state->weekly_count, k_player_state_weekly_count_bits);
    }
}

void challenge_player_state_decode(c_bitstream * packet, s_player_challenge_state * out_state)
{
    packet->read_flags("flags", &out_state->flags);
    if (out_state->flags.test(_player_challenge_state_valid_bit))
    {
        out_state->daily_completed_count = packet->read_integer("daily completed count", k_player_state_daily_count_bits);
        out_state->daily_count = packet->read_integer("daily count", k_player_state_daily_count_bits);
        out_state->weekly_completed_count = packet->read_integer("weekly completed count", k_player_state_weekly_count_bits);
        out_state->weekly_count = packet->read_integer("weekly count", k_player_state_weekly_count_bits);
    }
}

void challenges_inject_challenge_state(e_controller_index controller_index, s_challenge_state_chunk const * challenge_state)
{
    s_challenge_globals * globals = challenge_globals_get();
    if (!challenge_controller_signed_in(controller_index))
    {
        generate_event(_event_message, "challenges: challenges_inject_challenge_state() for a controller who is not signed in, ignoring.");
        return;
    }

    if (globals->lsp_synchronization_disabled)
    {
        return;
    }

    for (e_challenge_set challenge_set = _challenge_set_daily; challenge_set < k_challenge_set_count; challenge_set++)
    {
        s_active_challenge_set * active_challenge_set = &globals->active_challenge_sets[challenge_set];
        bool new_challenges = false;
        if (globals->challenges_received)
        {
            if (challenge_set == _challenge_set_daily)
            {
                if (active_challenge_set->set_id != challenge_state->daily_set_id)
                {
                    new_challenges = true;
                }
            }
            else if (challenge_set == _challenge_set_weekly)
            {
                if (active_challenge_set->set_id != challenge_state->weekly_set_id)
                {
                    new_challenges = true;
                }
            }
            else
            {
                halt_tag_debug_untracked_jul_11_2011(737, "unreachable");
            }
        }
        else
        {
            new_challenges = true;
        }

        if (challenges_would_like_new_challenges(challenge_set))
        {
            s_challenge_state_definition const * state_definitions = NULL;
            long count = 0;
            if (new_challenges)
            {
                user_interface_handle_new_challenges(challenge_set, globals->challenges_received);
                globals->new_challenges_pending = false;
                active_challenge_set->challenges.clear();
                if (challenge_set == _challenge_set_daily)
                {
                    active_challenge_set->set_id = challenge_state->daily_set_id;
                    active_challenge_set->next_delivery_time = challenge_state->next_daily_delivery_time;
                    count = challenge_state->daily_challenge_count;
                    state_definitions = challenge_state->daily_challenges.get_elements();
                }
                else if (challenge_set == _challenge_set_weekly)
                {
                    active_challenge_set->set_id = challenge_state->weekly_set_id;
                    active_challenge_set->next_delivery_time = challenge_state->next_weekly_delivery_time;
                    count = challenge_state->weekly_challenge_count;
                    state_definitions = challenge_state->weekly_challenges.get_elements();
                }
                else
                {
                    halt_tag_debug_untracked_jul_11_2011(776, "unreachable");
                }

                for (long challenge_index = 0; challenge_index < count; challenge_index++)
                {
                    c_active_challenge active_challenge;
                    s_challenge_state_definition const * challenge_state_definition = &state_definitions[challenge_index];
                    s_challenge_definition const * challenge_definition = challenge_definition_try_and_get(challenge_state_definition->category_index, challenge_state_definition->challenge_index);
                    memset(&active_challenge, 0, sizeof(active_challenge));
                    if (challenge_definition)
                    {
                        active_challenge.m_category_index = challenge_state_definition->category_index;
                        active_challenge.m_challenge_index = challenge_state_definition->challenge_index;
                        active_challenge.m_challenge_set = challenge_set;
                        active_challenge.set_challenge_state_definition(challenge_state_definition);
                        active_challenge_set->challenges.push_back(active_challenge);
                    }
                    else
                    {
                        generate_event(_event_warning, "challenges: Couldn't find a challenge definition for category %d, challenge %d.", challenge_state_definition->category_index, challenge_state_definition->challenge_index);
                    }
                }
            }
        }
        else if (globals->challenges_received && new_challenges)
        {
            globals->new_challenges_pending = true;
        }
    }

    globals->challenges_received = true;
}

void challenges_inject_controller_progress(e_controller_index controller_index, s_challenge_progress_chunk const * challenge_progress)
{
    s_challenge_globals * globals = challenge_globals_get();
    if (!challenge_controller_signed_in(controller_index))
    {
        generate_event(_event_message, "challenges: challenges_inject_controller_progress() for a controller who is not signed in, ignoring.");
    }
    else if (globals->lsp_synchronization_disabled)
    {
        // progress from the LSP is ignored while synchronization is disabled
    }
    else
    {
        s_challenge_progress_chunk * controller_progress = &globals->controller_progress[controller_index];
        *controller_progress = *challenge_progress;
        globals->controller_progress_pending.set(controller_index, true);
    }
}

bool challenges_get_controller_progress_chunk(e_controller_index controller_index, s_challenge_progress_chunk * out_challenge_progress)
{
    bool result = false;
    s_challenge_globals * globals = challenge_globals_get();
    if (!challenge_controller_signed_in(controller_index))
    {
        generate_event(_event_message, "challenges: challenges_get_controller_progress_chunk() for a controller who is not signed in, returning failure.");
    }
    else
    {
        s_active_challenge_set const * daily_challenge_set = &globals->active_challenge_sets[_challenge_set_daily];
        s_active_challenge_set const * weekly_challenge_set = &globals->active_challenge_sets[_challenge_set_weekly];
        out_challenge_progress->daily_set_id = NONE;
        out_challenge_progress->weekly_set_id = NONE;
        if (globals->challenges_received && controller_has_valid_challenge_state(controller_index))
        {
            out_challenge_progress->daily_set_id = daily_challenge_set->set_id;
            for (long challenge_index = 0; challenge_index < daily_challenge_set->challenges.count(); challenge_index++)
            {
                out_challenge_progress->daily_progress[challenge_index].progress = daily_challenge_set->challenges[challenge_index].get_lsp_challenge_progress(controller_index);
            }
            result = true;

            out_challenge_progress->weekly_set_id = weekly_challenge_set->set_id;
            for (long challenge_index = 0; challenge_index < weekly_challenge_set->challenges.count(); challenge_index++)
            {
                out_challenge_progress->weekly_progress[challenge_index].progress = weekly_challenge_set->challenges[challenge_index].get_lsp_challenge_progress(controller_index);
            }
            result = true;
        }
    }
    return result;
}

long challenges_get_set_id(e_challenge_set challenge_set)
{
    s_challenge_globals * globals = challenge_globals_get();
    s_active_challenge_set * active_challenge_set = &globals->active_challenge_sets[challenge_set];
    return active_challenge_set->set_id;
}

bool challenges_would_like_any_new_challenges(void)
{
    bool result = false;
    for (e_challenge_set challenge_set = _challenge_set_daily; challenge_set < k_challenge_set_count; challenge_set++)
    {
        if (challenges_would_like_new_challenges(challenge_set))
        {
            result = true;
            break;
        }
    }
    return result;
}

/* ---------- private code */

c_active_challenge_iterator_internal::c_active_challenge_iterator_internal(void)
{
}

c_active_challenge * c_active_challenge_iterator_internal::get_active_challenge(void) const
{
    s_challenge_globals * globals = challenge_globals_get();
    return globals->active_challenge_sets[m_set_iterator.m_challenge_set].challenges.get(m_set_iterator.m_challenge_index);
}

bool c_active_challenge_iterator_internal::next_active_challenge_by_name(long challenge_name)
{
    c_active_challenge * active_challenge = NULL;
    while (next())
    {
        if (get_active_challenge()->get_challenge_definition()->challenge_name == challenge_name)
        {
            active_challenge = get_active_challenge();
            break;
        }
    }
    return active_challenge != NULL;
}

s_challenge_definition const * c_active_challenge::get_challenge_definition(void) const
{
    return &m_definition;
}

void c_active_challenge::set_challenge_state_definition(s_challenge_state_definition const * state_definition)
{
    if (state_definition)
    {
        m_state_definition = *state_definition;
        m_has_state_definition = true;
    }
    else
    {
        m_has_state_definition = false;
    }
    refresh_challenge_definition();
}

s_challenge_category_definition const * c_active_challenge::try_and_get_challenge_category_definition(void) const
{
    return challenge_category_definition_try_and_get(m_category_index);
}

bool c_active_challenge::can_be_progressed_this_game(e_controller_index controller_index, e_progression_failure_reason * out_failure_reason) const
{
    bool can_be_progressed = false;
    e_progression_failure_reason failure_reason = _failed_success;
    assert_tag_debug_untracked_jul_11_2011(1005, challenge_controller_signed_in(controller_index));
    if (is_complete(controller_index))
    {
        failure_reason = _failed_already_complete;
    }
    else if (!challenge_test_required_game_type(get_challenge_definition()))
    {
        failure_reason = _failed_wrong_game_type;
    }
    else if (!challenge_test_required_level(get_challenge_definition()))
    {
        failure_reason = _failed_wrong_level;
    }
    else if (!challenge_test_required_skulls(get_challenge_definition()))
    {
        failure_reason = _failed_wrong_skulls;
    }
    else if (!challenge_test_required_maximum_player_deaths(get_challenge_definition(), controller_index))
    {
        failure_reason = _failed_too_many_deaths;
    }
    else if (!challenge_test_required_maximum_level_seconds(get_challenge_definition(), controller_index))
    {
        failure_reason = _failed_too_long_to_beat_level;
    }
    else if (!challenge_test_required_minimum_score_possible(get_challenge_definition(), controller_index))
    {
        failure_reason = _failed_score_cannot_be_achieved;
    }
    else
    {
        can_be_progressed = true;
    }

    if (out_failure_reason)
    {
        *out_failure_reason = failure_reason;
    }
    return can_be_progressed;
}

bool c_active_challenge::can_be_progressed_now(e_controller_index controller_index, e_progression_failure_reason * out_failure_reason) const
{
    bool can_be_progressed = false;
    e_progression_failure_reason failure_reason = _failed_success;
    assert_tag_debug_untracked_jul_11_2011(1055, challenge_controller_signed_in(controller_index));
    if (!can_be_progressed_this_game(controller_index, &failure_reason))
    {
        assert_tag_debug_untracked_jul_11_2011(1061, failure_reason != _failed_success);
    }
    else if (!challenge_test_required_minimum_score(get_challenge_definition(), controller_index))
    {
        failure_reason = _failed_score_not_yet_achieved;
    }
    else if (!challenge_test_minimum_sets_completed(get_challenge_definition()))
    {
        failure_reason = _failed_completed_sets_not_yet_achieved;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(1073, failure_reason == _failed_success);
        can_be_progressed = true;
    }

    if (out_failure_reason)
    {
        *out_failure_reason = failure_reason;
    }
    return can_be_progressed;
}

bool c_active_challenge::is_complete(e_controller_index controller_index) const
{
    assert_tag_debug_untracked_jul_11_2011(1088, challenge_controller_signed_in(controller_index));
    return get_current_progress(controller_index) >= get_challenge_definition()->required_progress_count;
}

long c_active_challenge::get_current_progress(e_controller_index controller_index) const
{
    assert_tag_debug_untracked_jul_11_2011(1096, challenge_controller_signed_in(controller_index));
    return m_controller_states[controller_index].progress;
}

void c_active_challenge::handle_completion(e_controller_index controller_index) const
{
    s_challenge_definition const * definition = get_challenge_definition();
    assert_tag_debug_untracked_jul_11_2011(1106, challenge_controller_signed_in(controller_index));
    player_rewards_add_cookies_to_controller(controller_index, definition->cookie_reward, _cookie_award_client_authoritative_type_challenge);
    if (game_in_progress())
    {
        user_interface_handle_challenge_completion(controller_index, m_category_index, m_challenge_index, m_challenge_set, definition->required_progress_count, definition->cookie_reward);
        user_interface_exit_experience_notify_challenge_completed(controller_index, m_category_index, m_challenge_index, definition->cookie_reward);
        if (m_challenge_set == _challenge_set_daily)
        {
            challenge_handle_progress_flag(controller_index, _challenge_progress_flag_complete_single_daily_challenge);
        }
        else if (m_challenge_set == _challenge_set_weekly)
        {
            challenge_handle_progress_flag(controller_index, _challenge_progress_flag_complete_single_weekly_challenge);
            controller_grant_achievement(controller_index, _achievement_complete_weekly_challenge);
        }

        bool incomplete_daily_challenge = false;
        c_active_challenge_iterator_internal iterator;
        while (iterator.next())
        {
            if (iterator.get_challenge_set() == _challenge_set_daily && !iterator.get_active_challenge()->is_complete(controller_index))
            {
                incomplete_daily_challenge = true;
                break;
            }
        }

        if (!incomplete_daily_challenge)
        {
            challenge_handle_progress_flag(controller_index, _challenge_progress_flag_complete_all_daily_challenges_in_a_day);
            controller_grant_achievement(controller_index, _achievement_complete_all_daily_challenges);
        }
    }
    else
    {
        generate_event(_event_error, "challenges: Not notifying external systems of completed challenge because !game_is_progress() is too dangerous - need a queue here to ship.");
    }

    generate_event(_event_message, "challenges:challenge_log: Completing challenge %s, from set %d, controller_index %d", string_id_get(definition->challenge_name), m_challenge_set, controller_index);
}

c_challenge_set c_active_challenge_iterator_internal::get_challenge_set(void) const
{
    return m_set_iterator.m_challenge_set;
}

long c_active_challenge::get_lsp_challenge_progress(e_controller_index controller_index) const
{
    long lsp_progress = 0;
    long current_progress = m_controller_states[controller_index].progress;
    assert_tag_debug_untracked_jul_11_2011(1192, challenge_controller_signed_in(controller_index));
    if (current_progress >= get_challenge_definition()->required_progress_count)
    {
        lsp_progress = LONG_MAX;
    }
    else
    {
        lsp_progress = CEILING(current_progress, LONG_MAX - 1);
    }
    return lsp_progress;
}

void c_active_challenge::initialize_for_new_map(void)
{
    refresh_challenge_definition();
}

void c_active_challenge::refresh_challenge_definition(void)
{
    s_challenge_definition const * definition = challenge_definition_try_and_get(m_category_index, m_challenge_index);
    if (definition)
    {
        m_definition = *definition;
        if (m_has_state_definition)
        {
            if (m_state_definition.cookie_reward != NONE)
            {
                m_definition.cookie_reward = m_state_definition.cookie_reward;
            }
            if (m_state_definition.required_progress_count != NONE)
            {
                m_definition.required_progress_count = m_state_definition.required_progress_count;
            }
            if (m_state_definition.minimum_score != NONE)
            {
                m_definition.minimum_score = m_state_definition.minimum_score;
            }
            if (m_state_definition.maximum_level_completion_seconds != NONE)
            {
                m_definition.maximum_level_completion_seconds = m_state_definition.maximum_level_completion_seconds;
            }
            if (m_state_definition.skulls != NONE)
            {
                c_flags<e_game_skulls, unsigned long, k_game_skulls_count> legal_skulls;
                unsigned long required_skulls = m_state_definition.skulls;
                legal_skulls.set_all();
                required_skulls &= legal_skulls.get_unsafe();
                m_definition.skulls.set_unsafe(required_skulls);
                if (required_skulls != m_state_definition.skulls)
                {
                    generate_event(_event_warning, "challenges:lsp: lsp provided invalid required skull set of 0x%x, culled to 0x%x to avoid crashing.", m_state_definition.skulls, required_skulls);
                }
            }
            if (m_state_definition.maximum_player_death_count != NONE)
            {
                m_definition.maximum_player_death_count = m_state_definition.maximum_player_death_count;
            }
            if (m_state_definition.progress_tracking_interval != NONE)
            {
                m_definition.progress_tracking_interval = m_state_definition.progress_tracking_interval;
            }
        }
    }
    else
    {
        generate_event(_event_error, "challenges: Cannot refresh_challenge_definition (category %d, challenge %d).", m_category_index, m_challenge_index);
    }
}

c_challenge_controller_monitor::c_challenge_controller_monitor(void)
{
    m_signed_in.set_all(false);
}

bool c_challenge_controller_monitor::controller_should_be_monitored(
    e_controller_index controller_index,
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    bool should_be_monitored = false;
    should_be_monitored = flags.test(_controller_monitor_signed_in_to_live_bit);
    return should_be_monitored;
}

void c_challenge_controller_monitor::handle_controller_sign_in(e_controller_index controller_index)
{
    challenge_clear_controller_state(controller_index);
    m_signed_in[controller_index] = true;
}

void c_challenge_controller_monitor::handle_controller_sign_out(e_controller_index controller_index)
{
    challenge_clear_controller_state(controller_index);
    m_signed_in[controller_index] = false;
}

bool c_challenge_controller_monitor::is_signed_in(e_controller_index controller_index)
{
    return m_signed_in[controller_index];
}

s_challenge_globals * challenge_globals_get(void)
{
    return &g_challenge_globals;
}

bool challenge_test_required_game_type(s_challenge_definition const * definition)
{
    return test_allowed_game_mode_flags(definition->permitted_game_types);
}

bool challenge_test_required_level(s_challenge_definition const * definition)
{
    bool result = false;
    long current_level_name = global_scenario_get()->map_name;
    result = definition->level_name == 0 || definition->level_name == current_level_name;
    return result;
}

bool challenge_test_required_skulls(s_challenge_definition const * definition)
{
    bool result = false;
    if (game_is_campaign_or_survival())
    {
        c_flags<e_game_skulls, unsigned long, k_game_skulls_count> active_skulls = game_options_get()->active_skulls;
        if ((active_skulls & definition->skulls) == definition->skulls)
        {
            result = true;
        }
    }
    else
    {
        result = true;
    }
    return result;
}

bool challenge_test_required_minimum_score(s_challenge_definition const * definition, e_controller_index controller_index)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(1409, challenge_controller_signed_in(controller_index));
    if (definition->minimum_score <= 0)
    {
        result = true;
    }
    else
    {
        long player_index = player_mapping_get_player_by_input_controller(controller_index);
        if (player_index != NONE)
        {
            long player_score = campaign_metagame_get_player_score(player_index);
            if (player_score >= definition->minimum_score)
            {
                result = true;
            }
        }
    }
    return result;
}

bool challenge_test_required_minimum_score_possible(s_challenge_definition const * definition, e_controller_index controller_index)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(1439, challenge_controller_signed_in(controller_index));
    if (definition->minimum_score <= 0)
    {
        result = true;
    }
    else
    {
        long player_index = player_mapping_get_player_by_input_controller(controller_index);
        if (player_index != NONE)
        {
            result = campaign_metagame_enabled();
        }
    }
    return result;
}

bool challenge_test_required_maximum_player_deaths(s_challenge_definition const * definition, e_controller_index controller_index)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(1465, challenge_controller_signed_in(controller_index));
    if (definition->maximum_player_death_count <= NONE)
    {
        result = true;
    }
    else
    {
        long player_index = player_mapping_get_player_by_input_controller(controller_index);
        if (player_index != NONE)
        {
            long death_count = game_results_statistic_get_current(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), _multiplayer_team_none, _game_results_statistic_deaths);
            if (death_count <= definition->maximum_player_death_count)
            {
                result = true;
            }
        }
    }
    return result;
}

bool challenge_test_required_maximum_level_seconds(s_challenge_definition const * definition, e_controller_index controller_index)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(1499, challenge_controller_signed_in(controller_index));
    if (definition->maximum_level_completion_seconds <= 0)
    {
        result = true;
    }
    else
    {
        long player_index = player_mapping_get_player_by_input_controller(controller_index);
        if (player_index != NONE)
        {
            s_campaign_metagame_runtime_globals_secondary const * metagame_globals = campaign_metagame_runtime_globals_secondary_get();
            if (game_ticks_to_seconds(static_cast<float>(metagame_globals->total_elapsed_tick_count)) <= static_cast<float>(definition->maximum_level_completion_seconds))
            {
                result = true;
            }
        }
    }
    return result;
}

bool challenge_test_minimum_sets_completed(s_challenge_definition const * definition)
{
    bool result = false;
    if (definition->minimum_sets_completed <= 0)
    {
        result = true;
    }
    else if (game_is_survival())
    {
        long set_index = survival_mode_get_set_index();
        long completed_sets = set_index;
        if (completed_sets >= definition->minimum_sets_completed)
        {
            result = true;
        }
    }
    return result;
}

void challenges_update_disqualification(void)
{
    if (game_in_progress() && !game_is_ui_shell())
    {
        c_active_challenge_iterator_internal iterator;
        while (iterator.next())
        {
            for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
            {
                if (challenge_controller_signed_in(controller_index))
                {
                    c_active_challenge * active_challenge = iterator.get_active_challenge();
                    bool can_progress = active_challenge->can_be_progressed_this_game(controller_index, NULL);
                    bool was_progressable = active_challenge->m_controller_states[controller_index].can_be_progressed_this_game;
                    bool complete = active_challenge->is_complete(controller_index);
                    if (was_progressable && !can_progress && !complete)
                    {
                        user_interface_handle_challenge_disqualification(controller_index, active_challenge->m_category_index, active_challenge->m_challenge_index, active_challenge->m_challenge_set);
                        generate_event(_event_message, "challenges:challenge_log: challenge %s disqualified for controller_index %d", string_id_get(active_challenge->get_challenge_definition()->challenge_name), controller_index);
                    }
                    active_challenge->m_controller_states[controller_index].can_be_progressed_this_game = can_progress;
                }
            }
        }
    }
}

void challenges_reset_disqualification(void)
{
    c_active_challenge_iterator_internal iterator;
    while (iterator.next())
    {
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            iterator.get_active_challenge()->m_controller_states[controller_index].can_be_progressed_this_game = false;
        }
    }
}

bool challenges_would_like_new_challenges(e_challenge_set challenge_set)
{
    return true;
}

void challenge_clear_controller_state(e_controller_index controller_index)
{
    s_challenge_globals * globals = challenge_globals_get();
    c_active_challenge_iterator_internal iterator;
    while (iterator.next())
    {
        memset(&iterator.get_active_challenge()->m_controller_states[controller_index], 0, sizeof(s_active_challenge_controller_state));
    }
    globals->user_files_received.set(controller_index, false);
}

bool challenge_controller_signed_in(e_controller_index controller_index)
{
    s_challenge_globals * globals = challenge_globals_get();
    return globals->controller_monitor.is_signed_in(controller_index);
}

void challenges_inject_controller_progress_internal(e_controller_index controller_index, s_challenge_progress_chunk const * challenge_progress)
{
    s_challenge_globals * globals = challenge_globals_get();
    assert_tag_debug_untracked_jul_11_2011(1800, challenge_controller_signed_in(controller_index));
    for (e_challenge_set challenge_set = _challenge_set_daily; challenge_set < k_challenge_set_count; challenge_set++)
    {
        s_active_challenge_set * active_challenge_set = &globals->active_challenge_sets[challenge_set];
        s_challenge_progress const * progress_elements = NULL;
        bool set_matches = false;
        if (challenge_set == _challenge_set_daily)
        {
            set_matches = active_challenge_set->set_id == challenge_progress->daily_set_id;
            progress_elements = challenge_progress->daily_progress.get_elements();
        }
        else if (challenge_set == _challenge_set_weekly)
        {
            set_matches = active_challenge_set->set_id == challenge_progress->weekly_set_id;
            progress_elements = challenge_progress->weekly_progress.get_elements();
        }
        else
        {
            halt_tag_debug_untracked_jul_11_2011(1826, "unreachable");
        }

        if (set_matches)
        {
            for (long challenge_index = 0; challenge_index < active_challenge_set->challenges.count(); challenge_index++)
            {
                c_active_challenge * active_challenge = &active_challenge_set->challenges[challenge_index];
                bool lsp_completed = progress_elements[challenge_index].progress == LONG_MAX;
                if (!active_challenge->is_complete(controller_index))
                {
                    if (lsp_completed)
                    {
                        active_challenge->m_controller_states[controller_index].progress = active_challenge->get_challenge_definition()->required_progress_count;
                    }
                    else
                    {
                        active_challenge->m_controller_states[controller_index].progress = MAX(active_challenge->m_controller_states[controller_index].progress, progress_elements[challenge_index].progress);
                    }

                    if (!lsp_completed)
                    {
                        long required_progress = active_challenge->get_challenge_definition()->required_progress_count;
                        if (active_challenge->m_controller_states[controller_index].progress >= required_progress)
                        {
                            active_challenge->handle_completion(controller_index);
                        }
                    }
                }
            }
        }
    }
}

c_active_challenge * find_first_active_challenge(long challenge_name)
{
    c_active_challenge * active_challenge = NULL;
    c_active_challenge_iterator_internal iterator;
    if (iterator.next_active_challenge_by_name(challenge_name))
    {
        active_challenge = iterator.get_active_challenge();
    }
    else
    {
        static unsigned long last_warning_time = 0;
        if (system_milliseconds() > last_warning_time + 5000)
        {
            generate_event(_event_error, "challenges: find_first_active_challenge() couldn't find an active challenge.");
            last_warning_time = system_milliseconds();
        }
    }
    return active_challenge;
}

void challenge_handle_progress_flag_internal(e_controller_index controller_index, e_challenge_progress_flag progress_flag, bool warn_on_failure)
{
    c_active_challenge_iterator_internal iterator;
    if (challenge_controller_signed_in(controller_index))
    {
        while (iterator.next())
        {
            c_active_challenge * active_challenge = iterator.get_active_challenge();
            s_challenge_definition const * definition = active_challenge->get_challenge_definition();
            if (definition->auto_progress_flags.test(progress_flag))
            {
                challenge_progress_with_warn_option(controller_index, definition->challenge_name, warn_on_failure);
            }
        }
    }
    else
    {
        static unsigned long last_warning_time = 0;
        if (system_milliseconds() > last_warning_time + 1000)
        {
            generate_event(_event_message, "challenges: challenge_handle_progress_flag_internal() for a controller who is not signed in, ignoring.");
            last_warning_time = system_milliseconds();
        }
    }
}

bool challenge_progress_with_warn_option(e_controller_index controller_index, long challenge_name, bool warn_on_failure)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(1935, game_in_progress());
    if (!game_in_progress())
    {
        generate_event(_event_error, "challenges: challenge_progress() for a controller %d and challenge %s when we are not in progress", controller_index, string_id_get(challenge_name));
    }
    else if (!challenge_controller_signed_in(controller_index))
    {
        generate_event(_event_status, "challenges: challenge_progress() for a controller %d / challenge %s who is not signed in, ignoring.", controller_index, string_id_get(challenge_name));
        if (warn_on_failure)
        {
            generate_event(_event_warning, "challenges: challenge_progress() for a controller %d / challenge %s who is not signed in, ignoring.", controller_index, string_id_get(challenge_name));
        }
    }
    else
    {
        result = challenge_progress_internal(controller_index, challenge_name, warn_on_failure, false);
    }
    return result;
}

bool challenge_progress_internal(e_controller_index controller_index, long challenge_name, bool warn_on_failure, bool force)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(1702, challenge_controller_signed_in(controller_index));
    if (player_rewards_reward_state_is_online(controller_index))
    {
        c_active_challenge_iterator_internal iterator;
        while (iterator.next_active_challenge_by_name(challenge_name))
        {
            c_active_challenge * active_challenge = iterator.get_active_challenge();
            e_progression_failure_reason progression_failure_reason = _failed_success;
            if (active_challenge->can_be_progressed_now(controller_index, &progression_failure_reason) || force)
            {
                s_challenge_definition const * definition = active_challenge->get_challenge_definition();
                result = true;
                ++active_challenge->m_controller_states[controller_index].progress;
                if (active_challenge->is_complete(controller_index))
                {
                    active_challenge->handle_completion(controller_index);
                }
                else if (definition->progress_tracking_interval != 0 && active_challenge->m_controller_states[controller_index].progress % definition->progress_tracking_interval == 0)
                {
                    user_interface_handle_challenge_progress(controller_index, active_challenge->m_category_index, active_challenge->m_challenge_index, active_challenge->m_challenge_set, active_challenge->get_current_progress(controller_index), definition->required_progress_count);
                    generate_event(_event_message, "challenges:challenge_log: Progressing challenge %s, from set %d, now at %d/%d, controller_index %d", string_id_get(challenge_name), iterator.get_challenge_set(), active_challenge->get_current_progress(controller_index), definition->required_progress_count, controller_index);
                }
            }
            else
            {
                generate_event(_event_status, "challenges: Cannot progress challenge %s (category %d, challenge %d) because game is not in the right state.", string_id_get(challenge_name), active_challenge->m_category_index, active_challenge->m_challenge_index);
                if (warn_on_failure)
                {
                    generate_event(_event_warning, "challenges: Cannot progress challenge %s (category %d, challenge %d) because '%s'.", string_id_get(challenge_name), active_challenge->m_category_index, active_challenge->m_challenge_index, get_failure_reason_string(progression_failure_reason));
                }
            }
        }
    }
    else if (warn_on_failure)
    {
        generate_event(_event_warning, "challenges:challenge_log: Failed to progress challenge %s, controller_index %d, because player has offline reward state", string_id_get(challenge_name), controller_index);
    }
    return result;
}

char const * get_failure_reason_string(e_progression_failure_reason failure_reason)
{
    char const * failure_reason_string = "unknown";
    if (VALID_INDEX(failure_reason, NUMBEROF(k_failure_reason_strings)))
    {
        failure_reason_string = k_failure_reason_strings[failure_reason];
    }
    return failure_reason_string;
}

void challenges_enable_lsp_synchronization_hs(bool enable)
{
    s_challenge_globals * globals = challenge_globals_get();
    globals->lsp_synchronization_disabled = !enable;
}

void challenges_clear_hs(void)
{
    challenges_dispose();
    challenges_initialize();
}

void challenges_activate_challenge_hs(long challenge_set_index, long category_index, long challenge_index)
{
    s_challenge_globals * globals = challenge_globals_get();
    e_challenge_set pinned_challenge_set = static_cast<e_challenge_set>(PIN(challenge_set_index, 0, k_challenge_set_count - 1));
    s_active_challenge_set * active_challenge_set = &globals->active_challenge_sets[pinned_challenge_set];
    s_challenge_definition const * definition = challenge_definition_try_and_get(category_index, challenge_index);
    if (definition)
    {
        if (!active_challenge_set->challenges.full())
        {
            c_active_challenge active_challenge;
            memset(&active_challenge, 0, sizeof(active_challenge));
            if (definition)
            {
                active_challenge.m_category_index = category_index;
                active_challenge.m_challenge_index = challenge_index;
                active_challenge.m_challenge_set = pinned_challenge_set;
                active_challenge.set_challenge_state_definition(NULL);
            }
            active_challenge_set->challenges.push_back(active_challenge);
        }
        else
        {
            generate_event(_event_error, "challenges: Cannot activate challenge because there are already the maximum number of challenges active.");
        }
    }
    else
    {
        generate_event(_event_error, "challenges: Cannot activate challenge because the specified challenge does not exist.");
    }
}

void challenges_list_active_challenges_for_controller_hs(e_controller_index controller_index)
{
    c_active_challenge_iterator_internal iterator;
    if (!challenge_controller_signed_in(controller_index))
    {
        generate_event(_event_warning, "challenges: challenges_list_active_challenges_for_controller_hs() for a controller who is not signed in.");
    }
    else
    {
        {
            static volatile long x_event_category_index = -1;
            s_event_properties properties = { _event_warning, 0, x_event_category_index };
            if (event_query(&properties))
            {
                long event_id = event_process(&properties, "challenges: active challenges for controller %d:", controller_index);
                if (properties.category_index == -1)
                {
                    event_store_category(event_id, &x_event_category_index);
                }
            }
        }

        while (iterator.next())
        {
            c_active_challenge * active_challenge = iterator.get_active_challenge();
            s_challenge_definition const * definition = active_challenge->get_challenge_definition();
            if (active_challenge->is_complete(controller_index))
            {
                static volatile long x_event_category_index = -1;
                s_event_properties properties = { _event_warning, 0, x_event_category_index };
                if (event_query(&properties))
                {
                    long event_id = event_process(&properties, "challenges: %s: cookies %d, progress %d of %d (completed)", string_id_get_string_const(definition->challenge_name), definition->cookie_reward, active_challenge->get_current_progress(controller_index), definition->required_progress_count);
                    if (properties.category_index == -1)
                    {
                        event_store_category(event_id, &x_event_category_index);
                    }
                }
            }
            else
            {
                e_progression_failure_reason failure_reason = _failed_success;
                if (active_challenge->can_be_progressed_now(controller_index, &failure_reason))
                {
                    static volatile long x_event_category_index = -1;
                    s_event_properties properties = { _event_warning, 0, x_event_category_index };
                    if (event_query(&properties))
                    {
                        long event_id = event_process(&properties, "challenges: %s: cookies %d, progress %d of %d, can be progressed further", string_id_get_string_const(definition->challenge_name), definition->cookie_reward, active_challenge->get_current_progress(controller_index), definition->required_progress_count);
                        if (properties.category_index == -1)
                        {
                            event_store_category(event_id, &x_event_category_index);
                        }
                    }
                }
                else
                {
                    static volatile long x_event_category_index = -1;
                    s_event_properties properties = { _event_warning, 0, x_event_category_index };
                    if (event_query(&properties))
                    {
                        long event_id = event_process(&properties, "challenges: %s: cookies %d, progress %d of %d (can't progress further because '%s')", string_id_get_string_const(definition->challenge_name), definition->cookie_reward, active_challenge->get_current_progress(controller_index), definition->required_progress_count, get_failure_reason_string(failure_reason));
                        if (properties.category_index == -1)
                        {
                            event_store_category(event_id, &x_event_category_index);
                        }
                    }
                }
            }
        }
    }
}

void challenge_advance_for_controller_hs(e_controller_index controller_index, long challenge_name, bool force)
{
    if (!challenge_controller_signed_in(controller_index))
    {
        generate_event(_event_warning, "challenges: challenge_advance_for_controller_hs() for a controller who is not signed in.");
    }
    else
    {
        bool progressed = challenge_progress_internal(controller_index, challenge_name, false, force);
        if (!progressed)
        {
            generate_event(_event_warning, "challenges: challenge_advance_for_controller_hs() failed to progress challenge '%s', perhaps it is not active?", string_id_get(challenge_name));
        }
    }
}

void challenge_complete_for_controller_hs(e_controller_index controller_index, long challenge_name, bool force)
{
    if (!challenge_controller_signed_in(controller_index))
    {
        generate_event(_event_warning, "challenges: challenge_advance_for_controller_hs() for a controller who is not signed in.");
    }
    else
    {
        c_active_challenge_iterator_internal iterator;
        while (iterator.next_active_challenge_by_name(challenge_name))
        {
            c_active_challenge * active_challenge = iterator.get_active_challenge();
            while (!active_challenge->is_complete(controller_index) && (active_challenge->can_be_progressed_now(controller_index, NULL) || force))
            {
                challenge_progress_internal(controller_index, challenge_name, false, force);
            }

            if (!active_challenge->is_complete(controller_index))
            {
                generate_event(_event_warning, "challenge %s: could not complete challenge", string_id_get(challenge_name));
            }
        }
    }
}

void challenge_advance_for_controller_by_indices_hs(e_controller_index controller_index, long category_index, long challenge_index, bool force)
{
    if (!challenge_controller_signed_in(controller_index))
    {
        generate_event(_event_warning, "challenges: challenge_advance_for_controller_hs() for a controller who is not signed in.");
    }
    else
    {
        s_challenge_definition const * definition = challenge_definition_try_and_get(category_index, challenge_index);
        if (definition)
        {
            challenge_advance_for_controller_hs(controller_index, definition->challenge_name, force);
        }
    }
}

void challenge_complete_for_controller_by_indices_hs(e_controller_index controller_index, long category_index, long challenge_index, bool force)
{
    if (!challenge_controller_signed_in(controller_index))
    {
        generate_event(_event_warning, "challenges: challenge_advance_for_controller_hs() for a controller who is not signed in.");
    }
    else
    {
        s_challenge_definition const * definition = challenge_definition_try_and_get(category_index, challenge_index);
        if (definition)
        {
            challenge_complete_for_controller_hs(controller_index, definition->challenge_name, force);
        }
    }
}

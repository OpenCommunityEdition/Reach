/* ---------- headers */

#include "omaha\interface\components\exit_experience_pipe_component.h"

#include <string.h>

#include "blamlib\player_grades.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\challenges\challenge_definitions.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface_exit_experience.h"
#include "omaha\interface\user_interface_sound.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_test_game_type_campaign = 0x20082,
    k_test_game_type_firefight = 0x20083,
    k_test_game_type_custom = 0x20084,
    k_test_game_type_forge = 0x20086,
    k_test_game_type_matchmaking = 0x20242,
};

enum
{
    k_string_id_game_complete = 0x20233,
    k_string_id_time_spent = 0x20234,
    k_string_id_winning = 0x20235,
    k_string_id_hopper = 0x20236,
    k_string_id_invasion = 0x20237,
    k_string_id_commendation = 0x20238,
    k_string_id_challenge = 0x2023A,
    k_string_id_achievement = 0x20185,
    k_string_id_jackpot = 0x2023B,
    k_string_id_heat = 0x2023C,
    k_string_id_summary = 0x2023D,
    k_string_id_rank_up = 0x2023E,
    k_string_id_sub_rank_up = 0x2023F,
    k_string_id_complete_custom = 0x20240,
    k_string_id_complete_matchmade = 0x20241,
};

enum
{
    k_sound_index_game_complete = 72,
    k_sound_index_time_spent = 73,
    k_sound_index_winning = 74,
    k_sound_index_hopper = 75,
    k_sound_index_invasion = 76,
    k_sound_index_commendation = 77,
    k_sound_index_challenge = 78,
    k_sound_index_achievement = 79,
    k_sound_index_jackpot = 80,
    k_sound_index_heat = 81,
    k_sound_index_summary = 82,
    k_sound_index_sub_rank_up = 83,
    k_sound_index_rank_up = 84,
    k_sound_index_complete = 85,
    k_sound_index_looping = 86,
};

/* ---------- definitions */

/* ---------- globals */

static s_exit_experience_result g_matchmaking_result =
{
    25, -1, 35, 40, 50, 60, 80, 90, 100, 110,
    {
        { 132026, 8, 20 },
        { 224, 110, 520 },
        { 762, 7, 77 },
        { 837, 12, 99 },
        { 1122, 0, 2000 },
        { 1026, 210, 320 },
        { 358, 110, 120 },
        { 623, 0, 120 },
    },
    8,
    {
        { 0, 0, 20 },
        { 0, 1, 100 },
        { 1, 0, 25 },
        { 1, 1, 20 },
        { 1, 2, 100 },
        { 1, 3, 25 },
        { 2, 0, 300 },
        { 2, 1, 180 },
        { 3, 0, 20 },
        { 3, 1, 240 },
    },
    4,
    3,
    20,
    1250,
    15,
};

static s_static_array<long, 10> const k_campaign_test_cookies =
{
    { 10, -1, 30, 40, 50, 60, 80, 90, 100, 110 }
};

static s_static_array<long, 10> const k_custom_test_cookies =
{
    { 10, -1, -1, -1, -1, -1, -1, 90, -1, -1 }
};

static s_static_array<long, 10> const k_firefight_test_cookies =
{
    { -1, 20, -1, -1, -1, 60, 80, 90, -1, 110 }
};

static s_static_array<long, 10> const k_matchmaking_test_cookies =
{
    { -1, 20, -1, 40, -1, 60, 80, 90, 100, 110 }
};

s_cui_component_description const c_cui_class_component_description<c_exit_experience_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    0x0010004D,
    9,
    &cui_component_create<c_exit_experience_pipe_component>,
    &cui_component_clone<c_exit_experience_pipe_component>,
    &cui_component_destroy
};

/* ---------- public code */

inline argb_color real_rgb_to_real_argb(rgb_color color)
{
    argb_color result;
    result.rgb = color;
    return result;
}

void exit_experience_set_test_parameters_hs(
    long game_type,
    char const * mask_string,
    long commendation_count,
    long challenge_count,
    long achievement_count,
    long previous_cookies,
    long current_cookies)
{
    s_static_array<long, 10> const * cookie_values = &k_campaign_test_cookies;
    bool matchmaking = false;

    switch (game_type)
    {
    case k_test_game_type_campaign:
        cookie_values = &k_campaign_test_cookies;
        matchmaking = true;
        break;
    case k_test_game_type_firefight:
        cookie_values = &k_firefight_test_cookies;
        break;
    case k_test_game_type_custom:
    case k_test_game_type_forge:
        cookie_values = &k_custom_test_cookies;
        break;
    case k_test_game_type_matchmaking:
        cookie_values = &k_matchmaking_test_cookies;
        matchmaking = true;
        break;
    }

    *reinterpret_cast<s_static_array<long, 10> *>(&g_matchmaking_result.game_complete_cookies) = *cookie_values;

    g_matchmaking_result.commendation_count = int_min<long>(commendation_count, 8);
    g_matchmaking_result.challenge_count = int_min<long>(challenge_count, 10);
    g_matchmaking_result.achievement_count = achievement_count;
    g_matchmaking_result.previous_cookies = previous_cookies;
    g_matchmaking_result.current_cookies = current_cookies;
    g_matchmaking_result.is_matchmade_game = matchmaking;

    long mask_length = (mask_string != 0) ? static_cast<long>(strlen(mask_string)) : 0;
    for (unsigned long i = 0; i < 10; ++i)
    {
        if (static_cast<long>(i) >= 0 && static_cast<long>(i) < mask_length && (&g_matchmaking_result.game_complete_cookies)[i] > 0 && mask_string[i] == '0')
        {
            (&g_matchmaking_result.game_complete_cookies)[i] = -1;
        }
    }
}

c_exit_experience_pipe::c_exit_experience_pipe(void) :
    c_cui_screen_pipe(),
    m_item_count(0),
    m_visible_item_count(0),
    m_current_item_index(_state_none),
    m_commendation_count(0),
    m_challenge_count(0),
    m_achievements_count(0),
    m_cookies_total(0),
    m_cookies_previous_value(0),
    m_cookies_new_value(0),
    m_credits_previous_value(0),
    m_credits_new_value(0),
    m_is_matchmade_game(0),
    m_driving_controller_index(k_any_controller),
    m_test_mode(false),
    m_skip_animation(false),
    m_complete(false),
    m_go_to_next_item(false),
    m_skip_to_end(false),
    m_went_to_next_item_event_name(NONE),
    m_rank_increased_event_name(NONE),
    m_subrank_increased_event_name(NONE),
    m_last_update_milliseconds(0xFFFFFFFF)
{
    tag_reference_initialize(&m_counting_sound_reference);
    tag_reference_initialize(&m_current_sound_reference);
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
    memset(&m_player_primary_model_tint_color, 0, sizeof(m_player_primary_model_tint_color));
    memset(&m_player_secondary_model_tint_color, 0, sizeof(m_player_secondary_model_tint_color));
    memset(&m_player_tertiary_model_tint_color, 0, sizeof(m_player_tertiary_model_tint_color));
    memset(&m_player_quaternary_model_tint_color, 0, sizeof(m_player_quaternary_model_tint_color));
}

void c_exit_experience_pipe::update(c_cui_update_context * update_context)
{
    if (!VALID_CONTROLLER(m_driving_controller_index))
    {
        static long error_count = 0;
        if (error_count++ < 1)
        {
            generate_event(_event_warning, "UI:Start Menu Options: no driving controller bound, your options will be borked");
        }
    }

    m_last_update_milliseconds = update_context->get_milliseconds();
    s_exit_experience_result const * exit_result = user_interface_exit_experience_state_get();
    s_user_interface_shared_globals const * shared_globals = user_interface_shared_tag_globals_try_and_get();

    if (exit_result == 0)
    {
        exit_result = &g_matchmaking_result;
        if (VALID_CONTROLLER(m_driving_controller_index))
        {
            c_controller_interface const * controller = controller_get(m_driving_controller_index);
            c_player_profile_interface const * profile = controller->get_player_profile_interface();
            if (profile != 0)
            {
                profile->get_player_appearance(&g_matchmaking_result.configuration.client.appearance);
                game_engine_variant_get_player_and_team_colors(
                    0,
                    g_matchmaking_result.configuration.client.appearance.player_model_choice,
                    _multiplayer_team_none,
                    false,
                    g_matchmaking_result.configuration.client.appearance.change_color_index,
                    g_matchmaking_result.colors);
            }
        }
    }

    clear_items();

    if (shared_globals != 0)
    {
        s_user_interface_sounds const * ui_sounds = static_cast<s_user_interface_sounds const *>(
            tag_get(k_user_interface_sounds_definition_tag, shared_globals->default_sounds.index));

        if (exit_result != 0)
        {
            long const * cookie_values = &exit_result->game_complete_cookies;
            m_cookies_total = 0;
            memcpy(&m_player_configuration, &exit_result->configuration, sizeof(m_player_configuration));
            m_player_primary_model_tint_color = real_rgb_to_real_argb(exit_result->model_colors[0]);
            m_player_secondary_model_tint_color = real_rgb_to_real_argb(exit_result->model_colors[1]);
            m_player_tertiary_model_tint_color = real_rgb_to_real_argb(exit_result->model_colors[2]);
            m_player_quaternary_model_tint_color = real_rgb_to_real_argb(exit_result->model_colors[3]);
            m_counting_sound_reference = ui_sounds->sounds[k_sound_index_looping];

            add_item(k_string_id_game_complete, cookie_values[0], _state_game_complete, ui_sounds->sounds[k_sound_index_game_complete]);
            add_item(k_string_id_time_spent, cookie_values[1], _state_time_spent, ui_sounds->sounds[k_sound_index_time_spent]);
            add_item(k_string_id_winning, cookie_values[2], _state_winning, ui_sounds->sounds[k_sound_index_winning]);
            add_item(k_string_id_hopper, cookie_values[3], _state_hopper, ui_sounds->sounds[k_sound_index_hopper]);
            add_item(k_string_id_invasion, cookie_values[4], _state_invasion, ui_sounds->sounds[k_sound_index_invasion]);
            add_item(k_string_id_commendation, cookie_values[5], _state_commendation, ui_sounds->sounds[k_sound_index_commendation]);
            add_item(k_string_id_challenge, cookie_values[6], _state_challenge, ui_sounds->sounds[k_sound_index_challenge]);
            add_item(k_string_id_achievement, cookie_values[7], _state_achievement, ui_sounds->sounds[k_sound_index_achievement]);
            add_item(k_string_id_jackpot, cookie_values[8], _state_jackpot, ui_sounds->sounds[k_sound_index_jackpot]);
            add_item(k_string_id_heat, cookie_values[9], _state_heat, ui_sounds->sounds[k_sound_index_heat]);

            for (long i = 0; i < exit_result->commendation_count; ++i)
            {
                add_commendation(
                    exit_result->commendations[i].name,
                    exit_result->commendations[i].previous_progress,
                    exit_result->commendations[i].current_progress);
            }

            for (long i = 0; i < exit_result->challenge_count; ++i)
            {
                s_challenge_definition const * challenge_definition = challenge_definition_try_and_get(
                    exit_result->challenges[i].category_index,
                    exit_result->challenges[i].challenge_index);
                if (challenge_definition != 0)
                {
                    add_challenge(challenge_definition->challenge_name, exit_result->challenges[i].cookie_reward);
                }
            }

            m_achievements_count = exit_result->achievement_count;
            m_cookies_previous_value = exit_result->previous_cookies;
            m_cookies_new_value = exit_result->current_cookies;
            m_credits_previous_value = exit_result->previous_cookies - exit_result->spent_cookies;
            m_credits_new_value = exit_result->current_cookies - exit_result->spent_cookies;
            m_is_matchmade_game = exit_result->is_matchmade_game;
        }

        m_went_to_next_item_event_name = NONE;
        m_rank_increased_event_name = NONE;
        m_subrank_increased_event_name = NONE;

        if (m_go_to_next_item)
        {
            m_go_to_next_item = false;
            if (m_visible_item_count >= 0 && m_visible_item_count < m_item_count)
            {
                m_went_to_next_item_event_name = m_items[m_visible_item_count].name;
                m_current_item_index = m_items[m_visible_item_count].bonus_type;
                m_current_sound_reference = m_items[m_visible_item_count].sound_reference;
                ++m_visible_item_count;
            }
            else if (!m_test_mode)
            {
                m_went_to_next_item_event_name = k_string_id_summary;
                m_current_item_index = _state_summary;
                m_current_sound_reference = ui_sounds->sounds[k_sound_index_summary];
                m_test_mode = true;
            }
            else
            {
                if (!m_skip_animation)
                {
                    e_player_grade last_viewed_grade;
                    bool ok = false;
                    c_player_profile_interface * player_profile = 0;
                    e_player_sub_grade base_sub_grade;
                    e_player_sub_grade earned_sub_grade;
                    e_player_grade grade;
                    s_player_sub_grade_definition sub_grade_definition;
                    if (VALID_CONTROLLER(m_driving_controller_index))
                    {
                        c_controller_interface * controller = controller_get(m_driving_controller_index);
                        if (controller->in_use())
                        {
                            player_profile = controller->get_player_profile_interface_writable();
                        }
                    }

                    if (player_profile != 0)
                    {
                        last_viewed_grade = player_profile->get_last_viewed_player_grade();
                        base_sub_grade = player_profile->get_last_viewed_player_sub_grade();
                        if (user_interface_exit_experience_state_get() == 0)
                        {
                            last_viewed_grade = _player_grade_0;
                            base_sub_grade = _player_sub_grade_0;
                        }

                        grade = player_rewards_get_grade(m_cookies_new_value);
                        earned_sub_grade = player_rewards_get_sub_grade(m_cookies_new_value);
                        ok = player_rewards_get_grade_cookie_definition(
                            grade,
                            earned_sub_grade,
                            &sub_grade_definition);

                        if (grade > last_viewed_grade)
                        {
                            m_went_to_next_item_event_name = k_string_id_rank_up;
                            if (ok)
                            {
                                m_rank_increased_event_name = sub_grade_definition.name;
                            }
                            m_current_item_index = _state_rank_up;
                            m_current_sound_reference = ui_sounds->sounds[k_sound_index_rank_up];
                            m_skip_animation = true;
                        }
                        else if (grade == last_viewed_grade && earned_sub_grade > base_sub_grade)
                        {
                            m_went_to_next_item_event_name = k_string_id_sub_rank_up;
                            if (ok)
                            {
                                m_subrank_increased_event_name = sub_grade_definition.name;
                            }
                            m_current_item_index = _state_sub_rank_up;
                            m_current_sound_reference = ui_sounds->sounds[k_sound_index_sub_rank_up];
                            m_skip_animation = true;
                        }
                        else
                        {
                            m_skip_animation = true;
                        }

                        if (grade != last_viewed_grade || earned_sub_grade != base_sub_grade)
                        {
                            player_profile->set_last_viewed_player_grade(grade, true);
                            player_profile->set_last_viewed_player_sub_grade(earned_sub_grade, true);
                        }
                    }
                    else
                    {
                        m_skip_animation = true;
                    }
                }

                if (m_skip_animation && m_went_to_next_item_event_name == -1)
                {
                    if (!m_complete)
                    {
                        if (m_is_matchmade_game != 0)
                        {
                            m_went_to_next_item_event_name = k_string_id_complete_matchmade;
                        }
                        else
                        {
                            m_went_to_next_item_event_name = k_string_id_complete_custom;
                        }
                    }
                    m_complete = true;
                    m_current_item_index = _state_complete;
                    m_current_sound_reference = ui_sounds->sounds[k_sound_index_complete];
                }
            }
        }

        if (m_skip_to_end)
        {
            m_skip_to_end = false;
            if (m_current_item_index <= _state_summary)
            {
                m_visible_item_count = m_item_count;
                m_test_mode = true;
                m_current_item_index = _state_summary;
                m_go_to_next_item = true;
            }
        }
    }
}

void c_exit_experience_pipe::clear_items(void)
{
    m_item_count = 0;
    m_commendation_count = 0;
}

void c_exit_experience_pipe::add_item(
    long title_string_id,
    long cookie_amount,
    c_enum<e_state, unsigned char, _state_none, k_state_count, s_default_enum_string_resolver> state,
    s_tag_reference const & sound)
{
    if (static_cast<unsigned long>(m_item_count) < k_max_items && cookie_amount > 0)
    {
        m_items[m_item_count].name = title_string_id;
        m_items[m_item_count].value = cookie_amount;
        m_items[m_item_count].bonus_type = state;
        m_items[m_item_count].sound_reference = sound;
        ++m_item_count;
        m_cookies_total += cookie_amount;
    }
}

void c_exit_experience_pipe::add_commendation(long name, long previous_progress, long current_progress)
{
    if (static_cast<unsigned long>(m_commendation_count) < k_max_commendations)
    {
        m_commendations[m_commendation_count].name = name;
        m_commendations[m_commendation_count].previous_value = previous_progress;
        m_commendations[m_commendation_count].new_value = current_progress;
        ++m_commendation_count;
    }
}

void c_exit_experience_pipe::add_challenge(long name, long cookie_reward)
{
    if (static_cast<unsigned long>(m_challenge_count) < k_max_challenges)
    {
        m_challenges[m_challenge_count].name = name;
        m_challenges[m_challenge_count].value = cookie_reward;
        ++m_challenge_count;
    }
}

unsigned long c_exit_experience_pipe::get_last_update_time(void)
{
    return m_last_update_milliseconds;
}

void c_exit_experience_pipe::set_go_to_next_item(void)
{
    m_go_to_next_item = true;
}

void c_exit_experience_pipe::set_skip_to_end(void)
{
    m_skip_to_end = true;
}

c_exit_experience_pipe_component::c_exit_experience_pipe_component(void) :
    c_screen_pipe_component(
        c_cui_class_component_description<c_exit_experience_pipe_component>::get(),
        c_cui_class_property_table<c_screen_pipe_component>::get_instance()),
    m_go_to_next_item(false),
    m_skip_to_end(false)
{
}

c_exit_experience_pipe_component::c_exit_experience_pipe_component(c_exit_experience_pipe_component const & other) :
    c_screen_pipe_component(other),
    m_go_to_next_item(other.m_go_to_next_item),
    m_skip_to_end(other.m_skip_to_end)
{
}

c_exit_experience_pipe * c_exit_experience_pipe_component::get_pipe(void) const
{
    return static_cast<c_exit_experience_pipe *>(c_screen_pipe_component::get_pipe());
}

void c_exit_experience_pipe_component::do_update(c_cui_update_context * update_context)
{
    c_screen_pipe_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        c_exit_experience_pipe * pipe = get_pipe();
        if (pipe != 0)
        {
            if (m_skip_to_end)
            {
                m_go_to_next_item = false;
                m_skip_to_end = false;
                pipe->set_skip_to_end();
            }
            else if (m_go_to_next_item)
            {
                m_go_to_next_item = false;
                pipe->set_go_to_next_item();
            }

            if (pipe->get_last_update_time() != update_context->get_milliseconds())
            {
                pipe->update(update_context);
            }
        }
    }
}

c_cui_screen_pipe * c_exit_experience_pipe_component::do_create_pipe(void)
{
#line 624 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\exit_experience_pipe_component.cpp"
    return new(__FILE__, 624, _ui_allocation_marker) c_exit_experience_pipe();
}

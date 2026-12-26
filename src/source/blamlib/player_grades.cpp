/* ---------- headers */

#include "blamlib\player_grades.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence.h"
#include "omaha\interface\c_controller.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- prototypes */

e_player_grade get_highest_achievable_grade(void);
e_player_sub_grade get_highest_achievable_sub_grade(void);

/* ---------- globals */

long g_player_grade_override_cap = NONE;
long g_player_sub_grade_override_cap = NONE;

/* ---------- public code */

bool player_rewards_grade_and_subgrade_available(e_controller_index controller_index)
{
    bool available = false;
    if (VALID_CONTROLLER(controller_index) && player_grade_globals_try_and_get())
    {
        available = true;
    }
    return available;
}

e_player_grade player_rewards_get_controller_grade(e_controller_index controller_index)
{
    long cookie_total = 0;
    if (VALID_CONTROLLER(controller_index))
    {
        cookie_total = reward_persistence_get_cookie_total(controller_index);
    }
    else
    {
        generate_event(_event_error, "player_rewards:grades: Invalid controller index in player_rewards_get_controller_grade");
    }

    e_player_grade grade = player_rewards_get_grade(cookie_total);
    return grade;
}

e_player_sub_grade player_rewards_get_controller_sub_grade(e_controller_index controller_index)
{
    long cookie_total = reward_persistence_get_cookie_total(controller_index);
    e_player_sub_grade grade = player_rewards_get_sub_grade(cookie_total);
    return grade;
}

long player_rewards_get_controller_current_grade_name(e_controller_index controller_index)
{
    long player_grade = NONE; // Display name string ID
    e_player_grade current_grade = player_rewards_get_controller_grade(controller_index);
    e_player_sub_grade sub_grade = player_rewards_get_controller_sub_grade(controller_index);
    s_player_sub_grade_definition sub_grade_definition;
    if (player_rewards_get_grade_cookie_definition(current_grade, sub_grade, &sub_grade_definition))
    {
        player_grade = sub_grade_definition.name;
    }
    return player_grade;
}

long player_rewards_get_controller_next_grade_name(e_controller_index controller_index)
{
    long next_grade_name = NONE;
    e_player_grade current_grade = player_rewards_get_controller_grade(controller_index);
    e_player_sub_grade sub_grade = player_rewards_get_controller_sub_grade(controller_index);
    s_player_sub_grade_definition sub_grade_definition;
    if (player_rewards_get_next_grade_cookie_definition(current_grade, sub_grade, &sub_grade_definition))
    {
        next_grade_name = sub_grade_definition.name;
    }
    return next_grade_name;
}

long player_rewards_get_controller_current_grade_cookie_threshold(e_controller_index controller_index)
{
    long threshold = 0;
    e_player_grade player_grade = player_rewards_get_controller_grade(controller_index);
    e_player_sub_grade sub_grade = player_rewards_get_controller_sub_grade(controller_index);
    s_player_sub_grade_definition sub_grade_definition;
    if (player_rewards_get_grade_cookie_definition(player_grade, sub_grade, &sub_grade_definition))
    {
        threshold = sub_grade_definition.cookie_threshold;
    }
    return threshold;
}

long player_rewards_get_controller_next_grade_cookie_threshold(e_controller_index controller_index)
{
    long next_threshold = NONE;
    e_player_grade player_grade = player_rewards_get_controller_grade(controller_index);
    e_player_sub_grade sub_grade = player_rewards_get_controller_sub_grade(controller_index);
    s_player_sub_grade_definition sub_grade_definition;
    if (player_rewards_get_next_grade_cookie_definition(player_grade, sub_grade, &sub_grade_definition))
    {
        next_threshold = sub_grade_definition.cookie_threshold;
    }
    return next_threshold;
}

e_player_grade player_rewards_get_grade(long cookie_count)
{
    e_player_grade grade = _player_grade_0;
    s_player_grade_globals_definition const * grade_globals = player_grade_globals_try_and_get();
    if (grade_globals)
    {
        e_player_grade highest_grade = get_highest_achievable_grade();
        while (grade < grade_globals->player_grades.count - 1 && grade < highest_grade)
        {
            s_player_grade_definition const * next_grade = static_cast<s_player_grade_definition const *>(
                tag_block_get_element_with_size(&grade_globals->player_grades, grade + 1, sizeof(s_player_grade_definition)));
            s_player_sub_grade_definition grade_definition;
            if (next_grade->sub_grades.count > 0 &&
                player_rewards_get_grade_cookie_definition(static_cast<e_player_grade>(grade + 1), _player_sub_grade_0, &grade_definition))
            {
                if (cookie_count < grade_definition.cookie_threshold)
                {
                    break;
                }
                else
                {
                    grade++;
                }
            }
            else
            {
                generate_event(_event_critical, "game:player_rewards: _player_grade_%i has no defined sub_grades", grade + 2);
                break;
            }
        }
    }
    else
    {
        generate_event(_event_error, "game:player_rewards: No player grade globals tag referenced from game globals");
    }
    return grade;
}

e_player_sub_grade player_rewards_get_sub_grade(long cookie_count)
{
    e_player_grade grade = player_rewards_get_grade(cookie_count);
    s_player_grade_globals_definition const * player_grade_globals = player_grade_globals_try_and_get();
    e_player_sub_grade sub_grade = _player_sub_grade_0;
    if (player_grade_globals && VALID_INDEX(grade, player_grade_globals->player_grades.count))
    {
        s_player_grade_definition const * grade_definition = static_cast<s_player_grade_definition const *>(
            tag_block_get_element_with_size(&player_grade_globals->player_grades, grade, sizeof(s_player_grade_definition)));
        e_player_grade highest_grade = get_highest_achievable_grade();
        e_player_sub_grade highest_sub_grade = static_cast<e_player_sub_grade>(k_player_sub_grade_count - 1);
        if (grade == highest_grade)
        {
            highest_sub_grade = get_highest_achievable_sub_grade();
        }
        while (sub_grade < grade_definition->sub_grades.count - 1 && sub_grade < highest_sub_grade)
        {
            s_player_sub_grade_definition sub_grade_definition;
            if (player_rewards_get_grade_cookie_definition(grade, static_cast<e_player_sub_grade>(sub_grade + 1), &sub_grade_definition))
            {
                if (cookie_count < sub_grade_definition.cookie_threshold)
                {
                    break;
                }
                else
                {
                    sub_grade++;
                }
            }
            else
            {
                break;
            }
        }
    }
    else
    {
        generate_event(_event_error, "game:player_rewards: No player grade globals tag referenced from game globals");
    }
    return sub_grade;
}

bool player_rewards_get_grade_cookie_definition(
    e_player_grade grade,
    e_player_sub_grade sub_grade,
    s_player_sub_grade_definition * definition)
{
    bool success = false;
    s_player_sub_grade_definition const * sub_grade_definition = NULL;
    s_player_grade_globals_definition const * grade_globals = player_grade_globals_try_and_get();
    if (grade_globals)
    {
        if (VALID_INDEX(grade, grade_globals->player_grades.count))
        {
            s_player_grade_definition const * grade_definition = static_cast<s_player_grade_definition const *>(
                tag_block_get_element_with_size(&grade_globals->player_grades, grade, sizeof(s_player_grade_definition)));
            if (VALID_INDEX(sub_grade, grade_definition->sub_grades.count))
            {
                s_player_grade_configuration const & player_grade_configuration = get_network_configuration().player_grades;
                long override_threshold = NONE;
                if (player_grade_configuration.indices.valid(grade) && player_grade_configuration.indices[grade].valid(sub_grade))
                {
                    override_threshold = player_grade_configuration.indices[grade][sub_grade];
                }

                sub_grade_definition = static_cast<s_player_sub_grade_definition const *>(
                    tag_block_get_element_with_size(&grade_definition->sub_grades, sub_grade, sizeof(s_player_sub_grade_definition)));
                *definition = *sub_grade_definition;
                if (override_threshold >= 0)
                {
                    definition->cookie_threshold = override_threshold;
                }
                success = true;
            }
            else
            {
                generate_event(_event_error, "game:player_rewards: _player_grade_%i has no defined sub_grades", grade + 1);
            }
        }
        else if (grade_globals->player_grades.count == 0)
        {
            generate_event(_event_error, "game:player_rewards: player_grade_globals is empty!");
        }
        else
        {
            generate_event(_event_error, "game:player_rewards: _player_grade_%i is not in player_grade_globals!", grade + 1);
        }
    }
    return success;
}

bool player_rewards_grade_is_or_exceeds_max_grade(e_player_grade grade, e_player_sub_grade sub_grade)
{
    return grade > get_highest_achievable_grade() ||
        (grade == get_highest_achievable_grade() && sub_grade >= get_highest_achievable_sub_grade());
}

bool player_rewards_get_next_grade_cookie_definition(
    e_player_grade grade,
    e_player_sub_grade sub_grade,
    s_player_sub_grade_definition * definition)
{
    bool success = false;
    s_player_grade_globals_definition const * grade_globals = player_grade_globals_try_and_get();
    if (grade_globals)
    {
        s_player_grade_definition const * grade_definition = static_cast<s_player_grade_definition const *>(
            tag_block_get_element_with_size(&grade_globals->player_grades, grade, sizeof(s_player_grade_definition)));
        if (VALID_INDEX(sub_grade + 1, grade_definition->sub_grades.count))
        {
            success = player_rewards_get_grade_cookie_definition(grade, static_cast<e_player_sub_grade>(sub_grade + 1), definition);
        }
        else if (VALID_INDEX(grade + 1, grade_globals->player_grades.count))
        {
            success = player_rewards_get_grade_cookie_definition(static_cast<e_player_grade>(grade + 1), _player_sub_grade_0, definition);
        }
        else
        {
            generate_event(_event_status, "game:player_rewards: trying to get next grade definition for a player already at maximum grade/subgrade.");
        }
    }
    return success;
}

long player_rewards_get_controller_grade_hs(e_controller_index controller_index)
{
    return player_rewards_get_controller_grade(controller_index);
}

long player_rewards_get_controller_sub_grade_hs(e_controller_index controller_index)
{
    return player_rewards_get_controller_sub_grade(controller_index);
}

void player_rewards_notify_game_starting(void)
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->is_signed_in_to_machine())
        {
            c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
            if (profile)
            {
                profile->set_recently_advanced_grades(false);
                profile->set_recently_advanced_sub_grades(false);
            }
        }
    }
}

void c_player_profile_interface::set_recently_advanced_grades(bool recently_advanced)
{
    m_recently_advanced_grades = recently_advanced;
}

void c_player_profile_interface::set_recently_advanced_sub_grades(bool recently_advanced)
{
    m_recently_advanced_sub_grades = recently_advanced;
}

/* ---------- private code */

e_player_grade get_highest_achievable_grade(void)
{
    long max_grade = k_player_grade_count - 1;
    s_player_grade_configuration const & network_configuration = get_network_configuration().player_grades;
    max_grade = network_configuration.m_u32_1CF8;
    if (g_player_grade_override_cap != NONE)
    {
        max_grade = g_player_grade_override_cap;
        max_grade = PIN(max_grade, 0, k_player_grade_count - 1);
    }
    return static_cast<e_player_grade>(max_grade);
}

e_player_sub_grade get_highest_achievable_sub_grade(void)
{
    long highest_sub_grade = k_player_sub_grade_count - 1;
    s_player_grade_configuration const & configuration = get_network_configuration().player_grades;
    highest_sub_grade = configuration.m_u32_1CFC;
    if (g_player_sub_grade_override_cap != NONE)
    {
        highest_sub_grade = g_player_sub_grade_override_cap;
        highest_sub_grade = PIN(highest_sub_grade, 0, k_player_sub_grade_count - 1);
    }
    return static_cast<e_player_sub_grade>(highest_sub_grade);
}

/* ---------- headers */

#include "omaha\networking\online\online_achievements.h"
#include "omaha\game\player_rewards\player_achievements.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\interface\user_interface_exit_experience.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include <string.h>

/* ---------- constants */

#define VALID_HANDLE(handle) ((handle) != NULL && (handle) != INVALID_HANDLE_VALUE)

static unsigned long const k_achievement_id_table[k_achievement_count] =
{
    74, 71, 75, 67, 77, 68, 94, 93,
    65, 64, 72, 76, 78, 80, 82, 84,
    87, 90, 92, 98, 95, 96, 97, 70,
    101, 99, 100, 103, 104, 105, 102, 112,
    85, 110, 106, 109, 66, 108, 111, 107,
    69, 73, 79, 81, 83, 86, 88, 91,
    89, 121, 122, 123, 124, 125, 126, 127,
    128, 129, 130, 131, 132, 133, 134, 135,
    136, 137, 138, 139, 140, 141, 142, 143,
    144, 145, 146, 147, 148, 149, 150,
};

static float const k_cinematics_no_longer_playing_timeout = 2.0f;

/* ---------- definitions */

/* ---------- prototypes */

extern void * operator new(unsigned int size, void * where);

static void online_achievements_register_controller_monitor(void);
static void online_achievements_controller_initialize(e_controller_index controller_index);
static bool controller_has_achievement_by_name_internal(e_controller_index controller_index, long achievement_name, bool warn_if_invalid);
static void online_achievements_controller_achievements_begin_retrieval(e_controller_index controller_index);

/* ---------- globals */

char const * k_controller_achievement_failure_text[k_controller_achievement_failure_count] =
{
    "achievements are disabled",
    "profile is not in use",
    "profile is temporary",
    "controller is guest",
    "game conditions don't allow achievement",
    "controller already has achievement",
};

static e_controller_achievement_failure_reason g_last_failure_reasons[k_number_of_controllers][k_achievement_count];
static s_achievement_globals g_achievement_globals;

/* ---------- public code */

bool c_controller_interface::is_unsigned_in_user(void) const
{
    return reinterpret_cast<c_flags_no_init<e_controller_state_flags, unsigned long, k_controller_state_flag_count> const *>(m_data)->test(_controller_state_flag_unsigned_in_user);
}

bool c_controller_interface::in_use(void) const
{
    return is_signed_in_to_machine() || is_unsigned_in_user();
}

bool c_cui_screen_manager::category_active(e_window_index window_index, e_cui_screen_category category) const
{
    s_window const * window = get_window(window_index);
    return window->m_active_category_flags.test(category);
}

e_achievement operator++(e_achievement & value, int)
{
    e_achievement previous = value;
    value = static_cast<e_achievement>(value + 1);
    return previous;
}

c_achievements_enumerate_overlapped_task::c_achievements_enumerate_overlapped_task(char const * file, long line) :
    c_overlapped_task(file, line),
    m_controller_index(k_no_controller),
    m_enumeration_handle(NULL),
    m_achievements(NULL),
    m_achievement_count(0)
{
}

char const * c_achievements_enumerate_overlapped_task::get_context_string(void) const
{
    return "XUserCreateAchievementEnumerator";
}

void c_achievements_enumerate_overlapped_task::initialize(e_controller_index controller_index)
{
#line 229 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(VALID_CONTROLLER(controller_index));
#line 230 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(!VALID_HANDLE(m_enumeration_handle));
#line 231 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(m_achievement_count==0);
    m_controller_index = controller_index;
}

unsigned long c_achievements_enumerate_overlapped_task::start(void * platform_handle)
{
#line 242 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(VALID_CONTROLLER(m_controller_index));
#line 243 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(m_achievements==NULL);
#line 244 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(!VALID_HANDLE(m_enumeration_handle));

    unsigned long result = ERROR_SUCCESS;
    c_controller_interface * controller_interface = controller_get(m_controller_index);
    unsigned long const title_id = 0;
    unsigned __int64 const xuid = 0;
    unsigned long const achievement_detail_flags = XACHIEVEMENT_DETAILS_TFC;
    unsigned long const start_index = 0;
    unsigned long const achievement_count = k_achievement_count;
    unsigned long buffer_size;

    result = (controller_interface->is_signed_in_to_machine() && !controller_interface->is_guest())
        ? XUserCreateAchievementEnumerator(
            0,
            m_controller_index,
            xuid,
            achievement_detail_flags,
            start_index,
            achievement_count,
            &buffer_size,
            &m_enumeration_handle)
        : E_FAIL;

    if (result == ERROR_SUCCESS)
    {
        if (buffer_size <= k_achievement_count * sizeof(XACHIEVEMENT_DETAILS))
        {
#line 278 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
            m_achievements = static_cast<XACHIEVEMENT_DETAILS *>(overlapped_malloc_tracked(k_achievement_count * sizeof(XACHIEVEMENT_DETAILS), __FILE__, __LINE__));
            if (m_achievements != NULL)
            {
                result = XEnumerate(
                    m_enumeration_handle,
                    m_achievements,
                    k_achievement_count * sizeof(XACHIEVEMENT_DETAILS),
                    NULL,
                    static_cast<XOVERLAPPED *>(platform_handle));
            }
            else
            {
                generate_event(_event_error, "networking:online:achievements: unable to enumerate achievements for controller #%ld : insufficient memory!", m_controller_index);
                result = ERROR_NOT_ENOUGH_MEMORY;
            }
        }
        else
        {
            generate_event(_event_warning, "networking:online:achievements: unable to enumerate achievements for controller #%ld : unexpected memory requirements!", m_controller_index);
            result = ERROR_NOT_ENOUGH_MEMORY;
        }
    }
    else
    {
        generate_event(_event_error, "networking:online:achievements: XUserCreateAchievementEnumerator() failed with error 0x%08lX", result);
    }

    return result;
}

void c_achievements_enumerate_overlapped_task::success(unsigned long return_result)
{
    c_overlapped_task::success(return_result);
    if (g_achievement_globals.controller_monitor.controller_being_monitored(m_controller_index)
        && g_achievement_globals.controller_monitor.controller_get_xuid(m_controller_index) == g_achievement_globals.enumeration_xuid)
    {
        c_controller_interface * controller = controller_get(m_controller_index);
        controller->controller_reset_achievements();

        long count = return_result < 0 ? 0 : static_cast<long>(return_result);
        count = count > k_achievement_count ? k_achievement_count : count;

        for (long index = 0; index < count; index++)
        {
            bool achieved = (m_achievements[index].dwFlags & XACHIEVEMENT_DETAILS_ACHIEVED) != 0 ? true : false;
            if (achieved)
            {
                unsigned long achievement_id = m_achievements[index].dwId;
                e_achievement achievement_index = get_e_achievement_from_online_achievement_id(achievement_id);
                if (achievement_index >= _first_achievement && achievement_index < k_achievement_count)
                {
                    controller->controller_grant_achievement(achievement_index);
                }
                else
                {
                    generate_event(_event_error, "networking:online:achievements: unknown achievement ID #%ld", achievement_id);
                }
            }
        }
    }
    else
    {
        generate_event(_event_warning, "networking:achievements: enumeration completed w/success for a controller we no longer know/care about [%d]", m_controller_index);
    }
}

void c_achievements_enumerate_overlapped_task::failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error)
{
    c_overlapped_task::failure(calling_result, overlapped_error, overlapped_extended_error);
    if (g_achievement_globals.controller_monitor.controller_being_monitored(m_controller_index)
        && g_achievement_globals.controller_monitor.controller_get_xuid(m_controller_index) == g_achievement_globals.enumeration_xuid)
    {
        c_controller_interface * controller = controller_get(m_controller_index);
        controller->controller_reset_achievements();
    }
    else
    {
        generate_event(_event_warning, "networking:achievements: enumeration failed for a controller we no longer know/care about [%d]", m_controller_index);
    }
}

void c_achievements_enumerate_overlapped_task::complete(void)
{
    c_overlapped_task::complete();
    if (VALID_HANDLE(m_enumeration_handle))
    {
        CloseHandle(m_enumeration_handle);
        m_enumeration_handle = INVALID_HANDLE_VALUE;
    }
    if (m_achievements != NULL)
    {
        overlapped_free(m_achievements);
        m_achievements = NULL;
    }
    user_interface_controller_update_network_properties(m_controller_index);
}

c_achievement_write_overlapped_task::c_achievement_write_overlapped_task(char const * file, long line) :
    c_overlapped_task(file, line),
    m_controller_index(k_no_controller),
    m_achievement_storage(NULL)
{
    m_achievement_flags.clear();
}

char const * c_achievement_write_overlapped_task::get_context_string(void) const
{
    return "XUserWriteAchievements";
}

void c_achievement_write_overlapped_task::initialize(e_controller_index controller_index, c_big_flags_typed_no_init<long, 256> const * achievement_flags)
{
#line 437 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(VALID_CONTROLLER(controller_index));
#line 438 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(achievement_flags!=NULL);
    m_controller_index = controller_index;
    memcpy(&m_achievement_flags, achievement_flags, sizeof(m_achievement_flags));
}

unsigned long c_achievement_write_overlapped_task::start(void * platform_handle)
{
#line 450 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(VALID_CONTROLLER(m_controller_index));
#line 451 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(m_achievement_storage==NULL);

    c_controller_interface * controller = controller_get(m_controller_index);
    long achievement_count = 0;
    unsigned long error = ERROR_SUCCESS;
    e_achievement achievement;

    for (achievement = _first_achievement; achievement < k_achievement_count; achievement++)
    {
        if (m_achievement_flags.test(achievement))
        {
            controller->controller_grant_achievement(achievement);
            achievement_count++;
        }
    }

    if (achievement_count > 0)
    {
#line 474 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
        m_achievement_storage = static_cast<XUSER_ACHIEVEMENT *>(overlapped_malloc_tracked(achievement_count * sizeof(XUSER_ACHIEVEMENT), __FILE__, __LINE__));
        if (m_achievement_storage != NULL)
        {
            long storage_index = 0;
            for (achievement = _first_achievement; achievement < k_achievement_count; achievement++)
            {
                if (m_achievement_flags.test(achievement))
                {
                    unsigned long online_id = get_online_achievement_id_from_e_achievement(achievement);
                    if (online_id != 0)
                    {
                        m_achievement_storage[storage_index].dwUserIndex = m_controller_index;
                        m_achievement_storage[storage_index].dwAchievementId = online_id;
                        storage_index++;
                    }
                    else
                    {
                        generate_event(
                            _event_error,
                            "networking:online:achievements: game achievement #%ld ('%s') has no corresponding Xbox Achievement ID. The XLAST file and/or the source code file 'C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp' needs to be updated!",
                            achievement,
                            string_id_get_string_const(achievement_get_name(achievement)));
                        achievement_count--;
                    }
                }
            }

            if (achievement_count > 0)
            {
                error = controller->is_signed_in_to_machine()
                    ? XUserWriteAchievements(achievement_count, m_achievement_storage, static_cast<XOVERLAPPED *>(platform_handle))
                    : E_FAIL;
            }
            else
            {
                generate_event(_event_error, "networking:online:achievements: unable to write achievements for controller #%ld : see previous errors", m_controller_index);
                error = E_FAIL;
            }
        }
        else
        {
            generate_event(_event_error, "networking:online:achievements: unable to write achievements for controller #%ld : insufficient memory!", m_controller_index);
            error = ERROR_NOT_ENOUGH_MEMORY;
        }
    }
    else
    {
        generate_event(_event_error, "networking:online:achievements: no achievements to write!");
        error = E_FAIL;
    }

    return error;
}

void c_achievement_write_overlapped_task::complete(void)
{
    c_overlapped_task::complete();
    if (m_achievement_storage != NULL)
    {
        overlapped_free(m_achievement_storage);
        m_achievement_storage = NULL;
    }
}

void achievements_initialize(void)
{
#line 558 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    g_achievement_globals.enumeration_task = new(__FILE__, __LINE__, _overlapped_allocation_marker) c_achievements_enumerate_overlapped_task(__FILE__, __LINE__);
#line 559 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(g_achievement_globals.enumeration_task!=NULL);
#line 560 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    g_achievement_globals.achievement_write_task = new(__FILE__, __LINE__, _overlapped_allocation_marker) c_achievement_write_overlapped_task(__FILE__, __LINE__);
#line 561 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(g_achievement_globals.achievement_write_task!=NULL);

    for (e_controller_index controller_index = first_controller(); controller_index < k_number_of_controllers; controller_index++)
    {
        online_achievements_controller_initialize(controller_index);
    }

    g_achievement_globals.achievement_wait_for_cinematics_finished_timer = 0.0f;
    online_achievements_register_controller_monitor();
}

void achievements_dispose(void)
{
    if (g_achievement_globals.enumeration_task != NULL)
    {
        overlapped_track_delete(g_achievement_globals.enumeration_task);
        g_achievement_globals.enumeration_task = NULL;
    }
    if (g_achievement_globals.achievement_write_task != NULL)
    {
        overlapped_track_delete(g_achievement_globals.achievement_write_task);
        g_achievement_globals.achievement_write_task = NULL;
    }
}

void achievements_update(float world_seconds_elapsed)
{
    e_controller_index enumerate_controller_index = k_no_controller;
    e_controller_index write_controller_index = k_no_controller;

    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        if (g_achievement_globals.controller_monitor.controller_being_monitored(controller_index))
        {
            if (enumerate_controller_index == k_no_controller && g_achievement_globals.controllers[controller_index].needs_enumeration)
            {
                enumerate_controller_index = controller_index;
            }
            if (write_controller_index == k_no_controller && g_achievement_globals.controllers[controller_index].pending_achievement_writes.get_lowest_bit_set() != NONE)
            {
                write_controller_index = controller_index;
            }
        }
    }

    if (VALID_CONTROLLER(enumerate_controller_index) && !g_achievement_globals.enumeration_task->busy())
    {
        g_achievement_globals.enumeration_task->reset();
        g_achievement_globals.enumeration_task->initialize(enumerate_controller_index);
#line 628 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
        if (overlapped_task_start(g_achievement_globals.enumeration_task))
        {
            generate_event(_event_message, "networking:online:achievements: launched achievement enumeration async task for controller #%ld", enumerate_controller_index);
            g_achievement_globals.enumeration_xuid = g_achievement_globals.controller_monitor.controller_get_xuid(enumerate_controller_index);
            g_achievement_globals.controllers[enumerate_controller_index].needs_enumeration = false;
        }
        else
        {
            generate_event(_event_error, "networking:online:achievements: failed to launch achievement enumeration async task for controller #%ld", enumerate_controller_index);
        }
    }

    {
        bool start_menu_active = cui_screen_manager_get()->category_active(static_cast<e_window_index>(4), static_cast<e_cui_screen_category>(0));
        if (game_time_get_paused() || user_interface_xbox_guide_is_active() || !start_menu_active)
        {
            g_achievement_globals.achievement_wait_for_cinematics_finished_timer = 0.0f;
        }
        else if (cinematic_in_progress())
        {
            if (game_in_progress() && game_is_ui_shell())
            {
                g_achievement_globals.achievement_wait_for_cinematics_finished_timer = 0.0f;
            }
            else
            {
                g_achievement_globals.achievement_wait_for_cinematics_finished_timer = k_cinematics_no_longer_playing_timeout;
            }
        }
        else if (g_achievement_globals.achievement_wait_for_cinematics_finished_timer > 0.0f)
        {
            g_achievement_globals.achievement_wait_for_cinematics_finished_timer -= world_seconds_elapsed;
        }
    }

    if (VALID_CONTROLLER(write_controller_index)
        && !g_achievement_globals.achievement_write_task->busy()
        && g_achievement_globals.achievement_wait_for_cinematics_finished_timer <= 0.0f)
    {
        g_achievement_globals.achievement_write_task->reset();
        g_achievement_globals.achievement_write_task->initialize(write_controller_index, &g_achievement_globals.controllers[write_controller_index].pending_achievement_writes);
#line 684 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
        if (overlapped_task_start(g_achievement_globals.achievement_write_task))
        {
            generate_event(_event_message, "networking:online:achievements: launched achievement write async task for controller #%ld", write_controller_index);
            g_achievement_globals.controllers[write_controller_index].pending_achievement_writes.clear();
        }
        else
        {
            generate_event(_event_error, "networking:online:achievements: failed to launch achievement write async task for controller #%ld", write_controller_index);
        }
    }
}

bool controller_has_achievement(e_controller_index controller_index, e_achievement achievement)
{
    bool has_achievement = false;
#line 708 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(VALID_CONTROLLER(controller_index));
#line 709 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(VALID_INDEX(achievement, k_achievement_count));

    if (g_achievement_globals.controller_monitor.controller_being_monitored(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        has_achievement = controller->controller_has_achievement(achievement)
            || g_achievement_globals.controllers[controller_index].pending_achievement_writes.test(achievement);
    }

    return has_achievement;
}

bool controller_has_achievement_by_name(e_controller_index controller_index, long achievement_name)
{
    return controller_has_achievement_by_name_internal(controller_index, achievement_name, true);
}

bool controller_has_achievement_by_name_no_warn(e_controller_index controller_index, long achievement_name)
{
    return controller_has_achievement_by_name_internal(controller_index, achievement_name, false);
}

char const * controller_failure_reason_get_string_const(e_controller_achievement_failure_reason reason)
{
    char const * result = "";
    if (VALID_INDEX(reason, k_controller_achievement_failure_count))
    {
        result = k_controller_achievement_failure_text[reason];
    }
    return result;
}

void controller_grant_achievement(e_controller_index controller_index, e_achievement achievement)
{
#line 794 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(VALID_CONTROLLER(controller_index));
#line 795 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(VALID_INDEX(achievement, k_achievement_count));

    if (!g_achievement_globals.controller_monitor.controller_being_monitored(controller_index))
    {
        generate_event(_event_error, "networking:achievement: attempting to award achievement to non-active controller?!?!? [%d]", controller_index);
    }
    else
    {
        e_controller_achievement_failure_reason failure_reason = controller_get_achievement_failure_reason(controller_index, achievement, true, true);
        if (failure_reason == k_controller_achievement_failure_none)
        {
            g_achievement_globals.controllers[controller_index].pending_achievement_writes.set(achievement, true);
            user_interface_exit_experience_notify_achievement_achieved(controller_index);
        }
        else if (g_last_failure_reasons[controller_index][achievement] != failure_reason)
        {
            generate_event(_event_error, "game:achievements: failed to award achievement %d to controller %d because %s", achievement, controller_index, controller_failure_reason_get_string_const(failure_reason));
            g_last_failure_reasons[controller_index][achievement] = failure_reason;
        }
    }
}

e_controller_achievement_failure_reason controller_get_achievement_failure_reason(e_controller_index controller_index, e_achievement achievement, bool check_already_has, bool check_conditions)
{
    e_controller_achievement_failure_reason failure_reason = k_controller_achievement_failure_none;
    c_controller_interface * controller = controller_get(controller_index);
    s_player_identifier identifier;
    controller->get_player_identifier(&identifier);

    if (!game_achievements_enabled())
    {
        failure_reason = _controller_achievement_failure_achievements_disabled;
    }
    else if (!controller->in_use())
    {
        failure_reason = _controller_achievement_failure_profile_not_in_use;
    }
    else if (controller->is_unsigned_in_user())
    {
        failure_reason = _controller_achievement_failure_profile_temporary;
    }
    else if (controller->is_guest())
    {
        failure_reason = _controller_achievement_failure_controller_is_guest;
    }
    else if (check_conditions && !game_conditions_allow_achievement(controller_index, achievement))
    {
        failure_reason = _controller_achievement_failure_disallowed_by_conditions;
    }
    else if (controller_has_achievement(controller_index, achievement) && check_already_has)
    {
        failure_reason = _controller_achievement_failure_already_has_achievement;
    }

    return failure_reason;
}

void controller_grant_achievement_lsp_no_condition_check(e_controller_index controller_index, e_achievement achievement)
{
#line 843 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(VALID_CONTROLLER(controller_index));
#line 844 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(VALID_INDEX(achievement, k_achievement_count));

    generate_event(_event_critical, "networking:achievement: awarding achievement %d (no condition check) to controller [%d]", achievement, controller_index);

    if (!g_achievement_globals.controller_monitor.controller_being_monitored(controller_index))
    {
        generate_event(_event_error, "networking:achievement: attempting to award achievement (no condition check) to non-active controller? [%d]", controller_index);
    }
    else
    {
        e_controller_achievement_failure_reason failure_reason = controller_get_achievement_failure_reason(controller_index, achievement, true, false);
#line 860 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
        assert(failure_reason != _controller_achievement_failure_disallowed_by_conditions);
        if (failure_reason == k_controller_achievement_failure_none)
        {
            g_achievement_globals.controllers[controller_index].pending_achievement_writes.set(achievement, true);
            user_interface_exit_experience_notify_achievement_achieved(controller_index);
        }
    }
}

void controller_grant_achievement_by_name(e_controller_index controller_index, long achievement_name)
{
    e_achievement achievement = achievement_get_by_name(achievement_name);
    if (VALID_INDEX(achievement, k_achievement_count))
    {
        controller_grant_achievement(controller_index, achievement);
    }
    else
    {
        generate_event(_event_error, "networking:online:achievements: tried to grant uknown achievement '%s'", string_id_get_string_const(achievement_name));
    }
}

void scripting_grant_achievement_to_all_players_by_name(long achievement_name)
{
    c_player_in_game_iterator iterator;
    iterator.begin();
    while (iterator.next())
    {
        if (player_is_local(iterator.get_index()) && iterator.get_datum()->machine_controller_index != NONE)
        {
            controller_grant_achievement_by_name(iterator.get_datum()->machine_controller_index, achievement_name);
        }
    }
}

e_achievement get_e_achievement_from_online_achievement_id(unsigned long online_achievement_id)
{
    e_achievement result = k_achievement_none;
    for (e_achievement achievement = _first_achievement; achievement < k_achievement_count; achievement++)
    {
        if (k_achievement_id_table[achievement] == online_achievement_id)
        {
            result = achievement;
            break;
        }
    }
    return result;
}

unsigned long get_online_achievement_id_from_e_achievement(e_achievement achievement)
{
    unsigned long result = VALID_INDEX(achievement, k_achievement_count) ? k_achievement_id_table[achievement] : 0;
    return result;
}

c_achievement_controller_monitor::c_achievement_controller_monitor(void) :
    c_controller_monitor()
{
}

bool c_achievement_controller_monitor::controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    bool should_monitor = false;
    should_monitor = flags.test(_controller_monitor_flag_1_bit) && !flags.test(_controller_monitor_guest_bit);
    return should_monitor;
}

void c_achievement_controller_monitor::handle_controller_sign_in(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:achievements: controller %d being tracked for achievements", controller_index);
    online_achievements_controller_initialize(controller_index);
    online_achievements_controller_achievements_begin_retrieval(controller_index);
}

void c_achievement_controller_monitor::handle_controller_sign_out(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:achievements: controller %d no longer being tracked for achievements", controller_index);
    online_achievements_controller_initialize(controller_index);
}

/* ---------- private code */

static void online_achievements_register_controller_monitor(void)
{
    new(&g_achievement_globals.controller_monitor) c_achievement_controller_monitor();
    controller_change_notification_register(&g_achievement_globals.controller_monitor);
}

static void online_achievements_controller_initialize(e_controller_index controller_index)
{
    memset(&g_achievement_globals.controllers[controller_index], 0, sizeof(s_achievement_controller));
}

static bool controller_has_achievement_by_name_internal(e_controller_index controller_index, long achievement_name, bool warn_if_invalid)
{
    bool has_achievement = false;
    e_achievement achievement = achievement_get_by_name(achievement_name);
    if (VALID_INDEX(achievement, k_achievement_count))
    {
        has_achievement = controller_has_achievement(controller_index, achievement);
    }
    else if (warn_if_invalid)
    {
        generate_event(_event_message, "networking:online:achievements: controller_gas_achievement_by_name() - invalid achievement name '%s'", string_id_get_string_const(achievement_name));
    }
    return has_achievement;
}

static void online_achievements_controller_achievements_begin_retrieval(e_controller_index controller_index)
{
#line 967 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_achievements.cpp"
    assert(VALID_CONTROLLER(controller_index));
    g_achievement_globals.controllers[controller_index].needs_enumeration = true;
}

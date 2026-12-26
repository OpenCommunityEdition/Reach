/* ---------- headers */

#include "omaha\interface\cui_screens\challenge_toast_screen\challenge_toast_screen.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\challenges\challenge_definitions.h"
#include "omaha\game\game.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\interface.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_user_interface_challenge_toast_queue g_user_interface_challenge_toast_queue;

/* ---------- public code */

void user_interface_challenge_toast_queue_initialize(void)
{
    g_user_interface_challenge_toast_queue.initialize();
}

void user_interface_challenge_toast_queue_initialize_for_new_map(void)
{
    user_interface_challenge_toast_queue_suppress_challenge_toasts(false);
}

void user_interface_challenge_toast_queue_dispose(void)
{
    g_user_interface_challenge_toast_queue.dispose();
}

void user_interface_challenge_toast_queue_dispose_from_old_map(void)
{
}

void user_interface_challenge_toast_queue_update(void)
{
    g_user_interface_challenge_toast_queue.update();
}

void user_interface_challenge_toast_queue_suppress_challenge_toasts(bool suppress)
{
    g_user_interface_challenge_toast_queue.suppress_challenge_toasts(suppress);
}

void c_user_interface_challenge_toast_queue::suppress_challenge_toasts(bool suppress)
{
    m_suppress_challenge_toasts = suppress;
}

void user_interface_handle_challenge_progress(e_controller_index controller_index, long category_index, long challenge_index, e_challenge_set challenge_set, long current_progress, long required_progress)
{
    c_cui_challenge_toast_screen_reference * screen_reference = VALID_CONTROLLER(controller_index) ? user_interface_networking_get_challenge_toast_screen_reference(controller_index) : NULL;
    if (screen_reference)
    {
        s_cui_challenge_toast_parameters parameters;
        parameters.challenge_name = 0;
        parameters.category_index = category_index;
        parameters.challenge_index = challenge_index;
        parameters.challenge_set = challenge_set;
        parameters.controller_index = controller_index;
        parameters.cookie_reward = 0;
        parameters.current_progress = current_progress;
        parameters.required_progress = required_progress;
        parameters.type = _cui_challenge_toast_progress;
        g_user_interface_challenge_toast_queue.add_challenge_toast_to_queue(&parameters);
    }
}

void user_interface_handle_challenge_completion(e_controller_index controller_index, long category_index, long challenge_index, e_challenge_set challenge_set, long required_progress, long cookie_reward)
{
    c_cui_challenge_toast_screen_reference * screen_reference = VALID_CONTROLLER(controller_index) ? user_interface_networking_get_challenge_toast_screen_reference(controller_index) : NULL;
    if (screen_reference)
    {
        s_cui_challenge_toast_parameters parameters;
        parameters.challenge_name = 0;
        parameters.category_index = category_index;
        parameters.challenge_index = challenge_index;
        parameters.challenge_set = challenge_set;
        parameters.controller_index = controller_index;
        parameters.cookie_reward = cookie_reward;
        parameters.current_progress = required_progress;
        parameters.required_progress = required_progress;
        parameters.type = _cui_challenge_toast_completion;
        g_user_interface_challenge_toast_queue.add_challenge_toast_to_queue(&parameters);
    }
}

void user_interface_handle_challenge_disqualification(e_controller_index controller_index, long category_index, long challenge_index, e_challenge_set challenge_set)
{
    c_cui_challenge_toast_screen_reference * screen_reference = VALID_CONTROLLER(controller_index) ? user_interface_networking_get_challenge_toast_screen_reference(controller_index) : NULL;
    if (screen_reference)
    {
        s_cui_challenge_toast_parameters parameters;
        parameters.challenge_name = 0;
        parameters.category_index = category_index;
        parameters.challenge_index = challenge_index;
        parameters.challenge_set = challenge_set;
        parameters.controller_index = controller_index;
        parameters.cookie_reward = 0;
        parameters.current_progress = 0;
        parameters.required_progress = 0;
        parameters.type = _cui_challenge_toast_disqualification;
        g_user_interface_challenge_toast_queue.add_challenge_toast_to_queue(&parameters);
    }
}

void user_interface_handle_new_challenges(e_challenge_set challenge_set, bool challenges_already_received)
{
}

void c_user_interface_challenge_toast_queue::initialize(void)
{
    m_suppress_challenge_toasts = false;
}

void c_user_interface_challenge_toast_queue::update(void)
{
    if (!m_suppress_challenge_toasts && !m_queue.empty() && (game_is_ui_shell() || !interface_is_split_screen()))
    {
        s_cui_challenge_toast_parameters * parameters = &m_queue.front();
        e_controller_index controller_index = parameters->controller_index;
        c_cui_challenge_toast_screen_reference * screen_reference = user_interface_networking_get_challenge_toast_screen_reference(controller_index);
        if (screen_reference && !screen_reference->is_valid())
        {
            e_window_index window_index = user_interface_get_window_for_controller(controller_index);
            bool window_available = window_index == _console_window
                ? is_window_available(_console_window)
                : is_window_available(_console_window) && is_window_available(window_index);
            if (window_available && !window_manager_get()->get_fading() && !user_interface_networking_xbox_guide_was_active_recently())
            {
                parameters->challenge_name = recover_challenge_name(parameters->category_index, parameters->challenge_index);
                cui_challenge_toast_reference_create(screen_reference, controller_index, parameters);
                m_queue.erase(m_queue.begin());
            }
        }
    }
}

void c_user_interface_challenge_toast_queue::dispose(void)
{
}

void c_user_interface_challenge_toast_queue::add_challenge_toast_to_queue(s_cui_challenge_toast_parameters const * parameters)
{
    assert_decomp(parameters, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui_screens\\challenge_toast_screen\\challenge_toast_screen.cpp", 227);
    if (!m_queue.full())
    {
        m_queue.push_back(*parameters);
    }
    else
    {
        generate_event(_event_warning, "ui:user_interface_challenge_toast_queue: failed to enqueue new challenge toast; no room in queue");
    }
}

/* ---------- private code */

bool c_user_interface_challenge_toast_queue::is_window_available(e_window_index window_index) const
{
    bool result = false;
    if (cui_screen_manager_available())
    {
        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        result = !screen_manager->category_active(window_index, _cui_screen_category_2)
            && !screen_manager->category_active(window_index, _cui_screen_category_3)
            && !screen_manager->category_active(window_index, static_cast<e_cui_screen_category>(7))
            && !screen_manager->category_active(window_index, static_cast<e_cui_screen_category>(8))
            && !screen_manager->category_active(window_index, static_cast<e_cui_screen_category>(13));
    }
    return result;
}

long c_user_interface_challenge_toast_queue::recover_challenge_name(long category_index, long challenge_index) const
{
    s_challenge_definition const * definition = challenge_definition_try_and_get(category_index, challenge_index);
    return definition ? definition->challenge_name : 312;
}

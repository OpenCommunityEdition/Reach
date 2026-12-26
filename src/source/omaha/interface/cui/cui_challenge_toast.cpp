/* ---------- headers */

#include "omaha\interface\cui\cui_challenge_toast.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\user_interface_window_manager.h"

/* ---------- constants */

static char const k_cui_challenge_toast_source_file[] =
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_challenge_toast.cpp";

static long const k_cui_challenge_toast_pipe_type = 0x0010001e;
static long const k_cui_challenge_toast_screen_name_progress = 0x0002064a;
static long const k_cui_challenge_toast_screen_name_completion = 0x0002064b;
static long const k_cui_challenge_toast_screen_name_disqualification = 0x0002064c;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_cui_challenge_toast_parameters::c_cui_challenge_toast_parameters(void)
{
    cui_challenge_toast_parameters_set_defaults(this);
}

c_cui_challenge_toast_parameters::c_cui_challenge_toast_parameters(s_cui_challenge_toast_parameters const & parameters)
    : s_cui_challenge_toast_parameters(parameters)
{
}

bool c_cui_challenge_toast_screen_reference::create_by_tag_index(
    c_cui_screen_manager * manager,
    long tag_index,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_challenge_toast_parameters const * challenge_toast_parameters)
{
    assert_decomp(challenge_toast_parameters, k_cui_challenge_toast_source_file, 35);
    return c_cui_screen_reference::create_by_tag_index(
        manager,
        tag_index,
        screen_parameters,
        k_cui_challenge_toast_pipe_type,
        k_cui_challenge_toast_pipe_type,
        challenge_toast_parameters);
}

bool c_cui_challenge_toast_screen_reference::create_by_name(
    c_cui_screen_manager * manager,
    long name,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_challenge_toast_parameters const * challenge_toast_parameters)
{
    assert_decomp(challenge_toast_parameters, k_cui_challenge_toast_source_file, 48);
    return c_cui_screen_reference::create_by_name(
        manager,
        name,
        screen_parameters,
        k_cui_challenge_toast_pipe_type,
        k_cui_challenge_toast_pipe_type,
        challenge_toast_parameters);
}

bool c_cui_challenge_toast_screen_reference::create(
    c_cui_screen_manager * manager,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_challenge_toast_parameters const * challenge_toast_parameters)
{
    assert_decomp(challenge_toast_parameters, k_cui_challenge_toast_source_file, 60);

    long screen_name = NONE;
    switch (challenge_toast_parameters->type)
    {
    case _cui_challenge_toast_progress:
        screen_name = k_cui_challenge_toast_screen_name_progress;
        break;
    case _cui_challenge_toast_completion:
        screen_name = k_cui_challenge_toast_screen_name_completion;
        break;
    case _cui_challenge_toast_disqualification:
        screen_name = k_cui_challenge_toast_screen_name_disqualification;
        break;
    }

    return c_cui_screen_reference::create_by_name(
        manager,
        screen_name,
        screen_parameters,
        k_cui_challenge_toast_pipe_type,
        k_cui_challenge_toast_pipe_type,
        challenge_toast_parameters);
}

c_cui_challenge_toast_pipe::c_cui_challenge_toast_pipe(s_cui_challenge_toast_parameters const & parameters)
    : c_cui_screen_pipe()
    , m_parameters(parameters)
{
}

void cui_challenge_toast_parameters_set_defaults(s_cui_challenge_toast_parameters * parameters)
{
    assert_decomp(parameters, k_cui_challenge_toast_source_file, 96);

    parameters->controller_index = k_no_controller;
    parameters->type = static_cast<e_cui_challenge_toast_type>(NONE);
    parameters->challenge_set = static_cast<e_challenge_set>(0);
    parameters->challenge_name = NONE;
    parameters->current_progress = 0;
    parameters->required_progress = 0;
    parameters->cookie_reward = 0;
    parameters->category_index = NONE;
    parameters->challenge_index = NONE;
}

bool cui_challenge_toast_reference_create(
    c_cui_challenge_toast_screen_reference * reference,
    e_controller_index controller_index,
    s_cui_challenge_toast_parameters const * challenge_toast_parameters)
{
    bool result = false;

    assert_decomp(reference, k_cui_challenge_toast_source_file, 116);
    assert_decomp(challenge_toast_parameters, k_cui_challenge_toast_source_file, 117);

    if (cui_screen_manager_available())
    {
        c_cui_screen_manager * manager = cui_screen_manager_get();
        e_window_index window_index = user_interface_get_window_for_controller(controller_index);
        c_cui_screen_parameters screen_parameters(window_index, controller_index);
        result = reference->create(manager, &screen_parameters, challenge_toast_parameters);
    }
    else
    {
        generate_event(
            _event_error,
            "cui:challenge_toast: Failed to create challenge toast because !game_in_progress().  We probably will have to queue these up.");
    }

    return result;
}

/* ---------- private code */

c_cui_screen_pipe * c_cui_challenge_toast_screen_reference::do_create_pipe(void const * data)
{
    s_cui_challenge_toast_parameters const * parameters = static_cast<s_cui_challenge_toast_parameters const *>(data);
    return new(k_cui_challenge_toast_source_file, 88, _ui_allocation_marker) c_cui_challenge_toast_pipe(*parameters);
}

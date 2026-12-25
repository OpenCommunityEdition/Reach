/* ---------- headers */

#include "omaha\networking\logic\network_arbitration.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_managed_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_arbitration.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void network_arbitration_update_registration(void);

/* ---------- globals */

s_network_arbitration_globals network_arbitration_globals;

static char const * g_network_arbitration_status_string[4] =
{
    "arbitration-status-none",
    "arbitration-status-registration-in-progress",
    "arbitration-status-registered",
    "arbitration-status-registration-failed",
};

/* ---------- public code */

bool network_arbitration_initialize(void)
{
    memset(&network_arbitration_globals, 0, sizeof(network_arbitration_globals));
    network_arbitration_globals.arbitration_managed_session_index = NONE;
    network_arbitration_globals.initialized = true;
    return true;
}

void network_arbitration_destory(void)
{
    memset(&network_arbitration_globals, 0, sizeof(network_arbitration_globals));
    network_arbitration_globals.arbitration_managed_session_index = NONE;
}

void network_arbitration_update(void)
{
    network_arbitration_update_registration();
}

e_network_arbitration_status network_arbitration_get_status(void)
{
    return network_arbitration_globals.arbitration_status;
}

bool network_arbitration_initiate(long managed_session_index, unsigned __int64 nonce)
{
    bool initiation_success = false;

    assert_tag_debug_untracked_jul_11_2011(87, managed_session_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(88, nonce);
    assert_tag_debug_untracked_jul_11_2011(89, network_arbitration_get_status() != _network_arbitration_status_registration_in_progress);

    network_arbitration_globals.arbitration_status = _network_arbitration_status_registration_failed;
    network_arbitration_globals.arbitration_managed_session_index = managed_session_index;

    {
        void * session_handle;
        if (!managed_session_get_handle(managed_session_index, &session_handle))
        {
            generate_event(_event_warning, "networking:leaderboards:arbitration: failed to get session handle for session 0x%08X", managed_session_index);
        }
        else if (!online_arbitration_initiate_registration(session_handle, nonce))
        {
            generate_event(_event_warning, "networking:leaderboards:arbitration: failed to initiate registration for session 0x%08X", managed_session_index);
        }
        else
        {
            generate_event(_event_message, "networking:leaderboards:arbitration: initiated arbitration registration for session 0x%08X handle 0x%08X nonce %I64d", managed_session_index, session_handle, nonce);
            network_arbitration_globals.arbitration_status = _network_arbitration_status_registration_in_progress;
            initiation_success = true;
        }
    }

    return initiation_success;
}

bool network_arbitration_get_results(long managed_session_index, s_arbitration_registration_result * registration_result)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(130, managed_session_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(131, registration_result);

    if (managed_session_index != network_arbitration_globals.arbitration_managed_session_index)
    {
        generate_event(_event_error, "networking:leaderboards:arbitration: failed to get arbitration result, session mismatch [0x%08X != 0x%08X]", managed_session_index, network_arbitration_globals.arbitration_managed_session_index);
    }
    else if (network_arbitration_globals.arbitration_status != _network_arbitration_status_registered)
    {
        assert_tag_debug_untracked_jul_11_2011(141, VALID_INDEX(network_arbitration_globals.arbitration_status, NUMBEROF(g_network_arbitration_status_string)));
        generate_event(_event_error, "networking:leaderboards:arbitration: failed to get arbitration result, arbitration state not registered [0x%08X %s]", managed_session_index, g_network_arbitration_status_string[network_arbitration_globals.arbitration_status]);
    }
    else
    {
        *registration_result = network_arbitration_globals.registration_result;
        success = true;
    }

    return success;
}

/* ---------- private code */

static void network_arbitration_update_registration(void)
{
    if (network_arbitration_globals.arbitration_status == _network_arbitration_status_registration_in_progress)
    {
        e_online_arbitration_registration_status registration_status = _online_arbitration_registration_none;
        registration_status = online_arbitration_registration_get_status();
        switch (registration_status)
        {
        case _online_arbitration_registration_in_progress:
            break;

        case _online_arbitration_registration_complete_failed:
            generate_event(_event_warning, "networking:leaderboards:arbitration: registration failed for session 0x%08X", network_arbitration_globals.arbitration_managed_session_index);
            network_arbitration_globals.arbitration_status = _network_arbitration_status_registration_failed;
            break;

        case _online_arbitration_registration_complete_success:
            generate_event(_event_message, "networking:leaderboards:arbitration: registration completed for session 0x%08X", network_arbitration_globals.arbitration_managed_session_index);
            if (!online_arbitration_registration_get_result(&network_arbitration_globals.registration_result))
            {
                generate_event(_event_message, "networking:leaderboards:arbitration: registration completed, but we failed to get results for session 0x%08X", network_arbitration_globals.arbitration_managed_session_index);
                network_arbitration_globals.arbitration_status = _network_arbitration_status_registration_failed;
            }
            else
            {
                network_arbitration_globals.arbitration_status = _network_arbitration_status_registered;
            }
            break;

        case _online_arbitration_registration_none:
            generate_event(_event_error, "networking:leaderboards:arbitration: registration failed for session 0x%08X (unexpected result)", network_arbitration_globals.arbitration_managed_session_index);
            network_arbitration_globals.arbitration_status = _network_arbitration_status_registration_failed;
            break;

        default:
            break;
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

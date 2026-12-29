/* ---------- headers */

#include "omaha\networking\online\online_arbitration_xenon.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_managed_session.h"

#include <string.h>
#include <xtl.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_online_arbitration_globals g_online_arbitration_globals;

/* ---------- public code */

void online_arbitration_initialize(void)
{
    memset(&g_online_arbitration_globals, 0, sizeof(g_online_arbitration_globals));
#line 97 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_arbitration_xenon.cpp"
    g_online_arbitration_globals.arbitration_overlapped_task =
        new(__FILE__, 97, _overlapped_allocation_marker) c_arbitration_overlapped_task(__FILE__, 97);
#line 98 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_arbitration_xenon.cpp"
    assert(g_online_arbitration_globals.arbitration_overlapped_task);
    g_online_arbitration_globals.initialized = true;
}

void online_arbitration_dispose(void)
{
    overlapped_track_delete(g_online_arbitration_globals.arbitration_overlapped_task);
    memset(&g_online_arbitration_globals, 0, sizeof(g_online_arbitration_globals));
}

bool online_arbitration_initiate_registration(void * session_handle, unsigned __int64 session_nonce)
{
    bool result = false;
#line 119 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_arbitration_xenon.cpp"
    assert(online_arbitration_registration_get_status() != _online_arbitration_registration_in_progress);
    g_online_arbitration_globals.arbitration_overlapped_task->initialize(session_handle, session_nonce);
#line 123 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_arbitration_xenon.cpp"
    result = overlapped_task_start(g_online_arbitration_globals.arbitration_overlapped_task);
    if (!result)
    {
        generate_event(
            _event_warning,
            "networking:online:arbitration: failed to initiate arbitration for session 0x%08X",
            session_handle);
    }
    return result;
}

e_online_arbitration_registration_status online_arbitration_registration_get_status(void)
{
    e_online_arbitration_registration_status status = _online_arbitration_registration_none;
    e_overlapped_task_state task_state = g_online_arbitration_globals.arbitration_overlapped_task->get_task_state();
    switch (task_state)
    {
    case _overlapped_task_state_starting:
    case _overlapped_task_state_pending:
    case _overlapped_task_state_completing:
        status = _online_arbitration_registration_in_progress;
        break;
    case _overlapped_task_state_succeeded:
        status = _online_arbitration_registration_complete_success;
        break;
    case _overlapped_task_state_failed:
        status = _online_arbitration_registration_complete_failed;
        break;
    case _overlapped_task_state_none:
        status = _online_arbitration_registration_none;
        break;
    default:
#line 156 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_arbitration_xenon.cpp"
        unreachable();
        break;
    }
    return status;
}

bool online_arbitration_registration_get_result(s_arbitration_registration_result * arbitration_result_out)
{
    bool result = false;
#line 168 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_arbitration_xenon.cpp"
    assert(arbitration_result_out);
#line 169 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_arbitration_xenon.cpp"
    assert(online_arbitration_registration_get_status() == _online_arbitration_registration_complete_success);

    memset(arbitration_result_out, 0, sizeof(*arbitration_result_out));
    {
        XSESSION_REGISTRATION_RESULTS const * results =
            reinterpret_cast<XSESSION_REGISTRATION_RESULTS const *>(g_online_arbitration_globals.arbitration_overlapped_task->m_results_buffer);
        arbitration_result_out->registrant_count = 0;

        for (unsigned long registrant_index = 0; registrant_index < results->wNumRegistrants; registrant_index++)
        {
            XSESSION_REGISTRANT const * registrant = &results->rgRegistrants[registrant_index];
            for (unsigned long user_index = 0; user_index < registrant->bNumUsers; user_index++)
            {
                s_arbitration_registrant * out_registrant =
                    &arbitration_result_out->registrants[arbitration_result_out->registrant_count];
#line 187 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_arbitration_xenon.cpp"
                assert(arbitration_result_out->registrant_count < NUMBEROF(arbitration_result_out->registrants));
                out_registrant->machine_id = registrant->qwMachineID;
                out_registrant->trustworthiness = registrant->bTrustworthiness;
                out_registrant->xuid = registrant->rgUsers[user_index];
                arbitration_result_out->registrant_count++;
            }
        }

        result = true;
    }
    return result;
}

c_arbitration_overlapped_task::c_arbitration_overlapped_task(char const * file, long line) :
    c_overlapped_task(file, line)
{
}

char const * c_arbitration_overlapped_task::get_context_string(void) const
{
    return "arbitration";
}

unsigned long c_arbitration_overlapped_task::start(void * platform_handle)
{
    unsigned long return_result;
    {
        unsigned long results_buffer_size = sizeof(m_results_buffer);
        return_result = E_FAIL;

        if (!online_is_connected_to_live())
        {
            generate_event(
                _event_warning,
                "networking:online:arbitration: not connected to live, not registering with arbitration");
        }
        else if (!managed_session_handle_valid(m_session_handle))
        {
            generate_event(
                _event_warning,
                "networking:online:arbitration: session handle 0x%08X is invalid",
                m_session_handle);
        }
        else
        {
            return_result = XSessionArbitrationRegister(
                m_session_handle,
                0,
                m_session_nonce,
                &results_buffer_size,
                reinterpret_cast<PXSESSION_REGISTRATION_RESULTS>(m_results_buffer),
                reinterpret_cast<PXOVERLAPPED>(platform_handle));
        }
    }

    return return_result;
}

void c_arbitration_overlapped_task::initialize(void * session_handle, unsigned __int64 session_nonce)
{
    m_session_handle = session_handle;
    m_session_nonce = session_nonce;
}

/* ---------- private code */

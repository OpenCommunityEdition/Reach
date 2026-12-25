#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_manager.cpp"

/* ---------- headers */

#include "omaha\networking\session\network_session_manager.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters_game.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_network_session_manager::initialize_session_manager(void)
{
    memset(m_sessions, 0, sizeof(m_sessions));
    return true;
}

void c_network_session_manager::destroy_session_manager(void)
{
    for (long session_index = 0; session_index < NUMBEROF(m_sessions); session_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(26, m_sessions[session_index]==NULL);
    }
}

void c_network_session_manager::register_session(c_network_session * session)
{
    assert_tag_debug_untracked_jul_11_2011(38, session);

    long session_index = session->session_index();

    assert_tag_debug_untracked_jul_11_2011(42, session_index<NUMBEROF(m_sessions));
    assert_tag_debug_untracked_jul_11_2011(43, m_sessions[session_index]==NULL);

    m_sessions[session_index] = session;
}

void c_network_session_manager::deregister_session(c_network_session const * session)
{
    assert_tag_debug_untracked_jul_11_2011(55, session);

    long session_index = session->session_index();

    assert_tag_debug_untracked_jul_11_2011(59, session_index<NUMBEROF(m_sessions));
    assert_tag_debug_untracked_jul_11_2011(60, m_sessions[session_index]==session);

    m_sessions[session_index] = NULL;
}

c_network_session * c_network_session_manager::get_session(s_transport_secure_identifier const * session_id) const
{
    c_network_session * result = NULL;
    for (long session_index = 0; session_index < NUMBEROF(m_sessions); session_index++)
    {
        if (m_sessions[session_index] != NULL && m_sessions[session_index]->compare_session_id(session_id))
        {
            result = m_sessions[session_index];
            break;
        }
    }
    return result;
}

c_network_session * c_network_session_manager::get_session(long session_index) const
{
    assert_tag_debug_untracked_jul_11_2011(89, session_index>=0 && session_index<NUMBEROF(m_sessions));
    return m_sessions[session_index];
}

c_network_session * c_network_session_manager::get_session_from_managed_session_index(long managed_session_index) const
{
    c_network_session * result = NULL;
    for (long session_index = 0; session_index < NUMBEROF(m_sessions); session_index++)
    {
        if (m_sessions[session_index] != NULL &&
            !m_sessions[session_index]->disconnected() &&
            m_sessions[session_index]->managed_session_index() == managed_session_index)
        {
            result = m_sessions[session_index];
            break;
        }
    }
    return result;
}

/* ---------- private code */

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "baselib\system_time_xenon.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_manager.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

#define __NETWORK_TIME_CPP_FILE__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_time.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_network_time_globals network_time_globals;

/* ---------- public code */

void network_time_lock(bool locked)
{
    network_time_globals.clock_paused = locked;
    network_time_globals.time = system_milliseconds();
}

void network_session_time_register_session_manager(c_network_session_manager * session_manager)
{
    assert_decomp(network_time_globals.session_manager==NULL, __NETWORK_TIME_CPP_FILE__, 40);
    network_time_globals.session_manager = session_manager;
}

void network_session_time_deregister_session_manager(void)
{
    assert_decomp(network_time_globals.session_manager!=NULL, __NETWORK_TIME_CPP_FILE__, 47);
    network_time_globals.session_manager = NULL;
}

bool network_session_time_exists(s_transport_secure_identifier const * session_id)
{
    bool exists = false;
    assert_decomp(session_id, __NETWORK_TIME_CPP_FILE__, 56);
    if (network_time_globals.session_manager != NULL)
    {
        c_network_session const * session = network_time_globals.session_manager->get_session(session_id);
        if (session != NULL)
        {
            exists = session->time_exists();
        }
    }
    return exists;
}

unsigned long network_session_time_get_time(s_transport_secure_identifier const * session_id)
{
    unsigned long time = 0;
    if (network_time_globals.session_manager != NULL)
    {
        assert_decomp(session_id, __NETWORK_TIME_CPP_FILE__, 79);
        c_network_session const * session = network_time_globals.session_manager->get_session(session_id);
        if (session != NULL && session->time_exists())
        {
            time = session->time_get();
        }
    }
    return time;
}

bool network_session_time_get_id_and_time(long session_index, s_transport_secure_identifier * session_id, unsigned long * time)
{
    bool found = false;
    if (network_time_globals.session_manager != NULL)
    {
        c_network_session const * session = network_time_globals.session_manager->get_session(session_index);
        if (session != NULL && session->time_exists())
        {
            session->get_secure_key(session_id, NULL, NULL);
            *time = session->time_get();
            found = true;
        }
    }
    return found;
}

/* ---------- private code */

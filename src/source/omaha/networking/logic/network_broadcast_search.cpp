/* ---------- headers */

#include "omaha\networking\logic\network_broadcast_search.h"

#include <string.h>

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\delivery\network_link.h"
#include "omaha\networking\logic\network_search.h"
#include "omaha\networking\messages\network_message_gateway.h"
#include "omaha\networking\messages\network_messages_out_of_band.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\network_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\sound\game_sound.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\networking\transport\transport_security.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_broadcast_search.cpp"

/* ---------- constants */

enum
{
    k_broadcast_search_interval_msec = 2000,
    k_broadcast_search_session_decay_msec = 4000,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

static s_network_broadcast_search_globals g_broadcast_search_globals;

/* ---------- public code */

bool network_broadcast_search_initialize(c_network_link * link, c_network_message_gateway * message_gateway)
{
    assert_tag_debug_untracked_jul_11_2011(49, !g_broadcast_search_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(50, link && message_gateway);

    g_broadcast_search_globals.link = link;
    g_broadcast_search_globals.message_gateway = message_gateway;
    g_broadcast_search_globals.initialized = true;
    return g_broadcast_search_globals.initialized;
}

void network_broadcast_search_dispose(void)
{
    memset(&g_broadcast_search_globals, 0, sizeof(g_broadcast_search_globals));
}

bool network_broadcast_search_begin(e_controller_index controller_index, long maximum_session_count, s_available_session * session_storage)
{
    assert_tag_debug_untracked_jul_11_2011(75, g_broadcast_search_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(76, maximum_session_count>0);
    assert_tag_debug_untracked_jul_11_2011(77, session_storage);

    if (!g_broadcast_search_globals.search_active)
    {
        if (c_network_link::physical_link_available())
        {
            g_broadcast_search_globals.search_active = true;
            g_broadcast_search_globals.sessions_updated = false;
            g_broadcast_search_globals.last_broadcast_message_sent = 0;
            g_broadcast_search_globals.search_nonce = transport_secure_nonce_generate();
            g_broadcast_search_globals.maximum_session_count = maximum_session_count;
            g_broadcast_search_globals.session_storage = session_storage;
            memset(
                g_broadcast_search_globals.session_storage,
                0,
                sizeof(s_available_session) * g_broadcast_search_globals.maximum_session_count);
        }
        else
        {
            generate_event(
                _event_error,
                "networking:logic:broadcast-search: no physical link available");
        }
    }

    return g_broadcast_search_globals.search_active;
}

void network_broadcast_search_end(void)
{
    assert_tag_debug_untracked_jul_11_2011(107, g_broadcast_search_globals.initialized);

    if (g_broadcast_search_globals.search_active)
    {
        g_broadcast_search_globals.search_active = false;
    }
}

bool network_broadcast_search_active(unsigned __int64 * out_nonce)
{
    assert_tag_debug_untracked_jul_11_2011(120, g_broadcast_search_globals.initialized);

    if (g_broadcast_search_globals.search_active && out_nonce != NULL)
    {
        *out_nonce = g_broadcast_search_globals.search_nonce;
    }

    return g_broadcast_search_globals.search_active;
}

void network_broadcast_search_update(void)
{
    assert_tag_debug_untracked_jul_11_2011(136, g_broadcast_search_globals.initialized);

    if (g_broadcast_search_globals.search_active)
    {
        if (network_time_since(g_broadcast_search_globals.last_broadcast_message_sent) > k_broadcast_search_interval_msec)
        {
            s_network_message_broadcast_search message;
            memset(&message, 0, sizeof(message));
            message.protocol_version = static_cast<unsigned short>(get_network_protocol_version());
            message.nonce = g_broadcast_search_globals.search_nonce;
            g_broadcast_search_globals.message_gateway->send_message_broadcast(
                _network_message_type_broadcast_search,
                sizeof(message),
                &message);
            g_broadcast_search_globals.last_broadcast_message_sent = network_time_get();
        }

        for (long session_index = 0; session_index < g_broadcast_search_globals.maximum_session_count; session_index++)
        {
            s_available_session * session = &g_broadcast_search_globals.session_storage[session_index];
            if (session->session_valid)
            {
                if (network_time_since(session->last_update_timestamp) > k_broadcast_search_session_decay_msec)
                {
                    memset(session, 0, sizeof(*session));
                    g_broadcast_search_globals.sessions_updated = true;
                }
            }
        }
    }
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

void network_broadcast_search_handle_reply(transport_address const * address, s_network_message_broadcast_reply const * message)
{
    assert_tag_debug_untracked_jul_11_2011(180, g_broadcast_search_globals.initialized);

    if (g_broadcast_search_globals.search_active)
    {
        long existing_session_index = NONE;
        long free_session_index = NONE;
        long replace_session_index = NONE;
        long session_index;

        for (session_index = 0; session_index < g_broadcast_search_globals.maximum_session_count; session_index++)
        {
            s_available_session const * session = &g_broadcast_search_globals.session_storage[session_index];
            if (!session->session_valid)
            {
                if (free_session_index == NONE)
                {
                    free_session_index = session_index;
                }
            }
            else if (transport_secure_address_compare(
                &session->status_data.game_details.description.host_address,
                &message->status.game_details.description.host_address))
            {
                assert_tag_debug_untracked_jul_11_2011(205, existing_session_index==NONE);
                existing_session_index = session_index;
                break;
            }
            else if (message->status.game_details.life_cycle_state != _life_cycle_state_none
                && message->status.game_details.privacy_mode.get_game_privacy() == _network_game_privacy_open
                && message->status.game_details.life_cycle_state < session->status_data.game_details.life_cycle_state)
            {
                replace_session_index = session_index;
            }
        }

        if (existing_session_index != NONE)
        {
            session_index = existing_session_index;
        }
        else if (free_session_index != NONE)
        {
            session_index = free_session_index;
        }
        else if (replace_session_index != NONE)
        {
            session_index = replace_session_index;
        }
        else
        {
            session_index = NONE;
        }

        if (session_index != NONE)
        {
            s_available_session * session = &g_broadcast_search_globals.session_storage[session_index];
            if (session_index != existing_session_index)
            {
                memset(session, 0, sizeof(*session));
            }

            if (memcmp(&session->status_data, &message->status, sizeof(session->status_data)) != 0)
            {
                session->status_data = message->status;
                session->status_data_valid = true;
                g_broadcast_search_globals.sessions_updated = true;
            }

            session->session_valid = true;
            session->last_update_timestamp = network_time_get();
            session->connect_established = true;
        }
        else
        {
            generate_event(
                _event_error,
                "networking:logic:broadcast-search: too many games on the network, can't store reply");
        }
    }
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

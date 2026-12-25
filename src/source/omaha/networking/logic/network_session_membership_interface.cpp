#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_session_membership_interface.cpp"

/* ---------- headers */

#include "omaha\networking\logic\network_session_membership_interface.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool network_squad_session_get_membership(
    long * local_peer_index,
    long * host_peer_index,
    long * leader_peer_index,
    long * peer_count,
    c_flags<long, unsigned long, 16> * peer_valid_flags,
    s_network_session_peer const ** peers,
    long * player_count,
    c_flags<long, unsigned long, 16> * player_valid_flags,
    s_network_session_player const ** players)
{
    c_network_session * session = NULL;
    bool success = false;
    if (network_session_interface_get_squad_session(&session))
    {
        success = network_session_get_membership(
            session,
            local_peer_index,
            host_peer_index,
            leader_peer_index,
            peer_count,
            peer_valid_flags,
            peers,
            player_count,
            player_valid_flags,
            players);
    }
    return success;
}

bool network_posse_session_get_membership(
    long * local_peer_index,
    long * host_peer_index,
    long * leader_peer_index,
    long * peer_count,
    c_flags<long, unsigned long, 16> * peer_valid_flags,
    s_network_session_peer const ** peers,
    long * player_count,
    c_flags<long, unsigned long, 16> * player_valid_flags,
    s_network_session_player const ** players)
{
    c_network_session * session = NULL;
    bool success = false;
    if (network_session_interface_get_posse_session(&session))
    {
        success = network_session_get_membership(
            session,
            local_peer_index,
            host_peer_index,
            leader_peer_index,
            peer_count,
            peer_valid_flags,
            peers,
            player_count,
            player_valid_flags,
            players);
    }
    return success;
}

bool network_group_session_get_membership(
    long * local_peer_index,
    long * host_peer_index,
    long * leader_peer_index,
    long * peer_count,
    c_flags<long, unsigned long, 16> * peer_valid_flags,
    s_network_session_peer const ** peers,
    long * player_count,
    c_flags<long, unsigned long, 16> * player_valid_flags,
    s_network_session_player const ** players)
{
    c_network_session * session = NULL;
    bool success = false;
    if (network_session_interface_get_group_session(&session))
    {
        success = network_session_get_membership(
            session,
            local_peer_index,
            host_peer_index,
            leader_peer_index,
            peer_count,
            peer_valid_flags,
            peers,
            player_count,
            player_valid_flags,
            players);
    }
    return success;
}

bool network_interactive_session_get_membership(
    long * local_peer_index,
    long * host_peer_index,
    long * leader_peer_index,
    long * peer_count,
    c_flags<long, unsigned long, 16> * peer_valid_flags,
    s_network_session_peer const ** peers,
    long * player_count,
    c_flags<long, unsigned long, 16> * player_valid_flags,
    s_network_session_player const ** players)
{
    c_network_session * session = NULL;
    bool success = false;
    if (network_session_interface_get_interactive_session(&session))
    {
        success = network_session_get_membership(
            session,
            local_peer_index,
            host_peer_index,
            leader_peer_index,
            peer_count,
            peer_valid_flags,
            peers,
            player_count,
            player_valid_flags,
            players);
    }
    return success;
}

bool network_session_get_membership(
    c_network_session const * session,
    long * local_peer_index,
    long * host_peer_index,
    long * leader_peer_index,
    long * peer_count,
    c_flags<long, unsigned long, 16> * peer_valid_flags,
    s_network_session_peer const ** peers,
    long * player_count,
    c_flags<long, unsigned long, 16> * player_valid_flags,
    s_network_session_player const ** players)
{
    bool succeeded = false;
    assert_tag_debug_untracked_jul_11_2011(115, session);
    assert_tag_debug_untracked_jul_11_2011(116, session->established_or_electing());
    c_network_session_membership const * membership = session->get_session_membership();
    long current_update_number = session->get_session_membership_update_number();
    assert_tag_debug_untracked_jul_11_2011(122, membership);
    assert_tag_debug_untracked_jul_11_2011(123, current_update_number!=NONE);
    if (local_peer_index != NULL)
    {
        *local_peer_index = membership->local_peer_index();
    }
    if (host_peer_index != NULL)
    {
        *host_peer_index = membership->host_peer_index();
    }
    if (leader_peer_index != NULL)
    {
        *leader_peer_index = membership->leader_peer_index();
    }
    if (peers != NULL)
    {
        *peers = membership->get_peers();
    }
    if (players != NULL)
    {
        *players = membership->get_players();
    }
    if (peer_count != NULL || peer_valid_flags != NULL || player_count != NULL || player_valid_flags != NULL)
    {
        long local_peer_count = membership->get_peer_count();
        c_flags<long, unsigned long, 16> local_peer_valid_flags;
        long local_player_count = membership->get_player_count();
        c_flags<long, unsigned long, 16> local_player_valid_flags;
        local_peer_valid_flags.set_unsafe(membership->get_peer_valid_mask());
        local_player_valid_flags.set_unsafe(membership->get_player_valid_mask());
        for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index = membership->get_next_peer(peer_index))
        {
            if (!membership->has_peer_ever_been_established(peer_index) && peer_index != membership->local_peer_index())
            {
                s_network_session_peer const * peer = membership->get_peer(peer_index);
                local_peer_count--;
                local_peer_valid_flags.set(peer_index, false);
                for (e_input_user_index input_user_index = first_input_user(); input_user_index != k_input_user_none; input_user_index = next_input_user(input_user_index))
                {
                    assert_tag_debug_untracked_jul_11_2011(157, input_user_index<NUMBEROF(peer->user_player_indices));
                    long player_index = peer->user_player_indices[input_user_index];
                    if (player_index != NONE)
                    {
                        local_player_count--;
                        local_player_valid_flags.set(player_index, false);
                    }
                }
            }
        }
        if (peer_count != NULL)
        {
            *peer_count = local_peer_count;
        }
        if (peer_valid_flags != NULL)
        {
            *peer_valid_flags = local_peer_valid_flags;
        }
        if (player_count != NULL)
        {
            *player_count = local_player_count;
        }
        if (player_valid_flags != NULL)
        {
            *player_valid_flags = local_player_valid_flags;
        }
    }
    succeeded = true;
    return succeeded;
}

/* ---------- private code */

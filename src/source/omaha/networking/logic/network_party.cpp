#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_party.cpp"

/* ---------- headers */

#include "omaha\networking\logic\network_party.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_network_party_globals * network_party_globals = NULL;

/* ---------- public code */

bool network_party_initialize(void)
{
    return true;
}

void network_party_memory_initialize(e_map_memory_configuration memory_configuration)
{
    network_party_initialize_internal();
}

void network_party_memory_dispose(void)
{
    network_party_dispose();
}

void network_party_dispose(void)
{
    if (network_party_globals)
    {
        network_party_dispose_internal();
    }
}

void network_party_update(void)
{
    if (network_party_globals && network_party_globals->flags.test(_network_party_state_changed_bit))
    {
        if (online_party_get_membership(&network_party_globals->online_party))
        {
            memset(&network_party_globals->online_party_local, 0, sizeof(network_party_globals->online_party_local));
            memset(&network_party_globals->online_party_non_local, 0, sizeof(network_party_globals->online_party_non_local));

            for (long user_index = 0; user_index < network_party_globals->online_party.player_count; user_index++)
            {
                if (online_party_user_is_local(&network_party_globals->online_party.players[user_index]))
                {
                    network_party_globals->online_party_local.players[network_party_globals->online_party_local.player_count] = network_party_globals->online_party.players[user_index];
                    network_party_globals->online_party_local.player_count++;
                }
                else
                {
                    network_party_globals->online_party_non_local.players[network_party_globals->online_party_non_local.player_count] = network_party_globals->online_party.players[user_index];
                    network_party_globals->online_party_non_local.player_count++;
                }
            }

            network_party_globals->flags.set(_network_party_state_changed_bit, false);
        }
    }
}

void network_party_notify_party_state_changed(void)
{
    if (network_party_globals)
    {
        network_party_globals->flags.set(_network_party_state_changed_bit, true);
    }
}

bool network_party_get_membership(s_online_party * online_party_out)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(137, online_party_out);

    if (network_party_globals)
    {
        *online_party_out = network_party_globals->online_party;
        success = true;
    }

    return success;
}

bool network_party_get_membership_local(s_online_party * online_party_out)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(153, online_party_out);

    if (network_party_globals)
    {
        *online_party_out = network_party_globals->online_party_local;
        success = true;
    }

    return success;
}

bool network_party_get_membership_non_local(s_online_party * online_party_out)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(169, online_party_out);

    if (network_party_globals)
    {
        *online_party_out = network_party_globals->online_party_non_local;
        success = true;
    }

    return success;
}

/* ---------- private code */

void network_party_initialize_internal(void)
{
    assert_tag_debug_untracked_jul_11_2011(193, !network_party_globals);
    network_party_globals = static_cast<s_network_party_globals *>(_physical_memory_malloc(_memory_stage_map_type_configuration, "network-party", sizeof(s_network_party_globals), 1, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 195));
    assert_tag_debug_untracked_jul_11_2011(196, network_party_globals);

    network_party_initialize_state();
    network_party_notify_party_state_changed();
}

void network_party_initialize_state(void)
{
    memset(network_party_globals, 0, sizeof(*network_party_globals));
}

void network_party_dispose_internal(void)
{
    assert_tag_debug_untracked_jul_11_2011(209, network_party_globals);
    physical_memory_free(network_party_globals);
    network_party_globals = NULL;
}

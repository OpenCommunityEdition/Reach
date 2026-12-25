/* ---------- headers */

#include "omaha\networking\session\network_session_helpers.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\session\network_session_state.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void dump_election_decision(s_network_election_decision const * decision, unsigned long unchanged_mask, unsigned long refusing_mask)
{
    char strings[17][32];
    generate_event(
        _event_message,
        "networking:session:election: [unchanged %d][refusing %d]",
        unchanged_mask,
        refusing_mask);
    generate_event(
        _event_message,
        "networking:session:election: [previous_host=%s] %d peers-> %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s",
        transport_secure_address_to_string(&decision->host_address, strings[0], sizeof(strings[0]), false, false),
        decision->current_peer_count,
        decision->current_peer_count > 0 ? transport_secure_address_to_string(&decision->current_peers[0], strings[1], sizeof(strings[1]), false, false) : "",
        decision->current_peer_count > 1 ? transport_secure_address_to_string(&decision->current_peers[1], strings[2], sizeof(strings[2]), false, false) : "",
        decision->current_peer_count > 2 ? transport_secure_address_to_string(&decision->current_peers[2], strings[3], sizeof(strings[3]), false, false) : "",
        decision->current_peer_count > 3 ? transport_secure_address_to_string(&decision->current_peers[3], strings[4], sizeof(strings[4]), false, false) : "",
        decision->current_peer_count > 4 ? transport_secure_address_to_string(&decision->current_peers[4], strings[5], sizeof(strings[5]), false, false) : "",
        decision->current_peer_count > 5 ? transport_secure_address_to_string(&decision->current_peers[5], strings[6], sizeof(strings[6]), false, false) : "",
        decision->current_peer_count > 6 ? transport_secure_address_to_string(&decision->current_peers[6], strings[7], sizeof(strings[7]), false, false) : "",
        decision->current_peer_count > 7 ? transport_secure_address_to_string(&decision->current_peers[7], strings[8], sizeof(strings[8]), false, false) : "",
        decision->current_peer_count > 8 ? transport_secure_address_to_string(&decision->current_peers[8], strings[9], sizeof(strings[9]), false, false) : "",
        decision->current_peer_count > 9 ? transport_secure_address_to_string(&decision->current_peers[9], strings[10], sizeof(strings[10]), false, false) : "",
        decision->current_peer_count > 10 ? transport_secure_address_to_string(&decision->current_peers[10], strings[11], sizeof(strings[11]), false, false) : "",
        decision->current_peer_count > 11 ? transport_secure_address_to_string(&decision->current_peers[11], strings[12], sizeof(strings[12]), false, false) : "",
        decision->current_peer_count > 12 ? transport_secure_address_to_string(&decision->current_peers[12], strings[13], sizeof(strings[13]), false, false) : "",
        decision->current_peer_count > 13 ? transport_secure_address_to_string(&decision->current_peers[13], strings[14], sizeof(strings[14]), false, false) : "",
        decision->current_peer_count > 14 ? transport_secure_address_to_string(&decision->current_peers[14], strings[15], sizeof(strings[15]), false, false) : "",
        decision->current_peer_count > 15 ? transport_secure_address_to_string(&decision->current_peers[15], strings[16], sizeof(strings[16]), false, false) : "");
    generate_event(
        _event_message,
        "networking:session:election: connectivity=%04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X ",
        decision->peer_masks[0],
        decision->peer_masks[1],
        decision->peer_masks[2],
        decision->peer_masks[3],
        decision->peer_masks[4],
        decision->peer_masks[5],
        decision->peer_masks[6],
        decision->peer_masks[7],
        decision->peer_masks[8],
        decision->peer_masks[9],
        decision->peer_masks[10],
        decision->peer_masks[11],
        decision->peer_masks[12],
        decision->peer_masks[13],
        decision->peer_masks[14],
        decision->peer_masks[15]);
}

/* ---------- private code */

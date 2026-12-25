#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\tools\\network_web_events.cpp"

/* ---------- headers */

#include <string.h>

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\tools\network_web_events.h"
#include "omaha\networking\tools\network_webstats.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void fill_out_network_web_event(
    s_network_web_event * web_event,
    long payload_type,
    void const * payload,
    long payload_length);

/* ---------- globals */

/* ---------- public code */

bool network_web_event_report_local_cheater(
    s_network_web_event_cheating_local_player const * cheating_local_player,
    s_network_web_event_local_player const * local_players,
    long local_player_count,
    e_map_id map_id,
    e_language language)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(86, cheating_local_player);
    assert_tag_debug_untracked_jul_11_2011(87, local_players);
    assert_tag_debug_untracked_jul_11_2011(88, IN_RANGE_INCLUSIVE(local_player_count, 0, k_number_of_controllers));

    if (online_is_connected_to_live())
    {
        s_network_web_event_payload_local_cheater payload = { 0 };
        s_network_web_event web_event;
        c_static_string<256> content_type;

        transport_secure_address_get_local_secure_machine_id(&payload.machine_id);
        payload.cheating_local_player = *cheating_local_player;
        payload.local_player_count = local_player_count;
        payload.map_id = map_id;
        payload.language = language;
        if (local_player_count > 0)
        {
            memcpy(payload.local_players, local_players, static_cast<size_t>(local_player_count) * sizeof(*local_players));
        }
        else
        {
            generate_event(_event_warning, "networking:web_event: reporting a local cheat with no signed in local users?");
        }

        content_type.print("application/x-%s-event", version_get_project_name());
        fill_out_network_web_event(&web_event, k_network_web_event_payload_local_cheater_detected_type, &payload, sizeof(payload));
        result = network_webstats_submit_buffer(_online_lsp_service_type_webstats, &web_event, sizeof(web_event), content_type.get_string(), NONE, 0);
    }

    return result;
}

bool network_web_event_report_remote_cheater(
    unsigned __int64 game_instance,
    s_network_web_event_cheating_remote_player const * cheating_remote_player,
    s_network_web_event_local_player const * local_players,
    long local_player_count)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(134, cheating_remote_player);
    assert_tag_debug_untracked_jul_11_2011(135, local_players);
    assert_tag_debug_untracked_jul_11_2011(136, IN_RANGE_INCLUSIVE(local_player_count, 0, k_number_of_controllers));

    if (online_is_connected_to_live())
    {
        s_network_web_event_payload_remote_cheater payload = { 0 };
        s_network_web_event web_event;
        c_static_string<256> content_type;

        transport_secure_address_get_local_secure_machine_id(&payload.machine_id);
        payload.game_instance = game_instance;
        payload.cheating_remote_player = *cheating_remote_player;
        payload.local_player_count = local_player_count;
        if (local_player_count > 0)
        {
            memcpy(payload.local_players, local_players, static_cast<size_t>(local_player_count) * sizeof(*local_players));
        }
        else
        {
            generate_event(_event_warning, "networking:web_event: reporting a remote cheater with no signed in local users?");
        }

        content_type.print("application/x-%s-event", version_get_project_name());
        fill_out_network_web_event(&web_event, k_network_web_event_payload_remote_cheater_detected_type, &payload, sizeof(payload));
        result = network_webstats_submit_buffer(_online_lsp_service_type_webstats, &web_event, sizeof(web_event), content_type.get_string(), NONE, 0);
    }

    return result;
}

/* ---------- private code */

static void fill_out_network_web_event(
    s_network_web_event * web_event,
    long payload_type,
    void const * payload,
    long payload_length)
{
    assert_tag_debug_untracked_jul_11_2011(181, web_event);
    assert_tag_debug_untracked_jul_11_2011(182, payload);
    assert_tag_debug_untracked_jul_11_2011(183, payload_length <= k_network_web_event_payload_size);

    memset(web_event, 0, sizeof(*web_event));
    web_event->safety_begin = k_network_web_event_safety_begin;
    web_event->major_version = static_cast<short>(k_network_web_event_major_version);
    web_event->minor_version = static_cast<short>(k_network_web_event_minor_version);
    web_event->build_number = version_get_build_number();
    web_event->safety_end = k_network_web_event_safety_end;
    web_event->payload_type = payload_type;
    memcpy(web_event->payload, payload, static_cast<size_t>(payload_length));
}

/* ---------- headers */

#include "omaha\networking\online\online_xenon.h"

#include <string.h>
#include <xtl.h>
#include <xonline.h>
#include <xbdm.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\online\online_arbitration_xenon.h"
#include "omaha\networking\online\online_avatar_xenon.h"
#include "omaha\networking\online\online_friend_xenon.h"
#include "omaha\networking\online\online_session_search_xenon.h"
#include "omaha\networking\online\online_statistics_xenon.h"
#include "omaha\networking\online\online_user_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"
#include "omaha\text\unicode.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_xenon.cpp"

/* ---------- constants */

enum
{
    k_notification_buffer_size = 4096,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long volatile g_notification_max = k_notification_buffer_size;
long volatile g_notification_get;
long volatile g_notification_put;
char g_notification_buffer[k_notification_buffer_size];
PDMN_SESSION g_notification_session;
bool g_online_is_connected_to_live_initial;
bool g_online_is_connected_to_live_current;

/* ---------- public code */

void online_initialize(void)
{
    online_arbitration_initialize();
    online_statistics_initialize();
    online_session_search_initialize();
    online_avatar_initialize();
    online_user_initialize();

    HRESULT result = DmOpenNotificationSession(DM_ASYNCSESSION, &g_notification_session);
    if (SUCCEEDED(result))
    {
        result = DmNotify(g_notification_session, DM_DEBUGSTR, online_process_debug_notify);
        if (FAILED(result))
        {
            DmCloseNotificationSession(g_notification_session);
            g_notification_session = NULL;
        }
    }
}

void online_dispose(void)
{
    if (g_notification_session != NULL)
    {
        DmCloseNotificationSession(g_notification_session);
        g_notification_session = NULL;
    }

    online_arbitration_dispose();
    online_statistics_dispose();
    online_session_search_dispose();
    online_avatar_dispose();
    online_user_dispose();
}

void online_update(void)
{
    online_user_update();
    online_friend_update();
    online_process_debug_output_queue();
    online_avatar_update();
}

bool online_is_connected_to_live_immediate(void)
{
    bool link_active = XNetGetEthernetLinkStatus() != 0;
    bool signed_in_to_live = false;

    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (online_user_is_signed_in_to_live_immediate(controller_index))
        {
            signed_in_to_live = true;
            break;
        }
    }

    return online_is_connected_to_live_internal(link_active, signed_in_to_live);
}

bool online_is_connected_to_live_internal(bool is_link_active, bool is_signed_in_to_live)
{
    if (is_link_active && is_signed_in_to_live)
    {
        online_notify_connected_to_live();
    }

    return is_link_active &&
        is_signed_in_to_live &&
        g_online_is_connected_to_live_initial &&
        g_online_is_connected_to_live_current;
}

void online_notify_connected_to_live(void)
{
    if (!g_online_is_connected_to_live_initial)
    {
        generate_event(_event_message, "networking:online: notified that we are connected to Live for the first time");
        g_online_is_connected_to_live_initial = true;
        g_online_is_connected_to_live_current = true;
    }
}

bool online_is_connected_to_live(void)
{
    bool link_active = XNetGetEthernetLinkStatus() != 0;
    bool signed_in_to_live = false;

    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (online_user_is_signed_in_to_live(controller_index))
        {
            signed_in_to_live = true;
            break;
        }
    }

    return online_is_connected_to_live_internal(link_active, signed_in_to_live);
}

void online_set_is_connected_to_live(bool is_connected)
{
    generate_event(_event_message, "networking:online: setting connected to live [%s]", is_connected ? "CONNECTED" : "DISCONNECTED");

    if (is_connected)
    {
        online_notify_connected_to_live();
    }
    g_online_is_connected_to_live_current = is_connected;
}

bool online_should_use_prerelease_settings(void)
{
    return true;
}

void online_get_title_name_string(unsigned long title_id, wchar_t * string, long size)
{
    usnzprintf(string, size, L"%08lX", title_id);
}

e_online_nat_type online_get_nat_type(void)
{
    XONLINE_NAT_TYPE xbox_nat_type = XONLINE_NAT_OPEN;
    e_online_nat_type nat_type = _online_nat_type_none;

    if (online_is_connected_to_live())
    {
        xbox_nat_type = XOnlineGetNatType();
    }

    switch (xbox_nat_type)
    {
    case XONLINE_NAT_OPEN:
        nat_type = _online_nat_type_open;
        break;
    case XONLINE_NAT_MODERATE:
        nat_type = _online_nat_type_moderate;
        break;
    case XONLINE_NAT_STRICT:
        nat_type = _online_nat_type_strict;
        break;
    default:
        generate_event(_event_error, "online: XOnlineGetNatType returned unknown NAT type 0x%08lX", xbox_nat_type);
        break;
    }

    if (network_globals.m_online_nat_type_override != _online_nat_type_none)
    {
        if (network_globals.m_online_nat_type_override >= _online_nat_type_open &&
            network_globals.m_online_nat_type_override <= _online_nat_type_strict)
        {
            nat_type = static_cast<e_online_nat_type>(network_globals.m_online_nat_type_override);
        }
        else
        {
            generate_event(_event_error, "online: invalid NAT override %d, resetting", network_globals.m_online_nat_type_override);
            network_globals.m_online_nat_type_override = _online_nat_type_none;
        }
    }

    return nat_type;
}

e_online_nat_type online_get_maximum_compatible_nat_type(e_online_nat_type nat_type)
{
    e_online_nat_type compatible_nat_type;

    switch (nat_type)
    {
    case _online_nat_type_open:
        compatible_nat_type = _online_nat_type_strict;
        break;
    case _online_nat_type_moderate:
        compatible_nat_type = _online_nat_type_moderate;
        break;
    case _online_nat_type_none:
    case _online_nat_type_strict:
        compatible_nat_type = _online_nat_type_open;
        break;
    default:
        generate_event(_event_error, "online: unexpected nat type %d passed to online_get_maximum_compatible_nat_type()", nat_type);
        compatible_nat_type = _online_nat_type_open;
        break;
    }

    return compatible_nat_type;
}

void online_dump_machine_info(unsigned __int64 game_instance)
{
    XUID xuid;
    unsigned __int64 machine_id = 0;
    XNADDR xnaddr;
    unsigned long result;

    memset(&xuid, 0, sizeof(xuid));
    for (long user_index = 0; user_index < k_number_of_controllers; user_index++)
    {
        result = XUserGetXUID(user_index, &xuid);
        if (result == ERROR_SUCCESS)
        {
            break;
        }
    }

    result = XNetGetTitleXnAddr(&xnaddr);
    if (result & XNET_GET_XNADDR_ONLINE)
    {
        XNetXnAddrToMachineId(&xnaddr, &machine_id);
    }

    generate_event(
        _event_message,
        "networking:online:machine_info: game instance-%0I64X, XUID-%0I64X, machine id-%0I64X",
        game_instance,
        xuid,
        machine_id);
}

unsigned long __stdcall online_process_debug_notify(unsigned long notification, unsigned long parameter)
{
    if (notification == DM_DEBUGSTR)
    {
        PDMN_DEBUGSTR debug_string = reinterpret_cast<PDMN_DEBUGSTR>(parameter);
        long length = debug_string->Length + 1;
        char * destination;
        long available_size;

        __lwsync();
        if (g_notification_put < g_notification_get)
        {
            destination = &g_notification_buffer[g_notification_put];
            available_size = g_notification_get - g_notification_put;
        }
        else if (g_notification_put + length <= k_notification_buffer_size ||
            (g_notification_get < length && g_notification_put + 2 <= k_notification_buffer_size))
        {
            destination = &g_notification_buffer[g_notification_put];
            available_size = k_notification_buffer_size - g_notification_put;
        }
        else
        {
            g_notification_max = g_notification_put;
            destination = g_notification_buffer;
            available_size = g_notification_get;
        }

        if (available_size >= length)
        {
            memcpy(destination, debug_string->String, debug_string->Length);
            destination[debug_string->Length] = '\0';
        }
        else if (available_size >= 2)
        {
            destination[0] = '*';
            destination[1] = '\0';
            length = 2;
        }
        else
        {
            g_notification_buffer[0] = '#';
            length = 0;
        }

        __lwsync();
        g_notification_put = destination - g_notification_buffer + length;
        assert_tag_debug_untracked_jul_11_2011(416, g_notification_put <= k_notification_buffer_size);
        if (g_notification_put > g_notification_max)
        {
            g_notification_max = k_notification_buffer_size;
        }
        __lwsync();
    }

    return 1;
}

void online_process_debug_output_queue(void)
{
    while (true)
    {
        __lwsync();
        long notification_get = g_notification_get;
        if (g_notification_put == notification_get)
        {
            break;
        }

        if (notification_get == g_notification_max)
        {
            notification_get = 0;
        }

        long length = strlen(&g_notification_buffer[notification_get]) + 1;
        assert_tag_debug_untracked_jul_11_2011(453, length + notification_get <= k_notification_buffer_size);
        generate_event(_event_message, "debugger: %s", &g_notification_buffer[notification_get]);

        __lwsync();
        g_notification_get = notification_get + length;
        assert_tag_debug_untracked_jul_11_2011(461, g_notification_get <= k_notification_buffer_size);
    }
}

/* ---------- private code */

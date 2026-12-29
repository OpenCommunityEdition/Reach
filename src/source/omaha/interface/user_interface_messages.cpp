/* ---------- headers */

#include <xtl.h>
#include <xonline.h>
#include <string.h>

#include "omaha\interface\user_interface_messages.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\input\input.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_messages.cpp"

/* ---------- constants */

enum
{
    _string_id_dialog_alpha_eula = 0x000200CB,
    _string_id_layer_dialog = 0x0002000C,
    _string_id_error_live_kicked_duplicate = 0x00040037,
};

enum e_session_network_message
{
    _session_network_message_guide_opened = 0,
    _session_network_message_guide_closed = 1,
    _session_network_message_live_connection_lost = 3,
    _session_network_message_live_connection_established = 4,
    _session_network_message_live_servers_too_busy = 5,
    _session_network_message_live_disconnected = 6,
};

enum e_network_session_class;

/* ---------- prototypes */

extern bool user_interface_is_tracked_memory(void const * memory);
extern void storage_device_manager_storage_devices_changed(void);
extern char const * string_id_get_string_const(long string_id);
extern void network_session_interface_handle_message(e_session_network_message message);
extern void online_guide_handle_custom_gamercard(bool opened);
extern void online_guide_handle_custom_action_pressed(void);
extern void network_party_notify_party_state_changed(void);
extern bool network_presence_notify_controller_presence_changed(unsigned __int64 player_xuid);
extern bool network_friends_notify_controller_friend_state_changed(unsigned __int64 player_xuid);

extern c_static_string<256> const online_error_get_string(unsigned long error_code);

static void update_xenon_messages(void);
static void voice_notify_box_in_private_char(bool in_private_chat);
static void storage_devices_changed(void);

/* ---------- globals */

static c_message_globals g_message_globals;

/* ---------- public code */

void user_interface_messaging_initialize(void)
{
    g_message_globals.initialize();
}

void c_message_globals::initialize(void)
{
    ULONGLONG areas = 0x000000EF;
    m_system_message_notification_handle = XNotifyCreateListener(areas);
    XCustomRegisterDynamicActions();
}

void user_interface_messaging_dispose(void)
{
    g_message_globals.dispose();
}

void c_message_globals::dispose(void)
{
    XCustomUnregisterDynamicActions();
    if (m_system_message_notification_handle != NULL && m_system_message_notification_handle != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_system_message_notification_handle);
        m_system_message_notification_handle = NULL;
    }
}

void user_interface_messaging_initialize_for_new_map(void)
{
    g_message_globals.initialize_for_new_map();
}

void c_message_globals::initialize_for_new_map(void)
{
    for (long index = 0; index < NUMBEROF(m_queue); index++)
    {
        m_queue[index].m_next = (index == NUMBEROF(m_queue) - 1) ? &m_queue[0] : &m_queue[index + 1];
        m_queue[index].m_previous = (index == 0) ? &m_queue[NUMBEROF(m_queue) - 1] : &m_queue[index - 1];
        m_queue[index].m_message = NULL;
    }
    m_next_write = &m_queue[0];
    m_next_read = &m_queue[0];
}

void user_interface_messaging_dispose_from_old_map(void)
{
    g_message_globals.dispose_from_old_map();
}

void c_message_globals::dispose_from_old_map(void)
{
    empty_queue();
}

void c_message_globals::empty_queue(void)
{
    while (can_read())
    {
        c_message const * message = dequeue_node(m_next_read, true);
        ui_track_delete(message);
    }
}

c_message const * c_message_globals::dequeue_node(s_message_queue_node * node, bool remove_from_queue)
{
    assert_tag_debug_untracked_jul_11_2011(190, &m_queue[0]<=node && node<=&m_queue[NUMBEROF(m_queue)-1]);
    assert_tag_debug_untracked_jul_11_2011(191, node->m_message!=NULL);

    c_message const * message = node->m_message;
    if (remove_from_queue)
    {
        if (node == m_next_read)
        {
            m_next_read = m_next_read->m_next;
        }
        s_message_queue_node * next = node->m_next;
        s_message_queue_node * previous = node->m_previous;
        next->m_previous = node->m_previous;
        previous->m_next = node->m_next;
        node->m_message = NULL;

        next = m_next_write->m_next;
        next->m_previous = node;
        m_next_write->m_next = node;
        node->m_previous = m_next_write;
        node->m_next = next;
    }
    return message;
}

bool c_message_globals::can_read(void) const
{
    return m_next_read->m_message != NULL;
}

void user_interface_messaging_update(void)
{
    update_xenon_messages();
}

void user_interface_messaging_post(c_message const * message)
{
    bool queued = false;
    assert_tag_debug_untracked_jul_11_2011(399, message!=NULL);

    if (game_in_progress())
    {
        if (g_message_globals.can_write())
        {
            g_message_globals.queue(message);
            queued = true;
        }
        else
        {
            generate_event(_event_message, "ui: failed to post message because message queue is not writeable!");
        }
    }
    else
    {
        generate_event(_event_message, "ui: failed to post message because game is not in progress!");
    }

    if (!queued)
    {
        ui_track_delete(message);
    }
}

void c_message_globals::queue(c_message const * message)
{
    assert_tag_debug_untracked_jul_11_2011(145, message!=NULL);
    assert_tag_debug_untracked_jul_11_2011(146, can_write());
    assert_tag_debug_untracked_jul_11_2011(147, user_interface_is_tracked_memory(message));

    for (s_message_queue_node * node = m_next_read; node != NULL && node != m_next_write; node = node->m_next)
    {
        if (node->m_message != NULL && node->m_message == message)
        {
            vassert_tag_debug_untracked_jul_11_2011(157, false, "ui: attempting to queue a message that has already been queued");
            break;
        }
    }
    m_next_write->m_message = message;
    m_next_write = m_next_write->m_next;
}

bool c_message_globals::can_write(void) const
{
    return m_next_write->m_message == NULL && m_next_write->m_next != m_next_read;
}

bool user_interface_messaging_get_next_message(long screen_name, e_controller_index controller_index, e_window_index window_index, c_message const ** message)
{
    bool result = false;
    if (game_in_progress())
    {
        g_message_globals.get_next_message(screen_name, controller_index, window_index, message);
        result = (*message != NULL);
    }
    return result;
}

void c_message_globals::get_next_message(long screen_name, e_controller_index controller_index, e_window_index window_index, c_message const ** message_reference)
{
    assert_tag_debug_untracked_jul_11_2011(265, message_reference!=NULL);

    c_message const * prev_message = *message_reference;
    c_message const * next_message = NULL;
    s_message_queue_node * current_node = NULL;
    if (prev_message == NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(272, m_next_read!=NULL);
        current_node = m_next_read;
    }
    else
    {
        for (s_message_queue_node * search_node = m_next_read; search_node != NULL && search_node != m_next_write; search_node = search_node->m_next)
        {
            if (search_node->m_message != NULL && search_node->m_message == prev_message)
            {
                current_node = search_node->m_next;
                break;
            }
        }
    }

    while (current_node != NULL && current_node != m_next_write)
    {
        if (current_node->m_message != NULL && message_match(current_node->m_message, screen_name, controller_index, window_index))
        {
            next_message = current_node->m_message;
            break;
        }
        current_node = current_node->m_next;
    }
    *message_reference = next_message;
}

bool c_message_globals::message_match(c_message const * message, long screen_name, e_controller_index controller_index, e_window_index window_index)
{
    bool match = false;
    if ((screen_name == -1 || message->get_screen_name() == screen_name) &&
        (controller_index == k_any_controller || message->get_controller() == controller_index) &&
        (window_index == static_cast<e_window_index>(255) || window_index == -1 || message->get_window() == window_index))
    {
        match = true;
    }
    return match;
}

bool user_interface_messaging_is_memory_in_message_queue(void const * memory)
{
    return g_message_globals.is_memory_in_queue(memory);
}

bool c_message_globals::is_memory_in_queue(void const * memory) const
{
    bool found = false;
    for (s_message_queue_node * node = m_next_read; node != NULL && node != m_next_write; node = node->m_next)
    {
        if (node->m_message == memory)
        {
            found = true;
            break;
        }
    }
    return found;
}

void user_interface_messaging_pop(c_message const * message)
{
    if (game_in_progress())
    {
        g_message_globals.dequeue(message);
    }
}

void c_message_globals::dequeue(c_message const * message)
{
    for (s_message_queue_node * node = m_next_read; node != NULL && node != m_next_write; node = node->m_next)
    {
        if (node->m_message != NULL && node->m_message == message)
        {
            dequeue_node(node, true);
            break;
        }
    }
}

bool user_interface_message_queue_is_empty(void)
{
    bool empty = true;
    if (game_in_progress())
    {
        empty = !g_message_globals.can_read();
    }
    return empty;
}

bool user_interface_xbox_guide_is_active(void)
{
    return g_message_globals.get_xbox_guide_is_active();
}

bool c_message_globals::get_xbox_guide_is_active(void) const
{
    return m_xbox_guide_is_active;
}

static void update_xenon_messages(void)
{
    HANDLE notification_handle = g_message_globals.get_system_message_notification_handle();
    if (notification_handle != NULL && notification_handle != INVALID_HANDLE_VALUE)
    {
        DWORD filter = 0;
        DWORD notification_id;
        ULONG_PTR param;
        while (XNotifyGetNext(notification_handle, filter, &notification_id, &param))
        {
            c_message const * message = NULL;
            switch (notification_id)
            {
            case XN_SYS_UI:
            {
                long show = static_cast<long>(param);
                if (show != 0)
                {
                    g_message_globals.set_xbox_guide_is_active(true);
                    network_session_interface_handle_message(_session_network_message_guide_opened);
                    generate_event(_event_message, "automation: Xenon Guide is active");
                }
                else
                {
                    g_message_globals.set_xbox_guide_is_active(false);
                    network_session_interface_handle_message(_session_network_message_guide_closed);
                    generate_event(_event_message, "automation: Xenon Guide is inactive");
                }
            }
            break;
            case XN_SYS_SIGNINCHANGED:
            {
                unsigned long user_mask = static_cast<unsigned long>(param);
                message = new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 540, _ui_allocation_marker) c_xenon_message(k_no_controller, c_xenon_message::_xenon_message_type_signin_changed, user_mask);
            }
            break;
            case XN_SYS_STORAGEDEVICESCHANGED:
            {
                storage_devices_changed();
            }
            break;
            case XN_SYS_PROFILESETTINGCHANGED:
            {
                unsigned long user_mask = static_cast<unsigned long>(param);
                message = new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 552, _ui_allocation_marker) c_xenon_message(k_no_controller, c_xenon_message::_xenon_message_type_profile_setting_changed, user_mask);
            }
            break;
            case XN_SYS_INPUTDEVICESCHANGED:
            {
                message = new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 558, _ui_allocation_marker) c_xenon_message(k_no_controller, c_xenon_message::_xenon_message_type_input_devices_changed, -1);
            }
            break;
            case XN_LIVE_CONNECTIONCHANGED:
            {
                HRESULT logon_result = static_cast<HRESULT>(param);
                switch (logon_result)
                {
                case XONLINE_S_LOGON_CONNECTION_ESTABLISHED:
                {
                    network_session_interface_handle_message(_session_network_message_live_connection_established);
                }
                break;
                case XONLINE_S_LOGON_DISCONNECTED:
                {
                    generate_event(_event_warning, "ui: XNotifyGetNext() XONLINE_S_LOGON_DISCONNECTED");
                    network_session_interface_handle_message(_session_network_message_live_disconnected);
                }
                break;
                case XONLINE_E_LOGON_NO_NETWORK_CONNECTION:
                {
                    generate_event(_event_warning, "ui: XNotifyGetNext() XONLINE_E_LOGON_NO_NETWORK_CONNECTION");
                }
                break;
                case XONLINE_E_LOGON_CANNOT_ACCESS_SERVICE:
                {
                    generate_event(_event_warning, "ui: XNotifyGetNext() XONLINE_E_LOGON_CANNOT_ACCESS_SERVICE");
                }
                break;
                case XONLINE_E_LOGON_UPDATE_REQUIRED:
                {
                    generate_event(_event_warning, "ui: XNotifyGetNext() XONLINE_E_LOGON_UPDATE_REQUIRED");
                }
                break;
                case XONLINE_E_LOGON_SERVERS_TOO_BUSY:
                {
                    generate_event(_event_warning, "ui: XNotifyGetNext() XONLINE_E_LOGON_SERVERS_TOO_BUSY");
                }
                break;
                case XONLINE_E_LOGON_CONNECTION_LOST:
                {
                    generate_event(_event_warning, "ui: XNotifyGetNext() XONLINE_E_LOGON_CONNECTION_LOST");
                    network_session_interface_handle_message(_session_network_message_live_servers_too_busy);
                }
                break;
                case XONLINE_E_LOGON_KICKED_BY_DUPLICATE_LOGON:
                {
                    generate_event(_event_warning, "ui: XNotifyGetNext() XONLINE_E_LOGON_KICKED_BY_DUPLICATE_LOGON");
                    user_interface_error_manager_get()->post_error(_string_id_error_live_kicked_duplicate, k_any_controller, false);
                }
                break;
                case XONLINE_E_LOGON_INVALID_USER:
                {
                    generate_event(_event_warning, "ui: XNotifyGetNext() XONLINE_E_LOGON_INVALID_USER");
                }
                break;
                default:
                {
                    generate_event(_event_warning, "ui: XNotifyGetNext() unexpected logon result %s", online_error_get_string(logon_result).get_string());
                }
                break;
                }
            }
            break;
            case XN_LIVE_INVITE_ACCEPTED:
            {
                if (get_alpha_is_locked_down() && get_alpha_eula_accepted())
                {
                    c_load_screen_message * screen_message = new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 627, _ui_allocation_marker) c_load_screen_message(_string_id_dialog_alpha_eula, k_any_controller, static_cast<e_window_index>(4), _string_id_layer_dialog);
                    if (screen_message != NULL)
                    {
                        user_interface_messaging_post(screen_message);
                    }
                }
                else
                {
                    DWORD user_index = static_cast<DWORD>(param);
                    XINVITE_INFO invite_info = { 0 };
                    DWORD invite_result = XInviteGetAcceptedInfo(user_index, &invite_info);
                    if (invite_result != ERROR_SUCCESS)
                    {
                        generate_event(_event_error, "ui: XInviteGetAcceptedInfo() failed for user %d with error 0x%8X", user_index, invite_result);
                    }
                    else
                    {
                        user_interface_join_remote_session(
                            invite_info.fFromGameInvite == 0,
                            static_cast<e_network_session_class>(3),
                            reinterpret_cast<s_transport_secure_identifier const *>(&invite_info.hostInfo.sessionID),
                            reinterpret_cast<s_transport_secure_address const *>(&invite_info.hostInfo.hostAddress),
                            reinterpret_cast<s_transport_secure_key const *>(&invite_info.hostInfo.keyExchangeKey));
                    }
                }
            }
            break;
            case XN_LIVE_LINK_STATE_CHANGED:
            {
                long link_state = static_cast<long>(param);
            }
            break;
            case XN_LIVE_CONTENT_INSTALLED:
            {
                online_marketplace_refresh();
                storage_devices_changed();
            }
            break;
            case XN_LIVE_MEMBERSHIP_PURCHASED:
                break;
            case XN_LIVE_VOICECHAT_AWAY:
            {
                bool away = (param != 0);
                voice_notify_box_in_private_char(away);
            }
            break;
            case XN_LIVE_PRESENCE_CHANGED:
            case XN_FRIENDS_PRESENCE_CHANGED:
            {
                for (e_controller_index controller = first_controller(); controller != k_no_controller; controller = next_controller(controller))
                {
                    c_controller_interface * controller_interface = controller_get(controller);
                    if (controller_interface->is_signed_in_to_live())
                    {
                        network_presence_notify_controller_presence_changed(controller_interface->get_player_xuid());
                    }
                }
            }
            break;
            case XN_FRIENDS_FRIEND_ADDED:
            case XN_FRIENDS_FRIEND_REMOVED:
            {
                e_controller_index friend_controller = static_cast<e_controller_index>(param);
                c_controller_interface * friend_controller_interface = controller_get(friend_controller);
                if (friend_controller_interface->is_signed_in_to_live())
                {
                    network_friends_notify_controller_friend_state_changed(friend_controller_interface->get_player_xuid());
                }
            }
            break;
            case XN_XMP_STATECHANGED:
            {
                long xmp_state = static_cast<long>(param);
            }
            break;
            case XN_XMP_PLAYBACKBEHAVIORCHANGED:
                break;
            case XN_XMP_PLAYBACKCONTROLLERCHANGED:
            {
                long controller = static_cast<long>(param);
            }
            break;
            case XN_SYS_MUTELISTCHANGED:
                break;
            case XN_CUSTOM_GAMERCARD:
            {
                online_guide_handle_custom_gamercard(param != 0);
            }
            break;
            case XN_CUSTOM_ACTIONPRESSED:
            {
                online_guide_handle_custom_action_pressed();
            }
            break;
            case XN_SYS_AVATARCHANGED:
                break;
            case XN_PARTY_MEMBERS_CHANGED:
            {
                network_party_notify_party_state_changed();
                for (e_controller_index controller = first_controller(); controller != k_no_controller; controller = next_controller(controller))
                {
                    c_controller_interface * controller_interface = controller_get(controller);
                    if (controller_interface->is_signed_in_to_live())
                    {
                        network_presence_notify_controller_presence_changed(controller_interface->get_player_xuid());
                    }
                }
            }
            break;
            default:
            {
                dwarn("unexpected xenon notification type!");
            }
            break;
            }

            if (message != NULL)
            {
                user_interface_messaging_post(message);
            }
        }
    }
}

static void voice_notify_box_in_private_char(bool in_private_chat)
{
}

void c_message_globals::set_xbox_guide_is_active(bool active)
{
    m_xbox_guide_is_active = active;
}

void * c_message_globals::get_system_message_notification_handle(void)
{
    return m_system_message_notification_handle;
}

static void storage_devices_changed(void)
{
    storage_device_manager_storage_devices_changed();
    window_manager_storage_devices_changed();
}

c_message::c_message(e_ui_message_type type, long screen_name, e_controller_index controller, e_window_index window) :
    m_creation_time(game_time_initialized() ? game_time_get() : 0),
    m_type(type),
    m_screen_name(screen_name),
    m_controller(controller),
    m_window(window)
{
}

c_message::~c_message(void)
{
}

void c_message::initialize(void)
{
}

void c_message::update(void)
{
}

c_controller_input_message::c_controller_input_message(long screen_name, e_controller_index controller, e_window_index window, e_event_type event_type, e_controller_component component, long event_value) :
    c_message(_ui_message_type_controller_input, screen_name, controller, window),
    m_event_type(event_type),
    m_component(component),
    m_event_value(event_value)
{
    *reinterpret_cast<bool *>(&m_extra) = false;
}

bool c_controller_input_message::button_pressed(e_gamepad_button button) const
{
    bool pressed = false;
    switch (static_cast<long>(button))
    {
    case 0:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_left_trigger);
        break;
    case 1:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_right_trigger);
        break;
    case 2:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_dpad_up);
        break;
    case 3:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_dpad_down);
        break;
    case 4:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_dpad_left);
        break;
    case 6:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_start);
        break;
    case 7:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_back);
        break;
    case 8:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_left_stick);
        break;
    case 9:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_right_stick);
        break;
    case 10:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_a);
        break;
    case 11:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_b);
        break;
    case 12:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_x);
        break;
    case 13:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_y);
        break;
    case 14:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_left_shoulder);
        break;
    case 15:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_button_right_shoulder);
        break;
    case 16:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_stick_left_stick_left);
        break;
    case 17:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_stick_left_stick_right);
        break;
    case 18:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_stick_left_stick_up);
        break;
    case 19:
        pressed = (get_event_type() == _event_type_button_press && get_component() == _controller_component_stick_left_stick_down);
        break;
    case 20:
        pressed = (get_event_type() == _event_type_alt_stick_left);
        break;
    case 21:
        pressed = (get_event_type() == _event_type_alt_stick_right);
        break;
    case 22:
        pressed = (get_event_type() == _event_type_alt_stick_up);
        break;
    case 23:
        pressed = (get_event_type() == _event_type_alt_stick_down);
        break;
    default:
        break;
    }
    return pressed;
}

c_xenon_message::c_xenon_message(e_controller_index controller, e_xenon_message_type type, long event_value) :
    c_message(_ui_message_type_xenon, -1, controller, k_no_window),
    m_xenon_message_type(type),
    m_event_value(event_value)
{
}

c_load_screen_message::c_load_screen_message(long screen_name, e_controller_index controller, e_window_index window, long layer) :
    c_message(_ui_message_type_load_screen, screen_name, controller, window),
    m_transition_type(_screen_transition_type_normal)
{
    m_reserved_1C[0] = 1;
    *reinterpret_cast<long *>(m_reserved_1C + 4) = -1;
    *reinterpret_cast<long *>(m_reserved_1C + 8) = -1;
    *reinterpret_cast<long *>(m_reserved_1C + 12) = -1;
    *reinterpret_cast<long *>(m_reserved_1C + 16) = -1;
    *reinterpret_cast<long *>(m_reserved_1C + 20) = -1;
    *reinterpret_cast<long *>(m_reserved_1C + 24) = layer;
    m_reserved_1C[28] = 1;
    m_reserved_1C[29] = 0;

    assert_tag_debug_untracked_jul_11_2011(982, VALID_CONTROLLER(controller) || controller == k_any_controller);
    assert_tag_debug_untracked_jul_11_2011(983, VALID_INDEX(window, k_number_of_render_windows));
    vassert_tag_debug_untracked_jul_11_2011(984, *reinterpret_cast<long *>(m_reserved_1C + 24) != k_string_id_invalid, "m_layered_position != k_string_id_invalid");

    if (screen_name == -1)
    {
        generate_event(_event_error, "ui:dialog: dialog %s (%d) does not exist", string_id_get_string_const(screen_name), screen_name);
    }
}

c_dialog_result_message::c_dialog_result_message(long screen_name, e_controller_index controller, e_window_index window, long dialog_name, e_gui_dialog_choice dialog_result) :
    c_message(_ui_message_type_dialog_result, screen_name, controller, window),
    m_dialog_result(dialog_result),
    m_dialog_name(dialog_name)
{
}

long c_message::get_screen_name(void) const
{
    return m_screen_name;
}

e_window_index c_message::get_window(void) const
{
    return m_window;
}

void c_load_screen_message::apply_initial_state(c_gui_screen_widget * screen) const
{
}

c_message_globals::c_message_globals(void)
{
    memset(m_queue, 0, sizeof(m_queue));
    m_next_read = NULL;
    m_next_write = NULL;
    m_xbox_guide_is_active = false;
    m_system_message_notification_handle = NULL;
}

c_message_globals::~c_message_globals(void)
{
}

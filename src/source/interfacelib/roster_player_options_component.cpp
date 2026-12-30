/* ---------- headers */

#include "interfacelib\roster_player_options_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_network_search.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_voice.h"
#include "omaha\networking\logic\network_active_roster.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_search.h"
#include "omaha\networking\session\network_session.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;

/* ---------- prototypes */

extern bool online_is_connected_to_live(void);
extern bool online_xuid_is_guest_account(unsigned __int64 xuid);
extern bool online_user_is_friend(e_controller_index controller_index, unsigned __int64 xuid);
extern bool shell_has_utility_drive(void);
extern bool voice_guests_allowed(void);
extern bool user_interface_networking_build_is_compatible(long a, long b, long c);
extern bool user_interface_remote_squad_contains_local_peer(s_network_session_status_data const * status_data);
extern bool user_interface_remote_squad_is_joinable(s_network_session_status_data const * status_data);

/* ---------- globals */

static c_cui_string_id_property_enum_table::s_entry const g_roster_option_enum_entries[] =
{
    { 0x0002001C },
    { 0x00020187 },
    { 0x0002001B },
    { 0x00000181 },
    { 0x0000015A },
    { 0x000203AD },
    { 0x000203AE },
    { 0x00020347 },
    { 0x00000158 },
    { 0x00000159 }
};

static c_cui_string_id_property_enum_table g_roster_option_enum_table(
    g_roster_option_enum_entries,
    NUMBEROF(g_roster_option_enum_entries));

static s_cui_object_property_table_entry g_roster_player_options_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 1, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_roster_player_options_component, t_controller_index_enum, &c_roster_player_options_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_roster_player_options_component, t_controller_index_enum, &c_roster_player_options_component::set_driving_controller_index>
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_roster_player_options_component, long, &c_roster_player_options_component::get_item_count>,
        0
    },
    {
        { 0x000E036B, _cui_property_type_string_id, 2, &g_roster_option_enum_table },
        cui_object_component_get_property_element_count<c_roster_player_options_component, &c_roster_player_options_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_player_options_component, c_cui_string_id, &c_roster_player_options_component::get_item_count, &c_roster_player_options_component::get_item_name>,
        0
    },
    {
        { 0x000E033E, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_roster_player_options_component, &c_roster_player_options_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_roster_player_options_component, bool, &c_roster_player_options_component::get_item_count, &c_roster_player_options_component::is_item_enabled>,
        0
    },
    {
        { 0x000E04B4, _cui_property_type_player_identifier, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_roster_player_options_component, s_player_identifier, &c_roster_player_options_component::get_player_identifier>,
        cui_set_scalar_property_by_const_reference<c_roster_player_options_component, s_player_identifier, &c_roster_player_options_component::set_player_identifier>
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_roster_player_options_component, s_player_configuration const *, &c_roster_player_options_component::get_player_configuration>,
        cui_set_scalar_property_by_value<c_roster_player_options_component, s_player_configuration const *, &c_roster_player_options_component::set_player_configuration>
    },
    {
        { 0x000E04B0, _cui_property_type_bool, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_roster_player_options_component, bool, &c_roster_player_options_component::is_player_from_active_roster>,
        cui_set_scalar_property_by_value<c_roster_player_options_component, bool, &c_roster_player_options_component::set_player_from_active_roster>
    },
    {
        { 0x000E04BA, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_roster_player_options_component, bool, &c_roster_player_options_component::is_player_joinable>,
        0
    },
    {
        { 0x000E04F4, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_roster_player_options_component, long, &c_roster_player_options_component::get_player_system_link_available_squad_index>,
        0
    },
    {
        { 0x000E0458, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_roster_player_options_component, long, &c_roster_player_options_component::get_network_active_roster_absolute_player_index>,
        0
    }
};

s_cui_component_description const c_cui_class_component_description<c_roster_player_options_component>::g_instance =
{
    0,
    0x00100117,
    9,
    &cui_component_create<c_roster_player_options_component>,
    &cui_component_clone<c_roster_player_options_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_roster_player_options_component>::g_instance(
    g_roster_player_options_component_properties,
    NUMBEROF(g_roster_player_options_component_properties));

/* ---------- public code */

c_roster_player_options_component::s_item::s_item(long name, bool enabled) :
    name(name),
    enabled(enabled)
{
}

c_roster_player_options_component::c_roster_player_options_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_roster_player_options_component>::get(),
        c_cui_class_property_table<c_roster_player_options_component>::get_instance()),
    m_driving_controller_index(k_any_controller),
    m_player_from_active_roster(false),
    m_player_system_link_available_squad_index(NONE),
    m_network_active_roster_absolute_player_index(NONE),
    m_player_joinable(false),
    m_player_in_game(false)
{
    memset(&m_player_identifier, 0, sizeof(m_player_identifier));
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

t_controller_index_enum c_roster_player_options_component::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

void c_roster_player_options_component::set_driving_controller_index(t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

long c_roster_player_options_component::get_item_count(void) const
{
    return m_items.size();
}

c_cui_string_id c_roster_player_options_component::get_item_name(long index) const
{
    return c_cui_string_id(m_items[index].name);
}

bool c_roster_player_options_component::is_item_enabled(long index) const
{
    return m_items[index].enabled;
}

s_player_identifier c_roster_player_options_component::get_player_identifier(void) const
{
    return m_player_identifier;
}

void c_roster_player_options_component::set_player_identifier(s_player_identifier const & player_identifier)
{
    memcpy(&m_player_identifier, &player_identifier, sizeof(m_player_identifier));
}

s_player_configuration const * c_roster_player_options_component::get_player_configuration(void) const
{
    return &m_player_configuration;
}

void c_roster_player_options_component::set_player_configuration(s_player_configuration const * player_configuration)
{
    if (player_configuration != 0)
    {
        memcpy(&m_player_configuration, player_configuration, sizeof(m_player_configuration));
    }
}

bool c_roster_player_options_component::is_player_from_active_roster(void) const
{
    return m_player_from_active_roster;
}

void c_roster_player_options_component::set_player_from_active_roster(bool from_active_roster)
{
    m_player_from_active_roster = from_active_roster;
}

bool c_roster_player_options_component::is_player_joinable(void) const
{
    return m_player_joinable;
}

long c_roster_player_options_component::get_player_system_link_available_squad_index(void) const
{
    return m_player_system_link_available_squad_index;
}

long c_roster_player_options_component::get_network_active_roster_absolute_player_index(void) const
{
    return m_network_active_roster_absolute_player_index;
}

void c_roster_player_options_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        m_player_system_link_available_squad_index = NONE;
        m_network_active_roster_absolute_player_index = NONE;
        m_player_joinable = false;
        m_player_in_game = false;
        if (m_player_from_active_roster && game_is_ui_shell())
        {
            update_player_joinable();
        }
        update_items();
    }
}

/* ---------- private code */

void c_roster_player_options_component::update_items(void)
{
    t_option_flags visible_mask;
    t_option_flags enabled_mask;

    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        get_option_masks(m_driving_controller_index, &visible_mask, &enabled_mask);
    }
    else
    {
        t_option_flags controller_visible_mask;
        t_option_flags controller_enabled_mask;

        get_option_masks(static_cast<e_controller_index>(0), &controller_visible_mask, &controller_enabled_mask);
        visible_mask |= controller_visible_mask;
        enabled_mask |= controller_enabled_mask;

        get_option_masks(static_cast<e_controller_index>(1), &controller_visible_mask, &controller_enabled_mask);
        visible_mask |= controller_visible_mask;
        enabled_mask |= controller_enabled_mask;

        get_option_masks(static_cast<e_controller_index>(2), &controller_visible_mask, &controller_enabled_mask);
        visible_mask |= controller_visible_mask;
        enabled_mask |= controller_enabled_mask;

        get_option_masks(static_cast<e_controller_index>(3), &controller_visible_mask, &controller_enabled_mask);
        visible_mask |= controller_visible_mask;
        enabled_mask |= controller_enabled_mask;
    }

    m_items.clear();
    add_item(visible_mask.test(_option_join_game), 131910, enabled_mask.test(_option_join_game));
    add_item(visible_mask.test(_option_join_active_roster_player), 131911, enabled_mask.test(_option_join_active_roster_player));
    add_item(visible_mask.test(_option_view_service_record), 131903, enabled_mask.test(_option_view_service_record));
    add_item(visible_mask.test(_option_show_gamercard), 131100, enabled_mask.test(_option_show_gamercard));
    add_item(visible_mask.test(_option_show_player_review), 131463, enabled_mask.test(_option_show_player_review));
    add_item(visible_mask.test(_option_send_friend_request), 131099, enabled_mask.test(_option_send_friend_request));
    add_item(visible_mask.test(_option_promote_to_party_leader), 385, enabled_mask.test(_option_promote_to_party_leader));
    add_item(visible_mask.test(_option_boot_player), 346, enabled_mask.test(_option_boot_player));
    add_item(visible_mask.test(_option_send_game_invite), 132013, enabled_mask.test(_option_send_game_invite));
    add_item(visible_mask.test(_option_send_message), 132014, enabled_mask.test(_option_send_message));
    add_item(visible_mask.test(_option_mute_player), 344, enabled_mask.test(_option_mute_player));
    add_item(visible_mask.test(_option_unmute_player), 345, enabled_mask.test(_option_unmute_player));
}

void c_roster_player_options_component::add_item(bool visible, long name, bool enabled)
{
    if (visible)
    {
        m_items.push_back(s_item(name, enabled));
    }
}

void c_roster_player_options_component::get_option_masks(
    e_controller_index controller_index,
    t_option_flags * out_visible_mask,
    t_option_flags * out_enabled_mask)
{
    out_visible_mask->clear();
    out_enabled_mask->set_all();

    c_controller_interface * controller = controller_get(controller_index);
    if (controller != 0 && controller->in_use())
    {
        s_user_interface_session_player_index user_index;
        s_user_interface_session_player_index target_index;
        s_user_interface_session_player_index target_squad_player_index;

        bool in_main_menu = game_in_progress() && game_is_ui_shell();
        s_player_identifier controller_user_id;
        controller->get_player_identifier(&controller_user_id);
        user_interface_interactive_session_get_player_index(&controller_user_id, &user_index);
        user_interface_interactive_session_get_player_index(&m_player_identifier, &target_index);
        user_interface_squad_get_player_index(&m_player_identifier, &target_squad_player_index);

        unsigned __int64 target_account_xuid = m_player_configuration.client.player_xuid;
        unsigned __int64 current_player_xuid = controller->get_player_xuid();
        bool target_is_self = player_identifier_compare(&controller_user_id, &m_player_identifier);
        bool is_online = online_is_connected_to_live();
        bool controller_is_live = controller->is_silver_or_gold_live();
        bool local_player_is_online_enabled = controller->is_allowed_online_multiplayer_gaming();
        bool local_controller_guest = controller_is_live && online_xuid_is_guest_account(current_player_xuid);
        bool local_live_enabled = is_online && controller_is_live && local_player_is_online_enabled;
        bool has_utility_drive_access = shell_has_utility_drive();
        bool target_is_local = target_index.absolute_player_index != NONE ?
            user_interface_interactive_session_is_local_player(&target_index) :
            false;
        bool player_is_live = m_player_configuration.client.flags.test(_is_silver_or_gold_live_bit);
        bool player_online_allowed = m_player_configuration.client.flags.test(_is_online_enabled_bit);
        bool target_is_guest = player_is_live && online_xuid_is_guest_account(target_account_xuid);
        bool player_is_live_friend = is_online &&
            player_is_live &&
            !target_is_guest &&
            controller_is_live &&
            !local_controller_guest &&
            online_user_is_friend(controller_index, target_account_xuid);
        bool player_live_access = player_is_live && player_online_allowed;
        bool user_content_allowed = controller->is_content_created_by_xuid_allowed(target_account_xuid);
        bool local_peer_is_squad_host = !user_interface_interactive_session_is_group() && user_interface_squad_local_peer_is_leader();
        bool target_in_local_squad = (target_squad_player_index.absolute_player_index != NONE) &&
            user_interface_interactive_session_is_player_valid(&target_squad_player_index);
        bool squad_in_game = user_interface_get_session_game_mode() == _session_game_mode_in_game;
        bool in_live_session = user_interface_squad_exists() && user_interface_squad_get_session_class() == _network_session_class_xbox_live;
        bool squad_open = user_interface_squad_is_joinable() == 0 && user_interface_squad_get_join_permission() != _squad_join_permission_closed;
        bool local_squad_has_space = user_interface_squad_get_player_count() < user_interface_squad_get_maximum_player_count();
        bool local_controller_can_send_game_invite = !squad_in_game && in_live_session && squad_open && local_squad_has_space;

        out_visible_mask->set(_option_join_game, in_main_menu && m_player_from_active_roster && !target_in_local_squad);
        out_enabled_mask->set(_option_join_game, m_player_joinable);

        out_visible_mask->set(
            _option_join_active_roster_player,
            player_live_access && local_live_enabled && !local_controller_guest && !target_in_local_squad && !target_is_guest && local_controller_can_send_game_invite);

        out_visible_mask->set(_option_view_service_record, in_main_menu && m_player_from_active_roster && !target_in_local_squad);
        out_enabled_mask->set(_option_view_service_record, m_player_in_game);

        out_visible_mask->set(
            _option_show_gamercard,
            in_main_menu && is_online && controller_is_live && !local_controller_guest && player_is_live && !target_is_guest && !squad_in_game);

        out_visible_mask->set(
            _option_show_player_review,
            in_main_menu && is_online && controller_is_live && !local_controller_guest && player_is_live && !target_is_guest && !squad_in_game && has_utility_drive_access && user_content_allowed);
        out_enabled_mask->set(_option_show_player_review, !network_life_cycle_in_matchmaking_prepare_map());

        out_visible_mask->set(
            _option_send_friend_request,
            is_online && controller_is_live && !local_controller_guest && player_is_live && !target_is_guest);

        out_visible_mask->set(
            _option_promote_to_party_leader,
            game_options_valid() && !game_is_playback() && local_peer_is_squad_host && target_in_local_squad && !target_is_local && !squad_in_game);

        out_visible_mask->set(
            _option_boot_player,
            local_peer_is_squad_host && target_in_local_squad && !target_is_local && user_interface_squad_is_booting_allowed());

        out_visible_mask->set(
            _option_send_game_invite,
            is_online && controller_is_live && !local_controller_guest && player_is_live && !target_is_self && !player_is_live_friend && !target_is_guest && !squad_in_game);

        out_visible_mask->set(
            _option_send_message,
            is_online && controller_is_live && !local_controller_guest && player_is_live && !target_is_self && !target_is_guest);

        if (user_index.absolute_player_index != NONE &&
            target_index.absolute_player_index != NONE)
        {
            out_visible_mask->set(
                _option_mute_player,
                !target_is_self && (!target_is_guest || voice_guests_allowed()) && !target_is_local && !user_interface_voice_get_mute(&user_index, &target_index));
            out_visible_mask->set(
                _option_unmute_player,
                !target_is_self && (!target_is_guest || voice_guests_allowed()) && !target_is_local && user_interface_voice_get_mute(&user_index, &target_index));
            out_enabled_mask->set(
                _option_unmute_player,
                out_visible_mask->test(_option_unmute_player) && !user_interface_voice_get_local_mute_through_guide(&user_index, &target_index));
        }
    }
}

void c_roster_player_options_component::update_player_joinable(void)
{
    unsigned __int64 player_xuid = m_player_configuration.client.player_xuid;
    e_network_session_class squad_session_class = user_interface_squad_get_session_class();
    if (squad_session_class == _network_session_class_2 &&
        (player_xuid != 0 || player_identifier_is_valid(&m_player_identifier)))
    {
        long available_squad_index = user_interface_available_squads_find_by_player(&player_xuid, &m_player_identifier);
        if (available_squad_index != NONE)
        {
            s_available_session * available_squad = user_interface_available_squad_get(available_squad_index);
            s_network_session_status_data const * status_data = user_interface_available_squad_get_status(available_squad_index);
            bool local_box = status_data != 0 && user_interface_available_squad_is_local_box(available_squad_index);
            if (available_squad != 0 && available_squad->connect_established && status_data != 0 && !local_box)
            {
                bool local_peer_present = user_interface_remote_squad_contains_local_peer(status_data);
                // The three build values follow the first word of the session status data.
                bool build_compatible = user_interface_networking_build_is_compatible(
                    reinterpret_cast<long const *>(status_data)[1],
                    reinterpret_cast<long const *>(status_data)[2],
                    reinterpret_cast<long const *>(status_data)[3]);
                if (!local_box && !local_peer_present && build_compatible)
                {
                    m_player_system_link_available_squad_index = available_squad_index;
                    m_player_joinable = user_interface_remote_squad_is_joinable(status_data);
                }
                m_player_in_game = true;
            }
        }
    }
    else if (squad_session_class == _network_session_class_xbox_live && player_xuid != 0)
    {
        long player_index = network_active_roster_get_player_index_by_xuid(player_xuid);
        s_network_active_roster_player active_roster_player;
        if (player_index != NONE && network_active_roster_get_player(player_index, &active_roster_player))
        {
            if (active_roster_player.flags.test(_network_active_roster_player_joinable_bit))
            {
                m_network_active_roster_absolute_player_index = player_index;
                m_player_joinable = true;
            }
            m_player_in_game = active_roster_player.flags.test(_network_active_roster_player_squad_status_valid_bit);
        }
    }
}

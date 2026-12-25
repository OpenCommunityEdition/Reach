#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_lsp.cpp"

/* ---------- headers */

#include <xtl.h>
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "baselib\system_time_xenon.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\random_math.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_lsp.h"
#include "omaha\networking\online\online_lsp_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\http_client.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long g_service_overrides_server_ip_table[k_online_lsp_service_type_count] =
{
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE
};

long g_disabled_server_list[c_online_lsp_manager::k_total_maximum_server_count] =
{
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE
};

long g_lsp_override_server_service_id = NONE;

char const * k_service_type_descriptions[k_online_lsp_service_type_count] =
{
    "title_files",
    "user_files",
    "mass_storage",
    "mass_storage_uploads",
    "webstats",
    "presence",
    "stats_database",
    "debug"
};

char const * k_server_connection_result_descriptions[c_online_lsp_manager::k_connection_result_count] =
{
    "success",
    "failure_client",
    "failure_server",
    "failure_network"
};

bool g_lsp_allow_lsp_connections = false;
bool g_lsp_allow_raw_connections = false;
c_flags<e_online_lsp_service_type, unsigned char, k_online_lsp_service_type_count> g_disabled_service_mask;
c_online_lsp_manager g_online_lsp_manager;

static s_server_connect_info const k_additional_raw_upload_address_list[6] =
{
    { "10.194.176.5", 80, "web,dbg" },
    { "10.218.42.42", 80, "web,dbg" },
    { "10.10.17.130", 80, "web,dbg" },
    { "10.218.42.55", 80, "web,dbg" },
    { "65.52.82.42", 80, "web,dbg" },
    { "0.0.0.0", 0, "" }
};

static t_lsp_service_description const g_server_descriptions[k_online_lsp_service_type_count] =
{
    "ttl",
    "usr",
    "shr",
    "upl",
    "web",
    "prs",
    "std",
    "dbg"
};

/* ---------- public code */

void online_lsp_display_services_and_servers(void)
{
    g_online_lsp_manager.display_services_and_servers();
}

void online_lsp_force_server(char const * service_name, long server_index, bool enable)
{
    g_online_lsp_manager.force_server_by_service(service_name, server_index, enable);
}

void online_lsp_disable_server(long server_index, bool disable)
{
    g_online_lsp_manager.disable_server(server_index, disable);
}

void online_lsp_disable_service(char const * service_name, bool disable)
{
    g_online_lsp_manager.disable_service(service_name, disable);
}

c_online_lsp_manager::c_online_lsp_manager(void) :
    m_next_client_token(0),
    m_last_search_start_time(0),
    m_last_online_state(false),
    m_crash_mode(false)
{
    initialize_clients_and_service_map();
    initialize_servers();
}

c_online_lsp_manager::s_server_data::s_server_data(void)
{
}

c_online_lsp_manager::s_client_data::s_client_data(void)
{
}

c_online_lsp_manager * c_online_lsp_manager::get(void)
{
    return &g_online_lsp_manager;
}

void c_online_lsp_manager::update(void)
{
    c_critical_section_scope scope(g_omaha_critical_sections[_critical_section_lsp_manager]);
    update_online_status();
    update_server_deactivation();
    online_lsp_update();
}

void c_online_lsp_manager::update_online_status(void)
{
    bool current_online_state = online_lsp_service_available();
    if (current_online_state != m_last_online_state)
    {
        generate_event(_event_message, "networking:online:lsp: online status changed, clearing lsp");
        reset();
        m_last_online_state = current_online_state;
    }
}

void c_online_lsp_manager::update_server_deactivation(void)
{
    if (online_lsp_service_available() && online_lsp_get_state() == _online_lsp_state_search_succeeded)
    {
        for (long server_index = 0; server_index < m_lsp_server_count; server_index++)
        {
            bool server_is_activated = false;
            bool can_deactivate = true;
            for (long service_index = 0; service_index < k_online_lsp_service_type_count; service_index++)
            {
                if (m_service_to_activated_server_map[service_index].currently_activated_server_index == server_index)
                {
                    server_is_activated = true;
                    can_deactivate = can_deactivate && !any_client_connecting_to_service(static_cast<e_online_lsp_service_type>(service_index));
                    can_deactivate = can_deactivate && !any_client_connected_to_service(static_cast<e_online_lsp_service_type>(service_index));
                }
            }
            if (server_is_activated && can_deactivate)
            {
                bool should_deactivate = false;
                if (!lsp_server_has_had_recent_activity(server_index))
                {
                    generate_event(_event_message, "networking:online:lsp: deactivating lsp server %d [inactivity]", server_index);
                    should_deactivate = true;
                }
                else
                {
                    s_network_configuration_sub_1888 const * lsp_config = &get_network_configuration().sub_1888;
                    for (long service_index = 0; service_index < k_online_lsp_service_type_count; service_index++)
                    {
                        if (m_servers[server_index].supported_services.test(static_cast<e_online_lsp_service_type>(service_index)))
                        {
                            s_lsp_service_configuration const * service_config = &lsp_config->lsp_services[service_index];
                            if (service_config->count > 0 && m_servers[server_index].failure_count_network >= service_config->count)
                            {
                                generate_event(_event_message, "networking:online:lsp: deactivating lsp server %d [network failure count %d]", server_index, m_servers[server_index].failure_count_network);
                                should_deactivate = true;
                                break;
                            }
                        }
                    }
                }
                if (should_deactivate)
                {
                    online_lsp_deactivate_server(server_index);
                    clients_and_services_handle_server_deactivation(server_index);
                    m_servers[server_index].failure_count_network = 0;
                }
            }
        }
    }
}

e_online_lsp_server_acquire_result c_online_lsp_manager::acquire_server(
    e_online_lsp_service_type service_type,
    long * out_connection_token,
    long * ip_address_out,
    unsigned short * port_out,
    char const * client_description)
{
    e_online_lsp_server_acquire_result result = _online_lsp_server_acquire_result_failure;
    long slot_index = find_empty_slot_index();
    assert_tag_debug_untracked_jul_11_2011(367, slot_index == NONE || m_clients[slot_index].client_state == _client_state_none);
    assert_tag_debug_untracked_jul_11_2011(368, ip_address_out);
    assert_tag_debug_untracked_jul_11_2011(369, port_out);
    assert_tag_debug_untracked_jul_11_2011(370, out_connection_token);

    c_critical_section_scope scope(g_omaha_critical_sections[_critical_section_lsp_manager]);
    fixup_network_configuration_if_nescessary();

    if (slot_index == NONE)
    {
        generate_event(_event_error, "networking:online:lsp: no empty client slots. increase k_maximum_simultaneous_clients?");
    }
    else if (!m_crash_mode && any_client_connecting_to_service(service_type))
    {
        result = _online_lsp_server_acquire_result_pending;
    }
    else
    {
        update_online_status();
        if (online_lsp_service_available())
        {
            e_online_lsp_state state = online_lsp_get_state();
            if (state == _online_lsp_state_search_succeeded && !any_client_connected_or_connecting() && !search_results_still_fresh())
            {
                generate_event(_event_message, "networking:online:lsp: refreshing search results");
                state = _online_lsp_state_none;
            }
            switch (state)
            {
            case _online_lsp_state_none:
                reset();
                if (online_lsp_begin_search())
                {
                    generate_event(_event_message, "networking:online:lsp: starting lsp search.");
                    m_last_search_start_time = system_milliseconds();
                    result = _online_lsp_server_acquire_result_pending;
                }
                break;

            case _online_lsp_state_searching:
                result = _online_lsp_server_acquire_result_pending;
                break;

            case _online_lsp_state_search_failed:
            {
                e_service_to_server_query_failure_reason failure_reason = _service_to_server_query_failure_none;
                generate_event(_event_message, "networking:online:lsp: search failed.  %d raw servers available", m_raw_server_count);
                online_lsp_reset();
                if (m_raw_server_count > 0)
                {
                    if (register_best_server(service_type, ip_address_out, port_out, &failure_reason))
                    {
                        result = _online_lsp_server_acquire_result_success;
                    }
                    else
                    {
                        generate_event(_event_message, "networking:online:lsp: we had raw servers available, and those failed too (result %d)", failure_reason);
                    }
                }
                break;
            }

            case _online_lsp_state_search_succeeded:
            {
                e_service_to_server_query_failure_reason failure_reason = _service_to_server_query_failure_none;
                m_lsp_server_count = online_lsp_get_server_count();
                assert_tag_debug_untracked_jul_11_2011(457, m_raw_server_count == NUMBEROF(k_additional_raw_upload_address_list)-1);
                m_total_server_count = m_lsp_server_count + m_raw_server_count;
                initialize_server_services();
                generate_event(_event_message, "networking:online:lsp: %d lsp servers found (%d raw already existed).  choosing best one.", m_lsp_server_count, m_raw_server_count);
                if (register_best_server(service_type, ip_address_out, port_out, &failure_reason))
                {
                    result = _online_lsp_server_acquire_result_success;
                }
                else
                {
                    generate_event(_event_message, "networking:online:lsp: failed to register a server for service type %d (result %d)", service_type, failure_reason);
                }
                break;
            }

            default:
                halt_tag_debug_untracked_jul_11_2011(483, "unreachable");
                break;
            }
        }
        else
        {
            e_service_to_server_query_failure_reason failure_reason = _service_to_server_query_failure_none;
            if (register_best_server(service_type, ip_address_out, port_out, &failure_reason))
            {
                result = _online_lsp_server_acquire_result_success;
            }
        }
    }

    if (result == _online_lsp_server_acquire_result_success)
    {
        assert_tag_debug_untracked_jul_11_2011(501, *ip_address_out != 0);
        assert_tag_debug_untracked_jul_11_2011(502, *port_out != 0);
        m_clients[slot_index].client_state = _client_state_connecting;
        m_clients[slot_index].service_type = service_type;
        m_clients[slot_index].connection_token = m_next_client_token;
        m_next_client_token++;
        m_clients[slot_index].client_description.set(client_description);
        *out_connection_token = m_clients[slot_index].connection_token;
        generate_event(_event_message, "networking:online:lsp: token=%d, server acquired", m_clients[slot_index].connection_token);
    }

    return result;
}

void c_online_lsp_manager::initialize_clients(void)
{
    for (long index = 0; index < m_clients.get_count(); index++)
    {
        m_clients[index].initialize();
    }
}

void c_online_lsp_manager::s_client_data::initialize(void)
{
    client_state = _client_state_none;
    service_type = static_cast<e_online_lsp_service_type>(NONE);
    connection_token = NONE;
    client_description.clear();
}

void c_online_lsp_manager::initialize_service_to_activated_server_map(void)
{
    for (long index = 0; index < m_service_to_activated_server_map.get_count(); index++)
    {
        m_service_to_activated_server_map[index].initialize();
    }
}

void c_online_lsp_manager::s_service_to_activated_server_data::initialize(void)
{
    currently_activated_server_index = NONE;
    currently_activated_server_ip = 0;
}

void c_online_lsp_manager::initialize_servers(void)
{
    for (long index = 0; index < m_servers.get_count(); index++)
    {
        m_servers[index].initialize();
    }
    m_lsp_server_count = 0;
    m_raw_server_count = k_raw_maximum_server_count;
    m_total_server_count = m_lsp_server_count + m_raw_server_count;
    initialize_server_services();
}

void c_online_lsp_manager::s_server_data::initialize(void)
{
    failure_count_network = 0;
    failure_count_other = 0;
    supported_services.clear();
    service_usage.set_memory(0);
}

void c_online_lsp_manager::initialize_server_services(void)
{
    for (long server_index = 0; server_index < m_lsp_server_count; server_index++)
    {
        long target_index = server_index;
        c_static_string<200> server_description;
        c_flags<e_online_lsp_service_type, unsigned char, k_online_lsp_service_type_count> services;
        if (online_lsp_get_server_description(server_index, &server_description))
        {
            for (long service_index = 0; service_index < k_online_lsp_service_type_count; service_index++)
            {
                if (service_type_in_list(&g_server_descriptions[service_index], &server_description))
                {
                    services.set(static_cast<e_online_lsp_service_type>(service_index), true);
                }
            }
        }
        m_servers[target_index].supported_services = services;
    }

    for (long raw_index = 0; raw_index < m_raw_server_count; raw_index++)
    {
        long target_index = raw_index + m_lsp_server_count;
        c_flags<e_online_lsp_service_type, unsigned char, k_online_lsp_service_type_count> services;
        for (long service_index = 0; service_index < k_online_lsp_service_type_count; service_index++)
        {
            if (service_type_in_list(&g_server_descriptions[service_index], &k_additional_raw_upload_address_list[raw_index].services_supported))
            {
                services.set(static_cast<e_online_lsp_service_type>(service_index), true);
            }
        }
        m_servers[target_index].supported_services = services;
    }
}

bool c_online_lsp_manager::any_client_connecting_to_service(e_online_lsp_service_type service_type) const
{
    bool result = false;
    for (long client_index = 0; client_index < m_clients.get_count(); client_index++)
    {
        if (m_clients[client_index].service_type == service_type && m_clients[client_index].client_state == _client_state_connecting)
        {
            result = true;
            break;
        }
    }
    return result;
}

bool c_online_lsp_manager::any_client_connected_to_service(e_online_lsp_service_type service_type) const
{
    bool result = false;
    for (long client_index = 0; client_index < m_clients.get_count(); client_index++)
    {
        if (m_clients[client_index].service_type == service_type && m_clients[client_index].client_state == _client_state_connected)
        {
            result = true;
            break;
        }
    }
    return result;
}

bool c_online_lsp_manager::any_client_connected_or_connecting(void)
{
    bool result = false;
    for (long client_index = 0; client_index < m_clients.get_count(); client_index++)
    {
        if (m_clients[client_index].client_state == _client_state_connecting || m_clients[client_index].client_state == _client_state_connected)
        {
            result = true;
            break;
        }
    }
    return result;
}

long c_online_lsp_manager::find_empty_slot_index(void) const
{
    long slot_index = NONE;
    for (long client_index = 0; client_index < k_maximum_simultaneous_clients; client_index++)
    {
        if (m_clients[client_index].client_state == _client_state_none)
        {
            slot_index = client_index;
            break;
        }
    }
    return slot_index;
}

long c_online_lsp_manager::find_client_index_from_token(long connection_token) const
{
    long slot_index = NONE;
    for (long client_index = 0; client_index < k_maximum_simultaneous_clients; client_index++)
    {
        if (m_clients[client_index].client_state != _client_state_none && m_clients[client_index].connection_token == connection_token)
        {
            slot_index = client_index;
            break;
        }
    }
    return slot_index;
}

void c_online_lsp_manager::server_connected(long connection_token)
{
    assert_tag_debug_untracked_jul_11_2011(695, connection_token != NONE);
    c_critical_section_scope scope(g_omaha_critical_sections[_critical_section_lsp_manager]);
    long client_index = find_client_index_from_token(connection_token);
    if (client_index != NONE && m_clients[client_index].client_state == _client_state_connecting)
    {
        generate_event(_event_message, "networking:online:lsp: token=%d, server connected", connection_token);
        m_clients[client_index].client_state = _client_state_connected;
    }
}

void c_online_lsp_manager::disconnect_from_server(long connection_token, e_connection_result result)
{
    assert_tag_debug_untracked_jul_11_2011(717, connection_token != NONE);
    c_critical_section_scope scope(g_omaha_critical_sections[_critical_section_lsp_manager]);
    long client_index = find_client_index_from_token(connection_token);
    if (client_index != NONE)
    {
        e_online_lsp_service_type service_type = m_clients[client_index].service_type;
        long server_index = m_service_to_activated_server_map[service_type].currently_activated_server_index;
        assert_tag_debug_untracked_jul_11_2011(727, VALID_INDEX(server_index, m_total_server_count));
        assert_tag_debug_untracked_jul_11_2011(728, m_clients[client_index].client_state != _client_state_none);

        switch (result)
        {
        case _connection_result_success:
            break;
        case _connection_result_failure_client:
            m_servers[server_index].service_usage[service_type].failure_count_client++;
            break;
        case _connection_result_failure_server:
            m_servers[server_index].service_usage[service_type].failure_count_server++;
            break;
        case _connection_result_failure_network:
            m_servers[server_index].failure_count_other++;
            m_servers[server_index].failure_count_network++;
            break;
        }

        generate_event(
            _event_message,
            "networking:online:lsp: server request [token %d server %d service %s] complete result '%s' [c/s/nr/no failures %d/%d/%d/%d]",
            connection_token,
            server_index,
            k_service_type_descriptions[service_type],
            k_server_connection_result_descriptions[result],
            m_servers[server_index].service_usage[service_type].failure_count_client,
            m_servers[server_index].service_usage[service_type].failure_count_server,
            m_servers[server_index].failure_count_network,
            m_servers[server_index].failure_count_other);

        m_clients[client_index].initialize();
        m_servers[server_index].service_usage[service_type].last_use_time = system_milliseconds();
    }
}

void c_online_lsp_manager::initialize_clients_and_service_map(void)
{
    initialize_clients();
    initialize_service_to_activated_server_map();
}

void c_online_lsp_manager::clients_and_services_handle_server_deactivation(long server_index)
{
    for (long service_type = 0; service_type < m_service_to_activated_server_map.get_count(); service_type++)
    {
        if (m_service_to_activated_server_map[service_type].currently_activated_server_index == server_index)
        {
            assert_tag_debug_untracked_jul_11_2011(782, !any_client_connecting_to_service((e_online_lsp_service_type)service_type));
            assert_tag_debug_untracked_jul_11_2011(783, !any_client_connected_to_service((e_online_lsp_service_type)service_type));
            for (long client_index = 0; client_index < k_maximum_simultaneous_clients; client_index++)
            {
                if (m_clients[client_index].service_type == client_index)
                {
                    m_clients[client_index].initialize();
                }
            }
            m_service_to_activated_server_map[service_type].initialize();
        }
    }
}

void c_online_lsp_manager::reset(void)
{
    initialize_servers();
    online_lsp_reset();
    initialize_clients_and_service_map();
    m_last_search_start_time = 0;
}

bool c_online_lsp_manager::lsp_server_has_had_recent_activity(long server_index)
{
    assert_tag_debug_untracked_jul_11_2011(815, VALID_INDEX(server_index, m_lsp_server_count));
    bool recent_activity = false;
    for (long service_index = 0; service_index < k_online_lsp_service_type_count; service_index++)
    {
        if (m_servers[server_index].supported_services.test(static_cast<e_online_lsp_service_type>(service_index)))
        {
            long elapsed_milliseconds = static_cast<long>(system_milliseconds() - m_servers[server_index].service_usage[service_index].last_use_time);
            if (elapsed_milliseconds < get_network_configuration().sub_1888.lsp_services[service_index].timeout_ms)
            {
                recent_activity = true;
                break;
            }
        }
    }
    return recent_activity;
}

bool c_online_lsp_manager::search_results_still_fresh(void)
{
    bool still_fresh = false;
    long age = static_cast<long>(system_milliseconds() - m_last_search_start_time);
    if (age < get_network_configuration().sub_1888.m_u32_1890)
    {
        still_fresh = true;
    }
    return still_fresh;
}

long c_online_lsp_manager::get_best_server_index(e_online_lsp_service_type service_type, e_service_to_server_query_failure_reason * failure_reason_out)
{
    long best_server_index;
    long best_server_failure_count;
    e_service_to_server_query_failure_reason failure_reason;
    best_server_index = NONE;
    best_server_failure_count = 0;
    failure_reason = _service_to_server_query_failure_no_servers;

    for (long server_index = 0; server_index < m_total_server_count; server_index++)
    {
        bool consider_server = false;
        if (server_index < m_lsp_server_count && g_lsp_allow_lsp_connections)
        {
            consider_server = true;
        }
        else if (server_index >= m_lsp_server_count && g_lsp_allow_raw_connections)
        {
            consider_server = true;
        }

        if (server_index < m_lsp_server_count)
        {
            if (consider_server)
            {
                long server_ip = NONE;
                if (online_lsp_get_server_ip(server_index, &server_ip) && online_lsp_get_disabled_server_index_by_ip(server_ip) != NONE)
                {
                    consider_server = false;
                }
            }
            if (consider_server && g_service_overrides_server_ip_table[service_type] != NONE)
            {
                long server_ip = NONE;
                if (online_lsp_get_server_ip(server_index, &server_ip) && g_service_overrides_server_ip_table[service_type] != server_ip)
                {
                    consider_server = false;
                }
            }
        }

        if (consider_server && m_servers[server_index].supported_services.test(service_type))
        {
            long failure_count = 0;
            s_lsp_service_configuration const * service_config = &get_network_configuration().sub_1888.lsp_services[service_type];
            if (service_config->flag0)
            {
                failure_count += m_servers[server_index].service_usage[service_type].failure_count_client;
            }
            if (service_config->flag1)
            {
                failure_count += m_servers[server_index].service_usage[service_type].failure_count_server;
            }
            if (service_config->flag2)
            {
                failure_count += m_servers[server_index].failure_count_other;
            }
            if (best_server_index == NONE || failure_count < best_server_failure_count)
            {
                best_server_index = server_index;
                best_server_failure_count = failure_count;
            }
        }
    }

    if (best_server_index != NONE)
    {
        *failure_reason_out = _service_to_server_query_failure_none;
    }
    else
    {
        *failure_reason_out = failure_reason;
    }
    return best_server_index;
}

long online_lsp_get_disabled_server_index_by_ip(long ip_address)
{
    long result = NONE;
    for (unsigned long index = 0; index < NUMBEROF(g_disabled_server_list); index++)
    {
        if (g_disabled_server_list[index] == ip_address)
        {
            result = index;
            break;
        }
    }
    return result;
}

bool c_online_lsp_manager::service_type_in_list(c_static_string<4> const * service_requested, c_static_string<200> const * server_description)
{
    c_static_string<200> local_server_description(server_description->get_string());
    c_static_string<200> temp_string;
    bool match = server_description->length() == 0;

    while (!match && local_server_description.index_of(",") != NONE)
    {
        long separator_index = local_server_description.index_of(",");
        local_server_description.substring(0, separator_index, &temp_string);
        match |= temp_string.is_equal(service_requested->get_string());
        temp_string.set(local_server_description);
        if (separator_index + 1 >= temp_string.length())
        {
            break;
        }
        temp_string.substring(separator_index + 1, temp_string.length() - separator_index - 1, &local_server_description);
    }

    match |= local_server_description.is_equal(service_requested->get_string());
    return match;
}

bool c_online_lsp_manager::register_best_server(
    e_online_lsp_service_type service_type,
    long * ip_address_out,
    unsigned short * port_out,
    e_service_to_server_query_failure_reason * failure_reason_out)
{
    bool raw_server;
    bool service_available;
    long best_server_index;
    bool is_activated;
    bool was_connected;
    bool result;
    long ip_address;
    unsigned short port;

    result = false;
    best_server_index = NONE;
    was_connected = false;
    is_activated = false;
    service_available = true;
    raw_server = false;
    ip_address = 0;
    port = 0;

    assert_tag_debug_untracked_jul_11_2011(998, ip_address_out);
    assert_tag_debug_untracked_jul_11_2011(999, port_out);
    assert_tag_debug_untracked_jul_11_2011(1000, m_crash_mode || !any_client_connecting_to_service(service_type));

    if (g_disabled_service_mask.test(service_type))
    {
        service_available = false;
        *failure_reason_out = _service_to_server_query_failure_service_disabled;
    }

    if (!service_available)
    {
        generate_event(_event_warning, "networking:online:lsp: service %s is disabled", k_service_type_descriptions[service_type]);
    }
    else
    {
        if (any_client_connected_to_service(service_type))
        {
            assert_tag_debug_untracked_jul_11_2011(1020, m_service_to_activated_server_map[service_type].currently_activated_server_index != NONE);
            best_server_index = m_service_to_activated_server_map[service_type].currently_activated_server_index;
            ip_address = m_service_to_activated_server_map[service_type].currently_activated_server_ip;
            port = static_cast<unsigned short>(get_lsp_port());
            was_connected = true;
            result = true;
        }
        else
        {
            best_server_index = get_best_server_index(service_type, failure_reason_out);
            if (best_server_index != NONE)
            {
                if (best_server_index == m_service_to_activated_server_map[service_type].currently_activated_server_index)
                {
                    ip_address = m_service_to_activated_server_map[service_type].currently_activated_server_ip;
                    port = static_cast<unsigned short>(get_lsp_port());
                    is_activated = true;
                    result = true;
                }
                else if (best_server_index < m_lsp_server_count)
                {
                    if (online_lsp_activate_and_retrieve_server(best_server_index, &ip_address))
                    {
                        port = static_cast<unsigned short>(get_lsp_port());
                        result = true;
                    }
                    else
                    {
                        generate_event(_event_message, "networking:online:lsp: register_best_server failing because online_lsp_activate_and_retrieve_server failed.");
                        *failure_reason_out = _service_to_server_query_failure_activation_failed;
                    }
                }
                else
                {
                    ip_address = static_cast<long>(inet_addr(k_additional_raw_upload_address_list[best_server_index - m_lsp_server_count].ip.get_string()));
                    port = k_additional_raw_upload_address_list[best_server_index - m_lsp_server_count].port;
                    raw_server = true;
                    result = true;
                }
            }
            else
            {
                generate_event(_event_message, "networking:online:lsp: register_best_server() failed in get_best_server_index() (result %d)", *failure_reason_out);
            }

            if (result)
            {
                m_service_to_activated_server_map[service_type].currently_activated_server_index = best_server_index;
                m_service_to_activated_server_map[service_type].currently_activated_server_ip = ip_address;
            }
        }
    }

    if (result)
    {
        assert_tag_debug_untracked_jul_11_2011(1087, best_server_index != NONE);
        assert_tag_debug_untracked_jul_11_2011(1088, port != 0);
        assert_tag_debug_untracked_jul_11_2011(1089, ip_address != 0);
        assert_tag_debug_untracked_jul_11_2011(1090, VALID_INDEX(best_server_index, m_total_server_count));

        *ip_address_out = ip_address;
        *port_out = port;
        *failure_reason_out = _service_to_server_query_failure_none;
        m_servers[best_server_index].service_usage[service_type].last_use_time = system_milliseconds();

        c_static_string<16> ip_string;
        c_http_client::get_ip_address_string(*ip_address_out, &ip_string);
        generate_event(
            _event_message,
            "networking:online:lsp: connecting to %s server %d ip %s port %d [already connected - %s][already activated - %s]",
            raw_server ? "RAW" : "LSP",
            best_server_index,
            ip_string.get_string(),
            *port_out,
            was_connected ? "YES" : "NO",
            is_activated ? "YES" : "NO");
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(1112, *failure_reason_out != _service_to_server_query_failure_none);
    }

    return result;
}

void c_online_lsp_manager::go_into_crash_mode(void)
{
    c_critical_section_scope scope(g_omaha_critical_sections[_critical_section_lsp_manager]);
    generate_event(_event_message, "networking:online:lsp: entering crash mode");
    reset();
    m_crash_mode = true;
}

void c_online_lsp_manager::display_services_and_servers(void) const
{
    if (!online_lsp_service_available())
    {
        generate_event(_event_warning, "networking:online:lsp: lsp unavailable");
    }
    else
    {
        e_online_lsp_state state = online_lsp_get_state();
        if (state != _online_lsp_state_search_succeeded)
        {
            generate_event(_event_warning, "networking:online:lsp: don't have valid search results");
        }
        else
        {
            for (long server_index = 0; server_index < m_lsp_server_count; server_index++)
            {
                c_static_string<200> server_description;
                if (!online_lsp_get_server_description(server_index, &server_description))
                {
                    generate_event(_event_warning, "networking:online:lsp: failed to get server description for server %d", server_index);
                }
                else
                {
                    c_flags<e_online_lsp_service_type, unsigned char, k_online_lsp_service_type_count> supported_services = m_servers[server_index].supported_services;
                    generate_event(_event_critical, "networking:online:lsp: server %d '%s'", server_index, server_description.get_string());
                    for (long service_index = 0; service_index < k_online_lsp_service_type_count; service_index++)
                    {
                        if (supported_services.test(static_cast<e_online_lsp_service_type>(service_index)))
                        {
                            generate_event(_event_critical, "networking:online:lsp: service %d '%s'", service_index, k_service_type_descriptions[service_index]);
                        }
                    }
                }
            }
        }
    }
}

void c_online_lsp_manager::force_server_by_service(char const * service_name, long server_index, bool enable)
{
    if (!online_lsp_service_available())
    {
        generate_event(_event_warning, "networking:online:lsp: lsp unavailable");
    }
    else
    {
        e_online_lsp_state state = online_lsp_get_state();
        if (state != _online_lsp_state_search_succeeded)
        {
            generate_event(_event_warning, "networking:online:lsp: don't have valid search results");
        }
        else if (server_index < 0 || server_index >= m_lsp_server_count)
        {
            generate_event(_event_warning, "networking:online:lsp: server index %d is not valid [%d]", server_index, m_lsp_server_count);
        }
        else
        {
            long server_ip = NONE;
            if (!online_lsp_get_server_ip(server_index, &server_ip))
            {
                generate_event(_event_warning, "networking:online:lsp: failed to get ip for server %d", server_index);
            }
            else
            {
                c_static_string<256> requested_service(service_name);
                long service_index = NONE;
                for (unsigned long index = 0; index < NUMBEROF(k_service_type_descriptions); index++)
                {
                    c_static_string<256> service_description(k_service_type_descriptions[index]);
                    if (requested_service.is_equal(service_description.get_string()))
                    {
                        service_index = index;
                        break;
                    }
                }
                if (service_index == NONE)
                {
                    generate_event(_event_warning, "networking:online:lsp: failed to find service %s", service_name);
                }
                else if (!m_servers[server_index].supported_services.test(static_cast<e_online_lsp_service_type>(service_index)))
                {
                    generate_event(_event_warning, "networking:online:lsp: service %s doesn't exist on server %d", service_name, server_index);
                }
                else if (enable)
                {
                    generate_event(_event_critical, "networking:online:lsp: forcing service %s to use server %d [ip %d]", service_name, server_index, server_ip);
                    g_service_overrides_server_ip_table[service_index] = server_ip;
                }
                else
                {
                    generate_event(_event_critical, "networking:online:lsp: allowing service %s to use default server", service_name);
                    g_service_overrides_server_ip_table[service_index] = NONE;
                }
            }
        }
    }
}

void c_online_lsp_manager::disable_server(long server_index, bool disable)
{
    if (!online_lsp_service_available())
    {
        generate_event(_event_warning, "networking:online:lsp: lsp unavailable");
    }
    else
    {
        e_online_lsp_state state = online_lsp_get_state();
        if (state != _online_lsp_state_search_succeeded)
        {
            generate_event(_event_warning, "networking:online:lsp: don't have valid search results");
        }
        else if (server_index < 0 || server_index >= m_lsp_server_count)
        {
            generate_event(_event_warning, "networking:online:lsp: server index %d is not valid [%d]", server_index, m_lsp_server_count);
        }
        else
        {
            long server_ip = NONE;
            if (!online_lsp_get_server_ip(server_index, &server_ip))
            {
                generate_event(_event_warning, "networking:online:lsp: failed to get ip for server %d", server_index);
            }
            else
            {
                long disabled_index = online_lsp_get_disabled_server_index_by_ip(server_ip);
                if (disabled_index == NONE)
                {
                    if (disable)
                    {
                        long free_index = online_lsp_get_free_disabled_server_index();
                        if (free_index == NONE)
                        {
                            generate_event(_event_warning, "networking:online:lsp: failed to add server %d to disabled list", server_index);
                        }
                        else
                        {
                            generate_event(_event_critical, "networking:online:lsp: disabled server %d [ip %d]", server_index, server_ip);
                            g_disabled_server_list[free_index] = server_ip;
                        }
                    }
                    else
                    {
                        generate_event(_event_warning, "networking:online:lsp: server %d already enabled", server_index);
                    }
                }
                else if (disable)
                {
                    generate_event(_event_warning, "networking:online:lsp: server %d already disabled", server_index);
                }
                else
                {
                    generate_event(_event_critical, "networking:online:lsp: enabled server %d [ip %d]", server_index, server_ip);
                    g_disabled_server_list[disabled_index] = NONE;
                }
            }
        }
    }
}

long online_lsp_get_free_disabled_server_index(void)
{
    long result = NONE;
    for (unsigned long index = 0; index < NUMBEROF(g_disabled_server_list); index++)
    {
        if (g_disabled_server_list[index] == NONE)
        {
            result = index;
            break;
        }
    }
    return result;
}

void c_online_lsp_manager::disable_service(char const * service_name, bool disable)
{
    if (!online_lsp_service_available())
    {
        generate_event(_event_warning, "networking:online:lsp: lsp unavailable");
    }
    else
    {
        e_online_lsp_state state = online_lsp_get_state();
        if (state != _online_lsp_state_search_succeeded)
        {
            generate_event(_event_warning, "networking:online:lsp: don't have valid search results");
        }
        else
        {
            c_static_string<256> requested_service(service_name);
            long service_index = NONE;
            for (unsigned long index = 0; index < NUMBEROF(k_service_type_descriptions); index++)
            {
                c_static_string<256> service_description(k_service_type_descriptions[index]);
                if (requested_service.is_equal(service_description.get_string()))
                {
                    service_index = index;
                    break;
                }
            }
            if (service_index == NONE)
            {
                generate_event(_event_warning, "networking:online:lsp: failed to find service %s", service_name);
            }
            else
            {
                generate_event(_event_critical, "networking:online:lsp: %s service %s", disable ? "DISABLING" : "ENABLING", service_name);
                g_disabled_service_mask.set(static_cast<e_online_lsp_service_type>(service_index), disable);
            }
        }
    }
}

long c_online_lsp_manager::get_recommended_retry_count(void)
{
    long retry_count = 0;
    c_critical_section_scope scope(g_omaha_critical_sections[_critical_section_lsp_manager]);
    if (g_lsp_allow_lsp_connections)
    {
        retry_count += 2;
    }
    if (g_lsp_allow_raw_connections)
    {
        retry_count += 5;
    }
    return retry_count;
}

long c_online_lsp_manager::get_lsp_port(void)
{
    long start = get_network_configuration().sub_1888.m_u32_1888;
    long end = get_network_configuration().sub_1888.m_u32_1888 + get_network_configuration().sub_1888.m_u32_188C;
    long port = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1434, static_cast<short>(start), static_cast<short>(end));
    if (g_lsp_override_server_service_id != NONE)
    {
        port = g_lsp_override_server_service_id;
    }
    return static_cast<unsigned short>(port);
}

void c_online_lsp_manager::fixup_network_configuration_if_nescessary(void)
{
    s_network_configuration_sub_1888 zero_config;
    memset(&zero_config, 0, sizeof(zero_config));
    if (memcmp(&get_network_configuration().sub_1888, &zero_config, sizeof(zero_config)) == 0)
    {
        network_configuration_initialize(false);
    }
}

/* ---------- private code */

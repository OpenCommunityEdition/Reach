#ifndef __ONLINE_LSP_H__
#define __ONLINE_LSP_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_configuration.h"

/* ---------- constants */

enum e_online_lsp_server_acquire_result
{
    _online_lsp_server_acquire_result_pending = 0,
    _online_lsp_server_acquire_result_success = 1,
    _online_lsp_server_acquire_result_failure = 2
};

/* ---------- definitions */

struct s_server_connect_info
{
    c_static_string<16> ip;
    unsigned short port;
    c_static_string<200> services_supported;
};

typedef c_static_string<4> t_lsp_service_description;
typedef c_static_string<200> t_services_supported_string;

class c_online_lsp_manager
{
public:
    enum
    {
        k_lsp_maximum_server_count = 17,
        k_raw_maximum_server_count = 5,
        k_total_maximum_server_count = 22,
        k_maximum_simultaneous_clients = 16,
        k_client_description_length = 48
    };

    enum e_client_state
    {
        _client_state_none = 0,
        _client_state_connecting = 1,
        _client_state_connected = 2
    };

    enum e_connection_result
    {
        _connection_result_success = 0,
        _connection_result_failure_client = 1,
        _connection_result_failure_server = 2,
        _connection_result_failure_network = 3,
        k_connection_result_count
    };

    enum e_service_to_server_query_failure_reason
    {
        _service_to_server_query_failure_none = 0,
        _service_to_server_query_failure_no_servers = 1,
        _service_to_server_query_failure_activation_failed = 2,
        _service_to_server_query_failure_service_disabled = 3,
        k_service_to_server_query_failure_reason_count
    };

    struct s_service_to_activated_server_data
    {
        void initialize(void);

        long currently_activated_server_index;
        long currently_activated_server_ip;
    };

    struct s_server_data
    {
        struct s_service_usage_data
        {
            long failure_count_client;
            long failure_count_server;
            unsigned long last_use_time;
        };

        s_server_data(void);
        void initialize(void);

        long failure_count_network;
        long failure_count_other;
        c_flags<e_online_lsp_service_type, unsigned char, k_online_lsp_service_type_count> supported_services;
        s_static_array<s_service_usage_data, k_online_lsp_service_type_count> service_usage;
    };

    struct s_client_data
    {
        s_client_data(void);
        void initialize(void);

        e_client_state client_state;
        e_online_lsp_service_type service_type;
        long connection_token;
        c_static_string<k_client_description_length> client_description;
    };

    c_online_lsp_manager(void);
    static c_online_lsp_manager * get(void);

    void update(void);
    e_online_lsp_server_acquire_result acquire_server(
        e_online_lsp_service_type service_type,
        long * out_connection_token,
        long * ip_address_out,
        unsigned short * port_out,
        char const * client_description);
    void server_connected(long connection_token);
    void disconnect_from_server(long connection_token, e_connection_result result);
    void go_into_crash_mode(void);
    void display_services_and_servers(void) const;
    void force_server_by_service(char const * service_name, long server_index, bool enable);
    void disable_server(long server_index, bool disable);
    void disable_service(char const * service_name, bool disable);
    static long get_recommended_retry_count(void);

private:
    void update_online_status(void);
    void update_server_deactivation(void);
    void initialize_clients(void);
    void initialize_service_to_activated_server_map(void);
    void initialize_servers(void);
    void initialize_server_services(void);
    bool any_client_connecting_to_service(e_online_lsp_service_type service_type) const;
    bool any_client_connected_to_service(e_online_lsp_service_type service_type) const;
    bool any_client_connected_or_connecting(void);
    long find_empty_slot_index(void) const;
    long find_client_index_from_token(long connection_token) const;
    void initialize_clients_and_service_map(void);
    void clients_and_services_handle_server_deactivation(long server_index);
    void reset(void);
    bool lsp_server_has_had_recent_activity(long server_index);
    bool search_results_still_fresh(void);
    long get_best_server_index(e_online_lsp_service_type service_type, e_service_to_server_query_failure_reason * failure_reason_out);
    static bool service_type_in_list(c_static_string<4> const * service_requested, c_static_string<200> const * server_description);
    bool register_best_server(
        e_online_lsp_service_type service_type,
        long * ip_address_out,
        unsigned short * port_out,
        e_service_to_server_query_failure_reason * failure_reason_out);
    static long get_lsp_port(void);
    static void fixup_network_configuration_if_nescessary(void);

    s_static_array<s_service_to_activated_server_data, k_online_lsp_service_type_count> m_service_to_activated_server_map;
    s_static_array<s_server_data, k_total_maximum_server_count> m_servers;
    long m_lsp_server_count;
    long m_raw_server_count;
    long m_total_server_count;
    s_static_array<s_client_data, k_maximum_simultaneous_clients> m_clients;
    long m_next_client_token;
    unsigned long m_last_search_start_time;
    bool m_last_online_state;
    bool m_crash_mode;
};

class c_online_lsp_connection_handle
{
public:
    c_online_lsp_connection_handle(void);
    ~c_online_lsp_connection_handle(void);
    bool is_valid(void) const;
    operator long c_online_lsp_connection_handle::*(void) const;
    e_online_lsp_server_acquire_result acquire(e_online_lsp_service_type type, long * address, unsigned short * port, char const * description);
    void connected(void);
    void disconnect(bool success);

private:
    long m_token;
};

/* ---------- prototypes */

void online_lsp_display_services_and_servers(void);
void online_lsp_force_server(char const * service_name, long server_index, bool enable);
void online_lsp_disable_server(long server_index, bool disable);
void online_lsp_disable_service(char const * service_name, bool disable);
long online_lsp_get_disabled_server_index_by_ip(long ip_address);
long online_lsp_get_free_disabled_server_index(void);

/* ---------- globals */

extern c_online_lsp_manager g_online_lsp_manager;
extern bool g_lsp_allow_lsp_connections;
extern bool g_lsp_allow_raw_connections;
extern long g_lsp_override_server_service_id;
extern c_flags<e_online_lsp_service_type, unsigned char, k_online_lsp_service_type_count> g_disabled_service_mask;
extern long g_service_overrides_server_ip_table[k_online_lsp_service_type_count];
extern long g_disabled_server_list[c_online_lsp_manager::k_total_maximum_server_count];
extern char const * k_service_type_descriptions[k_online_lsp_service_type_count];
extern char const * k_server_connection_result_descriptions[c_online_lsp_manager::k_connection_result_count];

/* ---------- public code */

#endif // __ONLINE_LSP_H__

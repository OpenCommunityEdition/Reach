#ifndef __ONLINE_LSP_H__
#define __ONLINE_LSP_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_online_lsp_service_type;

enum e_online_lsp_server_acquire_result
{
    _online_lsp_server_acquire_result_pending = 0,
    _online_lsp_server_acquire_result_success,
    _online_lsp_server_acquire_result_failed
};

/* ---------- definitions */

class c_online_lsp_manager
{
public:
    enum e_connection_result
    {
        _connection_result_succeeded = 0,
        _connection_result_client_error,
        _connection_result_server_error,
        _connection_result_network_error,
        k_connection_result_count
    };

    static c_online_lsp_manager * get(void);
    static long get_recommended_retry_count(void);

    void update(void);
    e_online_lsp_server_acquire_result acquire_server(e_online_lsp_service_type service_type, long * out_connection_token, long * out_server_ip, unsigned short * out_server_port, char const * description);
    void server_connected(long connection_token);
    void disconnect_from_server(long connection_token, e_connection_result connection_result);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_LSP_H__


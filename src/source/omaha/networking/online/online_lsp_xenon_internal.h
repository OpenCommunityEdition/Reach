#pragma once
#ifndef __ONLINE_LSP_XENON_INTERNAL_H__
#define __ONLINE_LSP_XENON_INTERNAL_H__

/* ---------- headers */

#include <xtl.h>

#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\networking\online\online_lsp_xenon.h"

/* ---------- constants */

enum
{
    k_maximum_lsp_servers = 16,
};

/* ---------- definitions */

class c_lsp_search_task : public c_overlapped_task
{
public:
    c_lsp_search_task(char const * file, long line);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);
    virtual bool is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    virtual void success(unsigned long return_result);
    virtual void complete(void);
    virtual void reset(void);

    long get_found_server_count(void) const;
    XTITLE_SERVER_INFO const * get_found_server(long server_index);

private:
    HANDLE m_enumeration_handle;
    XTITLE_SERVER_INFO m_server_address[k_maximum_lsp_servers];
    XTITLE_SERVER_INFO * m_overlapped_results_buffer;
    unsigned long m_server_address_count;
};

struct s_lsp_server_entry
{
    bool active;
    IN_ADDR ip_address;
};

struct s_online_lsp_globals
{
    c_lsp_search_task * search_task;
    e_online_lsp_state current_state;
    e_online_lsp_state desired_state;
    s_lsp_server_entry servers[k_maximum_lsp_servers];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_LSP_XENON_INTERNAL_H__

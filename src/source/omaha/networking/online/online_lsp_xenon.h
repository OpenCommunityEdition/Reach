#pragma once
#ifndef __ONLINE_LSP_XENON_H__
#define __ONLINE_LSP_XENON_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

enum e_online_lsp_state
{
    _online_lsp_state_none = 0,
    _online_lsp_state_searching = 1,
    _online_lsp_state_search_succeeded = 2,
    _online_lsp_state_search_failed = 3,
    k_online_lsp_state_count
};

/* ---------- definitions */

/* ---------- prototypes */

extern void online_lsp_initialize(void);
extern void online_lsp_dispose(void);
extern void online_lsp_update(void);
extern bool online_lsp_service_available(void);
extern e_online_lsp_state online_lsp_get_state(void);
extern bool online_lsp_begin_search(void);
extern void online_lsp_reset(void);
extern void online_lsp_deactivate_server(long server_index);
extern unsigned long online_lsp_get_server_count(void);
extern bool online_lsp_get_server_description(long server_index, c_static_string<200> * description);
extern bool online_lsp_activate_and_retrieve_server(int server_index, long * ip_address);
extern bool online_lsp_get_server_ip(long server_index, long * ip_address);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_LSP_XENON_H__


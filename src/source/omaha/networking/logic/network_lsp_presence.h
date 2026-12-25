#pragma once
#ifndef __NETWORK_LSP_PRESENCE_H__
#define __NETWORK_LSP_PRESENCE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool network_lsp_presence_initialize(void);
extern void network_lsp_presence_dispose(void);
extern void network_lsp_presence_update(void);

extern bool network_lsp_presence_last_hearteat_failed(void);
extern bool network_lsp_presence_hearteat_in_progress(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_LSP_PRESENCE_H__


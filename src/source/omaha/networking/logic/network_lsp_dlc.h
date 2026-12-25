#pragma once
#ifndef __NETWORK_LSP_DLC_H__
#define __NETWORK_LSP_DLC_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\session\network_session_membership.h"

/* ---------- constants */

enum e_map_id;

/* ---------- definitions */

/* ---------- prototypes */

extern bool network_lsp_dlc_initialize(void);
extern void network_lsp_dlc_dispose(void);
extern void network_lsp_dlc_update(void);
extern bool network_lsp_dlc_map_manifest_ready(void);
extern bool network_lsp_dlc_map_is_dlc(e_map_id map_id);
extern c_flags_no_init<e_dlc_map_pack, unsigned char, k_dlc_map_pack_count> network_lsp_dlc_get_available_map_pack_mask(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_LSP_DLC_H__

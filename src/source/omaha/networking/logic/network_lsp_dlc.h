#pragma once
#ifndef __NETWORK_LSP_DLC_H__
#define __NETWORK_LSP_DLC_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\session\network_session_membership.h"
#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

enum e_map_id;

/* ---------- definitions */

struct s_network_lsp_dlc_map_pack
{
    unsigned char m_reserved_00[8];
    long map_count;
    s_static_array<e_map_id, 16> map_ids;
};

struct s_network_lsp_dlc_map
{
    s_network_lsp_dlc_map(void);

    union { long map_type; unsigned char m_reserved_000[8]; };
    wchar_t names[12][32];
    wchar_t descriptions[12][128];
    c_static_string<32> m_string_f08;
    c_static_string<32> m_string_f28;
    unsigned char m_reserved_f48[8];
};

/* ---------- prototypes */

extern bool network_lsp_dlc_initialize(void);
extern void network_lsp_dlc_dispose(void);
extern void network_lsp_dlc_update(void);
extern bool network_lsp_dlc_notify_changed(void);
extern bool network_lsp_dlc_map_manifest_ready(void);
extern long network_lsp_dlc_get_manifest_map_pack_count(void);
extern bool network_lsp_dlc_get_manifest_map_pack_data(long map_pack_index, s_network_lsp_dlc_map_pack * out_map_pack);
extern bool network_lsp_dlc_get_map_data(e_map_id map_id, s_network_lsp_dlc_map * out_map_data);
extern bool network_lsp_dlc_map_is_dlc(e_map_id map_id);
extern c_flags_no_init<e_dlc_map_pack, unsigned char, k_dlc_map_pack_count> network_lsp_dlc_get_available_map_pack_mask(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_LSP_DLC_H__

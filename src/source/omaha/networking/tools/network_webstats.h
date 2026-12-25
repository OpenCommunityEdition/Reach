#pragma once
#ifndef __NETWORK_WEBSTATS_H__
#define __NETWORK_WEBSTATS_H__

/* ---------- headers */

/* ---------- constants */

enum e_online_lsp_service_type;

/* ---------- definitions */

/* ---------- prototypes */

extern void network_webstats_force_reset(void);
extern void network_webstats_update(void);
extern bool network_webstats_submit_buffer(
    e_online_lsp_service_type service_type,
    void const * buffer,
    long buffer_length,
    char const * content_type,
    long priority,
    void (*callback)(bool));

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_WEBSTATS_H__


#pragma once
#ifndef __NETWORK_ACTIVE_ROSTER_H__
#define __NETWORK_ACTIVE_ROSTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool network_active_roster_initialize(void);
extern void network_active_roster_dispose(void);
extern void network_active_roster_update(void);

extern long network_active_roster_live_qos_active_count(void);
extern long network_active_roster_live_session_query_count(void);
extern long network_active_roster_lsp_presence_query_count(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_ACTIVE_ROSTER_H__


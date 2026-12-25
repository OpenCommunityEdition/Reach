#pragma once
#ifndef __XBOX_CONNECTION_MANAGER_H__
#define __XBOX_CONNECTION_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void xbox_connection_initialize(void);
extern void xbox_connection_dispose(void);
extern void xbox_connection_reset(void);
extern void xbox_connection_update(void);
extern void xbox_connection_set_xbox_name(char const * name);

/* ---------- globals */

extern char const * k_startup_notification_string;
extern bool g_sent_notification_once;

/* ---------- public code */

#endif // __XBOX_CONNECTION_MANAGER_H__


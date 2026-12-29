#pragma once
#ifndef __NETWORK_DEBUG_DUMP_H__
#define __NETWORK_DEBUG_DUMP_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern char const * netdebug_get_sessionid(void);
extern bool netdebug_initialize(char const * title, char const * build_identifier, char const * variant, char const * configuration, char const * system_identifier, void (*system_id_callback)(char *, long));
extern void netdebug_dispose(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_DEBUG_DUMP_H__


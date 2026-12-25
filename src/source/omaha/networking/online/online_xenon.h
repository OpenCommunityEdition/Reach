#pragma once
#ifndef __ONLINE_XENON_H__
#define __ONLINE_XENON_H__

/* ---------- headers */

#include "omaha\networking\transport\transport.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void online_initialize(void);
extern void online_dispose(void);
extern void online_update(void);
extern bool online_is_connected_to_live_immediate(void);
extern bool online_is_connected_to_live_internal(bool is_link_active, bool is_signed_in_to_live);
extern void online_notify_connected_to_live(void);
extern bool online_is_connected_to_live(void);
extern void online_set_is_connected_to_live(bool is_connected);
extern bool online_should_use_prerelease_settings(void);
extern void online_get_title_name_string(unsigned long title_id, wchar_t * string, long size);
extern e_online_nat_type online_get_nat_type(void);
extern e_online_nat_type online_get_maximum_compatible_nat_type(e_online_nat_type nat_type);
extern void online_dump_machine_info(unsigned __int64 game_instance);
extern unsigned long __stdcall online_process_debug_notify(unsigned long notification, unsigned long parameter);
extern void online_process_debug_output_queue(void);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_XENON_H__


#pragma once
#ifndef __MAIN_SECURITY_FUNCTIONS_H__
#define __MAIN_SECURITY_FUNCTIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_network_http_request_hash;

/* ---------- prototypes */

extern bool security_calculate_hash_and_pump_main_loop_pregame(void const * buffer, unsigned long buffer_size, bool use_secret_hash_salt, s_network_http_request_hash * hash);

/* ---------- globals */

/* ---------- public code */

#endif // __MAIN_SECURITY_FUNCTIONS_H__


#pragma once
#ifndef __NETWORK_JOIN_H__
#define __NETWORK_JOIN_H__

/* ---------- headers */

#include "omaha\main\main_game.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern e_network_join_queue_mode network_join_get_join_queue_mode(void);
extern bool network_join_is_join_to_squad_in_progress(void);
extern bool network_join_is_leaving_or_will_leave_group(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_JOIN_H__


#pragma once
#ifndef __NETWORK_JOIN_H__
#define __NETWORK_JOIN_H__

/* ---------- headers */

#include "omaha\main\main_game.h"

/* ---------- constants */

enum e_networking_join_destination_squad
{
    _join_destination_target = 0,
    _join_destination_group = 2,
    k_join_destination_count
};

/* ---------- definitions */

/* ---------- prototypes */

extern e_network_join_queue_mode network_join_get_join_queue_mode(void);
extern bool network_join_is_join_to_squad_in_progress(void);
extern bool network_join_is_any_join_in_progress_or_join_queue_active(void);
extern bool network_join_is_leaving_or_will_leave_group(void);
extern void network_join_leave_group_session_and_swap_if_necessary(e_networking_join_destination_squad group_to_leave);
extern long network_join_number_of_joins_in_queue(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_JOIN_H__


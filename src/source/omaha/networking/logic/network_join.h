#pragma once
#ifndef __NETWORK_JOIN_H__
#define __NETWORK_JOIN_H__

/* ---------- headers */

/* ---------- constants */

enum e_networking_join_destination_squad
{
    _networking_join_destination_squad_target = 0,
    k_networking_join_destination_squad_count
};

/* ---------- definitions */

/* ---------- prototypes */

extern void network_join_leave_group_session_and_swap_if_necessary(e_networking_join_destination_squad destination);
extern bool network_join_is_leaving_or_will_leave_group(void);
extern long network_join_number_of_joins_in_queue(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_JOIN_H__

#pragma once
#ifndef __DETERMINISM_DEBUG_MANAGER_H__
#define __DETERMINISM_DEBUG_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_game_state_consumer_interface;

struct s_determinism_debug_manager
{
    unsigned char pad0[0x22DE20];
    long mismatched_item_index;
    long mismatched_item_size;
    unsigned char mismatched_item_data[10240];
};

/* ---------- prototypes */

extern s_determinism_debug_manager * get_determinism_debug_manager(void);
extern bool determinism_debug_manager_consumer_index_valid(long consumer_index);
extern char const * determinism_debug_manager_consumer_get_name(long consumer_index);
extern c_game_state_consumer_interface * determinism_debug_manager_get_consumer_interface(long consumer_index);
extern void determinism_debug_manager_notify_client_out_of_sync(long machine_index);
extern void determinism_debug_manager_initialize_for_saved_game(long game_state_proc_flags);

/* ---------- globals */

extern long k_game_state_consumer_registration_list_count;

/* ---------- public code */

#endif // __DETERMINISM_DEBUG_MANAGER_H__

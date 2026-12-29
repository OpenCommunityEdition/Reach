#pragma once
#ifndef __SIMULATION_H__
#define __SIMULATION_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_synchronous_halt_type
{
    _synchronous_halt_type_none = 0,
    _synchronous_halt_type_waiting = 1,
    k_synchronous_halt_type_count = 2
};

/* ---------- definitions */

struct s_simulation_synchronous_halt_screen_status
{
    s_simulation_synchronous_halt_screen_status(void);

    long halt_flags;
    e_synchronous_halt_type halt_type;
    c_flags_no_init<long, unsigned long, 16> halting_machine_flags;
    long seconds_til_give_up;
};

class c_bitstream;
class c_simulation_view;
class c_simulation_world;
class c_simulation_type_collection;
struct s_simulation_player_network_metrics;

class c_simulation_debug_update_client_interface
{
public:
    c_simulation_debug_update_client_interface(void)
    {
    }

    virtual void generate_blob_for_update(unsigned char ** out_blob, long * out_blob_size, bool a3) = 0;
    virtual void process_blob_from_update(unsigned char const * blob, long bytes) = 0;
    virtual void encode_blob_into_bitstream(c_bitstream * bitstream, unsigned char const * blob, long bytes) = 0;
    virtual bool decode_blob_from_bitstream(c_bitstream * bitstream, unsigned char ** out_blob, long * out_blob_size) = 0;
    virtual void free_blob(unsigned char * blob) = 0;
    virtual void handle_time_discontinuity(void) = 0;
    virtual void initialize_for_new_map(void) = 0;
};

/* ---------- prototypes */

enum e_simulation_status;
extern e_simulation_status simulation_get_status(void);
extern c_simulation_world * simulation_get_world(void);
extern c_simulation_type_collection * simulation_get_type_collection(void);
extern bool game_is_distributed(void);
extern bool simulation_reset_in_progress(void);
extern void simulation_notify_going_active(void);
extern void simulation_notify_reset_initiate(void);
extern void simulation_notify_reset_complete(void);
extern bool simulation_performed_main_save_and_exit_campaign_immediately_this_map(void);
extern void simulation_set_performed_main_save_and_exit_campaign_immediately_this_map(bool value);
extern void simulation_action_game_engine_player_update(short player_index, c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_notify_synchronous_actions_message_send_delay(long delay_msec);
extern void simulation_prepare_to_load_saved_game(long game_state_proc_flags);
extern void simulation_initialize_for_saved_game(long game_state_proc_flags);

extern void simulation_prepare_to_send(void);
extern void simulation_notify_channel_closure(void * simulation_context);

extern bool simulation_in_progress(void);
extern bool simulation_is_synchronous(void);
extern void simulation_update_player_network_metrics(long player_index, s_simulation_player_network_metrics * out_network_metrics);
extern c_simulation_view * simulation_get_remote_view_by_machine_index(long machine_index);
extern long simulation_register_debug_update_client(c_simulation_debug_update_client_interface * client, char const * name);
extern bool simulation_debug_update_client_allocate(c_simulation_debug_update_client_interface * client, void ** out_block, long block_size);
extern void simulation_debug_update_client_free(c_simulation_debug_update_client_interface * client, void * block);
extern bool simulation_starting_up(void);
extern void simulation_get_synchronous_halt_screen_status(s_simulation_synchronous_halt_screen_status * out_status);
extern long simulation_time_get_maximum_available(bool * out_match_network_time);
extern bool simulation_wants_all_updates_consumed(void);
extern float simulation_time_get_network_induced_update_rate_variance_ms(void);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_H__

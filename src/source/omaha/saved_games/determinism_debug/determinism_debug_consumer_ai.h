#pragma once
#ifndef __DETERMINISM_DEBUG_CONSUMER_AI_H__
#define __DETERMINISM_DEBUG_CONSUMER_AI_H__

/* ---------- headers */

#include "omaha\ai\actors.h"
#include "omaha\ai\ai_dialogue.h"
#include "omaha\ai\cl_engine.h"
#include "omaha\hs\hs_runtime.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_consumers.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_state_consumer_actors : public c_game_state_consumer_datum_array<actor_datum>
{
public:
    virtual unsigned long get_deterministic_item_checksum(unsigned long crc, long index, void const * game_state_base_address);
    virtual void get_deterministic_item_data(long index, void const * game_state_base_address, void * data_out, long max_size, long * size_out);
};

class c_game_state_consumer_command_scripts : public c_game_state_consumer_datum_array<command_script_datum>
{
public:
    virtual unsigned long get_deterministic_item_checksum(unsigned long crc, long index, void const * game_state_base_address);
    virtual void get_deterministic_item_data(long index, void const * game_state_base_address, void * data_out, long max_size, long * size_out);
};

class c_game_state_consumer_hs_threads : public c_game_state_consumer_datum_array<hs_thread>
{
public:
    virtual unsigned long get_deterministic_item_checksum(unsigned long crc, long index, void const * game_state_base_address);
    virtual void get_deterministic_item_data(long index, void const * game_state_base_address, void * data_out, long max_size, long * size_out);
};

class c_game_state_consumer_vocalization_records : public c_game_state_consumer_datum_array<s_vocalization_record>
{
public:
    virtual unsigned long get_deterministic_item_checksum(unsigned long crc, long index, void const * game_state_base_address);
    virtual void get_deterministic_item_data(long index, void const * game_state_base_address, void * data_out, long max_size, long * size_out);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DETERMINISM_DEBUG_CONSUMER_AI_H__


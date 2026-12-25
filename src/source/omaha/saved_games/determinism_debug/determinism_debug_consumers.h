#ifndef __DETERMINISM_DEBUG_CONSUMERS_H__
#define __DETERMINISM_DEBUG_CONSUMERS_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

/* ---------- definitions */

struct s_game_state_consumer_iterator;

template<typename t_type, int k_count>
class c_game_state_consumer_generic
{
public:
    virtual void iterate_begin(s_game_state_consumer_iterator * iterator, void const * game_state_allocation_base);
    virtual bool iterate_next(s_game_state_consumer_iterator * iterator);
    virtual long get_item_index(s_game_state_consumer_iterator const * iterator);
    virtual long get_item_size(s_game_state_consumer_iterator const * iterator);
    virtual void describe_item(s_game_state_consumer_iterator const * iterator, c_static_string<128> * description_out);
    virtual unsigned long get_deterministic_item_checksum(unsigned long checksum, long item_index, void const * game_state_base_address);
    virtual void get_deterministic_item_data(long item_index, void const * game_state_base_address, void * data_out, long max_size, long * size_out);
    virtual bool compare_deterministic_item_data(long index_1, long size_1, void const * data_1, long index_2, long size_2, void const * data_2);
};

/* ---------- prototypes */

template<typename t_type>
unsigned long fast_checksum(unsigned long initial_checksum, t_type const * data);

/* ---------- globals */

/* ---------- public code */

#endif // __DETERMINISM_DEBUG_CONSUMERS_H__


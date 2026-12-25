#pragma once
#ifndef __DETERMINISM_DEBUG_CONSUMER_OBJECTS_H__
#define __DETERMINISM_DEBUG_CONSUMER_OBJECTS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\crc.h"
#include "omaha\objects\objects.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_consumers.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_state_consumer_objects : public c_game_state_consumer_datum_array<object_header_datum>
{
public:
    virtual long get_item_size(s_game_state_consumer_iterator const * iterator);
    virtual void describe_item(s_game_state_consumer_iterator const * iterator, c_static_string<128> * description_out);
    virtual unsigned long get_deterministic_item_checksum(unsigned long checksum, long item_index, void const * game_state_base_address);
    virtual void get_deterministic_item_data(long item_index, void const * game_state_base_address, void * data_out, long max_size, long * size_out);
    virtual bool compare_deterministic_item_data(long index_1, long size_1, void const * data_1, long index_2, long size_2, void const * data_2);

private:
    unsigned long determinism_debug_consumer_object_get_checksum(unsigned long checksum, long object_index);
    static long determinism_debug_consumer_object_get_data(long object_index, void * data_out, long max_size);
};

/* ---------- prototypes */

extern long determinism_debug_manager_get_scratch_space_size(void);
extern void * determinism_debug_manager_get_scratch_space(void);
extern unsigned long fast_checksum_new(void);
extern unsigned long fast_checksum_buffer(unsigned long checksum, void const * buffer, long size);
extern void * tag_get(unsigned long group_tag, long index);

#endif // __DETERMINISM_DEBUG_CONSUMER_OBJECTS_H__

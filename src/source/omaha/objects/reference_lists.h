#pragma once
#ifndef __REFERENCE_LISTS_H__
#define __REFERENCE_LISTS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_data_array;
class c_allocation_interface;

struct data_reference
{
    short identifier; // 0x0
    unsigned short pad; // 0x2
    long datum_index; // 0x4
    long next_reference_index; // 0x8
};

/* ---------- prototypes */

extern s_data_array * reference_list_new(char const * name, long payload_size, long maximum_count, c_allocation_interface * allocator);
extern long reference_list_get_next_datum_index(s_data_array * array, long * reference_index);
extern long reference_list_get_next_datum_and_payload(s_data_array * array, long * reference_index, long payload_size, void const ** out_payload);
extern void reference_list_add(s_data_array * array, long * first_reference_index, long datum_index, long payload_size, void const * payload);
extern void reference_list_update_payload(s_data_array * array, long const * first_reference_index, long datum_index, long payload_size, void const * payload);
extern void reference_list_remove(s_data_array * array, long * first_reference_index, long datum_index);
extern bool reference_list_contains(s_data_array * array, long const * first_reference_index, long datum_index);
extern void reference_list_delete(s_data_array * array, long first_reference_index);
extern void reference_list_copy(s_data_array * result, s_data_array const * source);

/* ---------- globals */

/* ---------- public code */

#endif // __REFERENCE_LISTS_H__

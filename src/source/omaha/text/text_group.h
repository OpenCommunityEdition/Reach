#pragma once
#ifndef __TEXT_GROUP_H__
#define __TEXT_GROUP_H__

/* ---------- headers */

#include "omaha\cache\security_functions.h"

/* ---------- constants */

/* ---------- definitions */

template<long k_maximum_count>
class c_static_wchar_string;

class c_language_pack
{
public:
    long string_reference_pointer;
    long string_data_pointer;
    long number_of_strings;
    long string_data_size;
    long string_reference_cache_offset;
    long string_data_cache_offset;
    s_network_http_request_hash string_reference_checksum;
    s_network_http_request_hash string_data_checksum;
    long data_loaded;
};

/* ---------- prototypes */

extern bool string_list_get_string(long string_list_index, long string_id, wchar_t * buffer, long buffer_length, bool * out_found);
extern bool string_list_get_normal_string(long string_list_index, long string_id, c_static_wchar_string<256> * buffer, bool * out_found = NULL);
extern bool string_list_get_absolute_normal_string(long string_list_index, long string_index, c_static_wchar_string<256> * buffer);

/* ---------- globals */

/* ---------- public code */

#endif // __TEXT_GROUP_H__


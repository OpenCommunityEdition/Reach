#pragma once
#ifndef __TEXT_GROUP_H__
#define __TEXT_GROUP_H__

/* ---------- headers */

#include "omaha\cache\security_functions.h"

/* ---------- constants */

/* ---------- definitions */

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

/* ---------- globals */

/* ---------- public code */

#endif // __TEXT_GROUP_H__


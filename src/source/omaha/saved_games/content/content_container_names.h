#pragma once
#ifndef __CONTENT_CONTAINER_NAMES_H__
#define __CONTENT_CONTAINER_NAMES_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

enum
{
    k_content_container_name_type_prefix_length_without_null = 1,
    k_content_container_name_encoded_portion_length_with_null = 42,
    k_content_container_raw_name_length = 42,
    k_content_container_name_length_with_null = 43,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void content_build_container_name_from_raw_container_name(c_static_string<k_content_container_name_length_with_null> * out_container_name, char const * const raw_container_name);
extern void content_build_raw_container_name_from_container_name(char * const out_raw_container_name, c_static_string<k_content_container_name_length_with_null> const * container_name);
extern void content_extract_type_prefix_from_container_name(c_static_string<k_content_container_name_length_with_null> * out_type_prefix_string, c_static_string<k_content_container_name_length_with_null> const * container_name);
extern void content_extract_encoded_portion_from_container_name(s_static_string<k_content_container_name_encoded_portion_length_with_null> * out_encoded_portion, c_static_string<k_content_container_name_length_with_null> const * container_name);
extern void content_build_container_name_from_type_prefix_and_encoded_portion(c_static_string<k_content_container_name_length_with_null> * out_container_name, c_static_string<k_content_container_name_length_with_null> const * type_prefix_string, s_static_string<k_content_container_name_encoded_portion_length_with_null> const * encoded_portion);

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_CONTAINER_NAMES_H__


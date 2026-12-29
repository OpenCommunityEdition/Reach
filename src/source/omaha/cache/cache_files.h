#pragma once
#ifndef __CACHE_FILES_H__
#define __CACHE_FILES_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

enum e_cache_file_shared_file_type
{
    _shared_file_main_menu = 0,
    _shared_file_multiplayer,
    _shared_file_single_player,
    k_number_of_shared_file_types
};

/* ---------- definitions */

struct s_cache_file_loaded_tags_header;

struct s_cache_file_tag_instance_bounds
{
	long first_tag_instance_index;
	long tag_instance_count;
};

#ifdef __WRAPPED_ARRAYS_H__
struct s_cache_file_header
{
    unsigned char m_data_000[0x1C];
    c_static_string<256> source_file; // 0x01C
    c_static_string<32> build_string; // 0x11C
    unsigned char m_data_13C[0x18C - 0x13C];
    c_static_string<32> scenario_name; // 0x18C
    long disk_language; // 0x1AC
    c_static_string<256> scenario_path; // 0x1B0
    unsigned char m_data_2B0[0x2C8 - 0x2B0];
    c_static_string<32> minor_version; // 0x2C8
    unsigned char m_data_2E8[0x2F0 - 0x2E8];
    c_basic_buffer<void> buffer_0; // 0x2F0
    c_basic_buffer<void> buffer_1; // 0x2F8
    c_basic_buffer<void> buffer_2; // 0x300
    c_basic_buffer<void> buffer_3; // 0x308
    c_basic_buffer<void> buffer_4; // 0x310
    c_basic_buffer<void> buffer_5; // 0x318
    unsigned char m_data_320[0xA000 - 0x320];
};
#endif

/* ---------- prototypes */

extern c_static_string<256> cache_file_get_path(char const * map_name);

extern void cache_file_get_instance_bounds_from_header(
	s_cache_file_loaded_tags_header const * header,
	s_cache_file_tag_instance_bounds * bounds);
extern long cache_file_get_global_tag_index_from_header(s_cache_file_loaded_tags_header const * header, unsigned long group_tag);
extern void * cache_file_get_tag_from_header(s_cache_file_loaded_tags_header const * header, unsigned long group_tag, long tag_index);

extern char const * cache_files_map_directory(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILES_H__

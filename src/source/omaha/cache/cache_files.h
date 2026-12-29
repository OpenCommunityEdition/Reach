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

/* ---------- prototypes */

extern c_static_string<256> cache_file_get_path(char const * map_name);

extern void cache_file_get_instance_bounds_from_header(
	s_cache_file_loaded_tags_header const * header,
	s_cache_file_tag_instance_bounds * bounds);
extern long cache_file_get_global_tag_index_from_header(s_cache_file_loaded_tags_header const * header, unsigned long group_tag);
extern void * cache_file_get_tag_from_header(s_cache_file_loaded_tags_header const * header, unsigned long group_tag, long tag_index);

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILES_H__

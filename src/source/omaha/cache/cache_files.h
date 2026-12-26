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

/* ---------- prototypes */

extern c_static_string<256> cache_file_get_path(char const * map_name);

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILES_H__

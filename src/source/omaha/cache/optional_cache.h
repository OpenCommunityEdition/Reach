#pragma once
#ifndef __OPTIONAL_CACHE_H__
#define __OPTIONAL_CACHE_H__

/* ---------- headers */

#include "omaha\cache\optional_cache_constants.h"

/* ---------- constants */

enum e_optional_cache_user
{
    k_optional_cache_user_count = 6,
};

/* ---------- definitions */

class c_optional_cache_user_callback
{
public:
    virtual char const * get_name(void) = 0;
    virtual void get_memory_configuration(e_map_memory_configuration memory_configuration, s_optional_cache_user_memory_configuration * out_configuration) = 0;
    virtual void idle(void const *) {}
    virtual void terminate(void const *) = 0;
};

/* ---------- prototypes */

char const * optional_cache_user_get_name(enum e_optional_cache_user user);

/* ---------- globals */

/* ---------- public code */

#endif // __OPTIONAL_CACHE_H__


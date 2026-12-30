#pragma once
#ifndef __OPTIONAL_CACHE_H__
#define __OPTIONAL_CACHE_H__

/* ---------- headers */

#include "omaha\cache\optional_cache_constants.h"

/* ---------- constants */

enum e_optional_cache_user
{
    _optional_cache_user_game_state_saving = 3,
    _optional_cache_user_game_state_loading = 4,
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

class c_optional_cache_backend
{
public:
    c_optional_cache_backend(void);

    virtual void initialize(e_map_memory_configuration memory_configuration, s_static_array<s_optional_cache_user_memory_configuration, k_optional_cache_user_count> const * configurations) = 0;
    virtual void dispose(void) = 0;
    virtual void * try_to_allocate(e_optional_cache_user user, e_optional_cache_user_priority priority, char const * file, long line, long size, c_optional_cache_user_callback * callback) = 0;
    virtual void deallocate(e_optional_cache_user user, char const * file, long line, void * memory) = 0;
};

/* ---------- prototypes */

char const * optional_cache_user_get_name(enum e_optional_cache_user user);
extern void optional_cache_register_user(e_optional_cache_user user, c_optional_cache_user_callback * callback);
extern void optional_cache_unregister_user(e_optional_cache_user user, c_optional_cache_user_callback * callback);
extern void * _optional_cache_try_to_allocate(e_optional_cache_user user, e_optional_cache_user_priority priority, char const * file, long line, long size, c_optional_cache_user_callback * callback);
extern void _optional_cache_free(e_optional_cache_user user, char const * file, long line, void * memory);

/* ---------- globals */

/* ---------- public code */

#endif // __OPTIONAL_CACHE_H__


#pragma once
#ifndef __FALLBACK_OPTIONAL_CACHE_BACKEND_H__
#define __FALLBACK_OPTIONAL_CACHE_BACKEND_H__

/* ---------- headers */

#include "omaha\cache\optional_cache.h"
#include "omaha\cache\physical_memory_map.h"

/* ---------- constants */

/* ---------- definitions */

struct s_memory_pool;

class c_fallback_optional_cache_backend :
    public c_optional_cache_backend
{
public:
    c_fallback_optional_cache_backend(void);

    virtual void initialize(e_map_memory_configuration memory_configuration, s_static_array<s_optional_cache_user_memory_configuration, k_optional_cache_user_count> const * configurations);
    virtual void dispose(void);
    virtual void * try_to_allocate(e_optional_cache_user user, e_optional_cache_user_priority priority, char const * file, long line, long size, c_optional_cache_user_callback * callback);
    virtual void deallocate(e_optional_cache_user user, char const * file, long line, void * memory);

private:
    c_physical_memory_allocation m_allocation;
    s_memory_pool * m_memory_pool;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FALLBACK_OPTIONAL_CACHE_BACKEND_H__


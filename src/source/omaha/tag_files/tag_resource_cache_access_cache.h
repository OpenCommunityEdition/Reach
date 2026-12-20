#pragma once
#ifndef __TAG_RESOURCE_CACHE_ACCESS_CACHE_H__
#define __TAG_RESOURCE_CACHE_ACCESS_CACHE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_allocation_interface;

class c_tag_resource_cache_file_access_cache
{
public:
    void allocate_storage(unsigned long count, c_allocation_interface * allocator);
    void initialize(unsigned long count, c_allocation_interface * allocator);
    void free_storage(void);
    void dispose(void);

private:
    unsigned char m_storage[40];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_RESOURCE_CACHE_ACCESS_CACHE_H__


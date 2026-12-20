#pragma once
#ifndef __TAG_RESOURCE_CACHE_ACCESS_CACHE_H__
#define __TAG_RESOURCE_CACHE_ACCESS_CACHE_H__

/* ---------- headers */

/* ---------- constants */

enum e_tag_resource_access_state_bit
{
	_tag_resource_access_state_unknown0 = 0,
	_tag_resource_access_state_unknown1 = 1,
};

/* ---------- definitions */

class c_allocation_interface;

class c_tag_resource_cache_file_access_cache
{
public:
    void allocate_storage(unsigned long count, c_allocation_interface * allocator);
    void initialize(unsigned long count, c_allocation_interface * allocator);
    void free_storage(void);
    void dispose(void);
    void clear(void);
    void set_resource(long resource_handle, unsigned __int64 snapshot, void * address);
    void set_resource_flag(long resource_handle, e_tag_resource_access_state_bit bit);

private:
    unsigned char m_storage[40];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_RESOURCE_CACHE_ACCESS_CACHE_H__


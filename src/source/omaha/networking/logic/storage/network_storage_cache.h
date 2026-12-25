#pragma once
#ifndef __NETWORK_STORAGE_CACHE_H__
#define __NETWORK_STORAGE_CACHE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_network_storage_cache_key
{
    char value[80]; // 0x00
    unsigned long checksum; // 0x50

    void set(char const * source, long source_size);
    void copy_from(s_network_storage_cache_key const * other);
    bool equals(s_network_storage_cache_key const * other) const;
};

class c_network_storage_cache
{
public:
    static c_network_storage_cache * get(void);
    bool remove(s_network_storage_cache_key const * key);
};

/* ---------- prototypes */

extern void network_storage_cache_initialize(void);
extern void network_storage_cache_dispose(void);
extern void network_storage_cache_update(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_STORAGE_CACHE_H__

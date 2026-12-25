#pragma once
#ifndef __NETWORK_STORAGE_MANIFEST_H__
#define __NETWORK_STORAGE_MANIFEST_H__

/* ---------- headers */

#include "omaha\cache\security_functions.h"
#include "omaha\networking\logic\storage\network_storage_cache.h"
#include "omaha\networking\logic\storage\network_storage_files.h"

/* ---------- constants */

/* ---------- definitions */

class c_network_storage_manifest
{
public:
    enum e_entry_state
    {
        _entry_state_none = 0,
        _entry_state_tracked = 1,
        _entry_state_untracked_success = 2,
        _entry_state_untracked_file_not_found = 3,
        _entry_state_no_manifest = 4,
    };

    enum
    {
        k_maximum_number_of_tracked_entries = 128,
        k_maximum_number_of_untracked_entries = 32,
        k_entry_index_tracked_flag = 0x80000000,
        k_entry_index_mask = 0x7FFFFFFF,
    };

    struct s_untracked_manifest_entry
    {
        e_entry_state state; // 0x00
        s_network_storage_cache_key cache_key; // 0x04
        s_network_http_request_hash hash; // 0x58
        long expiration_milliseconds; // 0x6C
    };

    c_network_storage_manifest(void);

    static c_network_storage_manifest * get(void);
    void initialize(void);
    void update(void);
    void clear_untracked_entries(void);
    long get_cache_entry_index(s_network_storage_cache_key const * cache_key);
    e_entry_state get_entry_state(long cache_entry_index, s_network_storage_cache_key const * cache_key);
    e_network_file_load_status get_load_status(void);
    long get_last_downloaded_time(long cache_entry_index, s_network_storage_cache_key const * cache_key);
    bool get_hash(long cache_entry_index, s_network_storage_cache_key const * cache_key, s_network_http_request_hash * hash);
    void add_untracked_entry(s_network_storage_cache_key const * cache_key, s_network_http_request_hash const * hash, long untracked_lifetime_seconds);
    void tracked_entry_was_downloaded(s_network_storage_cache_key const * cache_key);

private:
    bool untracked_slot_valid(long entry_index) const;

    long m_manifest_entry_last_download_time[k_maximum_number_of_tracked_entries]; // 0x000
    s_untracked_manifest_entry m_untracked_entries[k_maximum_number_of_untracked_entries]; // 0x200
};

/* ---------- prototypes */

extern void network_storage_manifest_initialize(void);
extern void network_storage_manifest_dispose(void);
extern void network_storage_manifest_update(void);
extern e_network_file_load_status network_storage_manifest_get_load_status(void);
extern bool network_storage_manifest_initialized(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_STORAGE_MANIFEST_H__

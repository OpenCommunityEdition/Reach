#pragma once
#ifndef __STORAGE_DEVICE_H__
#define __STORAGE_DEVICE_H__

/* ---------- headers */

/* ---------- constants */

enum e_storage_device_type
{
    _storage_device_type_none = 0,
    _storage_device_type_hard_drive = 1,
    k_storage_device_type_count
};

/* ---------- definitions */

class c_storage_device
{
public:
    e_storage_device_type get_device_type(void) const;
    unsigned __int64 get_total_storage_bytes(void) const;
    unsigned __int64 get_total_free_bytes(void) const;
    bool is_valid(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STORAGE_DEVICE_H__

#pragma once
#ifndef __STORAGE_DEVICE_MANAGER_H__
#define __STORAGE_DEVICE_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

enum e_controller_index;

/* ---------- definitions */

class c_storage_device;

class c_storage_device_accessor
{
public:
    c_storage_device_accessor(e_controller_index controller_index);
    ~c_storage_device_accessor(void);
    c_storage_device * operator->(void);

private:
    c_storage_device * m_storage_device;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STORAGE_DEVICE_MANAGER_H__

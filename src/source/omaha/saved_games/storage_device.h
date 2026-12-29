#pragma once
#ifndef __STORAGE_DEVICE_H__
#define __STORAGE_DEVICE_H__

/* ---------- headers */

#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_storage_device_type
{
    _storage_device_type_invalid = -1,
    _storage_device_type_none = 0,
    _storage_device_type_hard_drive = 1,
    k_storage_device_type_count
};

enum
{
    k_storage_device_invalid_id = 0xCACACACA,
    k_storage_device_max_name_length = 128,
};

/* ---------- definitions */

class c_storage_device;

class c_storage_device_selector_overlapped_task : public c_overlapped_task
{
public:
    c_storage_device_selector_overlapped_task(char const * file, long line);
    virtual ~c_storage_device_selector_overlapped_task(void);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * overlapped);
    virtual void success(unsigned long return_result);
    virtual void failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);

    e_controller_index get_controller_index(void) const;
    void initialize(c_storage_device * storage_device, e_controller_index controller_index, unsigned long bytes_requested, unsigned long * device_id);

private:
    c_storage_device * m_storage_device; // 0x18
    e_controller_index m_controller_index; // 0x1C
    unsigned long m_bytes_requested; // 0x20
    unsigned long * m_device_id; // 0x24
    bool m_force_show_ui; // 0x28
};

class c_storage_device
{
public:
    enum e_storage_device_flag
    {
        _storage_device_flag_valid = 0,
        _storage_device_flag_selection_cancelled = 1,
        k_storage_device_flag_count = 2
    };

    c_storage_device(void);

    void select_device(unsigned long bytes_requested);
    void release(void);
    bool is_being_selected(void) const;
    void set_device_selection_cancelled(bool cancelled);
    void storage_device_selection_succeeded(unsigned long result);
    void storage_device_selection_failed(void);
    void storage_device_selection_cancelled(void);

    e_controller_index get_controller_index(void) const;
    unsigned long get_device_id(void) const;
    e_storage_device_type get_device_type(void) const;
    unsigned __int64 get_total_storage_bytes(void) const;
    unsigned __int64 get_total_free_bytes(void) const;
    wchar_t * get_display_name(wchar_t * buffer, long buffer_length) const;
    bool is_valid(void) const;

    static bool get_device_data(
        unsigned long device_id,
        e_storage_device_type * out_device_type,
        unsigned __int64 * out_total_bytes,
        unsigned __int64 * out_free_bytes,
        wchar_t * out_display_name,
        long display_name_length);

private:
    c_flags<e_storage_device_flag, unsigned char, k_storage_device_flag_count> m_flags; // 0x0
    unsigned long m_device_id; // 0x4
    e_controller_index m_controller_index; // 0x8
    c_storage_device_selector_overlapped_task m_device_selector_task; // 0xC
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STORAGE_DEVICE_H__

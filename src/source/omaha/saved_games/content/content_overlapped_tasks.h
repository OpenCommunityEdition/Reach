#pragma once
#ifndef __CONTENT_OVERLAPPED_TASKS_H__
#define __CONTENT_OVERLAPPED_TASKS_H__

/* ---------- headers */

#include <xtl.h>
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"

/* ---------- constants */

enum e_content_creation_flag
{
    _content_create_always_bit = 0,
    _content_create_open_existing_bit = 1,
    _content_create_no_profile_transfer_bit = 2,
    _content_create_no_device_transfer_bit = 3,
    _content_create_strong_signed_bit = 4,
    k_content_creation_flag_count = 5
};

static e_content_origin const _content_origin_invalid = k_content_origin_none;
static e_content_origin const _content_origin_dlc = _content_origin_built_in;
static e_content_origin const _content_origin_user = _content_origin_user_created;
static e_content_origin const _content_origin_cross_title = _content_origin_downloaded;

/* ---------- definitions */

#ifndef __CONTENT_ITEM_DATA_COMPONENT_BASE_H__
struct s_content_enumeration_result
{
    s_content_item_platform_handle platform_handle; // 0x000 (308B, aligned to 4)
    unsigned char m_reserved_134[4];                // 0x134
    s_content_item_mini_metadata mini_metadata;     // 0x138 (48B)
};
#endif

#ifndef __USER_INTERFACE_INTERNAL_H__
struct s_content_cross_title_enumeration_result
{
    s_content_cross_title_enumeration_result(void);

    s_content_item_platform_handle platform_handle; // 0x000 (308B)
    unsigned long title_id;                         // 0x134 (4B)
};
#endif

class c_content_overlapped_task_callback_interface
{
public:
    virtual void complete(bool succeeded, void * user_data) = 0;
};

class c_content_overlapped_task :
    public c_overlapped_task
{
public:
    c_content_overlapped_task(void);
    c_content_overlapped_task(char const * file, long line);

    virtual void initialize(
        e_controller_index controller_index,
        c_content_overlapped_task_callback_interface * const callback,
        void * const user_data);

protected:
    void clear(void);

    e_controller_index m_controller_index;                         // 0x18
    c_content_overlapped_task_callback_interface * m_callback;     // 0x1C
    void * m_callback_user_data;                                   // 0x20
    bool m_succeeded;                                              // 0x24
};

class c_content_single_item_overlapped_task :
    public c_content_overlapped_task
{
public:
    enum e_single_item_overlapped_task_type
    {
        _single_item_overlapped_task_type_none = -1,
        _single_item_overlapped_task_type_create = 0,
        _single_item_overlapped_task_type_cross_title_create = 1,
        _single_item_overlapped_task_type_delete = 2,
        _single_item_overlapped_task_type_flush = 3,
        _single_item_overlapped_task_type_close = 4,
        k_single_item_overlapped_task_type_count = 5
    };

    virtual void initialize(
        e_controller_index controller_index,
        c_content_overlapped_task_callback_interface * const callback,
        void * const user_data);

    void initialize_create(
        XCONTENT_DATA const * const content_data,
        c_flags<e_content_creation_flag, unsigned char, k_content_creation_flag_count> content_creation_flags,
        long maximum_size_bytes,
        s_static_string<256> const * const content_container_path);
    void initialize_cross_title_create(
        XCONTENT_CROSS_TITLE_DATA const * const content_data,
        s_static_string<256> const * const content_container_path);
    void initialize_delete(XCONTENT_DATA const * const content_data);
    void initialize_flush(s_static_string<256> const * const content_container_path);
    void initialize_close(s_static_string<256> const * const content_container_path);

    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);
    virtual void success(unsigned long return_result);
    virtual void failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    virtual void complete(void);
    friend e_async_completion content_open_items_task_async_work_callback(void * context);
    friend e_async_completion content_open_cross_title_items_task_async_work_callback(void * context);

    virtual void post_complete(e_overlapped_task_state task_state);

private:
    unsigned long start_content_create(void * platform_handle);
    unsigned long start_content_create_cross_title(void * platform_handle);
    unsigned long start_content_delete(void * platform_handle);
    unsigned long start_content_flush(void * platform_handle);
    unsigned long start_content_close(void * platform_handle);

    e_single_item_overlapped_task_type m_task_type; // 0x28
    union
    {
        struct
        {
            XCONTENT_DATA content_data;
            c_flags_no_init<e_content_creation_flag, unsigned char, k_content_creation_flag_count> content_creation_flags;
            long maximum_size_bytes;
            s_static_string<256> content_container_path;
            unsigned long disposition;
            bool is_corrupt;
        } create;
        struct
        {
            XCONTENT_CROSS_TITLE_DATA content_data;
            s_static_string<256> content_container_path;
            unsigned long disposition;
            bool is_corrupt;
        } cross_title_create;
        struct
        {
            XCONTENT_DATA content_data;
        } delete_item;
        struct
        {
            s_static_string<256> content_container_path;
        } flush;
        struct
        {
            s_static_string<256> content_container_path;
        } close;
    } m_task_data; // 0x2C
};

class c_content_enumerate_overlapped_task :
    public c_content_overlapped_task
{
public:
    virtual void initialize(
        e_controller_index controller_index,
        c_content_overlapped_task_callback_interface * const callback,
        void * const user_data,
        unsigned long content_types,
        c_flags<e_content_origin, unsigned char, k_content_origin_count> origin_mask,
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> item_type_mask,
        s_content_enumeration_result * const results_array,
        long results_array_length,
        void * const optional_resume_enumeration_handle,
        e_content_origin optional_resume_enumeration_origin);

    virtual unsigned long start(void * platform_handle);
    virtual void success(unsigned long return_result);
    virtual void failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    virtual void complete(void);
    virtual void post_complete(e_overlapped_task_state task_state);
    virtual char const * get_context_string(void) const { return "XContentCreateEnumerator"; }
    friend class c_content_enumerate_items_task;
    friend class c_enumeration_callback;
    friend bool content_continue_enumerating_items(e_controller_index controller_index, c_content_enumerate_items_task * const task);

    virtual bool is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);

private:
    s_content_enumeration_result * m_results_array;                                         // 0x28
    long m_results_array_length;                                                            // 0x2C
    long m_results_array_valid_length;                                                      // 0x30
    long m_dlc_start_index;                                                                 // 0x34
    long m_dlc_count;                                                                       // 0x38
    bool m_more_items_available;                                                            // 0x3C
    HANDLE m_enumeration_handle;                                                            // 0x40
    e_content_origin m_content_origin;                                                      // 0x44
    unsigned long m_content_types;                                                          // 0x48
    c_flags<e_content_origin, unsigned char, k_content_origin_count> m_origin_mask;         // 0x4C
    c_flags<e_content_item_type, unsigned short, k_content_item_type_count> m_item_type_mask; // 0x4E
    XCONTENT_DATA * m_xcontent_array;                                                       // 0x50
};

class c_content_enumerate_cross_title_overlapped_task :
    public c_content_overlapped_task
{
public:
    virtual void initialize(
        e_controller_index controller_index,
        c_content_overlapped_task_callback_interface * const callback,
        void * const user_data,
        unsigned long content_types,
        c_flags<e_content_origin, unsigned char, k_content_origin_count> origin_mask,
        s_content_cross_title_enumeration_result * const results_array,
        long results_array_length,
        void * const optional_resume_enumeration_handle,
        e_content_origin optional_resume_enumeration_origin);

    virtual unsigned long start(void * platform_handle);
    virtual void success(unsigned long return_result);
    virtual void failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    virtual void complete(void);
    virtual void post_complete(e_overlapped_task_state task_state);
    virtual char const * get_context_string(void) const { return "XContentCreateCrossTitleEnumerator"; }
    friend class c_content_enumerate_cross_title_items_task;
    friend class c_cross_title_enumeration_callback;
    friend bool content_continue_enumerating_items(e_controller_index controller_index, c_content_enumerate_cross_title_items_task * const task);

    virtual bool is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);

private:
    s_content_cross_title_enumeration_result * m_results_array;                     // 0x28
    long m_results_array_length;                                                    // 0x2C
    long m_results_array_valid_length;                                              // 0x30
    long m_unused_34;                                                               // 0x34
    bool m_more_items_available;                                                    // 0x38
    HANDLE m_enumeration_handle;                                                    // 0x3C
    e_content_origin m_content_origin;                                              // 0x40
    unsigned long m_content_types;                                                  // 0x44
    c_flags<e_content_origin, unsigned char, k_content_origin_count> m_origin_mask; // 0x48
    XCONTENT_CROSS_TITLE_DATA * m_xcontent_cross_title_array;                       // 0x4C
};

/* ---------- prototypes */

extern unsigned long xcontent_flags_from_content_creation_flags(
    c_flags<e_content_creation_flag, unsigned char, k_content_creation_flag_count> content_creation_flags);

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_OVERLAPPED_TASKS_H__


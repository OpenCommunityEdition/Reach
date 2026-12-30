#pragma once
#ifndef __CONTENT_INTERNAL_H__
#define __CONTENT_INTERNAL_H__

/* ---------- constants */

enum
{
    k_tracked_open_content_item_maximum_count = 15,
};

enum e_tracked_open_content_item_flag
{
    _close_active = 0,
    k_tracked_open_content_item_flag_count = 1,
};

enum e_open_item_tracker_result
{
    _tracker_result_already_open = 0,
    _tracker_result_wait = 1,
    _tracker_result_proceed = 2,
    k_tracker_result_count = 3,
};

enum e_async_task_state
{
    _async_task_state_consider_tracker = 0,
    _async_task_state_submit_overlapped = 1,
    _async_task_state_wait_for_overlapped = 2,
    k_async_task_state_count = 3,
};

enum e_create_task_state
{
    _create_task_state_submit_open = 0,
    _create_task_state_wait_for_open = 1,
    k_create_task_state_count = 2,
};

/* ---------- definitions */

struct s_opened_content_item_fields
{
    unsigned long disposition;
    c_flags_no_init<s_opened_content_item::e_opened_content_item_flag, unsigned char, s_opened_content_item::k_opened_content_item_flag_count> flags;
    s_content_item_metadata metadata;
    s_content_item_platform_handle platform_handle;
};

struct s_async_task_support
{
    s_async_task_support(void) :
        m_overlapped_complete()
    {
    }

    ~s_async_task_support(void)
    {
    }

    bool m_overlapped_succeeded;
    c_synchronized_int32 m_overlapped_complete;
    long m_state;
};

struct s_tracked_open_content_item
{
    static long const k_refcount_open_in_progress = -2;
    static long const k_refcount_close_in_progress = -1;

    s_datum_header header;
    s_content_item_platform_handle platform_handle;
    s_opened_content_item opened_content_item;
    e_controller_index controller_index;
    c_flags_no_init<e_tracked_open_content_item_flag, unsigned char, k_tracked_open_content_item_flag_count> flags;
    long refcount;
    long pending_auto_closure_count;
};

struct s_content_enumerate_items_private_data
{
    c_flags<e_content_item_type, unsigned short, k_content_item_type_count> m_item_type_mask;
    c_flags<e_content_origin, unsigned char, k_content_origin_count> m_origin_mask;
    unsigned char * m_buffer;
    long m_buffer_size;
    c_content_enumerate_items_task::s_results m_results;
    c_content_enumerate_overlapped_task m_overlapped_task;
};

struct s_content_enumerate_cross_title_items_private_data
{
    c_flags<e_content_origin, unsigned char, k_content_origin_count> m_origin_mask;
    unsigned char * m_buffer;
    long m_buffer_size;
    c_content_enumerate_cross_title_items_task::s_results m_results;
    c_content_enumerate_cross_title_overlapped_task m_overlapped_task;
};

struct s_content_open_items_private_data
{
    c_content_open_items_task::s_input const * m_input_array;
    long m_input_array_count;
    unsigned char * m_output_buffer;
    long m_output_buffer_size;
    bool m_create_new;
    bool m_no_profile_transfer;
    long m_input_processing_index;
    c_content_open_items_task::s_results m_results;
    c_content_single_item_overlapped_task m_overlapped_task;
    s_async_task_support m_async_task_support;
};

struct s_content_open_cross_title_items_private_data
{
    s_content_cross_title_enumeration_result const * m_input_array;
    long m_input_array_count;
    unsigned char * m_output_buffer;
    long m_output_buffer_size;
    long m_input_processing_index;
    c_content_open_cross_title_items_task::s_results m_results;
    c_content_single_item_overlapped_task m_overlapped_task;
    s_async_task_support m_async_task_support;
};

struct s_content_flush_items_private_data
{
    s_content_item_platform_handle const * m_input_array;
    long m_input_array_count;
    long m_input_processing_index;
    c_content_single_item_overlapped_task m_overlapped_task;
    s_async_task_support m_async_task_support;
};

struct s_content_close_items_private_data
{
    s_content_item_platform_handle const * m_input_array;
    long m_input_array_count;
    long m_input_processing_index;
    c_content_single_item_overlapped_task m_overlapped_task;
    s_async_task_support m_async_task_support;
};

struct s_content_create_item_private_data
{
    s_content_item_mini_metadata m_mini_metadata;
    c_static_wchar_string<128> m_display_name;
    long m_maximum_size;
    c_content_open_items_task::s_input m_open_input;
    c_content_create_item_task::s_result m_result;
    s_async_task_support m_async_task_support;
    c_content_open_items_task m_open_task;
    unsigned char m_open_buffer[1016];
};

struct s_content_delete_item_private_data
{
    s_content_item_platform_handle m_platform_handle;
    c_content_single_item_overlapped_task m_overlapped_task;
};

struct s_content_globals
{
    s_data_array * tracked_open_content_items;
    long open_items_high_water_mark;
    long currently_closing_content_item_index;
    c_content_close_items_task close_task;
};

class c_content_globals_container
{
public:
    c_content_globals_container(void)
    {
    }

    ~c_content_globals_container(void)
    {
    }

    s_content_globals m_globals;
};

struct s_content_globals_non_threadsafe
{
    c_enumeration_callback enumeration_callback;
    c_cross_title_enumeration_callback cross_title_enumeration_callback;
    c_open_callback open_callback;
    c_open_cross_title_callback open_cross_title_callback;
    c_flush_callback flush_callback;
    c_close_callback close_callback;
    c_deletion_callback deletion_callback;
};

class c_content_globals_accessor
{
public:
    c_content_globals_accessor(void);
    ~c_content_globals_accessor(void);
    s_content_globals const * operator->(void) const;
    s_content_globals * operator->(void);
};

#endif

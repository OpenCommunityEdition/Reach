#pragma once
#ifndef __CONTENT_H__
#define __CONTENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\content\content_task.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum e_content_origin
{
    k_content_origin_none = -1,
    _content_origin_built_in = 0,
    _content_origin_user_created = 1,
    _content_origin_downloaded = 2,
    k_content_origin_count = 3,
};

enum e_content_controller_state
{
    _content_controller_state_invalid = 0,
    _content_controller_state_none = _content_controller_state_invalid,
    _content_controller_state_no_storage_device = 1,
    _content_controller_state_ready = 2,
    k_content_controller_state_count = 3,
};

/* ---------- definitions */

struct s_file_reference;
struct s_content_item_mini_metadata_input;
struct s_content_enumerate_items_private_data;
struct s_content_enumerate_cross_title_items_private_data;
struct s_content_open_items_private_data;
struct s_content_open_cross_title_items_private_data;
struct s_content_close_items_private_data;
struct s_content_flush_items_private_data;
struct s_content_create_item_private_data;
struct s_content_delete_item_private_data;
struct _XCONTENT_DATA;

struct s_content_item_platform_handle
{
    bool operator==(s_content_item_platform_handle const & other) const;
    bool operator!=(s_content_item_platform_handle const & other) const { return !(*this == other); }
    s_content_item_platform_handle(void);
    bool is_valid(void) const;
    void get_title(c_static_wchar_string<128> * const out_title) const;

    __declspec(align(4)) c_opaque_data<_XCONTENT_DATA, 308, 4> content_data;
};

struct s_opened_content_item
{
    enum e_opened_content_item_flag
    {
        _opened_content_item_valid_bit = 0,
        _opened_content_item_corrupt_bit = 1,
        _opened_content_item_valid_metadata_bit = 2,
        k_opened_content_item_flag_count = 3,
    };

    s_opened_content_item(void) :
        m_flags()
    {
    }
    bool valid(void) const
    {
        return m_flags.test(_opened_content_item_valid_bit);
    }
    bool corrupt(void) const;
    s_content_item_metadata const * get_metadata(void) const;

    unsigned long m_unknown_000;
    c_flags<e_opened_content_item_flag, unsigned char, k_opened_content_item_flag_count> m_flags;
    unsigned char m_unknown_005[696 - 5];
    s_content_item_platform_handle platform_handle;
};

struct s_enumerated_content_item
{
    s_content_item_platform_handle platform_handle;
    unsigned char m_reserved[52];
};

class c_content_enumerate_items_task :
    public c_content_task
{
public:
    struct s_results
    {
        long result_count;
        s_enumerated_content_item * results;
        bool more_results_available;
    };

    c_content_enumerate_items_task(void);
    virtual ~c_content_enumerate_items_task(void);
    void initialize(
        c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types,
        unsigned char * const buffer,
        long buffer_size);
    void dispose(void);
    s_results const * get_results(void) const;

    c_typed_opaque_data<s_content_enumerate_items_private_data, 108, 4> m_enumerate_items_data;
};

struct s_enumerated_cross_title_content_item;
struct s_content_cross_title_enumeration_result;
struct s_enumerated_cross_title_content_item
{
    s_content_item_platform_handle platform_handle;
    unsigned long title_id;
};

class c_content_enumerate_cross_title_items_task :
    public c_content_task
{
public:
    struct s_results
    {
        long result_count;
        s_enumerated_cross_title_content_item * results;
        bool more_results_available;
    };

    c_content_enumerate_cross_title_items_task(void);
    virtual ~c_content_enumerate_cross_title_items_task(void);
    void initialize(
        c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
        unsigned char * const buffer,
        long buffer_size);
    void dispose(void);
    s_results const * get_results(void) const;

    c_typed_opaque_data<s_content_enumerate_cross_title_items_private_data, 108, 4> m_enumerate_cross_title_items_data;
};

class c_content_open_items_task :
    public c_content_task
{
public:
    struct s_input
    {
        s_input(void)
        {
        }

        s_content_item_platform_handle platform_handle;
        s_static_string<256> container_path;
    };

    struct s_results
    {
        long result_count;
        s_opened_content_item const * results;
    };

    c_content_open_items_task(void);
    virtual ~c_content_open_items_task(void);
    void initialize(s_input const * inputs, long input_count, unsigned char * const buffer, long buffer_size);
    s_results const * get_results(void) const;

    c_typed_opaque_data<s_content_open_items_private_data, 668, 4> m_open_items_data;
};

class c_content_open_cross_title_items_task :
    public c_content_task
{
public:
    struct s_results
    {
        long result_count;
        s_opened_content_item const * results;
    };

    c_content_open_cross_title_items_task(void);
    virtual ~c_content_open_cross_title_items_task(void);
    void initialize(s_content_cross_title_enumeration_result const * inputs, long input_count, unsigned char * const buffer, long buffer_size);
    s_results const * get_results(void) const;

    c_typed_opaque_data<s_content_open_cross_title_items_private_data, 664, 4> m_open_cross_title_items_data;
};

class c_content_close_items_task :
    public c_content_task
{
public:
    c_content_close_items_task(void);
    virtual ~c_content_close_items_task(void);
    void initialize(s_content_item_platform_handle const * const platform_handles, long platform_handle_count);

    c_typed_opaque_data<s_content_close_items_private_data, 648, 4> m_close_items_data;
};

class c_content_flush_items_task :
    public c_content_task
{
public:
    c_content_flush_items_task(void);
    virtual ~c_content_flush_items_task(void);
    void initialize(s_content_item_platform_handle const * platform_handles, long platform_handle_count);

    c_typed_opaque_data<s_content_flush_items_private_data, 648, 4> m_flush_items_data;
};

class c_content_create_item_task :
    public c_content_task
{
public:
    struct s_result
    {
        s_content_item_platform_handle platform_handle;
        s_opened_content_item opened_content_item;
    };

    c_content_create_item_task(void);
    virtual ~c_content_create_item_task(void);
    void initialize(
        s_content_item_mini_metadata_input const * mini_metadata,
        c_static_wchar_string<128> const * display_name,
        long maximum_size);
    s_result const * get_result(void) const;

    __declspec(align(8)) c_typed_opaque_data<s_content_create_item_private_data, 3936, 8> m_create_item_data;
};

class c_content_delete_item_task :
    public c_content_task
{
public:
    c_content_delete_item_task(void);
    virtual ~c_content_delete_item_task(void);
    void initialize(s_content_item_platform_handle const * platform_handle);

    c_typed_opaque_data<s_content_delete_item_private_data, 932, 4> m_delete_item_data;
};

/* ---------- prototypes */

extern void content_initialize(void);
extern void content_dispose(void);
extern void content_update(void);
extern bool content_item_is_still_valid(s_content_item_platform_handle const * platform_handle);
extern long content_get_open_item_count(void);
extern void content_log_open_items(void);
extern void content_build_directory_reference(s_opened_content_item const * const opened_content_item, s_file_reference * out_file_reference);

extern void content_build_filename(
    s_content_item_platform_handle const * platform_handle,
    s_static_string<256> const *const filename,
    s_static_string<256> * out_filename);
extern bool content_submit_task(e_controller_index controller_index, c_content_task * const task);
extern bool content_continue_enumerating_items(e_controller_index controller_index, c_content_enumerate_items_task * const task);
extern bool content_continue_enumerating_items(e_controller_index controller_index, c_content_enumerate_cross_title_items_task * const task);
extern c_static_string<256> content_item_platform_handle_to_string(s_content_item_platform_handle const & platform_handle);
extern bool content_close_item(s_content_item_platform_handle const * const platform_handle);
extern bool content_item_is_open(s_content_item_platform_handle const * platform_handle);
extern e_content_controller_state content_get_controller_state(e_controller_index controller_index);

extern void content_build_file_reference(
    s_opened_content_item const *const opened_content_item,
    s_static_string<256> const *const filename,
    s_file_reference * out_file_reference);

extern c_static_string<256> content_item_platform_handle_to_string(s_content_item_platform_handle const & platform_handle);

/* ---------- globals */

/* ---------- public code */

extern void content_build_raw_container_name_from_container_name(char * const out_raw_container_name, c_static_string<43> const * container_name);

#endif // __CONTENT_H__

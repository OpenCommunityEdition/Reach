#pragma once
#ifndef __CONTENT_H__
#define __CONTENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\saved_games\content\content_task.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

struct s_file_reference;
struct s_content_item_mini_metadata_input;
struct s_content_open_items_private_data;
struct s_content_close_items_private_data;
struct s_content_create_item_private_data;
struct s_content_delete_item_private_data;
struct _XCONTENT_DATA;

struct s_content_item_platform_handle
{
    bool operator==(s_content_item_platform_handle const & other) const;
    s_content_item_platform_handle(void);
    bool is_valid(void) const;

    __declspec(align(4)) c_opaque_data<_XCONTENT_DATA, 308, 4> content_data;
};

struct s_opened_content_item
{
    bool valid(void) const;

    unsigned char m_unknown_000[696];
    s_content_item_platform_handle platform_handle;
};

class c_content_open_items_task :
    public c_content_task
{
public:
    struct s_input
    {
        s_input(void);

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

class c_content_close_items_task :
    public c_content_task
{
public:
    c_content_close_items_task(void);
    virtual ~c_content_close_items_task(void);
    void initialize(s_content_item_platform_handle const * const platform_handles, long platform_handle_count);

    c_typed_opaque_data<s_content_close_items_private_data, 648, 4> m_close_items_data;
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

extern void content_build_filename(
    s_content_item_platform_handle const * platform_handle,
    s_static_string<256> const *const filename,
    s_static_string<256> * out_filename);
extern bool content_submit_task(e_controller_index controller_index, c_content_task * const task);
extern bool content_close_item(s_content_item_platform_handle const * const platform_handle);

extern void content_build_file_reference(
    s_opened_content_item const *const opened_content_item,
    s_static_string<256> const *const filename,
    s_file_reference * out_file_reference);

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_H__

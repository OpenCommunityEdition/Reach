#ifndef __USER_INTERFACE_CONTENT_TASKS_H__
#define __USER_INTERFACE_CONTENT_TASKS_H__
#pragma once

/* ---------- headers */

#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_overlapped_tasks.h"

/* ---------- constants */

/* ---------- definitions */

class c_ui_content_enumerate_items_task_base :
    public c_content_enumerate_items_task
{
public:
    c_ui_content_enumerate_items_task_base(
        c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types,
        void * buffer,
        unsigned int buffer_size);
    virtual ~c_ui_content_enumerate_items_task_base(void);
    bool has_remaining_items(void) const;
};

template<unsigned int k_maximum_item_count>
class c_ui_content_enumerate_items_task :
    public c_ui_content_enumerate_items_task_base
{
public:
    c_ui_content_enumerate_items_task(
        c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types);

private:
    unsigned char m_buffer[k_maximum_item_count * 360 + 12];
};

class c_ui_content_enumerate_cross_title_items_task_base :
    public c_content_enumerate_cross_title_items_task
{
public:
    c_ui_content_enumerate_cross_title_items_task_base(
        c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
        void * buffer,
        unsigned int buffer_size);
    virtual ~c_ui_content_enumerate_cross_title_items_task_base(void);
    bool has_remaining_items(void) const;
};

template<unsigned int k_maximum_item_count>
class c_ui_content_enumerate_cross_title_items_task :
    public c_ui_content_enumerate_cross_title_items_task_base
{
public:
    c_ui_content_enumerate_cross_title_items_task(
        c_flags<e_content_origin, unsigned char, k_content_origin_count> origins);

private:
    unsigned char m_buffer[k_maximum_item_count * 324];
};

class c_ui_content_open_cross_title_item_task :
    public c_content_open_cross_title_items_task
{
public:
    c_ui_content_open_cross_title_item_task(s_content_cross_title_enumeration_result const * input) :
        c_content_open_cross_title_items_task()
    {
        assert_decomp(input, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h", 241);
        m_input = *input;
        initialize(&m_input, 1, m_buffer, sizeof(m_buffer));
    }

private:
    s_content_cross_title_enumeration_result m_input;
    unsigned char m_buffer[1016];
};

class c_ui_content_open_item_task :
    public c_content_open_items_task
{
public:
    c_ui_content_open_item_task(s_content_item_platform_handle const * platform_handle, s_static_string<256> const * container_path);
    void get_opened_item(s_opened_content_item * out_opened_content_item) const;

private:
    c_content_open_items_task::s_input m_input;
    unsigned char m_buffer[1016];
};

class c_ui_content_close_item_task :
    public c_content_close_items_task
{
public:
    c_ui_content_close_item_task(s_content_item_platform_handle const * platform_handle);

private:
    s_content_item_platform_handle m_platform_handle;
};

class c_ui_content_create_item_task :
    public c_content_create_item_task
{
public:
    c_ui_content_create_item_task(
        s_content_item_mini_metadata const * mini_metadata,
        c_static_wchar_string<128> const * display_name,
        unsigned int maximum_size);
    void get_opened_item(s_opened_content_item * out_opened_content_item) const;

private:
    unsigned char m_create_task_data[0xF98 - sizeof(c_content_create_item_task)];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_ui_content_enumerate_items_task_base::c_ui_content_enumerate_items_task_base(
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
    c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types,
    void * buffer,
    unsigned int buffer_size) :
    c_content_enumerate_items_task()
{
    assert_decomp(buffer, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h", 38);
    assert_decomp(buffer_size, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h", 39);
    initialize(origins, types, static_cast<unsigned char *>(buffer), buffer_size);
}

inline bool c_ui_content_enumerate_items_task_base::has_remaining_items(void) const
{
    assert_decomp(is_complete(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h", 24);
    return get_results()->more_results_available;
}

template<unsigned int k_maximum_item_count>
inline c_ui_content_enumerate_items_task<k_maximum_item_count>::c_ui_content_enumerate_items_task(
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
    c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types) :
    c_ui_content_enumerate_items_task_base(origins, types, m_buffer, sizeof(m_buffer))
{
}

inline c_ui_content_enumerate_cross_title_items_task_base::c_ui_content_enumerate_cross_title_items_task_base(
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
    void * buffer,
    unsigned int buffer_size) :
    c_content_enumerate_cross_title_items_task()
{
    assert_decomp(buffer, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h", 93);
    assert_decomp(buffer_size, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h", 94);
    initialize(origins, static_cast<unsigned char *>(buffer), buffer_size);
}

template<unsigned int k_maximum_item_count>
inline c_ui_content_enumerate_cross_title_items_task<k_maximum_item_count>::c_ui_content_enumerate_cross_title_items_task(
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origins) :
    c_ui_content_enumerate_cross_title_items_task_base(origins, m_buffer, sizeof(m_buffer))
{
}

inline bool c_ui_content_enumerate_cross_title_items_task_base::has_remaining_items(void) const
{
    assert_decomp(is_complete(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h", 80);
    return get_results()->more_results_available;
}

inline c_ui_content_open_item_task::c_ui_content_open_item_task(
    s_content_item_platform_handle const * platform_handle,
    s_static_string<256> const * container_path) :
    c_content_open_items_task(),
    m_input()
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h"
    assert_tag_debug_untracked_jul_11_2011(197, platform_handle);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    m_input.platform_handle = *platform_handle;
    m_input.container_path.set(container_path != NULL ? container_path->get_string() : "");
    initialize(&m_input, 1, m_buffer, sizeof(m_buffer));
}

inline c_ui_content_close_item_task::c_ui_content_close_item_task(
    s_content_item_platform_handle const * input) :
    c_content_close_items_task(),
    m_platform_handle()
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h"
    assert_tag_debug_untracked_jul_11_2011(302, input);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    m_platform_handle = *input;
    initialize(&m_platform_handle, 1);
}

inline c_ui_content_create_item_task::c_ui_content_create_item_task(
    s_content_item_mini_metadata const * mini_metadata,
    c_static_wchar_string<128> const * display_title,
    unsigned int maximum_size) :
    c_content_create_item_task()
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h"
    assert_tag_debug_untracked_jul_11_2011(147, mini_metadata);
    assert_tag_debug_untracked_jul_11_2011(148, display_title);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    initialize(mini_metadata, display_title, maximum_size);
}

#endif // __USER_INTERFACE_CONTENT_TASKS_H__


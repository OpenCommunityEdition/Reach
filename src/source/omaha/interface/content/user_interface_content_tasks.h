#ifndef __USER_INTERFACE_CONTENT_TASKS_H__
#define __USER_INTERFACE_CONTENT_TASKS_H__
#pragma once

/* ---------- headers */

#include "omaha\saved_games\content\content.h"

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
    virtual ~c_ui_content_enumerate_items_task(void);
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

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_CONTENT_TASKS_H__


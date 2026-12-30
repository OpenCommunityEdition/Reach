#pragma once
#ifndef __CONTENT_CALLBACKS_H__
#define __CONTENT_CALLBACKS_H__

/* ---------- headers */

#include "omaha\saved_games\content\content_overlapped_tasks.h"

/* ---------- constants */

/* ---------- definitions */

class c_enumeration_callback :
    public c_content_overlapped_task_callback_interface
{
public:
    virtual void complete(bool succeeded, void * const user_data);
};

class c_cross_title_enumeration_callback :
    public c_content_overlapped_task_callback_interface
{
public:
    virtual void complete(bool succeeded, void * const user_data);
};

class c_open_callback :
    public c_content_overlapped_task_callback_interface
{
public:
    virtual void complete(bool succeeded, void * const user_data);
};

class c_open_cross_title_callback :
    public c_content_overlapped_task_callback_interface
{
public:
    virtual void complete(bool succeeded, void * const user_data);
};

class c_flush_callback :
    public c_content_overlapped_task_callback_interface
{
public:
    virtual void complete(bool succeeded, void * const user_data);
};

class c_close_callback :
    public c_content_overlapped_task_callback_interface
{
public:
    virtual void complete(bool succeeded, void * const user_data);
};

class c_deletion_callback :
    public c_content_overlapped_task_callback_interface
{
public:
    virtual void complete(bool succeeded, void * const user_data);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_CALLBACKS_H__

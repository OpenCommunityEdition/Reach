#pragma once
#ifndef __CUSTOM_BITMAP_TASKS_H__
#define __CUSTOM_BITMAP_TASKS_H__

/* ---------- headers */

#include "omaha\interface\async\async_helpers.h"
#include "omaha\saved_games\saved_game_file_tasks.h"

/* ---------- constants */

/* ---------- definitions */

class c_custom_bitmap_key;
class c_custom_bitmap_ptr;
class c_synchronized_int32;

class __declspec(align(16)) c_load_jpeg_from_buffer_async
{
public:
    static bool submit(
        c_load_jpeg_from_buffer_async * task,
        c_synchronized_int32 * cancel_flag,
        c_async_task<e_async_pending_bool> * out_task);

    c_load_jpeg_from_buffer_async(
        void const * buffer,
        unsigned int buffer_size,
        c_custom_bitmap_key const & key);
    ~c_load_jpeg_from_buffer_async(void);

    c_custom_bitmap_ptr const & get_bitmap(void) const;

private:
    unsigned char m_storage[2704];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUSTOM_BITMAP_TASKS_H__

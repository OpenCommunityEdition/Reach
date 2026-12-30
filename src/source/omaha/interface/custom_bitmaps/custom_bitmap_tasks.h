#pragma once
#ifndef __CUSTOM_BITMAP_TASKS_H__
#define __CUSTOM_BITMAP_TASKS_H__

/* ---------- headers */

#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_manager.h"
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

class __declspec(align(16)) c_load_jpeg_from_blf_chunk_async
{
public:
    typedef e_async_pending_bool t_async_result;

    c_load_jpeg_from_blf_chunk_async(
        c_saved_game_file_seek_blf_chunk_async::s_parameters const & seek_parameters,
        unsigned int chunk_index,
        c_custom_bitmap_key const & key) :
        m_seek_parameters(seek_parameters),
        m_chunk_index(chunk_index),
        m_key(key),
        m_state(-1),
        m_allocation_attempts(0),
        m_bitmap()
    {
    }

    c_load_jpeg_from_blf_chunk_async(c_load_jpeg_from_blf_chunk_async const & other) :
        m_seek_parameters(other.m_seek_parameters),
        m_chunk_index(other.m_chunk_index),
        m_key(other.m_key),
        m_state(-1),
        m_allocation_attempts(0),
        m_bitmap()
    {
    }

    ~c_load_jpeg_from_blf_chunk_async(void)
    {
    }

    c_custom_bitmap_ptr const & get_bitmap(void) const
    {
        return m_bitmap;
    }

    e_async_pending_bool operator()(s_file_reference * file_reference, c_synchronized_int32 * cancel);

protected:
    c_saved_game_file_seek_blf_chunk_async::s_parameters m_seek_parameters;
    unsigned int m_chunk_index;
    c_custom_bitmap_key m_key;
    long m_state;
    unsigned long m_allocation_attempts;
    c_custom_bitmap_ptr m_bitmap;
    unsigned char m_decompress_storage[6476];
};

class __declspec(align(16)) c_load_jpeg_from_content_item_blf_chunk_async :
    public c_load_jpeg_from_blf_chunk_async
{
public:
    typedef e_async_pending_bool t_async_result;
    enum
    {
        k_async_priority = 6,
        k_async_category = 4,
    };

    c_load_jpeg_from_content_item_blf_chunk_async(
        c_saved_game_file_seek_blf_chunk_async::s_parameters const & seek_parameters,
        unsigned int chunk_index,
        c_custom_bitmap_key const & key) :
        c_load_jpeg_from_blf_chunk_async(seek_parameters, chunk_index, key)
    {
    }

    ~c_load_jpeg_from_content_item_blf_chunk_async(void)
    {
    }

    c_load_jpeg_from_content_item_blf_chunk_async * initialize(
        s_content_item_mini_metadata const * mini_metadata,
        s_opened_content_item * opened_content_item);

    c_custom_bitmap_ptr const & get_bitmap(void) const
    {
        return c_load_jpeg_from_blf_chunk_async::get_bitmap();
    }

    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        return c_load_jpeg_from_blf_chunk_async::operator()(&m_file_reference, cancel);
    }

private:
    s_file_reference m_file_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUSTOM_BITMAP_TASKS_H__

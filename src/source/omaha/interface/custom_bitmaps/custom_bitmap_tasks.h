#pragma once
#ifndef __CUSTOM_BITMAP_TASKS_H__
#define __CUSTOM_BITMAP_TASKS_H__

/* ---------- headers */

#include "libjpeg\jpeglib.h"
#include "omaha\interface\user_interface_jpeg.h"
#include "omaha\interface\jpeg\jpeg_argb_image.h"
#include "omaha\interface\jpeg\jpeg_decompressor.h"
#include "omaha\memory\wrapped_arrays.h"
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
    typedef e_async_pending_bool t_async_result;

    static bool submit(
        c_load_jpeg_from_buffer_async * task,
        c_synchronized_int32 * cancel_flag,
        c_async_task<e_async_pending_bool> * out_task);

    c_load_jpeg_from_buffer_async(
        void const * buffer,
        unsigned int buffer_size,
        c_custom_bitmap_key const & key);
    ~c_load_jpeg_from_buffer_async(void);

    e_async_pending_bool operator()(c_synchronized_int32 * cancel_flag);
    c_custom_bitmap_ptr const & get_bitmap(void) const;

private:
    enum e_state
    {
        _state_start = 0,
        _state_acquire_allocate = 1,
        _state_run = 2,
        k_state_count = 3,
    };

    e_async_pending_bool start(void);
    void switch_state(e_state state);
    e_async_pending_bool update_acquire_allocate(void);
    e_async_pending_bool run(void);

    c_jpeg_buffer_decompression_source m_source;
    c_user_interface_jpeg_allocator m_allocator;
    c_jpeg_source_decompressor m_decompressor;
    c_custom_bitmap_key m_requested_key;
    c_custom_bitmap_key m_actual_key;
    e_state m_state;
    c_jpeg_argb_image m_image;
    c_custom_bitmap_ptr m_bitmap;
    long m_allocation_attempts;
};

class __declspec(align(16)) c_load_jpeg_from_blf_chunk_async
{
public:
    typedef e_async_pending_bool t_async_result;

    c_load_jpeg_from_blf_chunk_async(
        c_saved_game_file_seek_blf_chunk_async::s_parameters const & seek_parameters,
        unsigned int skip_bytes,
        c_custom_bitmap_key const & key) :
        m_seek_parameters(seek_parameters),
        m_skip_bytes(skip_bytes),
        m_requested_key(key),
        m_state(_state_invalid),
        m_target_state(_state_open),
        m_bitmap()
    {
    }

    c_load_jpeg_from_blf_chunk_async(c_load_jpeg_from_blf_chunk_async const & other) :
        m_seek_parameters(other.m_seek_parameters),
        m_skip_bytes(other.m_skip_bytes),
        m_requested_key(other.m_requested_key),
        m_state(_state_invalid),
        m_target_state(_state_open),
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

    class c_decompress_state
    {
    public:
        c_decompress_state(s_file_reference * file_reference);
        ~c_decompress_state(void);

        e_async_pending_bool update(
            c_custom_bitmap_key const & requested_key,
            c_custom_bitmap_ptr * out_bitmap,
            c_synchronized_int32 * cancel_flag);

    private:
        enum e_substate
        {
            _substate_start = 0,
            _substate_acquire_allocate = 1,
            _substate_run = 2,
            k_substate_count = 3,
        };

        e_async_pending_bool start(c_custom_bitmap_key const & requested_key);
        void switch_substate(e_substate substate);
        e_async_pending_bool update_acquire_allocate(
            c_custom_bitmap_key const & requested_key,
            c_custom_bitmap_ptr * out_bitmap);
        e_async_pending_bool run(c_custom_bitmap_ptr * out_bitmap);

        c_user_interface_jpeg_allocator m_allocator;
        c_jpeg_file_reference_decompression_source m_source;
        c_jpeg_source_decompressor m_decompressor;
        c_custom_bitmap_key m_actual_key;
        e_substate m_substate;
        c_jpeg_argb_image m_image;
        long m_allocation_attempts;
    };

    static bool submit(
        c_load_jpeg_from_blf_chunk_async * other,
        s_file_reference * file_reference,
        c_synchronized_int32 * cancel_flag,
        c_async_task<e_async_pending_bool> * out_task);

    e_async_pending_bool operator()(
        s_file_reference * file_reference,
        c_synchronized_int32 * cancel_flag);

private:
    enum e_state
    {
        _state_invalid = -1,
        _state_open = 0,
        _state_seek = 1,
        _state_decompress = 2,
        _state_close_failure = 3,
        _state_close_success = 4,
        k_state_count = 5,
    };

    e_async_pending_bool open(s_file_reference * file_reference);
    void switch_state(e_state state);
    void seek(s_file_reference * file_reference, c_synchronized_int32 * cancel_flag);
    void decompress(c_synchronized_int32 * cancel_flag);
    e_async_pending_bool close(s_file_reference * file_reference);

    c_saved_game_file_seek_blf_chunk_async::s_parameters m_seek_parameters;
    unsigned int m_skip_bytes;
    c_custom_bitmap_key m_requested_key;
    e_state m_state;
    e_state m_target_state;
    c_custom_bitmap_ptr m_bitmap;
    __declspec(align(16)) union
    {
        c_opaque_data<c_saved_game_file_seek_blf_chunk_async, 4, 4> m_seek_state;
        c_opaque_data<c_decompress_state, 6464, 16> m_decompress_state;
    };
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
        unsigned int skip_bytes,
        c_custom_bitmap_key const & key) :
        c_load_jpeg_from_blf_chunk_async(seek_parameters, skip_bytes, key)
    {
    }

    ~c_load_jpeg_from_content_item_blf_chunk_async(void)
    {
    }

    void set_file_reference(s_file_reference const & file_reference);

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

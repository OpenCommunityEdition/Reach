#ifndef __ONLINE_FILE_TRANSFER_MANAGER_PRIVATE_H__
#define __ONLINE_FILE_TRANSFER_MANAGER_PRIVATE_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\tools\network_blf_compress.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\saved_games\saved_game_file_tasks.h"

/* ---------- constants */

/* ---------- definitions */

class c_compress_content_item_to_utility_drive_async :
    public c_network_blf_compress_to_utility_drive_async
{
public:
    typedef e_async_pending_bool t_async_result;

    static long const k_async_priority = 4;
    static long const k_async_category = 5;

    c_compress_content_item_to_utility_drive_async(
        s_network_blf_zlib_parameters * zlib_parameters,
        void * input_buffer,
        unsigned int input_buffer_size,
        void * output_buffer,
        unsigned int output_buffer_size,
        s_file_reference * target_file_reference);
    c_compress_content_item_to_utility_drive_async * initialize(
        s_content_item_mini_metadata const * mini_metadata,
        s_opened_content_item * opened_content_item);
    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        return c_network_blf_compress_to_utility_drive_async::operator()(&m_source_file_reference, m_target_file_reference, cancel);
    }
    float get_progress(void) const
    {
        return c_network_blf_compress_to_utility_drive_async::get_progress();
    }

private:
    s_file_reference * m_target_file_reference;
    s_file_reference m_source_file_reference;
};

class c_decompress_to_content_item_async :
    public c_network_blf_decompress_async
{
public:
    typedef e_async_pending_bool t_async_result;

    static long const k_async_priority = 4;
    static long const k_async_category = 5;

    c_decompress_to_content_item_async(
        s_network_blf_zlib_parameters * zlib_parameters,
        void * input_buffer,
        unsigned int input_buffer_size,
        void * output_buffer,
        unsigned int output_buffer_size,
        s_file_reference * source_file_reference);
    c_decompress_to_content_item_async * initialize(
        s_content_item_mini_metadata const * mini_metadata,
        s_opened_content_item * opened_content_item);
    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        return c_network_blf_decompress_async::operator()(m_source_file_reference, &m_target_file_reference, cancel);
    }
    float get_progress(void) const
    {
        return c_network_blf_decompress_async::get_progress();
    }

private:
    s_file_reference * m_source_file_reference;
    s_file_reference m_target_file_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_TRANSFER_MANAGER_PRIVATE_H__

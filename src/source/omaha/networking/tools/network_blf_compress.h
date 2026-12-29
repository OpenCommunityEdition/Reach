#pragma once
#ifndef __NETWORK_BLF_COMPRESS_H__
#define __NETWORK_BLF_COMPRESS_H__

/* ---------- headers */

#include "omaha\interface\async\async_helpers.h"
#include "omaha\saved_games\saved_game_file_tasks.h"

/* ---------- constants */

/* ---------- definitions */

struct s_file_reference;
struct s_network_blf_zlib_parameters
{
    s_network_blf_zlib_parameters(void) :
        buffer(NULL),
        buffer_size(0),
        compression_level(3)
    {
    }

    void * buffer;
    unsigned long buffer_size;
    long compression_level;
};

class c_network_blf_compress_to_utility_drive_async
{
public:
    static bool submit(c_network_blf_compress_to_utility_drive_async * task, s_file_reference * source_file_reference, s_file_reference * target_file_reference, c_synchronized_int32 * cancel, c_async_task<e_async_pending_bool> * out_task);
    c_network_blf_compress_to_utility_drive_async(s_network_blf_zlib_parameters * zlib_parameters, void * input_buffer, unsigned int input_buffer_size, void * output_buffer, unsigned int output_buffer_size);
    e_async_pending_bool operator()(s_file_reference * source_file_reference, s_file_reference * target_file_reference, c_synchronized_int32 * cancel);
    float get_progress(void) const
    {
        return m_progress;
    }

private:
    unsigned char m_data_0[24];
    float m_progress;
    unsigned char m_data_1C[4240 - 28];
};

class c_network_blf_decompress_to_utility_drive_async
{
public:
    static bool submit(c_network_blf_decompress_to_utility_drive_async * task, s_file_reference * source_file_reference, s_file_reference * target_file_reference, c_synchronized_int32 * cancel, c_async_task<e_async_pending_bool> * out_task);
    c_network_blf_decompress_to_utility_drive_async(s_network_blf_zlib_parameters * zlib_parameters, void * input_buffer, unsigned int input_buffer_size, void * output_buffer, unsigned int output_buffer_size);
    float get_progress(void) const
    {
        return m_progress;
    }

private:
    unsigned char m_data_0[24];
    float m_progress;
    unsigned char m_data_1C[4232 - 28];
};

class c_network_blf_decompress_async
{
public:
    static bool submit(c_network_blf_decompress_async * task, s_file_reference * source_file_reference, s_file_reference * target_file_reference, c_synchronized_int32 * cancel, c_async_task<e_async_pending_bool> * out_task);
    c_network_blf_decompress_async(s_network_blf_zlib_parameters * zlib_parameters, void * input_buffer, unsigned int input_buffer_size, void * output_buffer, unsigned int output_buffer_size);
    c_network_blf_decompress_async(c_network_blf_decompress_async const & other);
    e_async_pending_bool operator()(s_file_reference * source_file_reference, s_file_reference * target_file_reference, c_synchronized_int32 * cancel);
    float get_progress(void) const
    {
        return m_progress;
    }

private:
    unsigned char m_data_0[24];
    float m_progress;
    unsigned char m_data_1C[120 - 28];
};

class c_synchronized_int32;

/* ---------- prototypes */

inline bool network_blf_zlib_parameters_valid(s_network_blf_zlib_parameters const & parameters)
{
    return parameters.buffer != NULL && parameters.buffer_size != 0;
}

extern bool is_canceled(c_synchronized_int32 * canceled);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BLF_COMPRESS_H__

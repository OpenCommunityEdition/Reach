#ifndef __ONLINE_FILE_SCREENSHOT_WIDGET_H__
#define __ONLINE_FILE_SCREENSHOT_WIDGET_H__
#pragma once

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __ONLINE_FILE_SCREENSHOT_WIDGET_DEFINED_FORWARD_SLASH__
#endif

#include "baselib\synchronized_value_windows.h"
#include "interfacelib\custom_bitmap_widget.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\tag_files\files.h"

#ifdef __ONLINE_FILE_SCREENSHOT_WIDGET_DEFINED_FORWARD_SLASH__
#undef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#undef __ONLINE_FILE_SCREENSHOT_WIDGET_DEFINED_FORWARD_SLASH__
#endif

/* ---------- constants */

/* ---------- definitions */

class c_file_manager_listing_component;
class c_online_file_details_pipe_component;
struct s_network_blf_zlib_parameters;
struct s_online_file_transfer_download_parameters;

struct s_network_blf_zlib_parameters
{
    unsigned char * buffer;
    unsigned int buffer_size;
    unsigned int unknown;
    s_network_blf_zlib_parameters(void);
};

extern bool network_blf_zlib_parameters_valid(s_network_blf_zlib_parameters const & parameters);

class c_network_blf_decompress_to_utility_drive_async
{
public:
    c_network_blf_decompress_to_utility_drive_async(
        s_network_blf_zlib_parameters * parameters,
        void * input_buffer,
        unsigned int input_buffer_size,
        void * output_buffer,
        unsigned int output_buffer_size);

    e_async_pending_bool operator()(
        s_file_reference * compressed_file,
        s_file_reference * decompressed_file,
        c_synchronized_int32 * cancel);
    float get_progress(void) const;

private:
    unsigned char m_storage[4232];
};

struct s_online_file_transfer_download_parameters
{
    s_online_file_transfer_download_parameters(
        unsigned __int64 user_xuid,
        unsigned __int64 share_id,
        unsigned __int64 file_id,
        bool from_auto_queue);

    unsigned __int64 user_xuid;
    unsigned __int64 share_id;
    unsigned __int64 file_id;
    bool from_auto_queue;
};

class __declspec(align(4)) c_online_file_transfer_download_with_queue_async
{
public:
    c_online_file_transfer_download_with_queue_async(void * buffer, unsigned int buffer_size);

    e_async_pending_bool operator()(
        s_online_file_transfer_download_parameters const & parameters,
        s_file_reference * output_file,
        c_synchronized_int32 * cancel,
        c_synchronized_int32 * progress);

    float get_progress(void) const
    {
        return *reinterpret_cast<float const *>(m_storage + 4136);
    }

    c_url_string const & get_url(void) const
    {
        return *reinterpret_cast<c_url_string const *>(m_storage + 4152);
    }

private:
    unsigned char m_storage[4424];
};

class __declspec(align(16)) c_load_jpeg_from_blf_chunk_async
{
public:
    c_load_jpeg_from_blf_chunk_async(
        c_saved_game_file_seek_blf_chunk_async::s_parameters const & parameters,
        unsigned int alignment,
        c_custom_bitmap_key const & key);
    ~c_load_jpeg_from_blf_chunk_async(void);

    e_async_pending_bool operator()(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    c_custom_bitmap_ptr const & get_bitmap(void) const;

private:
    unsigned char m_storage[6832];
};

class c_online_file_screenshot_widget :
    public c_custom_bitmap_widget
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, 255> t_controller_index_enum;
    typedef c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count> t_transfer_status_enum;

    class __declspec(align(16)) c_fetch_async
    {
    public:
        typedef e_async_pending_bool t_async_result;

        enum e_state
        {
            _state_downloading = 0,
            _state_decompressing = 1,
            _state_loading = 2,
            _state_failed = 3,
            _state_complete = 4,
            k_state_count = 5,
        };

        class c_decompress_state
        {
        public:
            c_decompress_state(
                unsigned char * input_buffer,
                unsigned int input_buffer_size,
                unsigned char * output_buffer,
                unsigned int output_buffer_size);
            ~c_decompress_state(void);

            e_async_pending_bool update(
                s_file_reference * compressed_file,
                s_file_reference * decompressed_file,
                c_synchronized_int32 * cancel);
            float get_progress(void) const;

        private:
            s_network_blf_zlib_parameters m_parameters;
            c_network_blf_decompress_to_utility_drive_async m_decompress;
        };

        static long const k_async_priority;
        static long const k_async_category;

        static bool submit(
            c_fetch_async * task,
            c_synchronized_int32 * cancel,
            c_async_task<e_async_pending_bool> * out_task);

        c_fetch_async(
            s_online_file_transfer_download_parameters const & parameters,
            c_custom_bitmap_key const & key);
        ~c_fetch_async(void);

        e_async_pending_bool operator()(c_synchronized_int32 * cancel);
        t_transfer_status_enum get_transfer_status(void) const;
        float get_progress(void) const;
        c_custom_bitmap_ptr const & get_bitmap(void) const;
        c_url_string const & get_url(void) const;

    private:
        static unsigned int const k_input_buffer_size;
        static unsigned int const k_output_buffer_size;

        void download(c_synchronized_int32 * cancel);
        void decompress(c_synchronized_int32 * cancel);
        void load(c_synchronized_int32 * cancel);
        e_async_pending_bool delete_files(void);
        void switch_state(e_state state);

        s_online_file_transfer_download_parameters m_parameters;
        c_custom_bitmap_key m_key;
        s_file_reference m_compressed_file;
        s_file_reference m_decompressed_file;
        c_synchronized_int32 m_active_state;
        e_state m_next_state;
        c_synchronized_int32 m_progress;
        c_url_string m_url;
        unsigned char m_input_buffer[4096];
        unsigned char m_output_buffer[4096];
        c_custom_bitmap_ptr m_bitmap;
        __declspec(align(16)) union
        {
            c_opaque_data<c_online_file_transfer_download_with_queue_async, 4424, 8> m_download;
            c_opaque_data<c_decompress_state, 4244, 4> m_decompress;
            c_opaque_data<c_load_jpeg_from_blf_chunk_async, 6832, 16> m_load;
        };
    };

    c_online_file_screenshot_widget(void);
    c_online_file_screenshot_widget(c_online_file_screenshot_widget const & other);
    virtual ~c_online_file_screenshot_widget(void);

    t_controller_index_enum get_controller_index(void) const;
    void set_controller_index(t_controller_index_enum controller_index);
    c_file_manager_listing_component * get_file_manager_listing(void) const;
    void set_file_manager_listing(c_file_manager_listing_component * file_manager_listing);
    long get_file_manager_listing_item_index(void) const;
    void set_file_manager_listing_item_index(long file_manager_listing_item_index);
    c_online_file_details_pipe_component * get_file_details_pipe(void) const;
    void set_file_details_pipe(c_online_file_details_pipe_component * file_details_pipe);
    bool is_busy(void) const;
    t_transfer_status_enum get_transfer_status(void) const;
    long get_transfer_progress(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    e_controller_index m_controller_index;
    c_file_manager_listing_component * m_file_manager_listing;
    long m_file_manager_listing_item_index;
    c_online_file_details_pipe_component * m_file_details_pipe;
    unsigned __int64 m_id;
    bool m_needs_load;
    __declspec(align(16)) c_typed_opaque_data<c_fetch_async, 16208, 16> m_fetch_async;
    __declspec(align(16)) c_synchronized_int32 m_cancel;
    c_async_task<e_async_pending_bool> m_task;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_SCREENSHOT_WIDGET_H__

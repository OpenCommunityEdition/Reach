#ifndef __ONLINE_FILE_TRANSFER_TASKS_H__
#define __ONLINE_FILE_TRANSFER_TASKS_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\async\async_helpers.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\saved_game_file_tasks.h"

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\online\online_url.h"

/* ---------- constants */

/* ---------- definitions */

class c_http_client;
class c_synchronized_int32;
struct s_file_reference;

class c_online_file_transfer_async_base
{
public:
    enum e_error
    {
        _error_none = -1,
        _error_file_size,
        _error_create_directories,
        _error_create_file,
        _error_set_position,
        _error_open_file,
        _error_file_not_found,
        _error_start_request,
        _error_parse_response,
        _error_request_failed,
        _error_start_client,
        _error_acquire_server,
        _error_client_failed,
        k_error_count,
    };

    static char const * get_error_string(e_error error);
    e_error get_error(void) const
    {
        return m_error;
    }

protected:
    c_online_file_transfer_async_base(void);
    void set_error(e_error error);

    e_error m_error;
};

struct s_online_file_transfer_upload_parameters
{
    enum e_target
    {
        _target_none = -1,
        _target_share = 0,
        _target_recent_screenshots = 1,
        _target_user_image = 2,
    };

    s_online_file_transfer_upload_parameters(void) :
        user_xuid(0),
        share_id(0),
        unique_id(0),
        content_type(k_content_item_type_none),
        file_size(0),
        server_file_id(0),
        target(_target_none)
    {
    }

    s_online_file_transfer_upload_parameters(unsigned __int64 user_xuid_in, unsigned __int64 unique_id_in, e_content_item_type content_type_in, unsigned long file_size_in) :
        user_xuid(user_xuid_in),
        share_id(0),
        unique_id(unique_id_in),
        content_type(content_type_in),
        file_size(file_size_in),
        server_file_id(0),
        target(_target_recent_screenshots)
    {
    }

    s_online_file_transfer_upload_parameters(unsigned __int64 user_xuid_in, unsigned __int64 share_id_in, unsigned __int64 unique_id_in, e_content_item_type content_type_in, unsigned long file_size_in, unsigned __int64 server_file_id_in) :
        user_xuid(user_xuid_in),
        share_id(share_id_in),
        unique_id(unique_id_in),
        content_type(content_type_in),
        file_size(file_size_in),
        server_file_id(server_file_id_in),
        target(_target_share)
    {
    }

    s_online_file_transfer_upload_parameters(unsigned __int64 user_xuid_in) :
        user_xuid(user_xuid_in),
        share_id(0),
        unique_id(0),
        content_type(k_content_item_type_none),
        file_size(0),
        server_file_id(0),
        target(_target_user_image)
    {
    }

    unsigned __int64 user_xuid;
    unsigned __int64 share_id;
    unsigned __int64 unique_id;
    e_content_item_type content_type;
    unsigned long file_size;
    unsigned __int64 server_file_id;
    e_target target;
};

class c_online_file_transfer_upload_async : public c_online_file_transfer_async_base
{
public:
    enum e_state
    {
        _state_none = -1,
        _state_open_file,
        _state_start,
        _state_resume,
        _state_transfer,
        _state_close_file_failed,
        _state_close_file_success,
        k_state_count,
    };

    static bool submit(c_online_file_transfer_upload_async * task, s_online_file_transfer_upload_parameters const & parameters, s_file_reference * file_reference, c_synchronized_int32 * cancel, c_synchronized_int32 * pause, c_async_task<e_async_pending_bool> * out_task);
    static char const * get_state_string(e_state state);
    c_online_file_transfer_upload_async(void * buffer, unsigned int buffer_size, c_http_client * http_client);

    e_state get_error_state(void) const
    {
        return m_error_state;
    }
    unsigned __int64 get_server_file_id(void) const
    {
        return m_server_file_id;
    }
    float get_progress(void) const
    {
        return m_progress;
    }
    long get_http_response_code(void) const
    {
        return m_http_response_code;
    }

    c_online_file_transfer_upload_async(c_online_file_transfer_upload_async const & other);
    e_async_pending_bool operator()(s_online_file_transfer_upload_parameters const & parameters, s_file_reference * file, c_synchronized_int32 * cancel, c_synchronized_int32 * pause);

private:
    struct s_start_state;
    struct s_resume_state;
    struct s_transfer_state;

    void switch_state(e_state state);
    void exit_state(e_state state);
    void enter_state(e_state state);
    void set_error(e_error error);
    e_async_pending_bool open_file(s_online_file_transfer_upload_parameters const & parameters, s_file_reference * file);
    e_async_pending_bool close_file(s_file_reference * file);
    void start(s_online_file_transfer_upload_parameters const & parameters);
    void resume(s_online_file_transfer_upload_parameters const & parameters);
    void transfer(s_online_file_transfer_upload_parameters const & parameters, s_file_reference * file);

    unsigned char * m_buffer;
    unsigned int m_buffer_size;
    c_http_client * m_http_client;
    e_state m_state;
    e_state m_next_state;
    e_state m_error_state;
    unsigned long m_file_size;
    unsigned __int64 m_server_file_id;
    unsigned long m_start_position;
    float m_progress;
    long m_http_response_code;
    union
    {
        c_opaque_data<s_start_state, 16, 4> m_start;
        c_opaque_data<s_resume_state, 16, 4> m_resume;
        c_opaque_data<s_transfer_state, 3544, 8> m_transfer;
        unsigned __int64 m_state_alignment;
    };
};

struct s_online_file_transfer_download_parameters
{
    s_online_file_transfer_download_parameters(unsigned __int64 user_xuid_in, unsigned __int64 share_id_in, unsigned __int64 server_file_id_in, bool from_auto_queue_in) :
        user_xuid(user_xuid_in),
        share_id(share_id_in),
        server_file_id(server_file_id_in),
        from_auto_queue(from_auto_queue_in)
    {
    }

    unsigned __int64 user_xuid;
    unsigned __int64 share_id;
    unsigned __int64 server_file_id;
    bool from_auto_queue;
};

class c_online_file_transfer_download_with_client_async : public c_online_file_transfer_async_base
{
public:
    enum e_state
    {
        _state_none = -1,
        _state_open_file,
        _state_stage,
        _state_transfer,
        _state_close_file_failed,
        _state_close_file_success,
        k_state_count,
    };

    static bool submit(c_online_file_transfer_download_with_client_async * task, s_online_file_transfer_download_parameters const & parameters, s_file_reference * file_reference, c_synchronized_int32 * cancel, c_synchronized_int32 * pause, c_async_task<e_async_pending_bool> * out_task);
    static char const * get_state_string(e_state state);
    c_online_file_transfer_download_with_client_async(void * buffer, unsigned int buffer_size, c_http_client * http_client);

    e_state get_error_state(void) const
    {
        return m_error_state;
    }
    float get_progress(void) const
    {
        return m_progress;
    }

    c_online_file_transfer_download_with_client_async(c_online_file_transfer_download_with_client_async const & other);
    e_async_pending_bool operator()(s_online_file_transfer_download_parameters const & parameters, s_file_reference * file, c_synchronized_int32 * cancel, c_synchronized_int32 * pause);

private:
    struct s_stage_state;
    struct s_transfer_state;

    void switch_state(e_state state);
    void exit_state(e_state state);
    void enter_state(e_state state);
    void set_error(e_error error);
    e_async_pending_bool open_file(s_file_reference * file);
    e_async_pending_bool close_file(s_file_reference * file);
    void stage(s_online_file_transfer_download_parameters const & parameters);
    void transfer(s_online_file_transfer_download_parameters const & parameters);
    void flush_utility_drive(bool force);

    unsigned char * m_buffer;
    unsigned int m_buffer_size;
    c_http_client * m_http_client;
    e_state m_state;
    e_state m_next_state;
    e_state m_error_state;
    unsigned long m_start_position;
    c_aligned_stored_buffered_file_writer<4096> m_writer;
    float m_progress;
    unsigned long m_last_flush_time;
    unsigned long m_size;
    unsigned long m_full_size;
    c_url_string m_url;
    union
    {
        c_opaque_data<s_stage_state, 16, 4> m_stage;
        c_opaque_data<s_transfer_state, 2836, 8> m_transfer;
        unsigned __int64 m_state_alignment;
    };
};

class c_online_file_transfer_download_with_queue_async : public c_online_file_transfer_async_base
{
public:
    enum e_state
    {
        _state_none = -1,
        _state_open_file,
        _state_stage,
        _state_transfer,
        _state_close_file_failed,
        _state_close_file_success,
        k_state_count,
    };

    static bool submit(c_online_file_transfer_download_with_queue_async * task, s_online_file_transfer_download_parameters const & parameters, s_file_reference * file_reference, c_synchronized_int32 * cancel, c_synchronized_int32 * pause, c_async_task<e_async_pending_bool> * out_task);
    static char const * get_state_string(e_state state);
    c_online_file_transfer_download_with_queue_async(void * buffer, unsigned int buffer_size);

    e_state get_error_state(void) const
    {
        return m_error_state;
    }
    float get_progress(void) const
    {
        return m_progress;
    }

    c_online_file_transfer_download_with_queue_async(c_online_file_transfer_download_with_queue_async const & other);
    e_async_pending_bool operator()(s_online_file_transfer_download_parameters const & parameters, s_file_reference * file, c_synchronized_int32 * cancel, c_synchronized_int32 * pause);

private:
    struct s_stage_state;
    struct s_transfer_state;

    void switch_state(e_state state);
    void exit_state(e_state state);
    void enter_state(e_state state);
    void set_error(e_error error);
    e_async_pending_bool open_file(s_file_reference * file);
    e_async_pending_bool close_file(s_file_reference * file);
    void stage(s_online_file_transfer_download_parameters const & parameters);
    void transfer(s_online_file_transfer_download_parameters const & parameters);
    void flush_utility_drive(bool force);

    unsigned char * m_buffer;
    unsigned int m_buffer_size;
    e_state m_state;
    e_state m_next_state;
    e_state m_error_state;
    c_aligned_stored_buffered_file_writer<4096> m_writer;
    float m_progress;
    unsigned long m_last_flush_time;
    unsigned long m_size;
    unsigned long m_full_size;
    c_url_string m_url;
    union
    {
        c_opaque_data<s_stage_state, 16, 4> m_stage;
        c_opaque_data<s_transfer_state, 4, 4> m_transfer;
    };
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_TRANSFER_TASKS_H__


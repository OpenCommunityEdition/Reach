#ifndef __ONLINE_FILE_TRANSFER_TASKS_H__
#define __ONLINE_FILE_TRANSFER_TASKS_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\async\async_helpers.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\saved_game_file_tasks.h"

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
        _error_none = 0,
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
    unsigned char m_base_data[16];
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
        _state_none = 0,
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

private:
    e_state m_state;
    e_state m_error_state;
    unsigned char m_upload_pad_1C[4];
    unsigned __int64 m_server_file_id;
    unsigned char m_upload_pad_28[4];
    float m_progress;
    long m_http_response_code;
    unsigned char m_upload_data[3600 - 52];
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
        _state_none = 0,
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

private:
    e_state m_state;
    e_state m_error_state;
    unsigned __int64 m_download_align_pad;
    unsigned char m_download_pad_28[4144 - 40];
    float m_progress;
    unsigned char m_download_data[7256 - 4148];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_TRANSFER_TASKS_H__


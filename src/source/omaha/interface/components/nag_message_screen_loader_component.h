#pragma once
#ifndef __NAG_MESSAGE_SCREEN_LOADER_COMPONENT_H__
#define __NAG_MESSAGE_SCREEN_LOADER_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_nag_message.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"

/* ---------- constants */

/* ---------- definitions */

#pragma pack(push, 4)
struct s_nag_message
{
    static unsigned long const k_chunk_type = 'nagm';
    static short const k_chunk_major_version = 1;

    long message_id;
    long message_type;
    long header_byte_count;
    wchar_t header[48];
    long subheader_byte_count;
    wchar_t subheader[48];
    long option_a_byte_count;
    wchar_t option_a[48];
    long option_b_byte_count;
    wchar_t option_b[48];
    long message_byte_count;
    wchar_t message[1024];
    unsigned __int64 offer_id;
    long desired_view_count;
};
#pragma pack(pop)

struct s_user_nag_message_info
{
    unsigned __int64 xuid;
    long last_per_user_message_id;
    long last_global_message_id;
    bool viewed_per_user_message;
    bool viewed_global_message;
};

class c_nag_message_screen_loader_component : public c_cui_object_component
{
public:
    enum e_state
    {
        _state_start_download = 0,
        _state_downloading = 1,
        _state_waiting_to_show = 2,
        _state_showing = 3,
        _state_done = 4,
        k_state_count
    };

    c_nag_message_screen_loader_component(void);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_player_info(c_cui_update_context * update_context);
    void update_global_nag_message(c_cui_update_context * update_context);
    void update_per_user_nag_message(c_cui_update_context * update_context);
    void update_player_profiles(c_cui_update_context * update_context);
    void advance_controller_index(void);

    e_state m_global_state;
    e_state m_per_user_state;
    c_http_blf_simple_downloader<s_nag_message> m_global_downloader;
    c_http_blf_simple_downloader<s_nag_message> m_per_user_downloader;
    s_nag_message const * m_global_message;
    s_nag_message const * m_per_user_message;
    e_controller_index m_per_user_controller_index;
    c_cui_nag_message_screen_reference m_screen_reference;
    s_static_array<s_user_nag_message_info, k_number_of_controllers> m_user_info;
};

/* ---------- prototypes */

/* ---------- globals */

extern bool g_cui_nag_messages_enabled;

/* ---------- public code */

#endif // __NAG_MESSAGE_SCREEN_LOADER_COMPONENT_H__


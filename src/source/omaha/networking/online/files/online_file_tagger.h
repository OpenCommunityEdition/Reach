#ifndef __ONLINE_FILE_TAGGER_H__
#define __ONLINE_FILE_TAGGER_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\online\files\online_file_request.h"
#include "omaha\networking\online\files\online_file_tag.h"

/* ---------- constants */

/* ---------- definitions */

class c_online_file_tagger
{
public:
    c_online_file_tagger(void);

    bool start(void);
    void update(void);
    void reset(void);
    void set_user_xuid(unsigned __int64 user_xuid);
    void set_share_id(unsigned __int64 share_id);
    void set_server_file_id(unsigned __int64 server_file_id);
    void set_tag(s_online_file_tag const * tag);
    unsigned __int64 get_user_xuid(void) const;
    unsigned __int64 get_share_id(void) const;
    unsigned __int64 get_server_file_id(void) const;
    bool is_busy(void) const;
    bool is_complete(void) const;
    bool succeeded(void) const;

private:
    char m_response_buffer[1024]; // 0x0
    c_online_files_transient_request m_request; // 0x400
    unsigned __int64 m_user_xuid; // 0x410
    unsigned __int64 m_share_id; // 0x418
    unsigned __int64 m_server_file_id; // 0x420
    c_online_file_tag m_tag; // 0x428
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_TAGGER_H__


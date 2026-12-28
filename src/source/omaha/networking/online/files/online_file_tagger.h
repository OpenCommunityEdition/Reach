#ifndef __ONLINE_FILE_TAGGER_H__
#define __ONLINE_FILE_TAGGER_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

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

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_tagger.h"

inline c_online_file_tagger::c_online_file_tagger(void) :
    m_request(m_response_buffer, sizeof(m_response_buffer)),
    m_user_xuid(0),
    m_share_id(0),
    m_server_file_id(0)
{
}

inline void c_online_file_tagger::reset(void)
{
    m_request.reset();
}

inline void c_online_file_tagger::set_user_xuid(unsigned __int64 user_xuid)
{
    m_user_xuid = user_xuid;
}

inline void c_online_file_tagger::set_share_id(unsigned __int64 share_id)
{
    m_share_id = share_id;
}

inline void c_online_file_tagger::set_server_file_id(unsigned __int64 server_file_id)
{
    m_server_file_id = server_file_id;
}

inline void c_online_file_tagger::set_tag(s_online_file_tag const * tag)
{
    assert_tag_debug_untracked_jul_11_2011(37, tag);
    m_tag = *tag;
}

inline unsigned __int64 c_online_file_tagger::get_user_xuid(void) const
{
    return m_user_xuid;
}

inline unsigned __int64 c_online_file_tagger::get_share_id(void) const
{
    return m_share_id;
}

inline unsigned __int64 c_online_file_tagger::get_server_file_id(void) const
{
    return m_server_file_id;
}

inline bool c_online_file_tagger::is_busy(void) const
{
    return m_request.is_busy();
}

inline bool c_online_file_tagger::is_complete(void) const
{
    return m_request.is_complete();
}

inline bool c_online_file_tagger::succeeded(void) const
{
    return m_request.succeeded();
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ONLINE_FILE_TAGGER_H__


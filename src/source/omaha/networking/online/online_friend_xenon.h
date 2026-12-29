#pragma once
#ifndef __ONLINE_FRIEND_XENON_H__
#define __ONLINE_FRIEND_XENON_H__

/* ---------- headers */

#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_find_a_friend
{
    _find_a_friend_in_progress = 0,
    _find_a_friend_found = 1,
    _find_a_friend_not_found = 2,
    k_find_a_friend_count
};

enum
{
    k_maximum_online_friends = 100,
    k_find_a_friend_max_results = 20,
    k_our_title_id = 0x4D53085B,
};

/* ---------- definitions */

struct s_transport_secure_identifier;

// same layout as XONLINE_FRIEND
#pragma pack(push, 4)
struct s_online_friend
{
    unsigned __int64 xuid; // 0x0
    char gamertag[16]; // 0x8
    unsigned long friend_state; // 0x18
    unsigned char session_id[8]; // 0x1C
    unsigned long title_id; // 0x24
    unsigned long user_time[2]; // 0x28
    unsigned char invite_session_id[8]; // 0x30
    unsigned long game_invite_time[2]; // 0x38
    unsigned long rich_presence_length; // 0x40
    wchar_t rich_presence[64]; // 0x44
}; // 0xC4
#pragma pack(pop)

class c_online_friends_enumerate_task :
    public c_overlapped_task
{
public:
    c_online_friends_enumerate_task(char const * file, long line);
    c_online_friends_enumerate_task(void);
    virtual ~c_online_friends_enumerate_task(void);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * overlapped);
    virtual void success(unsigned long return_result);
    virtual void complete(void);
    virtual void reset(void);
    virtual bool is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);

    void initialize(e_controller_index controller_index);
    s_online_friend * get_friend_absolute_index(long absolute_index, s_online_friend * your_friend);
    bool get_friend(s_online_friend * target_friend, unsigned __int64 friend_xuid);

    e_controller_index get_controller_index(void) const
    {
        return m_controller_index;
    }

    unsigned long get_friends_count(void) const
    {
        return m_friend_count;
    }

private:
    void cleanup(void);

    e_controller_index m_controller_index;
    void * m_enumeration_handle;
    s_online_friend m_overlapped_results_buffer[k_maximum_online_friends];
    unsigned long m_friend_count;
};

#ifdef _XBOX_H_
#pragma pack(push, 1)
struct s_online_friend_packed_header
{
    bool active;
    bool joinable_search;
    bool friend_not_found;
    s_online_friend friend_buffer[k_find_a_friend_max_results];
};
#pragma pack(pop)

struct s_online_friend_globals : public s_online_friend_packed_header
{
    unsigned long friend_count;
    unsigned long next_friend_index;
    e_controller_index current_controller_index;
    bool enumerating;
    void * enumerator_handle;
    XOVERLAPPED overlapped;
};
#endif

/* ---------- prototypes */

extern void online_cancel_find_a_friend(bool wait_for_completion);
extern e_find_a_friend online_find_friend(char const * friend_name, unsigned __int64 * out_friend_xuid, s_transport_secure_identifier * out_session_id);
extern e_find_a_friend online_find_next_joinable_friend(unsigned __int64 * out_friend_xuid, s_transport_secure_identifier * out_session_id);

extern bool online_friend_is_actual_friend(s_online_friend const * your_friend);
extern void online_friend_update(void);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FRIEND_XENON_H__

#pragma once
#ifndef __ONLINE_PRESENCE_XENON_H__
#define __ONLINE_PRESENCE_XENON_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

enum
{
    k_maximum_online_presence_players = 101,
    k_online_presence_rich_presence_length = 64,
};

/* ---------- definitions */

// the title's view of XONLINE_PRESENCE
#pragma pack(push, 4)
struct s_online_presence
{
    unsigned __int64 xuid;
    unsigned long state_flags;
    unsigned char session_id[8];
    unsigned long title_id;
    unsigned long user_time[2];
    unsigned long rich_presence_length;
    wchar_t rich_presence[k_online_presence_rich_presence_length];
};
#pragma pack(pop)

class c_online_presence_enumerate_task : public c_overlapped_task
{
public:
    c_online_presence_enumerate_task(char const * file, long line);
    c_online_presence_enumerate_task(void);
    virtual ~c_online_presence_enumerate_task(void);
    void initialize(e_controller_index controller_index, long target_player_count, unsigned __int64 const * target_players);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * overlapped);
    virtual void success(unsigned long return_result);
    virtual void complete(void);
    virtual void reset(void);
    virtual bool is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    s_online_presence * get_player_presence(long player_absolute_index, s_online_presence * online_presence);

    e_controller_index get_controller_index(void) const
    {
        return m_controller_index;
    }

    unsigned long get_player_count(void) const
    {
        return m_player_count;
    }

private:
    void cleanup(void);

    e_controller_index m_controller_index;
    void * m_enumeration_handle;
    long m_target_player_count;
    unsigned __int64 m_target_players[k_maximum_online_presence_players];
    s_online_presence m_player_presence[k_maximum_online_presence_players];
    unsigned long m_player_count;
};

/* ---------- prototypes */

extern bool online_presence_initialize(long maximum_player_count);
extern bool online_presence_subscribe(e_controller_index controller_index, long player_count, unsigned __int64 const * players);
extern bool online_presence_unsubscribe(e_controller_index controller_index, long player_count, unsigned __int64 const * players);
extern bool online_presence_is_online(s_online_presence const * online_presence);
extern bool online_presence_is_playing(s_online_presence const * online_presence);
extern bool online_presence_has_voice(s_online_presence const * online_presence);
extern bool online_presence_is_joinable(s_online_presence const * online_presence);
extern bool online_presence_is_joinable_friends_only(s_online_presence const * online_presence);
extern bool online_presence_has_sent_invite(s_online_presence const * online_presence);
extern bool online_presence_has_received_invite(s_online_presence const * online_presence);
extern bool online_presence_has_accepted_invite(s_online_presence const * online_presence);
extern bool online_presence_has_rejected_invite(s_online_presence const * online_presence);
extern bool online_presence_has_sent_friend_request(s_online_presence const * online_presence);
extern bool online_presence_has_received_friend_request(s_online_presence const * online_presence);
extern bool online_presence_is_online_away(s_online_presence const * online_presence);
extern bool online_presence_is_online_busy(s_online_presence const * online_presence);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_PRESENCE_XENON_H__


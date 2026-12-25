#pragma once
#ifndef __ONLINE_SESSION_XENON_H__
#define __ONLINE_SESSION_XENON_H__

/* ---------- headers */

#include <xtl.h>
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum
{
    k_online_session_max_player_count = 16,
    k_xsession_maximum_member_count = 32
};

enum e_online_session_flags
{
    _online_session_create_as_host_bit = 0,
    _online_session_uses_presence_bit,
    _online_session_uses_stats_bit,
    _online_session_uses_matchmaking_bit,
    _online_session_uses_arbitration_bit,
    _online_session_multiplayer_bit,
    _online_session_invites_disabled_bit,
    _online_session_join_via_presence_disabled_bit,
    _online_session_join_in_progress_disabled_bit,
    _online_session_join_via_presence_friends_only_bit,
    k_online_session_flags_count
};

enum e_online_session_player_flags
{
    _online_session_player_valid_bit = 0,
    _online_session_player_occupies_private_slot_bit,
    _online_session_player_is_online_enabled_bit,
    k_online_session_player_flags_count
};

/* ---------- definitions */

typedef c_flags_no_init<e_online_session_flags, unsigned short, k_online_session_flags_count> c_online_session_flags;
typedef c_flags_no_init<e_online_session_player_flags, unsigned short, k_online_session_player_flags_count> c_online_session_player_flags;
typedef void (*managed_session_overlapped_completion_routine)(long managed_session_index, bool success, unsigned long return_result);

struct s_online_session_player
{
    c_online_session_player_flags flags; // 0x0
    unsigned __int64 xuid; // 0x8
};

struct s_online_session
{
    e_controller_index controller_index; // 0x0
    c_online_session_flags flags; // 0x4
    long public_slot_count; // 0x8
    long private_slot_count; // 0xC
    s_transport_session_description session_description; // 0x10
    unsigned __int64 nonce; // 0x50
    void * handle; // 0x58
    s_online_session_player players[k_online_session_max_player_count]; // 0x60
};

// XSessionGetDetails writes the member list straight after the details
struct s_xsession_full_details
{
    XSESSION_LOCAL_DETAILS details; // 0x0
    XSESSION_MEMBER members[k_xsession_maximum_member_count]; // 0x80
};

class c_managed_session_overlapped_task :
    public c_overlapped_task
{
public:
    enum e_overlapped_task
    {
        _process_create = 0,
        _process_delete,
        _process_session_host_migrate,
        _process_modify,
        _process_add_players,
        _process_remove_players,
        _process_start,
        _process_end
    };

    c_managed_session_overlapped_task(void);
    c_managed_session_overlapped_task(char const * file, long line);
    virtual ~c_managed_session_overlapped_task(void);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);
    virtual void success(unsigned long return_result);
    virtual void failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    virtual void complete(void);

    void process_create(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session, c_online_session_flags mask);
    void process_delete(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session);
    void process_session_host_migrate(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session, bool is_host, s_transport_session_description * host_migration_description);
    void process_modify(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session, s_online_session * desired_session, s_online_session * actual_session);
    void process_add_players(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session, unsigned __int64 const * player_xuids, bool const * online_enabled, bool const * private_slots, long player_count);
    void process_remove_players(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session, unsigned __int64 const * player_xuids, bool const * online_enabled, long player_count);
    static bool process_modify_immediately(s_online_session * desired_session, s_online_session * actual_session);
    bool process_add_players_immediately(s_online_session * session, unsigned __int64 const * player_xuids, bool const * online_enabled, bool const * private_slots, long player_count);
    bool process_remove_players_immediately(s_online_session * session, unsigned __int64 const * player_xuids, bool const * online_enabled, long player_count);
    void process_game_start(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session);
    void process_game_end(long managed_session_index, managed_session_overlapped_completion_routine completion_routine, s_online_session * session);

protected:
    void filter_local_users(long player_count, unsigned __int64 const * players, bool const * online_enabled, bool const * private_slots);

    e_overlapped_task m_overlapped_task; // 0x18
    s_online_session * m_session; // 0x1C
    s_online_session * m_desired_session; // 0x20
    s_online_session * m_actual_session; // 0x24
    long m_managed_session_index; // 0x28
    managed_session_overlapped_completion_routine m_completion_routine; // 0x2C
    bool m_result; // 0x30
    long m_return_result; // 0x34
    c_online_session_flags m_mask; // 0x38
    bool m_is_host; // 0x3A
    s_transport_session_description * m_host_migration_description; // 0x3C
    long m_player_count; // 0x40
    unsigned __int64 m_player_xuids[k_online_session_max_player_count]; // 0x48
    int m_private_slots[k_online_session_max_player_count]; // 0xC8
};

/* ---------- prototypes */

extern void calculate_slot_counts_for_session(s_online_session const * session, long wanted_private_slot_count, long wanted_public_slot_count, long * private_slot_count, long * public_slot_count);
extern unsigned long calculate_slot_counts(s_online_session const * desired_session, s_online_session * actual_session, long * private_slot_count, long * public_slot_count);
extern unsigned long build_xsession_flags_from_online_session_flags(c_online_session_flags flags);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_SESSION_XENON_H__


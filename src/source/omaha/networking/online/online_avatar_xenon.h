#pragma once
#ifndef __ONLINE_AVATAR_XENON_H__
#define __ONLINE_AVATAR_XENON_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_online_avatar_award
{
    _online_avatar_award_0 = 0,
    _online_avatar_award_1 = 1,
    _online_avatar_award_2 = 2,
    _online_avatar_award_3 = 3,
    _online_avatar_award_4 = 4,

    k_online_avatar_award_count
};

enum
{
    k_online_avatar_max_awards_per_grant = 4,
};

/* ---------- definitions */

struct s_avatar_award
{
    unsigned long user_index;
    unsigned long award_id;
};

struct s_online_avatar_award
{
    c_enum_no_init<e_controller_index, short, k_no_controller, k_any_controller> controller_index;
    e_online_avatar_award award;
};

struct s_online_avatar_award_list
{
    long count;
    s_static_array<s_online_avatar_award, k_online_avatar_max_awards_per_grant> awards;
};

class c_avatar_award_overlapped_task :
    public c_overlapped_task
{
public:
    c_avatar_award_overlapped_task(char const * file, long line);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);

    void initialize(long count, s_avatar_award const * awards);

private:
    long m_award_count;
    s_static_array<s_avatar_award, k_online_avatar_max_awards_per_grant> m_awards;
};

struct s_online_avatar_globals
{
    c_avatar_award_overlapped_task * avatar_award_task;
};

/* ---------- prototypes */

extern void online_avatar_initialize(void);
extern void online_avatar_dispose(void);
extern void online_avatar_update(void);
extern bool online_avatar_award_grant_in_progress(void);
extern bool online_avatar_award_grant(s_online_avatar_award_list const * award_list);
extern unsigned long online_avatar_get_award_id(e_online_avatar_award award);

/* ---------- globals */

extern s_online_avatar_globals online_avatar_globals;

/* ---------- public code */

#endif // __ONLINE_AVATAR_XENON_H__

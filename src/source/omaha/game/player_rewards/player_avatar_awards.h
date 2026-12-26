#pragma once
#ifndef __PLAYER_AVATAR_AWARDS_H__
#define __PLAYER_AVATAR_AWARDS_H__

/* ---------- headers */

#include "omaha\interface\c_controller.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_online_avatar_award
{
    k_online_avatar_award_none = -1,
    k_online_avatar_award_count = 5
};

/* ---------- definitions */

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_controller_index;

struct s_online_avatar_award
{
    c_controller_index controller;
    e_online_avatar_award award;
};

struct s_online_avatar_award_list
{
    long count;
    s_static_array<s_online_avatar_award, 4> awards;
};

struct s_single_avatar_award_definition
{
    long name;
    e_online_avatar_award award;
};

struct s_avatar_awards
{
    s_tag_block awards;
};

class c_player_avatar_award_controller_monitor :
    public c_controller_monitor
{
public:
    virtual bool controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
    virtual void handle_controller_sign_in(e_controller_index controller_index);
    virtual void handle_controller_sign_out(e_controller_index controller_index);
};

struct s_player_avatar_award_controller_state
{
    c_flags<e_online_avatar_award, unsigned char, k_online_avatar_award_count> pending_awards;
    c_flags<e_online_avatar_award, unsigned char, k_online_avatar_award_count> granted_awards;
};

struct s_player_avatar_award_globals
{
    c_player_avatar_award_controller_monitor controller_monitor;
    s_static_array<s_player_avatar_award_controller_state, k_number_of_controllers> controllers;
    bool initialized;
};

/* ---------- prototypes */

extern void player_avatar_awards_initialize(void);
extern void player_avatar_awards_dispose(void);
extern void player_avatar_awards_update(void);
extern bool player_avatar_awards_add_award_to_list(c_controller_index controller_index, e_online_avatar_award award, s_online_avatar_award_list * award_list_in_out);
extern e_online_avatar_award avatar_award_get_by_name(long name);
extern s_single_avatar_award_definition * game_avatar_awards_find_award_by_name(long name);
extern void player_avatar_award_initialize_controller_state(c_controller_index controller_index);

extern bool online_avatar_award_grant_in_progress(void);
extern bool online_avatar_award_grant(s_online_avatar_award_list const * award_list);

extern void player_avatar_awards_grant_by_name(long player_index, long avatar_award_name);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_AVATAR_AWARDS_H__


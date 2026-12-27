#pragma once
#ifndef __FRIEND_LEADERBOARD_DATA_COMPONENT_H__
#define __FRIEND_LEADERBOARD_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_friends_leaderboard.h"

/* ---------- constants */

/* ---------- definitions */

class c_friend_leaderboard_data_component :
    public c_cui_object_component
{
public:
    c_friend_leaderboard_data_component(void);
    c_friend_leaderboard_data_component(c_friend_leaderboard_data_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const;
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
    char const * get_player_name(void) const;
    long get_score(void) const;
    bool is_valid(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    e_controller_index m_controller_index;
    s_network_friends_leaderboard_friend_score m_friend_score;
    bool m_is_valid;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FRIEND_LEADERBOARD_DATA_COMPONENT_H__


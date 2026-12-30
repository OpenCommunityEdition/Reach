#pragma once
#ifndef __PLAYER_REWARDS_UPDATE_AUTO_BUY_COMPONENT_H__
#define __PLAYER_REWARDS_UPDATE_AUTO_BUY_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_rewards_update_auto_buy_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;

    c_player_rewards_update_auto_buy_component(void);
    c_player_rewards_update_auto_buy_component(c_player_rewards_update_auto_buy_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const
    {
        return t_controller_index_enum(m_driving_controller_index);
    }

    void set_driving_controller_index(t_controller_index_enum driving_controller_index)
    {
        m_driving_controller_index = driving_controller_index;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    e_controller_index m_driving_controller_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_REWARDS_UPDATE_AUTO_BUY_COMPONENT_H__



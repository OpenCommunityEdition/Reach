#pragma once
#ifndef __ACTIVE_CHALLENGE_DETAILS_LIST_DATA_COMPONENT_H__
#define __ACTIVE_CHALLENGE_DETAILS_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_mode_definitions.h"
#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
typedef c_enum<e_game_type, char, _game_type_campaign, k_game_type_count> t_game_type_enum;
typedef c_enum<e_game_activity_type, char, _game_activity_type_custom_game, k_game_activity_type_count> t_game_activity_type_enum;
typedef c_enum<e_game_skulls, char, NONE, k_game_skulls_count> t_game_skull_enum;

class c_active_challenge_details_list_data_component :
    public c_cui_object_component
{
public:
    c_active_challenge_details_list_data_component(void);

    t_controller_index_enum get_driving_controller_index(void) const
    {
        return t_controller_index_enum(m_driving_controller_index);
    }

    void set_driving_controller_index(t_controller_index_enum controller_index)
    {
        m_driving_controller_index = controller_index;
    }

    long get_challenge_index(void) const
    {
        return m_challenge_index;
    }

    void set_challenge_index(long challenge_index)
    {
        m_challenge_index = challenge_index;
    }

    long get_game_type_count(void) const
    {
        return m_game_type_count;
    }

    t_game_type_enum get_game_type(long index) const
    {
        return m_game_types[index];
    }

    long get_game_activity_type_count(void) const
    {
        return m_game_activity_type_count;
    }

    t_game_activity_type_enum get_game_activity_type(long index) const
    {
        return m_game_activity_types[index];
    }

    long get_skull_count(void) const
    {
        return m_skull_count;
    }

    t_game_skull_enum get_skull_type(long index) const
    {
        return m_skulls[index];
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    e_controller_index m_driving_controller_index;
    long m_challenge_index;
    long m_game_type_count;
    long m_game_activity_type_count;
    long m_skull_count;
    s_static_array<t_game_type_enum, k_game_type_count> m_game_types;
    s_static_array<t_game_activity_type_enum, k_game_activity_type_count> m_game_activity_types;
    s_static_array<t_game_skull_enum, k_game_skulls_count> m_skulls;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ACTIVE_CHALLENGE_DETAILS_LIST_DATA_COMPONENT_H__

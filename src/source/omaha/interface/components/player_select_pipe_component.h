#pragma once
#ifndef __PLAYER_SELECT_PIPE_COMPONENT_H__
#define __PLAYER_SELECT_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_screen_pipe.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

class c_player_select_pipe : public c_cui_screen_pipe
{
public:
    c_player_select_pipe(void);
    c_player_select_pipe(s_player_identifier player_identifier, s_player_configuration const * player_configuration);

    s_player_identifier get_player_identifier(void) const
    {
        return m_player_identifier;
    }

    void set_player_identifier(s_player_identifier player_identifier)
    {
        m_player_identifier = player_identifier;
    }

    s_player_configuration const * get_player_configuration(void) const
    {
        return &m_player_configuration;
    }

    void set_player_configuration(s_player_configuration const * player_configuration)
    {
        if (player_configuration != NULL)
        {
            memcpy(&m_player_configuration, player_configuration, sizeof(m_player_configuration));
        }
    }

    long get_player_index(void) const
    {
        return m_player_index;
    }

    void set_player_index(long player_index)
    {
        m_player_index = player_index;
    }

    long get_player_count(void) const
    {
        return m_player_count;
    }

    void set_player_count(long player_count)
    {
        m_player_count = player_count;
    }

    c_cui_input_event * get_input_event(void)
    {
        return &m_input_event;
    }

    long get_system_link_available_squad_index(void) const
    {
        return m_system_link_available_squad_index;
    }

    void set_system_link_available_squad_index(long system_link_available_squad_index)
    {
        m_system_link_available_squad_index = system_link_available_squad_index;
    }

    long get_network_active_roster_absolute_player_index(void) const
    {
        return m_network_active_roster_absolute_player_index;
    }

    void set_network_active_roster_absolute_player_index(long network_active_roster_absolute_player_index)
    {
        m_network_active_roster_absolute_player_index = network_active_roster_absolute_player_index;
    }

private:
    s_player_identifier m_player_identifier;
    s_player_configuration m_player_configuration;
    long m_player_index;
    long m_player_count;
    c_cui_input_event m_input_event;
    long m_system_link_available_squad_index;
    long m_network_active_roster_absolute_player_index;
};

class c_player_select_pipe_component : public c_screen_pipe_component
{
public:
    c_player_select_pipe_component(void);
    c_player_select_pipe_component(c_player_select_pipe_component const & other);

    c_player_select_pipe * get_pipe(void) const
    {
        return static_cast<c_player_select_pipe *>(c_screen_pipe_component::get_pipe());
    }

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_SELECT_PIPE_COMPONENT_H__


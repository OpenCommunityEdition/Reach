#pragma once
#ifndef __PLAYER_SELECT_PIPE_COMPONENT_H__
#define __PLAYER_SELECT_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_screen_pipe.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_select_pipe : public c_cui_screen_pipe
{
public:
    c_player_select_pipe(void);
    c_player_select_pipe(s_player_identifier player_identifier, s_player_configuration const * player_configuration);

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

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_SELECT_PIPE_COMPONENT_H__


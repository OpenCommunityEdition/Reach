#pragma once
#ifndef __PLAYER_SELECT_PIPE_WRITER_COMPONENT_H__
#define __PLAYER_SELECT_PIPE_WRITER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_input_event_component;
class c_player_select_pipe;
struct s_player_configuration;
struct s_player_identifier;

class c_player_select_pipe_writer_component :
    public c_screen_pipe_client_component
{
public:
    c_player_select_pipe_writer_component(void);
    c_player_select_pipe_writer_component(c_player_select_pipe_writer_component const & other);

    c_player_select_pipe * get_pipe(void) const;
    bool get_player_identifier(s_player_identifier * out_player_identifier) const;
    bool set_player_identifier(s_player_identifier player_identifier);
    bool get_player_configuration(s_player_configuration const ** out_player_configuration) const;
    bool set_player_configuration(s_player_configuration const * player_configuration);
    bool get_player_index(long * out_player_index) const;
    bool set_player_index(long player_index);
    bool get_player_count(long * out_player_count) const;
    bool set_player_count(long player_count);
    c_input_event_component * get_input_event_component(void) const;
    bool set_input_event_component(c_input_event_component * input_event_component);
    bool get_system_link_available_squad_index(long * out_system_link_available_squad_index) const;
    bool set_system_link_available_squad_index(long system_link_available_squad_index);
    bool get_network_active_roster_absolute_player_index(long * out_network_active_roster_absolute_player_index) const;
    bool set_network_active_roster_absolute_player_index(long network_active_roster_absolute_player_index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_SELECT_PIPE_WRITER_COMPONENT_H__


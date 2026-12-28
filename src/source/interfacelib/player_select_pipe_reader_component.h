#pragma once
#ifndef __PLAYER_SELECT_PIPE_READER_COMPONENT_H__
#define __PLAYER_SELECT_PIPE_READER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_input_event_component;
class c_player_select_pipe;
struct s_player_configuration;
struct s_player_identifier;

class c_player_select_pipe_reader_component :
    public c_screen_pipe_client_component
{
public:
    c_player_select_pipe_reader_component(void);
    c_player_select_pipe_reader_component(c_player_select_pipe_reader_component const & other);
    virtual ~c_player_select_pipe_reader_component(void);

    c_player_select_pipe * get_pipe(void) const;
    bool get_player_identifier(s_player_identifier * out_player_identifier) const;
    bool get_player_configuration(s_player_configuration const ** out_player_configuration) const;
    bool get_player_xuid(unsigned __int64 * out_player_xuid) const;
    bool get_player_index(long * out_player_index) const;
    bool get_player_count(long * out_player_count) const;
    c_input_event_component * get_input_event_component(void) const;
    bool get_system_link_available_squad_index(long * out_system_link_available_squad_index) const;
    bool get_network_active_roster_absolute_player_index(long * out_network_active_roster_absolute_player_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void destroy_input_event_component(void);

    c_input_event_component * m_input_event_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_SELECT_PIPE_READER_COMPONENT_H__


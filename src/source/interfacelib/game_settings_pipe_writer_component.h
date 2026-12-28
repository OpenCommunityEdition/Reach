#pragma once
#ifndef __GAME_SETTINGS_PIPE_WRITER_COMPONENT_H__
#define __GAME_SETTINGS_PIPE_WRITER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_settings_pipe;

class c_game_settings_pipe_writer_component :
    public c_screen_pipe_client_component
{
public:
    c_game_settings_pipe_writer_component(void);

    long get_current_submenu_category(void) const;
    void set_current_submenu_category(long submenu_category);
    long get_current_template_category(void) const;
    void set_current_template_category(long template_category);
    long get_current_option_index(void) const;
    void set_current_option_index(long option_index);
    long get_next_submenu_category(void) const;
    void set_next_submenu_category(long submenu_category);
    long get_next_template_category(void) const;
    void set_next_template_category(long template_category);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    c_game_settings_pipe * get_game_settings_pipe(void) const;

private:
    long m_current_stack_index;
    long m_next_stack_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SETTINGS_PIPE_WRITER_COMPONENT_H__


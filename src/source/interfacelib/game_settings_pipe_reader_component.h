#pragma once
#ifndef __GAME_SETTINGS_PIPE_READER_COMPONENT_H__
#define __GAME_SETTINGS_PIPE_READER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_settings_pipe;

class c_game_settings_pipe_reader_component :
    public c_screen_pipe_client_component
{
public:
    c_game_settings_pipe_reader_component(void);
    c_game_settings_pipe_reader_component(c_game_settings_pipe_reader_component const & other);

    long get_current_submenu_category(void) const;
    long get_current_template_category(void) const;
    long get_current_option_index(void) const;
    bool is_top_level_menu(void) const;
    wchar_t const * get_game_variant_name(void) const;
    wchar_t const * get_game_variant_description(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    c_game_settings_pipe const * get_game_settings_pipe(void) const;

private:
    long m_stack_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SETTINGS_PIPE_READER_COMPONENT_H__


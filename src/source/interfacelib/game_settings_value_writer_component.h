#pragma once
#ifndef __GAME_SETTINGS_VALUE_WRITER_COMPONENT_H__
#define __GAME_SETTINGS_VALUE_WRITER_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_screen_pipe_component;

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> t_controller_index_enum;

class c_game_settings_value_writer_component :
    public c_cui_object_component
{
public:
    c_game_settings_value_writer_component(void);
    c_game_settings_value_writer_component(c_game_settings_value_writer_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum controller_index);
    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);
    long get_current_submenu_category(void) const;
    void set_current_submenu_category(long submenu_category);
    long get_current_template_category(void) const;
    void set_current_template_category(long template_category);
    long get_current_option_index(void) const;
    void set_current_option_index(long option_index);
    long get_current_value_index(void) const;
    void set_current_value_index(long value_index);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_value(void);

    long m_current_submenu_category;
    long m_current_template_category;
    long m_current_option_index;
    long m_current_value_index;
    e_controller_index m_driving_controller_index;
    c_screen_pipe_component * m_pipe_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SETTINGS_VALUE_WRITER_COMPONENT_H__



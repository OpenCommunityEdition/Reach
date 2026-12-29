#pragma once
#ifndef __SCREEN_LOADER_COMPONENT_H__
#define __SCREEN_LOADER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_event_component;
class c_screen_pipe_component;

class c_screen_loader_component :
    public c_event_handler_component
{
public:
    c_screen_loader_component(void);

    s_tag_reference const * get_screen_reference(void) const
    {
        return &m_screen_reference;
    }
    bool set_screen_reference(s_tag_reference const * screen_reference);

    c_cui_string_id get_screen_name(void) const
    {
        return c_cui_string_id(m_screen_name);
    }
    void set_screen_name(c_cui_string_id screen_name)
    {
        m_screen_name = screen_name;
    }

    c_cui_string_id get_transition_in_animation_name(void) const
    {
        return c_cui_string_id(m_transition_in_animation_name);
    }
    void set_transition_in_animation_name(c_cui_string_id animation_name)
    {
        m_transition_in_animation_name = animation_name;
    }

    bool get_close_screen(void) const
    {
        return m_close_screen;
    }
    void set_close_screen(bool close_screen)
    {
        m_close_screen = close_screen;
    }

    c_cui_string_id get_transition_out_animation_name(void) const
    {
        return c_cui_string_id(m_transition_out_animation_name);
    }
    void set_transition_out_animation_name(c_cui_string_id animation_name)
    {
        m_transition_out_animation_name = animation_name;
    }

    c_screen_pipe_component * get_screen_pipe(void) const
    {
        return m_screen_pipe;
    }
    void set_screen_pipe(c_screen_pipe_component * screen_pipe)
    {
        m_screen_pipe = screen_pipe;
    }

protected:
    c_screen_loader_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event_component);

private:
    s_tag_reference m_screen_reference;
    long m_screen_name;
    long m_transition_in_animation_name;
    bool m_close_screen;
    long m_transition_out_animation_name;
    c_screen_pipe_component * m_screen_pipe;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SCREEN_LOADER_COMPONENT_H__


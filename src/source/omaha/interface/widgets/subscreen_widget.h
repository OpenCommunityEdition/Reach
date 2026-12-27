#ifndef __SUBSCREEN_WIDGET_H__
#define __SUBSCREEN_WIDGET_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_container_widget.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_screen_widget;
class c_screen_pipe_component;
struct s_tag_reference;

class c_subscreen_widget : public c_cui_container_widget
{
public:
    virtual ~c_subscreen_widget(void);

    c_cui_screen_widget * get_active_subscreen(void) const;
    c_screen_pipe_component * get_screen_pipe(void) const;
    bool load_subscreen(
        c_cui_update_context * update_context,
        s_tag_reference const * screen_reference,
        long transition_in_animation_name,
        c_screen_pipe_component * screen_pipe);
    void close_subscreen(long transition_out_animation_name);
    c_cui_string_id get_transition_out_animation_name(void) const
    {
        return c_cui_string_id(m_default_transition_in_animation_name);
    }

    void set_max_subscreen_count(long max_subscreen_count)
    {
        m_max_subscreen_count = (max_subscreen_count < 1) ? 1 : max_subscreen_count;
    }

protected:
    c_subscreen_widget(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table);

    virtual bool do_is_focusable(void) const;
    virtual bool do_dispatch_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event);
    virtual void do_render(c_cui_render_context * render_context) const;
    virtual bool do_load_subscreen(
        c_cui_update_context * update_context,
        s_tag_reference const * screen_reference,
        long transition_in_animation_name,
        c_screen_pipe_component * screen_pipe);
    virtual void do_set_subscreen(c_cui_screen_widget * subscreen);

    void update_subscreens(c_cui_update_context * update_context);
    void update_focus(c_cui_update_context * update_context);

private:
    c_screen_pipe_component * m_screen_pipe;
    c_cui_screen_widget * m_active_subscreen;
    long m_max_subscreen_count;
    long m_default_transition_in_animation_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SUBSCREEN_WIDGET_H__


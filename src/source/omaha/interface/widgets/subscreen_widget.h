#ifndef __SUBSCREEN_WIDGET_H__
#define __SUBSCREEN_WIDGET_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_container_widget.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_screen_widget;
class c_screen_pipe_component;
struct s_tag_reference;
struct s_cui_screen_parameters;

class c_subscreen_widget : public c_cui_container_widget
{
public:

    c_cui_screen_widget * get_active_subscreen(void) const;
    c_cui_screen_widget * get_subscreen(void) const;
    c_screen_pipe_component * get_screen_pipe(void) const;
    void set_screen_pipe(c_screen_pipe_component * screen_pipe);
    long get_max_subscreen_count(void) const;
    c_cui_widget * get_return_focus_to(void) const;
    void set_return_focus_to(c_cui_widget * return_focus_to);
    void set_transition_out_animation_name(c_cui_string_id transition_out_animation_name);
    bool load_subscreen(
        c_cui_update_context * update_context,
        s_tag_reference const * screen_reference,
        long transition_in_animation_name,
        c_screen_pipe_component * screen_pipe);
    void close_subscreen(long transition_out_animation_name);
    void close_subscreen(void);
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
    void get_subscreen_parameters(c_cui_update_context * update_context, long transition_in_animation_name, s_cui_screen_parameters * out_screen_parameters) const;
    c_cui_screen_widget * load_subscreen(c_cui_update_context * update_context, long screen_tag_index, s_cui_screen_parameters const * screen_parameters) const;
    void set_subscreen(c_cui_screen_widget * subscreen);

private:
    c_screen_pipe_component * m_screen_pipe;
    c_cui_screen_widget * m_active_subscreen;
    long m_max_subscreen_count;
    long m_default_transition_in_animation_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_screen_pipe_component * c_subscreen_widget::get_screen_pipe(void) const
{
    return m_screen_pipe;
}

inline bool c_subscreen_widget::load_subscreen(
    c_cui_update_context * update_context,
    s_tag_reference const * screen_reference,
    long transition_in_animation_name,
    c_screen_pipe_component * screen_pipe)
{
    assert_decomp(update_context, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/widgets/subscreen_widget.h", 91);
    assert_decomp(screen_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/widgets/subscreen_widget.h", 92);
    assert_decomp(screen_reference->index != NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/widgets/subscreen_widget.h", 93);
    return do_load_subscreen(update_context, screen_reference, transition_in_animation_name, screen_pipe);
}

inline void c_subscreen_widget::set_subscreen(c_cui_screen_widget * subscreen)
{
    assert_decomp(subscreen, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/widgets/subscreen_widget.h", 69);
    do_set_subscreen(subscreen);
}

#endif // __SUBSCREEN_WIDGET_H__


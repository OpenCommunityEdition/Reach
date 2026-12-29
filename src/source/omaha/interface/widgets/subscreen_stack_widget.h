#pragma once
#ifndef __SUBSCREEN_STACK_WIDGET_H__
#define __SUBSCREEN_STACK_WIDGET_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\widgets\subscreen_widget.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_subscreen_stack_widget :
    public c_subscreen_widget
{
public:
    c_subscreen_stack_widget(void);
    c_subscreen_stack_widget(c_subscreen_stack_widget const & other);

    s_tag_reference const * get_initial_screen_reference(void) const;
    bool set_initial_screen_reference(s_tag_reference const * initial_screen_reference);

    c_cui_string_id get_initial_transition_in_animation_name(void) const;
    void set_initial_transition_in_animation_name(c_cui_string_id animation_name);

    c_cui_string_id get_return_transition_in_animation_name(void) const;
    void set_return_transition_in_animation_name(c_cui_string_id animation_name);

protected:
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);
    virtual bool do_load_subscreen(
        c_cui_update_context * update_context,
        s_tag_reference const * screen_reference,
        long transition_in_animation_name,
        c_screen_pipe_component * screen_pipe);

private:
    struct s_stack_entry
    {
        long screen_tag_index;
        long focused_widget_name;
        long return_pipe_name;
        long focused_list_selected_item_index;
    };

    static long const k_stack_size = 16;

    s_tag_reference m_initial_screen_reference;
    long m_initial_transition_in_animation_name;
    long m_return_transition_in_animation_name;
    c_static_stack<s_stack_entry, k_stack_size> m_stack;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SUBSCREEN_STACK_WIDGET_H__


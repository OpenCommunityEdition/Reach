#pragma once
#ifndef __SUBSCREEN_SLIDER_WIDGET_H__
#define __SUBSCREEN_SLIDER_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\widgets\subscreen_widget.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_subscreen_slider_widget : public c_subscreen_widget
{
public:
    c_subscreen_slider_widget(void);

    s_tag_reference const * get_initial_screen_reference(void) const
    {
        return &m_initial_screen_reference;
    }

    bool set_initial_screen_reference(s_tag_reference const * initial_screen_reference);

    c_cui_string_id get_initial_transition_in_animation_name(void) const
    {
        return c_cui_string_id(m_initial_transition_in_animation_name);
    }

    void set_initial_transition_in_animation_name(c_cui_string_id animation_name)
    {
        m_initial_transition_in_animation_name = animation_name;
    }

    c_cui_string_id get_on_slide_left_animation_name(void) const
    {
        return c_cui_string_id(m_on_slide_left_animation_name);
    }

    void set_on_slide_left_animation_name(c_cui_string_id animation_name)
    {
        m_on_slide_left_animation_name = animation_name;
    }

    c_cui_string_id get_on_slide_right_animation_name(void) const
    {
        return c_cui_string_id(m_on_slide_right_animation_name);
    }

    void set_on_slide_right_animation_name(c_cui_string_id animation_name)
    {
        m_on_slide_right_animation_name = animation_name;
    }

protected:
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_set_subscreen(c_cui_screen_widget * subscreen);

private:
    s_tag_reference m_initial_screen_reference;
    long m_initial_transition_in_animation_name;
    long m_on_slide_left_animation_name;
    long m_on_slide_right_animation_name;
    float m_next_subscreen_offset;
    c_cui_screen_widget * m_last_active_subscreen;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SUBSCREEN_SLIDER_WIDGET_H__


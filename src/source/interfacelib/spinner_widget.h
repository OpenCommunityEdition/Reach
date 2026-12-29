#pragma once
#ifndef __SPINNER_WIDGET_H__
#define __SPINNER_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_container_widget.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

enum e_controller_index;
enum e_event_type;
enum e_controller_component;

class c_input_event_component;
class c_spinner_item_widget;

class c_spinner_widget :
    public c_cui_container_widget
{
public:
    enum e_input_mode
    {
        _input_mode_default = 0,
        _input_mode_triggers = 1,
        k_input_mode_count = 2
    };

    enum e_event_flags
    {
        _event_flag_selected = 0,
        _event_flag_next = 1,
        _event_flag_prev = 2,
        k_event_flag_count = 3
    };

    typedef c_enum<e_input_mode, unsigned char, 0, k_input_mode_count, s_default_enum_string_resolver> t_input_mode_enum;

    c_spinner_widget(void);
    c_spinner_widget(c_spinner_widget const & other);
    virtual ~c_spinner_widget(void);

    bool is_tab_input(e_controller_index controller_index);

    bool get_wrap(void) const;
    void set_wrap(bool wrap);
    bool get_selection_changed(void) const;
    long get_item_count(void) const;
    void set_item_count(long item_count);
    bool has_preceding_items(void) const;
    bool has_following_items(void) const;
    long get_initial_selected_item_index(void) const;
    void set_initial_selected_item_index(long index);
    long get_selected_item_index(void) const;
    void set_selected_item_index(long index);
    c_cui_string_id get_selected_item_name(void) const;
    c_input_event_component * get_selected_event(void) const;
    c_cui_widget * get_return_focus_to(void) const;
    void set_return_focus_to(c_cui_widget * widget);
    t_input_mode_enum get_alternate_input_mode(void) const;
    void set_alternate_input_mode(t_input_mode_enum mode);

protected:
    c_spinner_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_spinner_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);

    void set_selection_changed(bool changed);
    void set_item_selected(bool selected);
    bool get_item_selected(void) const;
    bool is_input_next(e_controller_index controller_index, e_event_type event_type, e_controller_component component, short input_value);
    bool is_input_prev(e_controller_index controller_index, e_event_type event_type, e_controller_component component, short input_value);

    virtual bool do_initialize_mode(e_cui_component_mode mode);
    virtual bool do_replicates_descendant(c_cui_component const * descendant) const;
    virtual bool do_is_focusable(void) const;
    virtual bool do_handle_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event);
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_pre_update(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);

    bool initialize_design_mode(void);

private:
    long m_item_count;
    long m_last_bound_element;
    long m_initial_selected_item_index;
    long m_previous_selected_item_index;
    long m_selected_item_index;
    c_spinner_item_widget * m_selected_item_widget;
    long m_alternate_input_mode;
    unsigned long m_last_tab_input_time;
    c_input_event_component * m_selected_event;
    c_flags<e_event_flags, unsigned char, k_event_flag_count, s_default_enum_string_resolver> m_event_flags;
    c_cui_widget * m_return_focus_to;
    c_cui_widget * m_pending_focus_target;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SPINNER_WIDGET_H__

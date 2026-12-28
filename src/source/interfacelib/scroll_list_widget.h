#pragma once
#ifndef __SCROLL_LIST_WIDGET_H__
#define __SCROLL_LIST_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\widgets\list_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_scroll_list_widget :
    public c_list_widget
{
public:
    c_scroll_list_widget(void);
    c_scroll_list_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_scroll_list_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_scroll_list_widget(c_scroll_list_widget const & other);
    virtual ~c_scroll_list_widget(void);

    long get_scroll_lock_time_override(void) const;
    void set_scroll_lock_time_override(long scroll_lock_time_override);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual bool is_scrolling_locked(void);
    virtual bool is_input_next_page(e_event_type event_type, e_controller_component component);
    virtual bool is_input_prev_page(e_event_type event_type, e_controller_component component);
    virtual float get_row_initial_position(void);
    virtual long get_bound_index(long index);
    virtual long get_replicate_count(void);
    virtual void on_top_item_increase(void);
    virtual void on_top_item_decrease(void);
    virtual long get_child_list_item_count(void) const;

private:
    long m_scroll_direction;
    long m_scroll_lock_time_remaining;
    long m_scroll_lock_time_override;
    long m_last_update_milliseconds;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SCROLL_LIST_WIDGET_H__


#pragma once
#ifndef __GRID_LIST_WIDGET_H__
#define __GRID_LIST_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\widgets\list_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_grid_list_widget :
    public c_list_widget
{
    friend class c_mixed_grid_list_widget;
public:
    c_grid_list_widget(void);
    c_grid_list_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_grid_list_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_grid_list_widget(c_grid_list_widget const & other);
    virtual ~c_grid_list_widget(void);

protected:
    virtual bool initialize_simulation_runtime_mode(e_cui_component_mode mode);
    virtual long get_replicate_count(void);
    virtual long get_row_count(void);
    virtual long get_column_count(void);

    bool is_input_next_column(e_event_type event_type, e_controller_component component);
    bool is_input_prev_column(e_event_type event_type, e_controller_component component);

    virtual bool next_column(void);
    virtual bool prev_column(void);
    virtual bool next_row(void);
    virtual bool prev_row(void);
    virtual bool next_page(long page_size);
    virtual bool prev_page(long page_size);
    virtual void update_top_item_index(void);
    virtual bool try_handle_input_item(c_cui_update_context * update_context, c_cui_input_event * input_event);

private:
    long m_row_count;
    long m_column_count;
    float m_column_width;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GRID_LIST_WIDGET_H__


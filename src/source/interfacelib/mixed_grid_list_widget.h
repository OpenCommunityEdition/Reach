#pragma once
#ifndef __MIXED_GRID_LIST_WIDGET_H__
#define __MIXED_GRID_LIST_WIDGET_H__

/* ---------- headers */

#include "interfacelib\grid_list_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_mixed_grid_list_data_base;

class c_mixed_grid_list_widget :
    public c_grid_list_widget
{
public:
    c_mixed_grid_list_widget(void);
    c_mixed_grid_list_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_mixed_grid_list_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_mixed_grid_list_widget(c_mixed_grid_list_widget const & other);

    c_cui_component * get_mixed_grid_list_data(void) const;
    void set_mixed_grid_list_data(c_cui_component * mixed_grid_list_data);

    virtual bool has_items_below_view(void) const;

protected:
    virtual bool next_column(void);
    virtual bool prev_column(void);
    virtual bool next_row(void);
    virtual bool prev_row(void);
    virtual bool next_page(long page_size);
    virtual bool prev_page(long page_size);
    virtual long get_bound_index(long index);
    virtual void update_top_item_index(void);

    long get_prev_row_item_count(long start_item_index) const;
    long get_current_row_item_count(long start_item_index) const;
    long get_next_row_item_count(long start_item_index) const;
    long get_row_item_count(long start_item_index, long step) const;
    long row_column_to_item_index(long row, long column, bool * out_is_exact) const;
    void item_index_to_row_column(long item_index, long * out_row, long * out_column) const;
    void item_index_to_row_column_width(long item_index, long * out_row, long * out_column, long * out_width) const;

private:
    long m_top_row_index; // 0x174
    c_mixed_grid_list_data_base * m_mixed_grid_list_data; // 0x178
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MIXED_GRID_LIST_WIDGET_H__


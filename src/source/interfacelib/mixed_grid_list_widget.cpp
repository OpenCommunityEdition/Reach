/* ---------- headers */

#include "interfacelib\mixed_grid_list_widget.h"

#include "omaha\cseries\cseries.h"
#include "interfacelib\mixed_grid_list_data_base.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"

/* ---------- constants */

enum
{
    k_mixed_grid_list_widget_type_name = 0x001000C0,
    k_mixed_grid_list_widget_type_category = 94,

    k_mixed_grid_list_widget_property_mixed_grid_list_data = 0x000E043F,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_mixed_grid_list_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_grid_list_widget>::get()),
    k_mixed_grid_list_widget_type_name,
    k_mixed_grid_list_widget_type_category,
    cui_component_create<c_mixed_grid_list_widget>,
    cui_component_clone<c_mixed_grid_list_widget>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_mixed_grid_list_widget_properties[] =
{
    {
        {
            k_mixed_grid_list_widget_property_mixed_grid_list_data,
            _cui_property_type_component_ptr,
            1,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_mixed_grid_list_widget,
            c_cui_component *,
            &c_mixed_grid_list_widget::get_mixed_grid_list_data>,
        cui_set_scalar_property_by_value<
            c_mixed_grid_list_widget,
            c_cui_component *,
            &c_mixed_grid_list_widget::set_mixed_grid_list_data>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_mixed_grid_list_widget>::g_instance(
    c_cui_class_property_table<c_list_widget>::get_instance(),
    g_mixed_grid_list_widget_properties,
    1);

/* ---------- public code */

c_mixed_grid_list_widget::c_mixed_grid_list_widget(void) :
    c_grid_list_widget(
        c_cui_class_component_description<c_mixed_grid_list_widget>::get(),
        c_cui_class_property_table<c_mixed_grid_list_widget>::get_instance()),
    m_top_row_index(0),
    m_mixed_grid_list_data(0)
{
}

c_mixed_grid_list_widget::c_mixed_grid_list_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_grid_list_widget(description, property_table),
    m_top_row_index(0),
    m_mixed_grid_list_data(0)
{
}

c_mixed_grid_list_widget::c_mixed_grid_list_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_grid_list_widget(description, property_table, flags),
    m_top_row_index(0),
    m_mixed_grid_list_data(0)
{
}

c_mixed_grid_list_widget::c_mixed_grid_list_widget(c_mixed_grid_list_widget const & other) :
    c_grid_list_widget(other),
    m_top_row_index(0),
    m_mixed_grid_list_data(0)
{
}

c_cui_component * c_mixed_grid_list_widget::get_mixed_grid_list_data(void) const
{
    return m_mixed_grid_list_data;
}

void c_mixed_grid_list_widget::set_mixed_grid_list_data(c_cui_component * mixed_grid_list_data)
{
    if (get_mode() == _cui_component_mode_running)
    {
        m_mixed_grid_list_data = cui_dynamic_cast<c_mixed_grid_list_data_base *>(mixed_grid_list_data);
    }
}

bool c_mixed_grid_list_widget::has_items_below_view(void) const
{
    bool result = false;
    long last_row = NONE;
    if (m_item_count > 0)
    {
        item_index_to_row_column(m_item_count - 1, &last_row, 0);
        result = last_row > m_top_row_index + (m_row_count - 1);
    }
    return result;
}

/* ---------- private code */

bool c_mixed_grid_list_widget::next_column(void)
{
    bool result = false;
    long cur_row = NONE;
    long column = NONE;
    long width = NONE;
    item_index_to_row_column_width(m_selected_item_index, &cur_row, &column, &width);
    if (cur_row != NONE)
    {
        long item_index = row_column_to_item_index(cur_row, column + width, 0);
        if (item_index == NONE)
        {
            if (get_wrap())
            {
                item_index = row_column_to_item_index(cur_row, 0, 0);
            }
            else
            {
                item_index = NONE;
            }
        }
        if (item_index != NONE)
        {
            result = step(item_index - m_selected_item_index, get_wrap());
        }
    }
    return result;
}

bool c_mixed_grid_list_widget::prev_column(void)
{
    bool result = false;
    long cur_row = NONE;
    long column = NONE;
    item_index_to_row_column(m_selected_item_index, &cur_row, &column);
    if (cur_row != NONE)
    {
        long item_index;
        if (column == 0)
        {
            if (get_wrap())
            {
                item_index = row_column_to_item_index(cur_row, m_column_count - 1, 0);
            }
            else
            {
                item_index = NONE;
            }
        }
        else
        {
            item_index = row_column_to_item_index(cur_row, column - 1, 0);
        }
        if (item_index != NONE)
        {
            result = step(item_index - m_selected_item_index, get_wrap());
        }
    }
    return result;
}

bool c_mixed_grid_list_widget::next_row(void)
{
    bool result = false;
    long cur_row_index = NONE;
    long cur_col_index = NONE;
    long end_row_index = NONE;
    item_index_to_row_column(m_selected_item_index, &cur_row_index, &cur_col_index);
    item_index_to_row_column(m_item_count - 1, &end_row_index, 0);
    if (cur_row_index != NONE && end_row_index != NONE)
    {
        long item_index;
        if (cur_row_index == end_row_index)
        {
            if (get_wrap())
            {
                item_index = row_column_to_item_index(0, cur_col_index, 0);
            }
            else
            {
                item_index = NONE;
            }
        }
        else
        {
            do
            {
                item_index = row_column_to_item_index(cur_row_index + 1, cur_col_index, 0);
                cur_col_index--;
            } while (item_index == NONE && cur_col_index != 0);
        }
        if (item_index != NONE)
        {
            result = step(item_index - m_selected_item_index, get_wrap());
        }
    }
    return result;
}

bool c_mixed_grid_list_widget::prev_row(void)
{
    bool result = false;
    long cur_row = NONE;
    long column = NONE;
    item_index_to_row_column(m_selected_item_index, &cur_row, &column);
    if (cur_row != NONE)
    {
        long item_index;
        if (cur_row == 0)
        {
            if (get_wrap())
            {
                long last_row_index = NONE;
                item_index_to_row_column(m_item_count - 1, &last_row_index, 0);
                item_index = row_column_to_item_index(last_row_index, column, 0);
            }
            else
            {
                item_index = NONE;
            }
        }
        else
        {
            do
            {
                item_index = row_column_to_item_index(cur_row - 1, column, 0);
                column--;
            } while (item_index == NONE && column != 0);
        }
        if (item_index != NONE)
        {
            result = step(item_index - m_selected_item_index, get_wrap());
        }
    }
    return result;
}

bool c_mixed_grid_list_widget::next_page(long page_size)
{
    bool result = false;
    long cur_row_index = NONE;
    long cur_col_index = NONE;
    long end_row_index = NONE;
    long last_col = NONE;
    item_index_to_row_column(m_selected_item_index, &cur_row_index, &cur_col_index);
    item_index_to_row_column(m_item_count - 1, &end_row_index, &last_col);
    if (cur_row_index != NONE && end_row_index != NONE)
    {
        long item_index;
        if (cur_row_index != end_row_index)
        {
            if (get_wrap() && cur_row_index + m_row_count > end_row_index)
            {
                item_index = row_column_to_item_index(end_row_index, cur_col_index, 0);
            }
            else
            {
                item_index = row_column_to_item_index(cur_row_index + m_row_count, cur_col_index, 0);
            }
            if (item_index == NONE)
            {
                item_index = m_item_count - 1;
            }
        }
        else if (cur_col_index < last_col)
        {
            item_index = m_item_count - 1;
        }
        else
        {
            item_index = m_item_count;
        }
        if (item_index != NONE)
        {
            result = step(item_index - m_selected_item_index, get_wrap());
        }
    }
    return result;
}

bool c_mixed_grid_list_widget::prev_page(long page_size)
{
    bool result = false;
    long cur_row = NONE;
    long column = NONE;
    item_index_to_row_column(m_selected_item_index, &cur_row, &column);
    if (cur_row != NONE)
    {
        long item_index;
        if (cur_row != 0)
        {
            if (get_wrap() && (cur_row - m_row_count) < 0)
            {
                item_index = row_column_to_item_index(0, column, 0);
            }
            else
            {
                item_index = row_column_to_item_index(cur_row - m_row_count, column, 0);
            }
            if (item_index == NONE)
            {
                item_index = 0;
            }
        }
        else if (column > 0)
        {
            item_index = 0;
        }
        else
        {
            item_index = -2;
        }
        if (item_index != NONE)
        {
            result = step(item_index - m_selected_item_index, get_wrap());
        }
    }
    return result;
}

long c_mixed_grid_list_widget::get_bound_index(long index)
{
    bool is_exact;
    long bound_index = row_column_to_item_index(m_top_row_index + (index / m_column_count), index % m_column_count, &is_exact);
    if (bound_index == NONE)
    {
        bound_index = m_item_count + 1;
    }
    else if (!is_exact)
    {
        bound_index = m_item_count;
    }
    return bound_index;
}

void c_mixed_grid_list_widget::update_top_item_index(void)
{
    long min_row = m_scroll_min_item_index == NONE ? 0 : m_scroll_min_item_index;
    long max_row = m_scroll_max_item_index == NONE ? m_row_count - 1 : m_scroll_max_item_index;
    long top_row = m_top_row_index;
    long selected_row;
    item_index_to_row_column(m_selected_item_index, &selected_row, 0);
    if (selected_row < top_row + min_row)
    {
        top_row = selected_row - min_row;
        on_top_item_decrease();
    }
    else if (selected_row > top_row + max_row)
    {
        top_row = selected_row - max_row;
        on_top_item_increase();
    }
    m_top_row_index = top_row;
    m_top_item_index = row_column_to_item_index(top_row, 0, 0);
}

long c_mixed_grid_list_widget::get_prev_row_item_count(long start_item_index) const
{
    return get_row_item_count(start_item_index, -1);
}

long c_mixed_grid_list_widget::get_current_row_item_count(long start_item_index) const
{
    return get_row_item_count(start_item_index, 1);
}

long c_mixed_grid_list_widget::get_next_row_item_count(long start_item_index) const
{
    long current_row_item_count = get_current_row_item_count(start_item_index);
    return get_row_item_count(start_item_index + current_row_item_count, 1);
}

long c_mixed_grid_list_widget::get_row_item_count(long start_item_index, long step) const
{
    long row_item_count = 0;
    long item_width = 0;
    long total_width = 0;
    bool complete = false;
    do
    {
        if (step < 0)
        {
            start_item_index += step;
        }
        item_width = m_mixed_grid_list_data != 0 ? m_mixed_grid_list_data->get_element_width_units(start_item_index) : NONE;
        if (item_width != NONE)
        {
            total_width += item_width;
            if (total_width <= m_column_count)
            {
                row_item_count++;
            }
            else
            {
                complete = true;
            }
        }
        else
        {
            complete = true;
        }
        if (step > 0)
        {
            start_item_index += step;
        }
    } while (!complete);
    return row_item_count;
}

long c_mixed_grid_list_widget::row_column_to_item_index(long row, long column, bool * out_is_exact) const
{
    long result = NONE;
    long index = 0;
    long row_item_count;
    if (out_is_exact != 0)
    {
        *out_is_exact = false;
    }
    if (m_mixed_grid_list_data != 0)
    {
        for (long item_index = 0; index < m_item_count; item_index++)
        {
            row_item_count = get_current_row_item_count(index);
            if (row == item_index)
            {
                long col;
                long col_idx = 0;
                for (long i = index; i < index + row_item_count; i++)
                {
                    col = m_mixed_grid_list_data != 0 ? m_mixed_grid_list_data->get_element_width_units(i) : 1;
                    if (column < col_idx + col)
                    {
                        if (out_is_exact != 0)
                        {
                            *out_is_exact = (col_idx == column);
                        }
                        result = i;
                        break;
                    }
                    col_idx += col;
                }
                break;
            }
            index += row_item_count;
        }
    }
    return result;
}

void c_mixed_grid_list_widget::item_index_to_row_column(long item_index, long * out_row, long * out_column) const
{
    item_index_to_row_column_width(item_index, out_row, out_column, 0);
}

void c_mixed_grid_list_widget::item_index_to_row_column_width(long item_index, long * out_row, long * out_column, long * out_width) const
{
    long index = 0;
    long row_item_count;
    if (out_row != 0)
    {
        *out_row = 0;
    }
    if (out_column != 0)
    {
        *out_column = 0;
    }
    if (out_width != 0)
    {
        *out_width = 0;
    }
    if (m_mixed_grid_list_data != 0)
    {
        for (long row_idx = 0; index < m_item_count; row_idx++)
        {
            row_item_count = get_current_row_item_count(index);
            if (item_index >= index && item_index < index + row_item_count)
            {
                long col;
                long col_idx = 0;
                if (out_column != 0 || out_width != 0)
                {
                    for (long j = index; j < index + row_item_count; j++)
                    {
                        col = m_mixed_grid_list_data != 0 ? m_mixed_grid_list_data->get_element_width_units(j) : 1;
                        if (item_index == j)
                        {
                            if (out_row != 0)
                            {
                                *out_row = row_idx;
                            }
                            if (out_column != 0)
                            {
                                *out_column = col_idx;
                            }
                            if (out_width != 0)
                            {
                                *out_width = col;
                            }
                            break;
                        }
                        col_idx += col;
                    }
                }
                else if (out_row != 0)
                {
                    *out_row = row_idx;
                }
                return;
            }
            index += row_item_count;
        }
    }
}

/* ---------- headers */

#include "interfacelib\grid_list_widget.h"

#include "interfacelib\list_item_widget.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

enum
{
    k_cui_component_type_grid_list_widget = 0x00100092,
    k_cui_component_type_flags_grid_list_widget = 0x0000005E,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const
    c_cui_class_component_description<c_grid_list_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_list_widget>::get()),
    k_cui_component_type_grid_list_widget,
    k_cui_component_type_flags_grid_list_widget,
    &cui_component_create<c_grid_list_widget>,
    &cui_component_clone<c_grid_list_widget>,
    &cui_component_destroy,
};

/* ---------- public code */

c_grid_list_widget::c_grid_list_widget(void) :
    c_list_widget(
        c_cui_class_component_description<c_grid_list_widget>::get(),
        c_cui_class_property_table<c_list_widget>::get_instance()),
    m_row_count(0),
    m_column_count(0),
    m_column_width(0.0f)
{
}

c_grid_list_widget::c_grid_list_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_list_widget(description, property_table),
    m_row_count(0),
    m_column_count(0),
    m_column_width(0.0f)
{
}

c_grid_list_widget::c_grid_list_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_list_widget(description, property_table, flags),
    m_row_count(1),
    m_column_count(1),
    m_column_width(0.0f)
{
}

c_grid_list_widget::c_grid_list_widget(c_grid_list_widget const & other) :
    c_list_widget(other),
    m_row_count(1),
    m_column_count(1),
    m_column_width(0.0f)
{
}

c_grid_list_widget::~c_grid_list_widget(void)
{
}

/* ---------- private code */

bool c_grid_list_widget::initialize_simulation_runtime_mode(e_cui_component_mode mode)
{
    bool result = c_list_widget::initialize_simulation_runtime_mode(mode);
    c_list_item_widget * list_item = get_first_child_of_type<c_list_item_widget>();
    if (list_item != 0)
    {
        if (is_vertical())
        {
            m_column_width = list_item->get_width();
            m_row_count = int_max(1, static_cast<long>(get_height() / list_item->get_height()));
            m_column_count = int_max(1, static_cast<long>(get_width() / list_item->get_width()));
        }
        else
        {
            m_column_width = list_item->get_width();
            m_row_count = int_max(1, static_cast<long>(get_width() / list_item->get_width()));
            m_column_count = int_max(1, static_cast<long>(get_height() / list_item->get_height()));
        }
    }
    return result;
}

long c_grid_list_widget::get_replicate_count(void)
{
    c_list_item_widget * item = get_first_child_of_type<c_list_item_widget>();
    float child_width = 1.0f;
    float child_height = 1.0f;
    if (item != 0)
    {
        child_width = item->get_width();
        child_height = item->get_height();
    }
    return static_cast<long>(get_width() / child_width) * static_cast<long>(get_height() / child_height);
}

long c_grid_list_widget::get_row_count(void)
{
    return m_row_count;
}

long c_grid_list_widget::get_column_count(void)
{
    return m_column_count;
}

bool c_grid_list_widget::is_input_next_column(e_event_type event_type, e_controller_component component)
{
    bool result = false;
    if (!is_vertical())
    {
        result = event_type == (get_alternate_input_mode() != _input_mode_default ? _event_type_alt_tab_down : _event_type_tab_down);
    }
    else
    {
        result = event_type == (get_alternate_input_mode() != _input_mode_default ? _event_type_alt_tab_right : _event_type_tab_right);
    }
    return result;
}

bool c_grid_list_widget::is_input_prev_column(e_event_type event_type, e_controller_component component)
{
    bool result = false;
    if (!is_vertical())
    {
        result = event_type == (get_alternate_input_mode() != _input_mode_default ? _event_type_alt_tab_up : _event_type_tab_up);
    }
    else
    {
        result = event_type == (get_alternate_input_mode() != _input_mode_default ? _event_type_alt_tab_left : _event_type_tab_left);
    }
    return result;
}

bool c_grid_list_widget::next_column(void)
{
    bool result = false;
    long current_row = m_selected_item_index / m_column_count;
    long last_row = (m_item_count - 1) / m_column_count;
    long column = m_selected_item_index % m_column_count;
    long column_count = (current_row < last_row || (m_item_count % m_column_count) == 0)
        ? m_column_count
        : (m_item_count % m_column_count);
    long delta = 1;
    if (column >= column_count - 1 || m_selected_item_index >= m_item_count - 1)
    {
        if (get_wrap())
        {
            delta = -(column_count - 1);
        }
        else
        {
            delta = 0;
        }
    }
    if (delta != 0)
    {
        result = step(delta, get_wrap());
    }
    return result;
}

bool c_grid_list_widget::prev_column(void)
{
    bool result = false;
    long current_row = m_selected_item_index / m_column_count;
    long last_row = (m_item_count - 1) / m_column_count;
    long column = m_selected_item_index % m_column_count;
    long column_count = (current_row < last_row || (m_item_count % m_column_count) == 0)
        ? m_column_count
        : (m_item_count % m_column_count);
    long delta = -1;
    if (column <= 0)
    {
        if (get_wrap())
        {
            delta = column_count - 1;
        }
        else
        {
            delta = 0;
        }
    }
    if (delta != 0)
    {
        result = step(delta, get_wrap());
    }
    return result;
}

bool c_grid_list_widget::next_row(void)
{
    bool result = false;
    long delta = m_column_count;
    long current_row = m_selected_item_index / m_column_count;
    long last_row = (m_item_count - 1) / m_column_count;
    if (current_row == last_row)
    {
        if (get_wrap())
        {
            delta = -(current_row * m_column_count);
        }
        else
        {
            delta = 0;
        }
    }
    if (delta != 0)
    {
        result = step(delta, get_wrap());
    }
    return result;
}

bool c_grid_list_widget::prev_row(void)
{
    long first_row;
    bool result = false;
    long delta = -m_column_count;
    long current_row = m_selected_item_index / m_column_count;
    first_row = 0;
    if (current_row == first_row)
    {
        if (get_wrap())
        {
            long last_row = (m_item_count - 1) / m_column_count;
            delta = (last_row - current_row) * m_column_count;
        }
        else
        {
            delta = 0;
        }
    }
    if (delta != 0)
    {
        result = step(delta, get_wrap());
    }
    return result;
}

bool c_grid_list_widget::next_page(long page_size)
{
    long delta = page_size;
    long current_row = m_selected_item_index / m_column_count;
    long last_row = (m_item_count - 1) / m_column_count;
    if (get_wrap() && current_row != last_row && m_selected_item_index + delta > m_item_count - 1)
    {
        delta = (last_row - current_row) * m_column_count;
    }
    return step(delta, false);
}

bool c_grid_list_widget::prev_page(long page_size)
{
    long first_row;
    long delta = -page_size;
    long current_row = m_selected_item_index / m_column_count;
    first_row = 0;
    if (get_wrap() && current_row != first_row && m_selected_item_index + delta < 0)
    {
        delta = -(current_row - first_row) * m_column_count;
    }
    return step(delta, false);
}

void c_grid_list_widget::update_top_item_index(void)
{
    long min_row = (m_scroll_min_item_index == NONE) ? 0 : (m_scroll_min_item_index / m_column_count);
    long max_row = (m_scroll_max_item_index == NONE) ? (m_row_count - 1) : (m_scroll_max_item_index / m_column_count);
    long top_row = m_top_item_index / m_column_count;
    long selected_row = m_selected_item_index / m_column_count;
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
    m_top_item_index = top_row * m_column_count;
}

bool c_grid_list_widget::try_handle_input_item(c_cui_update_context * update_context, c_cui_input_event * input_event)
{
    e_event_type event_type = input_event->get_event_type();
    e_controller_component controller_component = input_event->get_controller_component();
    bool handled = false;
    if (is_enabled() && !is_scrolling_locked())
    {
        if (is_input_prev_column(event_type, controller_component) && prev_column())
        {
            m_event_flags.set(_event_flag_prev, true);
            handled = true;
        }
        else if (is_input_next_column(event_type, controller_component) && next_column())
        {
            m_event_flags.set(_event_flag_next, true);
            handled = true;
        }
        else if (is_input_prev(event_type, controller_component) && prev_row())
        {
            m_event_flags.set(_event_flag_prev, true);
            handled = true;
        }
        else if (is_input_next(event_type, controller_component) && next_row())
        {
            m_event_flags.set(_event_flag_next, true);
            handled = true;
        }
        else if (is_input_next_page(event_type, controller_component) ||
                 is_input_prev_page(event_type, controller_component) ||
                 is_input_press(event_type, controller_component))
        {
            handled = c_list_widget::try_handle_input_item(update_context, input_event);
        }
    }
    return handled;
}

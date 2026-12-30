#pragma once
#ifndef __LIST_WIDGET_H__
#define __LIST_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_container_widget.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_list_item_widget;

class c_list_widget :
    public c_cui_container_widget
{
public:
    enum e_input_mode
    {
        _input_mode_default = 0,
        _input_mode_alt_stick,
        _input_mode_alt_tab,

        k_input_mode_count
    };

    enum e_event_flags
    {
        _event_flag_press = 0,
        _event_flag_next,
        _event_flag_prev,

        k_event_flag_count
    };

    enum e_orientation
    {
        _orientation_vertical = 0,
        _orientation_horizontal,

        k_orientation_count
    };

    c_list_widget(void);
    c_list_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_list_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_list_widget(c_list_widget const & other);
    virtual ~c_list_widget(void);

    virtual bool has_items_below_view(void) const;

    bool get_wrap(void) const;
    long get_selected_item_index(void) const;
    void set_initial_selected_item_index(long index);
    void set_selected_item_index(long index);
    bool get_manual_mode(void) const;
    bool is_vertical(void) const;
    c_enum<e_input_mode, unsigned char, _input_mode_default, k_input_mode_count> get_alternate_input_mode(void) const;
    void test_activate_selected_item(c_cui_update_context * update_context, c_enum<e_controller_index, short, -1, 255> controller_index);

protected:
    virtual bool do_initialize_mode(e_cui_component_mode mode);
    virtual bool do_replicates_descendant(c_cui_component const * descendant) const;
    virtual void do_update(c_cui_update_context * update_context);
    virtual bool do_is_focusable(void) const;
    virtual bool do_handle_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event);
    virtual void render_children(c_cui_render_context * render_context) const;

    virtual bool next(void);
    virtual bool prev(void);
    virtual bool next_page(long page_size);
    virtual bool prev_page(long page_size);
    virtual bool initialize_simulation_runtime_mode(e_cui_component_mode mode);
    virtual bool try_handle_input_item(c_cui_update_context * update_context, c_cui_input_event * input_event);
    virtual bool try_handle_input_focus(c_cui_update_context * update_context, c_cui_input_event * input_event);
    virtual bool is_scrolling_locked(void);
    virtual bool is_input_next(e_event_type event_type, e_controller_component component);
    virtual bool is_input_prev(e_event_type event_type, e_controller_component component);
    virtual bool is_input_next_page(e_event_type event_type, e_controller_component component);
    virtual bool is_input_prev_page(e_event_type event_type, e_controller_component component);
    virtual float get_row_initial_position(void);
    virtual float get_column_initial_position(void);
    virtual long get_row_count(void);
    virtual long get_column_count(void);
    virtual long get_bound_index(long index);
    virtual bool get_visible(c_list_item_widget * list_item, long index);
    virtual long get_replicate_count(void);
    virtual void on_top_item_increase(void);
    virtual void on_top_item_decrease(void);
    virtual void on_selected_item_increase(void);
    virtual void on_selected_item_decrease(void);
    virtual long get_child_list_item_count(void) const;
    virtual void update_top_item_index(void);

    bool step(long delta, bool wrap);
    bool is_input_press(e_event_type event_type, e_controller_component component);

    long m_item_count;
    long m_top_item_index;
    float m_scroll_position;
    long m_initial_selected_item_index;
    long m_selected_item_index;
    long m_previous_selected_item_index;
    long m_scroll_min_item_index;
    long m_scroll_max_item_index;
    long m_alternate_input_mode;
    long m_list_state_flags;
    c_flags<e_event_flags, unsigned char, k_event_flag_count> m_event_flags;
    c_cui_widget * m_prev_list;
    c_cui_widget * m_next_list;
    c_cui_widget * m_left_focus_to;
    c_cui_widget * m_up_focus_to;
    c_cui_widget * m_right_focus_to;
    c_cui_widget * m_down_focus_to;
    c_cui_widget * m_return_focus_to;
    c_cui_component * m_prev_event;
    c_cui_component * m_next_event;
    c_cui_widget * m_prev_arrow_component;
    s_tag_reference m_event_sound_scroll;
    s_tag_reference m_event_sound_press;
    c_cui_component * m_centered_parent_list;
    c_cui_component * m_list_item_selectable_list_data;
    long m_last_bound_item_index;
    long m_pending_selected_item_index;
    long m_scroll_direction;
    float m_scroll_timer;
    long m_scroll_state;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_list_widget::set_selected_item_index(long index) { m_selected_item_index = index; }

#endif // __LIST_WIDGET_H__


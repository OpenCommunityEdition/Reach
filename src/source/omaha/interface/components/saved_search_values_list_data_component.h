#pragma once
#ifndef __SAVED_SEARCH_VALUES_LIST_DATA_COMPONENT_H__
#define __SAVED_SEARCH_VALUES_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\saved_search_options_list_data_component.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_screen_pipe_component;
enum e_campaign_id;

class c_saved_search_values_list_data_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> t_controller_index_enum;
    typedef c_enum<c_saved_search_options_list_data_component::e_field, unsigned char, c_saved_search_options_list_data_component::_field_file_type, c_saved_search_options_list_data_component::k_field_count, s_default_enum_string_resolver> t_search_field_enum;

    struct s_item
    {
        c_static_wchar_string<32> name;
        long value;
    };

    c_saved_search_values_list_data_component(void);
    c_saved_search_values_list_data_component(c_saved_search_values_list_data_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum controller_index);
    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);
    long get_search_index(void) const;
    void set_search_index(long search_index);
    t_search_field_enum get_search_field(void) const;
    void set_search_field(t_search_field_enum search_field);
    bool get_visible(void) const;
    long get_item_count(void) const;
    wchar_t const * get_item_name(long item_index) const;
    c_cui_string_id get_item_value(long item_index) const;
    long get_initial_item_index(void) const;
    wchar_t const * get_initial_item_text(void) const;
    bool get_overridden_item_index(long & out_index) const;
    wchar_t const * get_display_item_text(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(c_cui_update_context * update_context);
    void clear_items(void);
    void add_item(long value, long string_id, c_cui_update_context * update_context);
    void add_item(long value, wchar_t const * name);
    void populate_items_from_campaign_maps(e_campaign_id campaign_id);
    void populate_items_from_multiplayer_maps(void);
    void populate_items_from_firefight_maps(void);

    static int __cdecl campaign_map_item_sort_proc(void const * item_a, void const * item_b);
    static int __cdecl multiplayer_map_item_sort_proc(void const * item_a, void const * item_b);

    static long const k_max_item_count = 178;

    long m_driving_controller_index;
    long m_search_index;
    c_static_sized_dynamic_array<s_item, k_max_item_count> m_items;
    long m_initial_item_index;
    long m_overridden_item_index;
    c_static_wchar_string<256> m_initial_item_text;
    c_static_wchar_string<256> m_display_item_text;
    long m_last_game_engine_type;
    c_file_browser_pipe_component * m_pipe_component;
    long m_search_field;
    long m_last_search_field;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_SEARCH_VALUES_LIST_DATA_COMPONENT_H__

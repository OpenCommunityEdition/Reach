#pragma once
#ifndef __SAVED_SEARCH_OPTIONS_LIST_DATA_COMPONENT_H__
#define __SAVED_SEARCH_OPTIONS_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_screen_pipe_component;

class c_saved_search_options_list_data_component :
    public c_cui_object_component
{
public:
    enum e_field
    {
        _field_file_type = 0,
        _field_game_engine_type = 1,
        _field_age = 2,
        _field_sort_criteria = 3,
        _field_map = 4,
        _field_author = 5,
        _field_tag = 6,
        _field_bookmark_author = 7,
        _field_megalo_category = 8,

        k_field_count
    };

    c_saved_search_options_list_data_component(void);
    c_saved_search_options_list_data_component(c_saved_search_options_list_data_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const
    {
        return m_driving_controller_index;
    }

    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
    {
        m_driving_controller_index = controller_index;
    }

    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);

    long get_search_index(void) const
    {
        return m_search_index;
    }

    void set_search_index(long search_index)
    {
        m_search_index = search_index;
    }

    long get_item_count(void) const
    {
        return m_item_count;
    }

    c_enum<e_field, unsigned char, _field_file_type, k_field_count> get_item_field(long index) const
    {
        return m_items[index].field;
    }

    c_cui_string_id get_item_name(long index) const
    {
        return c_cui_string_id(m_items[index].name);
    }

    c_cui_string_id get_item_description(long index) const
    {
        return c_cui_string_id(m_items[index].description);
    }

    bool get_item_enabled(long index) const
    {
        return m_items[index].enabled;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    struct s_item
    {
        e_field field;
        long name;
        long description;
        bool enabled;
    };

    void update_items(void);
    void clear_items(void);
    void add_item(e_field field, long name, long description, bool enabled);

    unsigned long m_item_count;
    s_item m_items[k_field_count];
    e_controller_index m_driving_controller_index;
    long m_search_index;
    c_file_browser_pipe_component * m_pipe_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_SEARCH_OPTIONS_LIST_DATA_COMPONENT_H__


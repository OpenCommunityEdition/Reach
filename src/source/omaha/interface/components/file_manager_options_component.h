#pragma once
#ifndef __FILE_MANAGER_OPTIONS_COMPONENT_H__
#define __FILE_MANAGER_OPTIONS_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

enum
{
    k_file_manager_options_max_items = 9,
};

/* ---------- definitions */

class c_file_share_listing_component;

class c_file_manager_options_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
    typedef c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> t_content_item_category_enum;

    c_file_manager_options_component(void);
    c_file_manager_options_component(c_file_manager_options_component const & other);

    c_cui_component * get_file_manager_component(void) const;
    void set_file_manager_component(c_cui_component * component);

    t_content_item_category_enum get_file_type(void) const;
    void set_file_type(t_content_item_category_enum file_type);

    long get_file_index(void) const;
    void set_file_index(long file_index);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum controller_index);

    long get_item_count(void) const;
    c_cui_string_id get_item_name(long element_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    long test_items_local_files(void);
    long test_items_my_file_manager(void);
    long test_items_not_my_file_manager(void);
    void update_items(void);
    void clear_items(void);
    void add_item(long item_name, bool enabled);

    c_file_share_listing_component * m_file_manager_component;
    e_content_item_category m_file_type;
    long m_file_index;
    long m_item_count;
    long m_items[k_file_manager_options_max_items];
    e_controller_index m_driving_controller_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_MANAGER_OPTIONS_COMPONENT_H__


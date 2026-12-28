#pragma once
#ifndef __FILE_MANAGER_SUMMARY_READER_COMPONENT_H__
#define __FILE_MANAGER_SUMMARY_READER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\file_manager_summary_component.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_share_summary_component;

struct s_summary_category_description
{
    e_content_item_category category;
    long singular_name;
    long plural_name;
};

class c_file_manager_summary_reader_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> t_content_item_category_enum;
    typedef c_file_manager_summary_component::t_enumeration_state_enum t_enumeration_state_enum;

    c_file_manager_summary_reader_component(void);
    c_file_manager_summary_reader_component(c_file_manager_summary_reader_component const & other);

    c_cui_component * get_file_manager_component(void) const;
    void set_file_manager_component(c_cui_component * component);

    t_content_item_category_enum get_locked_category(void) const
    {
        return t_content_item_category_enum(m_locked_category);
    }

    void set_locked_category(t_content_item_category_enum locked_category)
    {
        m_locked_category = locked_category;
    }

    t_enumeration_state_enum get_enumeration_state(void) const;
    bool is_busy(void) const;
    bool is_failed(void) const;
    bool is_my_file_share(void) const;
    bool has_new_items(void) const;

    long get_category_count(void) const;
    t_content_item_category_enum get_category_category(long index) const;
    c_cui_string_id get_category_display_name(long index) const;
    c_cui_string_id get_category_name(long index) const;
    long get_category_item_count(long index) const;
    long get_category_item_count2(long index) const;
    bool get_category_enabled(long index) const;
    long get_total_item_count(void) const;

private:
    c_file_manager_summary_component * m_file_manager_summary_component;
    c_file_share_summary_component * m_file_share_summary_component;
    e_content_item_category m_locked_category;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_MANAGER_SUMMARY_READER_COMPONENT_H__


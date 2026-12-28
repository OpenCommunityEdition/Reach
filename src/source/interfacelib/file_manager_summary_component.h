#pragma once
#ifndef __FILE_MANAGER_SUMMARY_COMPONENT_H__
#define __FILE_MANAGER_SUMMARY_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_manager_summary_component :
    public c_cui_object_component
{
public:
    enum e_enumeration_state
    {
        _enumeration_state_none = 0,
        _enumeration_state_busy = 1,
        _enumeration_state_ready = 2,
        _enumeration_state_failed = 3,
        k_enumeration_state_count = 4,
    };

    typedef c_enum<e_enumeration_state, unsigned char, _enumeration_state_none, k_enumeration_state_count> t_enumeration_state_enum;

    c_file_manager_summary_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_file_manager_summary_component(c_file_manager_summary_component const & other);
    virtual ~c_file_manager_summary_component(void);

    virtual t_enumeration_state_enum get_enumeration_state(void) const = 0;
    virtual bool has_new_items(void) const = 0;
    virtual long get_item_count(e_content_item_category category) const = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_MANAGER_SUMMARY_COMPONENT_H__



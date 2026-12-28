#ifndef __CONTENT_ITEM_FULL_DATA_COMPONENT_H__
#define __CONTENT_ITEM_FULL_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\content_item_data_component_base.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

class c_content_item_data_component_base;

class c_content_item_full_data_component :
    public c_cui_object_component
{
public:
    struct s_item
    {
        unsigned long flags;
        bool metadata_valid;
        bool corrupt;
        unsigned char m_reserved[2];
        s_content_item_platform_handle platform_handle;
        c_content_item_metadata metadata;
    };

    long get_item_count(void) const
    {
        return m_content_item_data != NULL ? m_content_item_data->get_item_count() : 0;
    }

    s_item const * get_item(long item_index) const;

protected:
    c_content_item_data_component_base * m_content_item_data;
};

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, c_content_item_full_data_component * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, c_content_item_full_data_component ** out_value);

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_content_item_full_data_component ** out_content_item_full_data)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
    assert_tag_debug_untracked_jul_11_2011(394, property_value);
    assert_tag_debug_untracked_jul_11_2011(395, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(396, out_content_item_full_data);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    *out_content_item_full_data = cui_dynamic_cast<c_content_item_full_data_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_content_item_full_data_component * content_item_full_data)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
    assert_tag_debug_untracked_jul_11_2011(406, property_value);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = content_item_full_data;
}

#endif // __CONTENT_ITEM_FULL_DATA_COMPONENT_H__


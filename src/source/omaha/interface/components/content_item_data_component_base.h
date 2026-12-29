#ifndef __CONTENT_ITEM_DATA_COMPONENT_BASE_H__
#define __CONTENT_ITEM_DATA_COMPONENT_BASE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_variant;
class c_map_variant;
struct s_content_enumeration_result;
struct s_file_reference;

#ifndef __CONTENT_OVERLAPPED_TASKS_H__
struct s_content_enumeration_result
{
    s_content_enumeration_result(void);

    s_content_item_platform_handle platform_handle;
    s_content_item_mini_metadata mini_metadata;
};
#endif

class c_content_item_data_component_base :
    public c_cui_object_component
{
protected:
    c_content_item_data_component_base(s_cui_component_description const * description, c_cui_object_property_table * property_table);

public:
    virtual ~c_content_item_data_component_base(void);
    virtual c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> get_controller_index(void) const;
    virtual bool is_busy(void) const;
    virtual long get_item_count(void) const;
    virtual bool get_default_game_variant(long item_index, c_game_variant * out_variant) const;
    virtual bool get_default_map_variant(long item_index, c_map_variant * out_variant) const;
    virtual bool get_content_enumeration_result(long item_index, s_content_enumeration_result * out_result) const;
    virtual bool get_mvar_file_reference(long item_index, s_file_reference * out_file_reference) const;
    virtual bool get_mglo_file_reference(long item_index, s_file_reference * out_file_reference) const;
    virtual bool get_marketplace_offer_id(long item_index, unsigned __int64 * out_offer_id) const;
};

/* ---------- prototypes */

extern long content_item_platform_handle_compare(
    s_content_item_platform_handle const * left,
    s_content_item_platform_handle const * right);

extern long content_enumeration_result_compare(
    s_content_enumeration_result const * left,
    s_content_enumeration_result const * right);

extern void cui_property_value_set(s_cui_property_value * property_value, c_content_item_data_component_base * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, c_content_item_data_component_base ** out_value);

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_content_item_data_component_base ** out_content_item_data_base)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_data_component_base.h"
    assert_tag_debug_untracked_jul_11_2011(60, property_value);
    assert_tag_debug_untracked_jul_11_2011(61, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(62, out_content_item_data_base);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    *out_content_item_data_base = cui_dynamic_cast<c_content_item_data_component_base *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_content_item_data_component_base * content_item_data_base)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_data_component_base.h"
    assert_tag_debug_untracked_jul_11_2011(72, property_value);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = content_item_data_base;
}


#endif // __CONTENT_ITEM_DATA_COMPONENT_BASE_H__


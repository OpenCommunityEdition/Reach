#ifndef __CONTENT_ITEM_DATA_COMPONENT_BASE_H__
#define __CONTENT_ITEM_DATA_COMPONENT_BASE_H__
#pragma once

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_variant;
class c_map_variant;
struct s_content_enumeration_result;
struct s_file_reference;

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

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_ITEM_DATA_COMPONENT_BASE_H__


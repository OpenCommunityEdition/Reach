#ifndef __FILE_MANAGER_LISTING_READER_COMPONENT_H__
#define __FILE_MANAGER_LISTING_READER_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_manager_listing_reader_component :
    public c_cui_object_component
{
public:
    c_file_manager_listing_reader_component(void);
    c_file_manager_listing_reader_component(c_file_manager_listing_reader_component const & other);
    virtual ~c_file_manager_listing_reader_component(void);

    void page_forward(void);
    void page_back(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_file_manager_listing_reader_component ** out_file_manager_listing_reader)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_reader_component.h", 91);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_reader_component.h", 92);
    assert_decomp(out_file_manager_listing_reader, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_reader_component.h", 93);
    *out_file_manager_listing_reader = cui_dynamic_cast<c_file_manager_listing_reader_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_file_manager_listing_reader_component * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_reader_component.h", 103);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#endif // __FILE_MANAGER_LISTING_READER_COMPONENT_H__



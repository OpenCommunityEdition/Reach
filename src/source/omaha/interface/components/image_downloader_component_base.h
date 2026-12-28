#ifndef __IMAGE_DOWNLOADER_COMPONENT_BASE_H__
#define __IMAGE_DOWNLOADER_COMPONENT_BASE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_image_downloader_component_base :
    public c_cui_object_component
{
public:
    c_image_downloader_component_base(c_image_downloader_component_base const & other);
    virtual ~c_image_downloader_component_base(void);

    virtual bool get_image_data(char const ** out_image_data, long * out_image_size);

protected:
    c_image_downloader_component_base(s_cui_component_description const * description, c_cui_object_property_table * property_table);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_image_downloader_component_base ** out_image_downloader_component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/image_downloader_component_base.h", 35);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/image_downloader_component_base.h", 36);
    assert_decomp(out_image_downloader_component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/image_downloader_component_base.h", 37);
    *out_image_downloader_component = cui_dynamic_cast<c_image_downloader_component_base *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_image_downloader_component_base * image_downloader_component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/image_downloader_component_base.h", 47);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = image_downloader_component;
}

#endif // __IMAGE_DOWNLOADER_COMPONENT_BASE_H__


#pragma once
#ifndef __IMAGE_DOWNLOADER_COMPONENT_BASE_H__
#define __IMAGE_DOWNLOADER_COMPONENT_BASE_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_image_downloader_component_base :
    public c_cui_object_component
{
public:
    virtual bool get_image_data(char const ** out_image_data, long * out_image_size);

    c_image_downloader_component_base(c_image_downloader_component_base const & other) :
        c_cui_object_component(other)
    {
    }

protected:
    c_image_downloader_component_base(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __IMAGE_DOWNLOADER_COMPONENT_BASE_H__


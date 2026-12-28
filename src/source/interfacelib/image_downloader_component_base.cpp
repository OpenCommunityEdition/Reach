/* ---------- headers */

#include "interfacelib\image_downloader_component_base.h"

#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

enum
{
    k_cui_component_type_image_downloader_component_base = 0x00100097,
    k_cui_component_category_data = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_image_downloader_component_base>::g_instance =
{
    NULL,
    k_cui_component_type_image_downloader_component_base,
    k_cui_component_category_data,
    NULL,
    NULL,
    NULL,
};

/* ---------- public code */

c_image_downloader_component_base::c_image_downloader_component_base(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table)
{
}

bool c_image_downloader_component_base::get_image_data(
    char const ** out_image_data,
    long * out_image_size)
{
    return false;
}

/* ---------- private code */

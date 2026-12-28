/* ---------- headers */

#include "interfacelib\list_item_selectable_list_data_base.h"

#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

enum
{
    k_cui_component_type_list_item_selectable_list_data_base = 0x001000A2,
    k_cui_component_category_data = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_list_item_selectable_list_data_base>::g_instance =
{
    0,
    k_cui_component_type_list_item_selectable_list_data_base,
    k_cui_component_category_data,
    &c_list_item_selectable_list_data_base::create,
    &c_list_item_selectable_list_data_base::clone,
    &c_list_item_selectable_list_data_base::destroy,
};

/* ---------- public code */

c_list_item_selectable_list_data_base::c_list_item_selectable_list_data_base(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table)
{
}

c_list_item_selectable_list_data_base::c_list_item_selectable_list_data_base(
    c_list_item_selectable_list_data_base const & other) :
    c_cui_object_component(other)
{
}

c_cui_component * c_list_item_selectable_list_data_base::create(void)
{
    return 0;
}

c_cui_component * c_list_item_selectable_list_data_base::clone(c_cui_component const * source)
{
    return 0;
}

void c_list_item_selectable_list_data_base::destroy(c_cui_component * component)
{
}

/* ---------- private code */

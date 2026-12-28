/* ---------- headers */

#include "interfacelib\mixed_grid_list_data_base.h"

#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

enum
{
    k_mixed_grid_list_data_base_type_name = 0x001000C1,
    k_mixed_grid_list_data_base_type_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_mixed_grid_list_data_base>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_list_item_selectable_list_data_base>::get()),
    k_mixed_grid_list_data_base_type_name,
    k_mixed_grid_list_data_base_type_category,
    &c_mixed_grid_list_data_base::create,
    &c_mixed_grid_list_data_base::clone,
    &c_mixed_grid_list_data_base::destroy,
};

/* ---------- public code */

c_mixed_grid_list_data_base::c_mixed_grid_list_data_base(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_list_item_selectable_list_data_base(description, property_table)
{
}

c_mixed_grid_list_data_base::c_mixed_grid_list_data_base(
    c_mixed_grid_list_data_base const & other) :
    c_list_item_selectable_list_data_base(other)
{
}

c_cui_component * c_mixed_grid_list_data_base::create(void)
{
    return 0;
}

c_cui_component * c_mixed_grid_list_data_base::clone(c_cui_component const * source)
{
    return 0;
}

void c_mixed_grid_list_data_base::destroy(c_cui_component * component)
{
}

/* ---------- private code */

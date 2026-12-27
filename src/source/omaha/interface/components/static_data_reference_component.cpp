/* ---------- headers */

#include "omaha\interface\components\static_data_reference_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\interface\user_interface_memory.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_static_data_reference_component_properties[] =
{
    {
        {
            0x000E05DE,
            _cui_property_type_tag_reference,
            1,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_static_data_reference_component,
            s_tag_reference const *,
            &c_static_data_reference_component::get_static_data_reference>,
        cui_set_scalar_property_by_const_pointer<
            c_static_data_reference_component,
            s_tag_reference,
            &c_static_data_reference_component::set_static_data_reference>,
    },
};

s_cui_component_description const
c_cui_class_component_description<c_static_data_reference_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_static_data_base_component>::get()),
    0x00100151,
    13,
    &c_static_data_reference_component::create,
    &c_static_data_reference_component::clone,
    &c_static_data_reference_component::destroy,
};

c_cui_object_property_table
c_cui_class_property_table<c_static_data_reference_component>::g_instance(
    c_cui_class_property_table<c_static_data_base_component>::get_instance(),
    g_static_data_reference_component_properties,
    sizeof(g_static_data_reference_component_properties) / sizeof(g_static_data_reference_component_properties[0]));

/* ---------- public code */

c_cui_component * c_static_data_reference_component::create(void)
{
    return new (
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\static_data_reference_component.cpp",
        54,
        _ui_allocation_marker) c_static_data_reference_component();
}

c_cui_component * c_static_data_reference_component::clone(c_cui_component const * source)
{
    return new (
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\static_data_reference_component.cpp",
        60,
        _ui_allocation_marker)
        c_static_data_reference_component(*static_cast<c_static_data_reference_component const *>(source));
}

void c_static_data_reference_component::destroy(c_cui_component * component)
{
    ui_track_delete<c_cui_component>(component);
}

c_static_data_reference_component::c_static_data_reference_component(void) :
    c_static_data_base_component(
        c_cui_class_component_description<c_static_data_reference_component>::get(),
        c_cui_class_property_table<c_static_data_reference_component>::get_instance())
{
    tag_reference_initialize(&m_reference);
}

/* ---------- private code */

c_static_data_reference_component::c_static_data_reference_component(
    c_static_data_reference_component const & other) :
    c_static_data_base_component(other),
    m_reference(other.m_reference)
{
}

/* ---------- headers */

#include "interfacelib\network_url_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\networking\network_configuration.h"

/* ---------- constants */

enum
{
    k_network_url_component_type_name = 0x001000CB,
    k_network_url_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_network_url_component_properties[] =
{
    {
        { 0x000E054E, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_network_url_component, wchar_t const *, &c_network_url_component::get_router_url>,
        0
    },
    {
        { 0x000E045A, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_network_url_component, wchar_t const *, &c_network_url_component::get_network_details_url>,
        0
    },
    {
        { 0x000E0028, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_network_url_component, wchar_t const *, &c_network_url_component::get_arena_url>,
        0
    },
    {
        { 0x000E02FC, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_network_url_component, wchar_t const *, &c_network_url_component::get_invasion_url>,
        0
    },
};

s_cui_component_description const c_cui_class_component_description<c_network_url_component>::g_instance =
{
    0,
    k_network_url_component_type_name,
    k_network_url_component_category,
    &cui_component_create<c_network_url_component>,
    &cui_component_clone<c_network_url_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_network_url_component>::g_instance(
    g_network_url_component_properties,
    sizeof(g_network_url_component_properties) / sizeof(g_network_url_component_properties[0]));

/* ---------- public code */

c_network_url_component::c_network_url_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_network_url_component>::get(),
        c_cui_class_property_table<c_network_url_component>::get_instance())
{
}

c_network_url_component::c_network_url_component(c_network_url_component const & other) :
    c_cui_object_component(other)
{
}

wchar_t const * c_network_url_component::get_router_url(void) const
{
    return get_network_configuration().strings.strings[0];
}

wchar_t const * c_network_url_component::get_network_details_url(void) const
{
    return get_network_configuration().strings.strings[3];
}

wchar_t const * c_network_url_component::get_arena_url(void) const
{
    return get_network_configuration().strings.strings[1];
}

wchar_t const * c_network_url_component::get_invasion_url(void) const
{
    return get_network_configuration().strings.strings[2];
}

/* ---------- private code */

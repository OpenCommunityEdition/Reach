/* ---------- headers */

#include <string.h>
#include "core\corelib\config\version.h"
#include "interfacelib\build_version_data_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"

/* ---------- constants */

enum
{
    k_build_version_data_component_type_name = 0x00100014,
    k_build_version_data_component_category = 13,
    k_build_version_property_string = 0x000E060C,
    k_build_version_property_tracked = 0x000E064B,
    k_build_version_property_untracked = 0x000E066A
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_build_version_data_component_properties[] =
{
    {
        { k_build_version_property_string, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_build_version_data_component, wchar_t const *, &c_build_version_data_component::get_string>,
        NULL
    },
    {
        { k_build_version_property_tracked, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_build_version_data_component, bool, &c_build_version_data_component::is_tracked>,
        NULL
    },
    {
        { k_build_version_property_untracked, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_build_version_data_component, bool, &c_build_version_data_component::is_untracked>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_build_version_data_component>::g_instance =
{
    NULL,
    k_build_version_data_component_type_name,
    k_build_version_data_component_category,
    cui_component_create<c_build_version_data_component>,
    cui_component_clone<c_build_version_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_build_version_data_component>::g_instance(
    g_build_version_data_component_properties,
    sizeof(g_build_version_data_component_properties) / sizeof(g_build_version_data_component_properties[0]));

/* ---------- public code */

c_build_version_data_component::c_build_version_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_build_version_data_component>::get(),
        c_cui_class_property_table<c_build_version_data_component>::get_instance()),
    m_build_string()
{
    char const * build_name = version_get_build_name();
    char const * build_string = version_get_build_string();
    if (strlen(build_name) <= 1)
    {
        m_build_string.print(L"build number: %hs", build_string);
    }
    else
    {
        m_build_string.print(L"build number: %hs (%hs)", build_string, build_name);
    }
}

c_build_version_data_component::c_build_version_data_component(c_build_version_data_component const & other) :
    c_cui_object_component(other),
    m_build_string(other.m_build_string)
{
}

wchar_t const * c_build_version_data_component::get_string(void) const
{
    return m_build_string.get_string();
}

bool c_build_version_data_component::is_tracked(void) const
{
    return version_is_tracked_build();
}

bool c_build_version_data_component::is_untracked(void) const
{
    return !version_is_tracked_build();
}

/* ---------- private code */

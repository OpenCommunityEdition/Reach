/* ---------- headers */

#include "interfacelib\cui_bool_property.h"
#include "interfacelib\global_fade_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface_window_manager.h"

/* ---------- constants */

enum
{
    k_global_fade_component_type_name = 0x00100090,
    k_global_fade_component_category = 9,
    k_global_fade_property_fading = 0x000E020F
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_global_fade_component_properties[] =
{
    {
        { k_global_fade_property_fading, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_global_fade_component, bool, &c_global_fade_component::get_fading>,
        cui_set_scalar_property_by_value<c_global_fade_component, bool, &c_global_fade_component::set_fading>
    }
};

s_cui_component_description const c_cui_class_component_description<c_global_fade_component>::g_instance =
{
    NULL,
    k_global_fade_component_type_name,
    k_global_fade_component_category,
    cui_component_create<c_global_fade_component>,
    cui_component_clone<c_global_fade_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_global_fade_component>::g_instance(
    g_global_fade_component_properties,
    sizeof(g_global_fade_component_properties) / sizeof(g_global_fade_component_properties[0]));

/* ---------- public code */

c_global_fade_component::c_global_fade_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_global_fade_component>::get(),
        c_cui_class_property_table<c_global_fade_component>::get_instance())
{
}

c_global_fade_component::~c_global_fade_component(void)
{
    window_manager_get()->set_fading(false);
}

bool c_global_fade_component::get_fading(void) const
{
    return window_manager_get()->get_fading();
}

void c_global_fade_component::set_fading(bool fading)
{
    window_manager_get()->set_fading(fading);
}

/* ---------- private code */

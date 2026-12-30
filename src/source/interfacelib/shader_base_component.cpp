/* ---------- headers */

#include "interfacelib\shader_base_component.h"

/* ---------- public code */

c_shader_base_component::c_shader_base_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table)
{
}

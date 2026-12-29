/* ---------- headers */

#include "omaha\interface\components\static_data_local_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface_memory.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const
c_cui_class_component_description<c_static_data_local_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_static_data_base_component>::get()),
    0x00100150,
    13,
    &c_static_data_local_component::create,
    &c_static_data_local_component::clone,
    &c_static_data_local_component::destroy,
};

/* ---------- public code */

c_cui_component * c_static_data_local_component::create(void)
{
    return new (
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\static_data_local_component.cpp",
        35,
        _ui_allocation_marker) c_static_data_local_component();
}

c_cui_component * c_static_data_local_component::clone(c_cui_component const * source)
{
    return new (
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\static_data_local_component.cpp",
        41,
        _ui_allocation_marker)
        c_static_data_local_component(*static_cast<c_static_data_local_component const *>(source));
}

void c_static_data_local_component::destroy(c_cui_component * component)
{
    ui_track_delete<c_cui_component>(component);
}

c_static_data_local_component::c_static_data_local_component(void) :
    c_static_data_base_component(
        c_cui_class_component_description<c_static_data_local_component>::get(),
        c_cui_class_property_table<c_static_data_base_component>::get_instance())
{
}

/* ---------- private code */

c_static_data_local_component::c_static_data_local_component(
    c_static_data_local_component const & other) :
    c_static_data_base_component(other)
{
}


/* ---------- headers */

#include "omaha\interface\components\transfer_focus_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\cui_widget.h"
#include "omaha\interface\user_interface_memory.h"

/* ---------- constants */

enum
{
    k_cui_transfer_focus_component_id = 0x00100165,
    k_cui_transfer_focus_property_focus_to = 0x000E0246,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_transfer_focus_component_properties[] =
{
    {
        { k_cui_transfer_focus_property_focus_to, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_transfer_focus_component, c_cui_widget *, &c_transfer_focus_component::get_focus_to>,
        cui_set_scalar_property_by_value<c_transfer_focus_component, c_cui_widget *, &c_transfer_focus_component::set_focus_to>,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_transfer_focus_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_transfer_focus_component_id,
    13,
    &c_transfer_focus_component::create,
    &c_transfer_focus_component::clone,
    &c_transfer_focus_component::destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_transfer_focus_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_transfer_focus_component_properties,
    NUMBEROF(g_transfer_focus_component_properties));

/* ---------- public code */

c_cui_component * c_transfer_focus_component::create(void)
{
#line 51 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\transfer_focus_component.cpp"
    return new(__FILE__, 51, _ui_allocation_marker) c_transfer_focus_component();
}

c_cui_component * c_transfer_focus_component::clone(c_cui_component const * other)
{
#line 57 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\transfer_focus_component.cpp"
    return new(__FILE__, 57, _ui_allocation_marker) c_transfer_focus_component(*static_cast<c_transfer_focus_component const *>(other));
}

void c_transfer_focus_component::destroy(c_cui_component * component)
{
    ui_track_delete<c_cui_component>(component);
}

c_transfer_focus_component::c_transfer_focus_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_transfer_focus_component>::get(),
        c_cui_class_property_table<c_transfer_focus_component>::get_instance()),
    m_focus_to(NULL)
{
}

/* ---------- private code */

c_transfer_focus_component::c_transfer_focus_component(c_transfer_focus_component const & other) :
    c_event_handler_component(other),
    m_focus_to(other.m_focus_to)
{
}

void c_transfer_focus_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() >= _cui_component_mode_initialized)
    {
        update_context->transfer_focus(m_focus_to);
    }
}

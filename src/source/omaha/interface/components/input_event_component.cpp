/* ---------- headers */

#include "omaha\interface\components\input_event_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\tag_files\string_ids.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\input_event_component.cpp"

/* ---------- definitions */

/* ---------- constants */

static s_cui_object_property_table_entry g_input_event_component_property_entries[] =
{
    {
        { 0x000E0207, _cui_property_type_string_id, 3, &g_input_event_name_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_event_component, c_cui_string_id, &c_event_component::get_event_name>,
        cui_set_scalar_property_by_value<c_event_component, c_cui_string_id, &c_event_component::set_event_name>,
    },
    {
        { 0x000E020B, _cui_property_type_long, 3, &g_event_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_input_event_component, t_event_type_enum, &c_input_event_component::get_event_type>,
        cui_set_scalar_property_by_value<c_input_event_component, t_event_type_enum, &c_input_event_component::set_event_type>,
    },
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_input_event_component, t_controller_index_enum, &c_input_event_component::get_controller_index>,
        cui_set_scalar_property_by_value<c_input_event_component, t_controller_index_enum, &c_input_event_component::set_controller_index>,
    },
    {
        { 0x000E015F, _cui_property_type_long, 3, &g_controller_component_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_input_event_component, t_controller_component_enum, &c_input_event_component::get_controller_component>,
        cui_set_scalar_property_by_value<c_input_event_component, t_controller_component_enum, &c_input_event_component::set_controller_component>,
    },
};

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_input_event_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_component>::get()),
    0x0010009A,
    13,
    &c_input_event_component::create,
    &c_input_event_component::clone,
    &c_input_event_component::destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_input_event_component>::g_instance(
    g_input_event_component_property_entries,
    4);

/* ---------- public code */

c_cui_component * c_input_event_component::create(void)
{
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 91, _ui_allocation_marker) c_input_event_component();
}

c_cui_component * c_input_event_component::clone(c_cui_component const * source)
{
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 97, _ui_allocation_marker) c_input_event_component(*static_cast<c_input_event_component const *>(source));
}

void c_input_event_component::destroy(c_cui_component * component)
{
    ui_track_delete(component);
}

bool c_input_event_component::create_or_update(c_input_event_component ** component, c_cui_input_event const * input_event)
{
    assert_tag_debug_untracked_jul_11_2011(111, component);
    assert_tag_debug_untracked_jul_11_2011(112, input_event);
    bool result = true;
    if (*component == NULL)
    {
        *component = new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 118, _ui_allocation_marker) c_input_event_component(*input_event);
        result = (*component != NULL);
    }
    else
    {
        (*component)->set_input_event(input_event);
    }
    return result;
}

c_input_event_component::c_input_event_component(void) :
    c_event_component(
        c_cui_class_component_description<c_input_event_component>::get(),
        c_cui_class_property_table<c_input_event_component>::get_instance(),
        k_string_id_invalid),
    m_input_event(static_cast<e_event_type>(0), k_no_controller, static_cast<e_controller_component>(0), 0)
{
}

c_input_event_component::c_input_event_component(c_cui_input_event const & input_event) :
    c_event_component(
        c_cui_class_component_description<c_input_event_component>::get(),
        c_cui_class_property_table<c_input_event_component>::get_instance(),
        cui_input_event_get_name(&input_event)),
    m_input_event(input_event)
{
}

void c_input_event_component::set_event_type(t_event_type_enum event_type)
{
    m_input_event.set_event_type(event_type);
}

void c_input_event_component::set_controller_component(t_controller_component_enum controller_component)
{
    m_input_event.set_controller_component(controller_component);
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

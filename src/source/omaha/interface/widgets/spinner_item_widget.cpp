/* ---------- headers */

#include "omaha\interface\widgets\spinner_item_widget.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_memory.h"

/* ---------- constants */

enum
{
    k_spinner_item_widget_component_name = 0x0010013C,
    k_spinner_item_widget_component_flags = 0x0000009E,
    k_spinner_item_widget_item_name_property = 0x000E036B,
    k_spinner_item_widget_property_flags = 0x00000003,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_spinner_item_widget_property_entries[] =
{
    {
        {
            k_spinner_item_widget_item_name_property,
            _cui_property_type_string_id,
            k_spinner_item_widget_property_flags,
            0,
        },
        0,
        cui_object_component_get_property<c_spinner_item_widget, &c_spinner_item_widget::get_item_name>,
        cui_object_component_set_property<c_spinner_item_widget, &c_spinner_item_widget::set_item_name>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_spinner_item_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_container_widget>::get()),
    k_spinner_item_widget_component_name,
    k_spinner_item_widget_component_flags,
    &c_spinner_item_widget::create,
    &c_spinner_item_widget::clone,
    &c_spinner_item_widget::destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_spinner_item_widget>::g_instance(
    c_cui_class_property_table<c_cui_container_widget>::get_instance(),
    g_spinner_item_widget_property_entries,
    sizeof(g_spinner_item_widget_property_entries) / sizeof(g_spinner_item_widget_property_entries[0]));

/* ---------- public code */

c_cui_component * c_spinner_item_widget::create(void)
{
#line 48 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\spinner_item_widget.cpp"
    return new (__FILE__, __LINE__, _ui_allocation_marker) c_spinner_item_widget();
}

c_cui_component * c_spinner_item_widget::clone(c_cui_component const * other)
{
#line 54
    return new (__FILE__, __LINE__, _ui_allocation_marker) c_spinner_item_widget(*static_cast<c_spinner_item_widget const *>(other));
}

void c_spinner_item_widget::destroy(c_cui_component * component)
{
    ui_track_delete(component);
}

c_spinner_item_widget::c_spinner_item_widget(void) :
    c_cui_container_widget(
        c_cui_class_component_description<c_spinner_item_widget>::get(),
        c_cui_class_property_table<c_spinner_item_widget>::get_instance()),
    m_item_name(-1)
{
}

c_spinner_item_widget::c_spinner_item_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_container_widget(description, property_table),
    m_item_name(-1)
{
}

c_spinner_item_widget::c_spinner_item_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_cui_container_widget(description, property_table, flags),
    m_item_name(-1)
{
}

c_spinner_item_widget::c_spinner_item_widget(c_spinner_item_widget const & other) :
    c_cui_container_widget(other),
    m_item_name(other.m_item_name)
{
}

bool c_spinner_item_widget::get_item_name(long element_index, s_cui_property_value * out_value) const
{
    cui_property_value_set_string_id(out_value, get_item_name());
    return true;
}

long c_spinner_item_widget::get_item_name(void) const
{
    return m_item_name;
}

bool c_spinner_item_widget::set_item_name(long element_index, s_cui_property_value const * value)
{
    set_item_name(cui_property_value_get_string_id(value));
    return true;
}

void c_spinner_item_widget::set_item_name(long item_name)
{
    m_item_name = item_name;
}

/* ---------- private code */

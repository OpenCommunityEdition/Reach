/* ---------- headers */

#include "interfacelib\list_item_widget.h"

#include "interfacelib\spinner_widget.h"
#include "omaha\interface\cui\animation\cui_component_animation.h"
#include "omaha\interface\cui\cui_binding_context.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

enum
{
    k_list_item_widget_type_name = 0x001000A3,
    k_list_item_widget_type_category = 30,

    k_list_item_widget_flag_selected = 8,

    k_list_item_widget_animation_select = 0x000A0004,
    k_list_item_widget_animation_deselect = 0x000A0003,

    k_list_item_widget_property_item_name = 0x000E036B,
    k_list_item_widget_property_item_index = 0x000E034B,
    k_list_item_widget_property_is_selected = 0x000E058E,
};

/* ---------- definitions */

struct s_cui_widget_not_focusable_or_spinner
{
    bool operator()(c_cui_widget const * widget) const
    {
        return !widget->is_focusable() || cui_dynamic_cast<c_spinner_widget const *>(widget) != 0;
    }
};

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_list_item_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_container_widget>::get()),
    k_list_item_widget_type_name,
    k_list_item_widget_type_category,
    cui_component_create<c_list_item_widget>,
    cui_component_clone<c_list_item_widget>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_list_item_widget_properties[] =
{
    {
        {
            k_list_item_widget_property_item_name,
            _cui_property_type_string_id,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_list_item_widget,
            c_cui_string_id,
            &c_list_item_widget::get_item_name>,
        cui_set_scalar_property_by_value<
            c_list_item_widget,
            c_cui_string_id,
            &c_list_item_widget::set_item_name>,
    },
    {
        {
            k_list_item_widget_property_item_index,
            _cui_property_type_long,
            2,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_list_item_widget,
            long,
            &c_list_item_widget::get_item_index>,
        0,
    },
    {
        {
            k_list_item_widget_property_is_selected,
            _cui_property_type_string_id,
            2,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_list_item_widget,
            bool,
            &c_list_item_widget::is_selected>,
        0,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_list_item_widget>::g_instance(
    c_cui_class_property_table<c_cui_container_widget>::get_instance(),
    g_list_item_widget_properties,
    3);

/* ---------- public code */

c_list_item_widget::c_list_item_widget(void) :
    c_cui_container_widget(
        c_cui_class_component_description<c_list_item_widget>::get(),
        c_cui_class_property_table<c_list_item_widget>::get_instance()),
    m_item_name(-1),
    m_unused(0)
{
}

c_list_item_widget::c_list_item_widget(c_list_item_widget const & other) :
    c_cui_container_widget(other),
    m_item_name(other.m_item_name),
    m_unused(other.m_unused)
{
}

c_list_item_widget::c_list_item_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table) :
    c_cui_container_widget(description, property_table),
    m_item_name(-1),
    m_unused(0)
{
}

c_list_item_widget::c_list_item_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags) :
    c_cui_container_widget(description, property_table, flags),
    m_item_name(-1),
    m_unused(0)
{
}

long c_list_item_widget::get_item_index(void) const
{
    return cui_component_get_bound_element(this);
}

void c_list_item_widget::set_item_name(c_cui_string_id item_name)
{
    m_item_name = item_name;
}

bool c_list_item_widget::is_selected(void) const
{
    return test_flag(k_list_item_widget_flag_selected);
}

void c_list_item_widget::set_selected(bool selected)
{
    bool was_selected = test_flag(k_list_item_widget_flag_selected);
    set_flag(k_list_item_widget_flag_selected, selected);
    if (selected != was_selected && animation_enabled())
    {
        long stop_animation = selected ? k_list_item_widget_animation_deselect : k_list_item_widget_animation_select;
        long start_animation = selected ? k_list_item_widget_animation_select : k_list_item_widget_animation_deselect;
        cui_component_stop_animation(this, stop_animation, s_cui_widget_not_focusable_or_spinner());
        cui_component_start_animation(this, start_animation, true, false, s_cui_widget_not_focusable_or_spinner());
    }
}

long cui_component_get_bound_element(c_cui_component const * component)
{
    c_cui_binding_context * binding_context = cui_component_get_binding_context(component);
    return binding_context != 0 ? binding_context->get_bound_element() : 0;
}

/* ---------- private code */

void c_list_item_widget::do_initialize(c_cui_update_context * update_context)
{
    c_cui_widget::do_initialize(update_context);
    if (animation_enabled())
    {
        long animation = test_flag(k_list_item_widget_flag_selected) ? k_list_item_widget_animation_select : k_list_item_widget_animation_deselect;
        cui_component_finish_animation(this, animation, true, false, s_cui_widget_not_focusable_or_spinner());
    }
}

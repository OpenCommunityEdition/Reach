/* ---------- headers */

#include "interfacelib\stacked_layout_container_widget.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"

/* ---------- constants */

enum
{
    k_stacked_layout_container_widget_type_name = 0x0010013E,
    k_stacked_layout_container_widget_type_flags = 0x0000001E,
    k_stacked_layout_container_widget_property_horizontal = 0x000E02D6,
    k_stacked_layout_container_widget_property_flags = 3,

    _stacked_layout_container_widget_flag_horizontal = 8,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_stacked_layout_container_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_container_widget>::get()),
    k_stacked_layout_container_widget_type_name,
    k_stacked_layout_container_widget_type_flags,
    cui_component_create<c_stacked_layout_container_widget>,
    cui_component_clone<c_stacked_layout_container_widget>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_stacked_layout_container_widget_properties[] =
{
    {
        {
            k_stacked_layout_container_widget_property_horizontal,
            _cui_property_type_bool,
            k_stacked_layout_container_widget_property_flags,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_stacked_layout_container_widget,
            bool,
            &c_stacked_layout_container_widget::is_horizontal>,
        cui_set_scalar_property_by_value<
            c_stacked_layout_container_widget,
            bool,
            &c_stacked_layout_container_widget::set_horizontal>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_stacked_layout_container_widget>::g_instance(
    c_cui_class_property_table<c_cui_container_widget>::get_instance(),
    g_stacked_layout_container_widget_properties,
    NUMBEROF(g_stacked_layout_container_widget_properties));

/* ---------- public code */

c_stacked_layout_container_widget::c_stacked_layout_container_widget(void) :
    c_cui_container_widget(
        c_cui_class_component_description<c_stacked_layout_container_widget>::get(),
        c_cui_class_property_table<c_stacked_layout_container_widget>::get_instance())
{
}

c_stacked_layout_container_widget::c_stacked_layout_container_widget(c_stacked_layout_container_widget const & other) :
    c_cui_container_widget(other)
{
}

c_stacked_layout_container_widget::~c_stacked_layout_container_widget(void)
{
}

void c_stacked_layout_container_widget::set_orientation(e_orientation orientation)
{
    set_flag(_stacked_layout_container_widget_flag_horizontal, orientation == _orientation_horizontal);
    update_bounds();
}

bool c_stacked_layout_container_widget::is_vertical(void) const
{
    return !test_flag(_stacked_layout_container_widget_flag_horizontal);
}

bool c_stacked_layout_container_widget::is_horizontal(void) const
{
    return test_flag(_stacked_layout_container_widget_flag_horizontal);
}

void c_stacked_layout_container_widget::set_horizontal(bool horizontal)
{
    set_orientation(horizontal ? _orientation_horizontal : _orientation_vertical);
}

/* ---------- private code */

void c_stacked_layout_container_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);
    if (animation_enabled())
    {
        update_bounds();
    }
}

void c_stacked_layout_container_widget::update_bounds(void)
{
    float position = 0.0f;
    for (c_cui_widget * child = get_first_child_widget(); child != 0; child = get_next_child_widget(child))
    {
        if (is_vertical())
        {
            child->set_top(position);
            position += child->get_height();
        }
        else
        {
            child->set_left(position);
            position += child->get_width();
        }
    }
}

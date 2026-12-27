/* ---------- headers */

#include "omaha\interface\widgets\simple_subscreen_widget.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template bool cui_get_scalar_property_by_return_value<c_simple_subscreen_widget, s_tag_reference const *, &c_simple_subscreen_widget::get_screen_reference>(void const *, long, s_cui_property_value *);
template bool cui_try_set_scalar_property_by_const_pointer<c_simple_subscreen_widget, s_tag_reference, &c_simple_subscreen_widget::set_screen_reference>(void *, long, s_cui_property_value const *);
template bool cui_get_scalar_property_by_return_value<c_simple_subscreen_widget, c_cui_string_id, &c_simple_subscreen_widget::get_transition_in_animation_name>(void const *, long, s_cui_property_value *);
template bool cui_set_scalar_property_by_value<c_simple_subscreen_widget, c_cui_string_id, &c_simple_subscreen_widget::set_transition_in_animation_name>(void *, long, s_cui_property_value const *);

static s_cui_object_property_table_entry g_simple_subscreen_widget_properties[] =
{
    {
        { 0x000E0569, _cui_property_type_tag_reference, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_simple_subscreen_widget, s_tag_reference const *, &c_simple_subscreen_widget::get_screen_reference>,
        cui_try_set_scalar_property_by_const_pointer<c_simple_subscreen_widget, s_tag_reference, &c_simple_subscreen_widget::set_screen_reference>
    },
    {
        { 0x000E064E, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_simple_subscreen_widget, c_cui_string_id, &c_simple_subscreen_widget::get_transition_in_animation_name>,
        cui_set_scalar_property_by_value<c_simple_subscreen_widget, c_cui_string_id, &c_simple_subscreen_widget::set_transition_in_animation_name>
    }
};

s_cui_component_description const c_cui_class_component_description<c_simple_subscreen_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_subscreen_widget>::get()),
    0x0010013A,
    14,
    &cui_component_create<c_simple_subscreen_widget>,
    &cui_component_clone<c_simple_subscreen_widget>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_simple_subscreen_widget>::g_instance(
    c_cui_class_property_table<c_subscreen_widget>::get_instance(),
    g_simple_subscreen_widget_properties,
    sizeof(g_simple_subscreen_widget_properties) / sizeof(g_simple_subscreen_widget_properties[0]));

/* ---------- public code */

c_simple_subscreen_widget::c_simple_subscreen_widget(void) :
    c_subscreen_widget(
        c_cui_class_component_description<c_simple_subscreen_widget>::get(),
        c_cui_class_property_table<c_simple_subscreen_widget>::get_instance()),
    m_transition_in_animation_name(0x000A000A)
{
    tag_reference_initialize(&m_screen_reference);
}

bool c_simple_subscreen_widget::set_screen_reference(s_tag_reference const * screen_reference)
{
    assert_decomp(screen_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\simple_subscreen_widget.cpp", 76);
    bool result = false;
    if (cui_tag_reference_property_valid(get_name(), "c_simple_subscreen_widget::set_screen_reference", screen_reference, 'cusc'))
    {
        set_screen_reference_changed(screen_reference->index != m_screen_reference.index);
        m_screen_reference = *screen_reference;
        result = true;
    }
    return result;
}

/* ---------- private code */

void c_simple_subscreen_widget::set_screen_reference_changed(bool changed)
{
    set_flag(8, changed);
}

bool c_simple_subscreen_widget::get_screen_reference_changed(void) const
{
    return test_flag(8);
}

void c_simple_subscreen_widget::do_initialize(c_cui_update_context * update_context)
{
    c_cui_widget::do_initialize(update_context);
    if (get_subscreen() == NULL && m_screen_reference.index != NONE)
    {
        load_subscreen(update_context, &m_screen_reference, m_transition_in_animation_name, get_screen_pipe());
    }
}

void c_simple_subscreen_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);
    if (get_screen_reference_changed())
    {
        if (m_screen_reference.index != NONE)
        {
            c_subscreen_widget::do_load_subscreen(update_context, &m_screen_reference, m_transition_in_animation_name, get_screen_pipe());
        }
        set_screen_reference_changed(false);
    }
    update_subscreens(update_context);
    update_focus(update_context);
}

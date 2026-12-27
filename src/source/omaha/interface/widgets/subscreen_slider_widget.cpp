/* ---------- headers */

#include "omaha\interface\widgets\subscreen_slider_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\animation\cui_component_animation.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"

/* ---------- constants */

enum
{
    k_subscreen_slider_widget_component_name = 0x00100156,
    k_subscreen_slider_widget_component_flags = 0x0000000E,
    k_default_initial_transition_in_animation_name = 0x000A000A,
    k_cui_screen_group_tag = 'cusc',
    k_invalid_animation_name = -1,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_subscreen_slider_widget_properties[] =
{
    {
        { 0x000E02EB, _cui_property_type_tag_reference, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_subscreen_slider_widget, s_tag_reference const *, &c_subscreen_slider_widget::get_initial_screen_reference>,
        cui_try_set_scalar_property_by_const_pointer<c_subscreen_slider_widget, s_tag_reference, &c_subscreen_slider_widget::set_initial_screen_reference>,
    },
    {
        { 0x000E02F3, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_subscreen_slider_widget, c_cui_string_id, &c_subscreen_slider_widget::get_initial_transition_in_animation_name>,
        cui_set_scalar_property_by_value<c_subscreen_slider_widget, c_cui_string_id, &c_subscreen_slider_widget::set_initial_transition_in_animation_name>,
    },
    {
        { 0x000E046B, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_subscreen_slider_widget, c_cui_string_id, &c_subscreen_slider_widget::get_on_slide_left_animation_name>,
        cui_set_scalar_property_by_value<c_subscreen_slider_widget, c_cui_string_id, &c_subscreen_slider_widget::set_on_slide_left_animation_name>,
    },
    {
        { 0x000E046C, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_subscreen_slider_widget, c_cui_string_id, &c_subscreen_slider_widget::get_on_slide_right_animation_name>,
        cui_set_scalar_property_by_value<c_subscreen_slider_widget, c_cui_string_id, &c_subscreen_slider_widget::set_on_slide_right_animation_name>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_subscreen_slider_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_subscreen_widget>::get()),
    k_subscreen_slider_widget_component_name,
    k_subscreen_slider_widget_component_flags,
    &cui_component_create<c_subscreen_slider_widget>,
    0,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_subscreen_slider_widget>::g_instance(
    c_cui_class_property_table<c_subscreen_widget>::get_instance(),
    g_subscreen_slider_widget_properties,
    sizeof(g_subscreen_slider_widget_properties) / sizeof(g_subscreen_slider_widget_properties[0]));

/* ---------- public code */

c_subscreen_slider_widget::c_subscreen_slider_widget(void) :
    c_subscreen_widget(
        c_cui_class_component_description<c_subscreen_slider_widget>::get(),
        c_cui_class_property_table<c_subscreen_slider_widget>::get_instance()),
    m_initial_transition_in_animation_name(k_default_initial_transition_in_animation_name),
    m_on_slide_left_animation_name(k_invalid_animation_name),
    m_on_slide_right_animation_name(k_invalid_animation_name),
    m_next_subscreen_offset(0.0f),
    m_last_active_subscreen(0)
{
    cui_tag_reference_initialize(&m_initial_screen_reference);
    set_max_subscreen_count(0x7FFFFFFF);
}

bool c_subscreen_slider_widget::set_initial_screen_reference(s_tag_reference const * initial_screen_reference)
{
    assert_decomp(
        initial_screen_reference,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\subscreen_slider_widget.cpp",
        118);

    bool result = false;
    if (cui_tag_reference_property_valid(
        get_name(),
        "c_subscreen_slider_widget::set_initial_screen_reference",
        initial_screen_reference,
        k_cui_screen_group_tag))
    {
        m_initial_screen_reference = *initial_screen_reference;
        result = true;
    }
    return result;
}

/* ---------- private code */

void c_subscreen_slider_widget::do_initialize(c_cui_update_context * update_context)
{
    c_cui_widget::do_initialize(update_context);
    if (m_initial_screen_reference.index != NONE)
    {
        load_subscreen(
            update_context,
            &m_initial_screen_reference,
            m_initial_transition_in_animation_name,
            get_screen_pipe());
    }
}

void c_subscreen_slider_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);

    float total_width = 0.0f;
    {
        c_cui_screen_widget * child_screen = cui_static_cast<c_cui_screen_widget *>(get_first_child());
        while (child_screen != 0)
        {
            total_width += cui_screen_get_root_container(child_screen)->get_width();
            child_screen = cui_static_cast<c_cui_screen_widget *>(child_screen->get_next_child(child_screen));
        }
    }

    m_next_subscreen_offset = (total_width < get_width()) ? 0.0f : (get_width() - total_width);

    {
        c_cui_screen_widget * current_screen = cui_static_cast<c_cui_screen_widget *>(get_first_child());
        while (current_screen != 0)
        {
            c_cui_container_widget * root_container = cui_screen_get_root_container(current_screen);
            root_container->set_left(m_next_subscreen_offset);
            m_next_subscreen_offset += root_container->get_width();
            current_screen = cui_static_cast<c_cui_screen_widget *>(current_screen->get_next_child(current_screen));
        }
    }

    c_cui_screen_widget * active_subscreen = get_active_subscreen();
    if (active_subscreen != m_last_active_subscreen)
    {
        if (active_subscreen != 0)
        {
            c_cui_widget * focused_widget = active_subscreen->get_focused_widget();
            if (animation_enabled() &&
                active_subscreen->get_next_sibling() != 0 &&
                m_on_slide_right_animation_name != k_invalid_animation_name &&
                m_on_slide_right_animation_name != 0)
            {
                cui_component_stop_animation(active_subscreen, m_on_slide_left_animation_name, true);
                cui_component_start_animation(active_subscreen, m_on_slide_right_animation_name, true, true, true);
            }
            if (focused_widget != 0)
            {
                focused_widget->set_focused(true);
            }
        }
        m_last_active_subscreen = active_subscreen;
    }

    update_subscreens(update_context);
    update_focus(update_context);
}

void c_subscreen_slider_widget::do_set_subscreen(c_cui_screen_widget * subscreen)
{
    if (animation_enabled())
    {
        for (c_cui_screen_widget * child_screen = cui_static_cast<c_cui_screen_widget *>(get_last_child());
            child_screen != 0;
            child_screen = cui_static_cast<c_cui_screen_widget *>(child_screen->get_prev_sibling()))
        {
            c_cui_widget * focused_widget = child_screen->get_focused_widget();
            if (m_on_slide_left_animation_name != k_invalid_animation_name &&
                m_on_slide_left_animation_name != 0)
            {
                cui_component_stop_animation(child_screen, m_on_slide_right_animation_name, true);
                cui_component_start_animation(child_screen, m_on_slide_left_animation_name, true, false, true);
            }
            if (focused_widget != 0)
            {
                focused_widget->set_focused(false);
            }
        }
    }

    m_last_active_subscreen = 0;
    cui_screen_get_root_container(subscreen)->set_left(m_next_subscreen_offset);
    add_child(subscreen);
}

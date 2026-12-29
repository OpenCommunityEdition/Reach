/* ---------- headers */

#include "omaha\interface\widgets\subscreen_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_load.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_render_context.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_memory.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\subscreen_widget.cpp"

/* ---------- constants */

enum
{
    k_subscreen_widget_type_name = 0x00100158,
    k_subscreen_widget_category = 14,
    k_default_max_subscreen_count = 2,
    k_default_transition_out_animation_name = 0x000A000B,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_subscreen_widget_properties[] =
{
    {
        { 0x000E0568, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_subscreen_widget,
            c_screen_pipe_component *,
            &c_subscreen_widget::get_screen_pipe>,
        cui_set_scalar_property_by_value<
            c_subscreen_widget,
            c_screen_pipe_component *,
            &c_subscreen_widget::set_screen_pipe>
    },
    {
        { 0x000E0424, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_subscreen_widget,
            long,
            &c_subscreen_widget::get_max_subscreen_count>,
        cui_set_scalar_property_by_value<
            c_subscreen_widget,
            long,
            &c_subscreen_widget::set_max_subscreen_count>
    },
    {
        { 0x000E0547, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_subscreen_widget,
            c_cui_widget *,
            &c_subscreen_widget::get_return_focus_to>,
        cui_set_scalar_property_by_value<
            c_subscreen_widget,
            c_cui_widget *,
            &c_subscreen_widget::set_return_focus_to>
    },
    {
        { 0x000E0610, _cui_property_type_component_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_subscreen_widget,
            c_cui_screen_widget *,
            &c_subscreen_widget::get_subscreen>,
        0
    },
    {
        { 0x000E064F, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_subscreen_widget,
            c_cui_string_id,
            &c_subscreen_widget::get_transition_out_animation_name>,
        cui_set_scalar_property_by_value<
            c_subscreen_widget,
            c_cui_string_id,
            &c_subscreen_widget::set_transition_out_animation_name>
    },
};

s_cui_component_description const c_cui_class_component_description<c_subscreen_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_container_widget>::get()),
    k_subscreen_widget_type_name,
    k_subscreen_widget_category,
    0,
    0,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_subscreen_widget>::g_instance(
    c_cui_class_property_table<c_cui_container_widget>::get_instance(),
    g_subscreen_widget_properties,
    sizeof(g_subscreen_widget_properties) / sizeof(g_subscreen_widget_properties[0]));

/* ---------- public code */

c_subscreen_widget::c_subscreen_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_container_widget(description, property_table),
    m_screen_pipe(0),
    m_active_subscreen(0),
    m_max_subscreen_count(k_default_max_subscreen_count),
    m_default_transition_in_animation_name(k_default_transition_out_animation_name)
{
}

void c_subscreen_widget::close_subscreen(long transition_out_animation_name)
{
    c_cui_screen_widget * subscreen = cui_static_cast<c_cui_screen_widget *>(get_last_child());
    if (subscreen != 0 && !subscreen->is_closing())
    {
        subscreen->close(transition_out_animation_name);
    }
}

void c_subscreen_widget::close_subscreen(void)
{
    close_subscreen(m_default_transition_in_animation_name);
}

c_cui_screen_widget * c_subscreen_widget::get_subscreen(void) const
{
    return cui_static_cast<c_cui_screen_widget *>(get_last_child());
}

c_cui_screen_widget * c_subscreen_widget::get_active_subscreen(void) const
{
    c_cui_screen_widget * selected = 0;
    c_cui_screen_widget * candidate = cui_static_cast<c_cui_screen_widget *>(get_last_child());
    while (candidate != 0)
    {
        if (!candidate->is_closing())
        {
            selected = candidate;
            break;
        }
        candidate = cui_static_cast<c_cui_screen_widget *>(get_prev_child(candidate));
    }
    return selected;
}

void c_subscreen_widget::set_screen_pipe(c_screen_pipe_component * screen_pipe)
{
    m_screen_pipe = screen_pipe;
}

long c_subscreen_widget::get_max_subscreen_count(void) const
{
    return m_max_subscreen_count;
}

c_cui_widget * c_subscreen_widget::get_return_focus_to(void) const
{
    return static_cast<c_cui_widget *>(m_active_subscreen);
}

void c_subscreen_widget::set_return_focus_to(c_cui_widget * return_focus_to)
{
    m_active_subscreen = static_cast<c_cui_screen_widget *>(return_focus_to);
}

void c_subscreen_widget::set_transition_out_animation_name(c_cui_string_id transition_out_animation_name)
{
    m_default_transition_in_animation_name = transition_out_animation_name;
}

/* ---------- private code */

void c_subscreen_widget::get_subscreen_parameters(
    c_cui_update_context * update_context,
    long transition_in_animation_name,
    s_cui_screen_parameters * out_screen_parameters) const
{
    assert_tag_debug_untracked_jul_11_2011(112, update_context);
    assert_tag_debug_untracked_jul_11_2011(113, out_screen_parameters);

    c_cui_screen_widget * parent_screen = update_context->get_screen();
    out_screen_parameters->m_window_index = update_context->get_window_index();
    if (parent_screen != 0)
    {
        out_screen_parameters->m_controller_flags = parent_screen->get_input_controller_mask();
        out_screen_parameters->m_unknown_08 = parent_screen->get_theme_name();
    }
    else
    {
        out_screen_parameters->m_controller_flags = c_flags<e_controller_index, unsigned char, k_number_of_controllers, s_default_enum_string_resolver>();
        out_screen_parameters->m_unknown_08 = k_cui_default_theme;
    }
    out_screen_parameters->m_unknown_0C = transition_in_animation_name;
    out_screen_parameters->m_unknown_10 = false;
}

c_cui_screen_widget * c_subscreen_widget::load_subscreen(
    c_cui_update_context * update_context,
    long screen_tag_index,
    s_cui_screen_parameters const * screen_parameters) const
{
    assert_tag_debug_untracked_jul_11_2011(139, update_context);
    assert_tag_debug_untracked_jul_11_2011(140, screen_tag_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(141, screen_parameters);

    long resolution_name = cui_get_window_resolution_name(screen_parameters->m_window_index);
    c_cui_screen_widget * subscreen = cui_load_screen_by_tag_index(screen_tag_index, resolution_name, screen_parameters->m_unknown_08);
    if (subscreen != 0)
    {
        subscreen->set_subscreen(true);
        subscreen->set_window_index(screen_parameters->m_window_index);
        subscreen->set_input_controller_mask(screen_parameters->m_controller_flags);
        subscreen->set_close_on_sign_out(screen_parameters->m_unknown_10);
    }
    return subscreen;
}

void c_subscreen_widget::do_set_subscreen(c_cui_screen_widget * subscreen)
{
    close_subscreen();
    add_child(subscreen);
}

bool c_subscreen_widget::do_load_subscreen(
    c_cui_update_context * update_context,
    s_tag_reference const * screen_reference,
    long transition_in_animation_name,
    c_screen_pipe_component * screen_pipe)
{
    s_cui_screen_parameters screen_parameters;
    get_subscreen_parameters(update_context, transition_in_animation_name, &screen_parameters);
    c_cui_screen_widget * subscreen = load_subscreen(update_context, screen_reference->index, &screen_parameters);
    if (subscreen != 0)
    {
        c_cui_update_context subscreen_update_context(*update_context, subscreen);
        if (screen_pipe != 0)
        {
            if (!screen_pipe->is_open())
            {
                screen_pipe->create_and_connect_pipe();
            }
            c_screen_pipe_component::connect(screen_pipe, subscreen);
        }
        subscreen->pre_update(&subscreen_update_context);
        subscreen->update(&subscreen_update_context);
        set_subscreen(subscreen);
        subscreen->initialize(&subscreen_update_context);
        subscreen->transition_in(screen_parameters.m_unknown_0C);
        subscreen->update(&subscreen_update_context);
    }
    return subscreen != 0;
}

bool c_subscreen_widget::do_is_focusable(void) const
{
    return get_active_subscreen() != 0;
}

bool c_subscreen_widget::do_dispatch_input_event(
    c_cui_update_context * update_context,
    c_cui_input_event * input_event)
{
    c_cui_screen_widget * subscreen = get_active_subscreen();
    bool result = false;
    if (subscreen != 0)
    {
        c_cui_update_context subscreen_update_context(*update_context, subscreen);
        result = subscreen->dispatch_input_event(&subscreen_update_context, input_event);
    }
    return result;
}

void c_subscreen_widget::do_render(c_cui_render_context * render_context) const
{
    c_cui_screen_widget * saved_screen = render_context->get_screen();
    c_cui_component * first_child = get_first_child();
    if (first_child != 0)
    {
        render_context->render_begin_container(get_name());
    }
    for (c_cui_screen_widget * subscreen = static_cast<c_cui_screen_widget *>(first_child);
         subscreen != 0;
         subscreen = cui_static_cast<c_cui_screen_widget *>(get_next_child_widget(subscreen)))
    {
        render_context->set_screen(subscreen);
        subscreen->render(render_context);
    }
    if (first_child != 0)
    {
        render_context->render_end_container(get_name());
    }
    render_context->set_screen(saved_screen);
}

void c_subscreen_widget::update_subscreens(c_cui_update_context * update_context)
{
    c_cui_screen_widget * parent_screen = update_context->get_screen();
    c_flags<e_controller_index, unsigned char, k_number_of_controllers, s_default_enum_string_resolver> input_controller_mask =
        (parent_screen != 0)
            ? parent_screen->get_input_controller_mask()
            : c_flags<e_controller_index, unsigned char, k_number_of_controllers, s_default_enum_string_resolver>();
    long count = 0;
    c_cui_screen_widget * current_subscreen = cui_static_cast<c_cui_screen_widget *>(get_last_child());
    while (current_subscreen != 0)
    {
        c_cui_screen_widget * prev_subscreen = cui_static_cast<c_cui_screen_widget *>(get_prev_child(current_subscreen));
        count++;
        if (current_subscreen->is_dead() || count > m_max_subscreen_count)
        {
            remove_child(current_subscreen);
            ui_track_delete(current_subscreen);
        }
        current_subscreen = prev_subscreen;
    }
    for (c_cui_screen_widget * child = cui_static_cast<c_cui_screen_widget *>(get_first_child());
         child != 0;
         child = cui_static_cast<c_cui_screen_widget *>(get_next_child(child)))
    {
        c_cui_update_context child_context(*update_context, child);
        child->set_input_controller_mask(input_controller_mask);
        child->update(&child_context);
    }
}

void c_subscreen_widget::update_focus(c_cui_update_context * update_context)
{
    if (is_focused() && get_active_subscreen() == 0)
    {
        update_context->transfer_focus(m_active_subscreen);
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

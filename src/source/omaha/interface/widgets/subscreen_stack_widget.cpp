/* ---------- headers */

#include "omaha\interface\widgets\subscreen_stack_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_binding_context.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\interface\widgets\list_widget.h"
#include "omaha\tag_files\string_ids.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\subscreen_stack_widget.cpp"

/* ---------- constants */

enum
{
    k_subscreen_stack_widget_type_name = 0x00100157,
    k_subscreen_stack_widget_category = 14,
    k_default_transition_in_animation_name = 0x000A000A,
    k_cui_screen_tag_group = 0x63757363, // 'cusc'
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_subscreen_stack_widget_properties[] =
{
    {
        { 0x000E02EB, _cui_property_type_tag_reference, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_subscreen_stack_widget,
            s_tag_reference const *,
            &c_subscreen_stack_widget::get_initial_screen_reference>,
        cui_try_set_scalar_property_by_const_pointer<
            c_subscreen_stack_widget,
            s_tag_reference,
            &c_subscreen_stack_widget::set_initial_screen_reference>
    },
    {
        { 0x000E02F3, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_subscreen_stack_widget,
            c_cui_string_id,
            &c_subscreen_stack_widget::get_initial_transition_in_animation_name>,
        cui_set_scalar_property_by_value<
            c_subscreen_stack_widget,
            c_cui_string_id,
            &c_subscreen_stack_widget::set_initial_transition_in_animation_name>
    },
    {
        { 0x000E0548, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_subscreen_stack_widget,
            c_cui_string_id,
            &c_subscreen_stack_widget::get_return_transition_in_animation_name>,
        cui_set_scalar_property_by_value<
            c_subscreen_stack_widget,
            c_cui_string_id,
            &c_subscreen_stack_widget::set_return_transition_in_animation_name>
    },
};

s_cui_component_description const c_cui_class_component_description<c_subscreen_stack_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_subscreen_widget>::get()),
    k_subscreen_stack_widget_type_name,
    k_subscreen_stack_widget_category,
    &cui_component_create<c_subscreen_stack_widget>,
    &cui_component_clone<c_subscreen_stack_widget>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_subscreen_stack_widget>::g_instance(
    c_cui_class_property_table<c_subscreen_widget>::get_instance(),
    g_subscreen_stack_widget_properties,
    sizeof(g_subscreen_stack_widget_properties) / sizeof(g_subscreen_stack_widget_properties[0]));

/* ---------- public code */

c_subscreen_stack_widget::c_subscreen_stack_widget(void) :
    c_subscreen_widget(
        c_cui_class_component_description<c_subscreen_stack_widget>::get(),
        c_cui_class_property_table<c_subscreen_stack_widget>::get_instance()),
    m_initial_transition_in_animation_name(k_default_transition_in_animation_name),
    m_return_transition_in_animation_name(k_default_transition_in_animation_name),
    m_stack()
{
    tag_reference_initialize(&m_initial_screen_reference);
}

c_subscreen_stack_widget::c_subscreen_stack_widget(c_subscreen_stack_widget const & other) :
    c_subscreen_widget(other),
    m_initial_screen_reference(other.m_initial_screen_reference),
    m_initial_transition_in_animation_name(other.m_initial_transition_in_animation_name),
    m_return_transition_in_animation_name(other.m_return_transition_in_animation_name),
    m_stack(other.m_stack)
{
}

s_tag_reference const * c_subscreen_stack_widget::get_initial_screen_reference(void) const
{
    return &m_initial_screen_reference;
}

bool c_subscreen_stack_widget::set_initial_screen_reference(s_tag_reference const * initial_screen_reference)
{
#line 104 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\subscreen_stack_widget.cpp"
    assert_tag_debug_untracked_jul_11_2011(104, initial_screen_reference);
    bool result = false;
    if (cui_tag_reference_property_valid(
            get_name(),
            "c_subscreen_stack_widget::set_initial_screen_reference",
            initial_screen_reference,
            k_cui_screen_tag_group))
    {
        m_initial_screen_reference = *initial_screen_reference;
        result = true;
    }
    return result;
}

c_cui_string_id c_subscreen_stack_widget::get_initial_transition_in_animation_name(void) const
{
    return c_cui_string_id(m_initial_transition_in_animation_name);
}

void c_subscreen_stack_widget::set_initial_transition_in_animation_name(c_cui_string_id animation_name)
{
    m_initial_transition_in_animation_name = animation_name;
}

c_cui_string_id c_subscreen_stack_widget::get_return_transition_in_animation_name(void) const
{
    return c_cui_string_id(m_return_transition_in_animation_name);
}

void c_subscreen_stack_widget::set_return_transition_in_animation_name(c_cui_string_id animation_name)
{
    m_return_transition_in_animation_name = animation_name;
}

void c_subscreen_stack_widget::do_initialize(c_cui_update_context * update_context)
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

void c_subscreen_stack_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);
    c_cui_screen_widget * current_subscreen = get_subscreen();
    if ((current_subscreen == NULL || current_subscreen->is_closing()) && !m_stack.empty())
    {
        s_stack_entry const & stack_entry = m_stack[m_stack.top()];
#line 130 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\subscreen_stack_widget.cpp"
        assert_tag_debug_untracked_jul_11_2011(130, stack_entry.screen_tag_index != NONE);

        s_cui_screen_parameters screen_parameters;
        get_subscreen_parameters(update_context, m_return_transition_in_animation_name, &screen_parameters);
        c_cui_screen_widget * new_subscreen = load_subscreen(update_context, stack_entry.screen_tag_index, &screen_parameters);
        if (new_subscreen != NULL)
        {
            c_cui_update_context subscreen_update_context(*update_context, new_subscreen);

            if (current_subscreen != NULL && stack_entry.return_pipe_name != -1 && stack_entry.return_pipe_name != 0)
            {
                c_cui_binding_context * binding_context = current_subscreen->get_binding_scope()->get_binding_context();
                if (binding_context != NULL)
                {
                    c_screen_pipe_component * return_pipe =
                        cui_dynamic_cast<c_screen_pipe_component *>(
                            binding_context->find_component_by_name(stack_entry.return_pipe_name));
                    if (return_pipe != NULL)
                    {
                        if (!c_screen_pipe_component::connect(return_pipe, new_subscreen))
                        {
                            generate_event(
                                _event_error,
                                "cui:subscreen_stack_widget: couldn't connect return pipe %s",
                                string_id_get_string_const(stack_entry.return_pipe_name));
                        }
                    }
                    else
                    {
                        generate_event(
                            _event_error,
                            "cui:subscreen_stack_widget: couldn't find return pipe %s",
                            string_id_get_string_const(stack_entry.return_pipe_name));
                    }
                }
            }

            if (stack_entry.focused_widget_name != -1 && stack_entry.focused_widget_name != 0)
            {
                c_cui_widget * focused_widget =
                    cui_dynamic_cast<c_cui_widget *>(
                        cui_component_get_first_descendant(new_subscreen, stack_entry.focused_widget_name));
                if (focused_widget != NULL)
                {
                    c_list_widget * focused_list = cui_dynamic_cast<c_list_widget *>(focused_widget);
                    new_subscreen->transfer_focus(focused_widget);
                    if (focused_list != NULL)
                    {
                        focused_list->set_initial_selected_item_index(stack_entry.focused_list_selected_item_index);
                        focused_list->set_selected_item_index(stack_entry.focused_list_selected_item_index);
                    }
                }
            }

            new_subscreen->pre_update(&subscreen_update_context);
            new_subscreen->update(&subscreen_update_context);
            set_subscreen(new_subscreen);
            new_subscreen->initialize(&subscreen_update_context);
            new_subscreen->transition_in(screen_parameters.m_unknown_0C);
            new_subscreen->update(&subscreen_update_context);
            m_stack.pop();
        }
    }

    update_subscreens(update_context);
    update_focus(update_context);
}

bool c_subscreen_stack_widget::do_load_subscreen(
    c_cui_update_context * update_context,
    s_tag_reference const * screen_reference,
    long transition_in_animation_name,
    c_screen_pipe_component * screen_pipe)
{
    s_stack_entry stack_entry;
    c_cui_screen_widget * current_subscreen = get_subscreen();
    if (current_subscreen != NULL)
    {
        long const tag_index = current_subscreen->get_tag_index();
        if (tag_index != NONE)
        {
            if (!m_stack.full())
            {
                c_cui_widget * focused_widget = current_subscreen->get_focused_widget();
                c_list_widget * focused_list = cui_dynamic_cast<c_list_widget *>(focused_widget);
                stack_entry.screen_tag_index = tag_index;
                stack_entry.focused_widget_name = (focused_widget != NULL) ? focused_widget->get_name() : NONE;
                stack_entry.focused_list_selected_item_index = (focused_list != NULL) ? focused_list->get_selected_item_index() : NONE;
                stack_entry.return_pipe_name = (screen_pipe != NULL) ? screen_pipe->get_name() : NONE;
                m_stack.push_back(stack_entry);
            }
            else
            {
                generate_event(_event_error, "cui:subscreen_stack_widget: no more room on stack");
            }
        }
        else
        {
            generate_event(_event_error, "cui:subscreen_stack_widget: not pushing screen with tag index of NONE");
        }
    }
    return c_subscreen_widget::do_load_subscreen(update_context, screen_reference, transition_in_animation_name, screen_pipe);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

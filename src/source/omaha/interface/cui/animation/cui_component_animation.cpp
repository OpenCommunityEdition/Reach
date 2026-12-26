/* ---------- headers */

#include "omaha\interface\cui\animation\cui_component_animation.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\cui\animation\cui_animation_manager.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_widget.h"
#include "omaha\tag_files\string_ids.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\animation\\cui_component_animation.cpp"

/* ---------- constants */

long const k_string_id_empty_string = 0;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

s_cui_animation_component_definition const * cui_component_get_templated_animation_component_definition(
    s_cui_component_screen_definition const * screen_definition,
    s_cui_component_definition const * component_definition,
    long resolution_name,
    long theme_name,
    long animation_name)
{
    s_cui_animation_component_definition const * result =
        cui_definitions_find_overlay_animation_component(
            &screen_definition->overlays,
            resolution_name,
            theme_name,
            animation_name,
            component_definition->name);

    if (result == 0)
    {
        s_cui_component_screen_definition const * template_screen = 0;
        s_cui_component_definition const * template_component = 0;
        if (cui_definitions_get_component_template(
                screen_definition,
                component_definition,
                &template_screen,
                &template_component))
        {
            result = cui_component_get_templated_animation_component_definition(
                template_screen,
                template_component,
                resolution_name,
                theme_name,
                animation_name);
        }
    }

    return result;
}

s_cui_animation_component_definition const * cui_component_get_animation_component_definition(
    c_cui_component * component,
    long animation_name)
{
    assert_tag_debug_untracked_jul_11_2011(43, component);
    assert_tag_debug_untracked_jul_11_2011(44, animation_name != k_string_id_invalid);
    assert_tag_debug_untracked_jul_11_2011(45, animation_name != k_string_id_empty_string);

    s_cui_component_screen_definition const * screen_definition = component->get_screen_definition();
    s_cui_animation_component_definition const * animation_definition = 0;

    if (screen_definition != 0)
    {
        c_cui_component_context * component_context = component->get_context();
        long resolution_name = k_cui_default_resolution;
        long theme_name = k_cui_default_theme;
        long component_name = component->get_name();

        if (component_context != 0)
        {
            resolution_name = component_context->get_resolution_name();
            theme_name = component_context->get_theme_name();
        }

        s_cui_component_definition const * component_definition =
            cui_definitions_find_component(screen_definition, component_name);

        if (component_definition != 0)
        {
            animation_definition = cui_component_get_templated_animation_component_definition(
                screen_definition,
                component_definition,
                resolution_name,
                theme_name,
                animation_name);
        }
        else
        {
            animation_definition = cui_definitions_find_overlay_animation_component(
                &screen_definition->overlays,
                resolution_name,
                theme_name,
                animation_name,
                component_name);
        }
    }

    return animation_definition;
}

unsigned long cui_component_get_animation_total_milliseconds(
    c_cui_widget * component,
    long animation_name,
    bool recursive)
{
    assert_tag_debug_untracked_jul_11_2011(86, component);

    c_cui_component_context * component_context = component->get_context();

    assert_tag_debug_untracked_jul_11_2011(90, component_context);

    s_cui_animation_component_definition const * definition =
        cui_component_get_animation_component_definition(component, animation_name);

    unsigned long total_milliseconds = definition != 0 ? definition->total_milliseconds : 0;

    if (recursive)
    {
        for (c_cui_widget * child = component->get_first_child_widget();
             child != 0;
             child = component->get_next_child_widget(child))
        {
            total_milliseconds = MAX(
                total_milliseconds,
                cui_component_get_animation_total_milliseconds(child, animation_name, true));
        }
    }

    return total_milliseconds;
}

void cui_component_start_animation_at(
    c_cui_widget * component,
    long animation_name,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop,
    bool recursive)
{
    assert_tag_debug_untracked_jul_11_2011(117, component);

    c_cui_component_context * component_context = component->get_context();
    c_cui_animation_manager * animation_manager = component->get_animation_manager();

    assert_tag_debug_untracked_jul_11_2011(122, component_context);
    assert_tag_debug_untracked_jul_11_2011(123, animation_manager);

    if (!animation_manager->is_active(animation_name))
    {
        long component_name = component->get_name();
        s_cui_animation_component_definition const * definition =
            cui_component_get_animation_component_definition(component, animation_name);

        if (definition != 0)
        {
            if (!animation_manager->start(animation_name, definition, start_milliseconds, allow_looping, auto_stop))
            {
                generate_event(
                    _event_error,
                    "cui:animation: too many animations playing on component %s",
                    string_id_get_string_const(component_name));
            }
        }
    }

    if (recursive)
    {
        for (c_cui_widget * child = component->get_first_child_widget();
             child != 0;
             child = component->get_next_child_widget(child))
        {
            cui_component_start_animation_at(child, animation_name, start_milliseconds, allow_looping, auto_stop, true);
        }
    }
}

void cui_component_restart_animation_at(
    c_cui_widget * component,
    long animation_name,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop,
    bool recursive)
{
    assert_tag_debug_untracked_jul_11_2011(157, component);

    c_cui_animation_manager * animation_manager = component->get_animation_manager();

    assert_tag_debug_untracked_jul_11_2011(161, animation_manager);

    animation_manager->restart(animation_name, start_milliseconds, allow_looping, auto_stop);

    if (recursive)
    {
        for (c_cui_widget * child = component->get_first_child_widget();
             child != 0;
             child = component->get_next_child_widget(child))
        {
            cui_component_restart_animation_at(child, animation_name, start_milliseconds, allow_looping, auto_stop, true);
        }
    }
}

void cui_component_start_or_restart_animation_at(
    c_cui_widget * component,
    long animation_name,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop,
    bool recursive)
{
    assert_tag_debug_untracked_jul_11_2011(184, component);

    c_cui_component_context * component_context = component->get_context();
    c_cui_animation_manager * animation_manager = component->get_animation_manager();

    assert_tag_debug_untracked_jul_11_2011(189, component_context);
    assert_tag_debug_untracked_jul_11_2011(190, animation_manager);

    long component_name = component->get_name();
    s_cui_animation_component_definition const * definition =
        cui_component_get_animation_component_definition(component, animation_name);

    if (definition != 0)
    {
        if (!animation_manager->start_or_restart(animation_name, definition, start_milliseconds, allow_looping, auto_stop))
        {
            generate_event(
                _event_error,
                "cui:animation: too many animations playing on component %s",
                string_id_get_string_const(component_name));
        }
    }

    if (recursive)
    {
        for (c_cui_widget * child = component->get_first_child_widget();
             child != 0;
             child = component->get_next_child_widget(child))
        {
            cui_component_start_or_restart_animation_at(child, animation_name, start_milliseconds, allow_looping, auto_stop, true);
        }
    }
}

void cui_component_start_or_restart_animation_at(
    c_cui_widget * component,
    long animation_name,
    s_cui_animation_component_definition const * definition,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop,
    bool recursive)
{
    assert_tag_debug_untracked_jul_11_2011(225, component);
    assert_tag_debug_untracked_jul_11_2011(226, definition);

    c_cui_component_context * component_context = component->get_context();
    c_cui_animation_manager * animation_manager = component->get_animation_manager();

    assert_tag_debug_untracked_jul_11_2011(231, component_context);
    assert_tag_debug_untracked_jul_11_2011(232, animation_manager);

    long component_name = component->get_name();

    if (!animation_manager->start_or_restart(animation_name, definition, start_milliseconds, allow_looping, auto_stop))
    {
        generate_event(
            _event_error,
            "cui:animation: too many animations playing on component %s",
            string_id_get_string_const(component_name));
    }

    if (recursive)
    {
        for (c_cui_widget * child = component->get_first_child_widget();
             child != 0;
             child = component->get_next_child_widget(child))
        {
            cui_component_start_or_restart_animation_at(child, animation_name, definition, start_milliseconds, allow_looping, auto_stop, true);
        }
    }
}

void cui_component_finish_animation(
    c_cui_widget * component,
    long animation_name,
    bool allow_looping,
    bool auto_stop,
    bool recursive)
{
    assert_tag_debug_untracked_jul_11_2011(260, component);

    c_cui_component_context * component_context = component->get_context();
    c_cui_animation_manager * animation_manager = component->get_animation_manager();

    assert_tag_debug_untracked_jul_11_2011(265, component_context);
    assert_tag_debug_untracked_jul_11_2011(266, animation_manager);

    long component_name = component->get_name();
    s_cui_animation_component_definition const * definition =
        cui_component_get_animation_component_definition(component, animation_name);

    if (definition != 0)
    {
        unsigned long start_milliseconds =
            component_context->get_milliseconds() - definition->total_milliseconds;

        if (!animation_manager->start_or_restart(animation_name, definition, start_milliseconds, allow_looping, auto_stop))
        {
            generate_event(
                _event_error,
                "cui:animation: too many animations playing on component %s",
                string_id_get_string_const(component_name));
        }
    }

    if (recursive)
    {
        for (c_cui_widget * child = component->get_first_child_widget();
             child != 0;
             child = component->get_next_child_widget(child))
        {
            cui_component_finish_animation(child, animation_name, allow_looping, auto_stop, true);
        }
    }
}

void cui_component_stop_animation(
    c_cui_widget * component,
    long animation_name,
    bool recursive)
{
    assert_tag_debug_untracked_jul_11_2011(298, component);

    c_cui_animation_manager * animation_manager = component->get_animation_manager();

    assert_tag_debug_untracked_jul_11_2011(302, animation_manager);

    animation_manager->stop(animation_name);

    if (recursive)
    {
        for (c_cui_widget * child = component->get_first_child_widget();
             child != 0;
             child = component->get_next_child_widget(child))
        {
            cui_component_stop_animation(child, animation_name, true);
        }
    }
}

c_cui_component_context * c_cui_component::get_context(void)
{
    return m_component_context;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#ifndef __CUI_COMPONENT_ANIMATION_H__
#define __CUI_COMPONENT_ANIMATION_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_widget.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cui_animation_component_definition;
struct s_cui_component_definition;
struct s_cui_component_screen_definition;
class c_cui_component;
class c_cui_widget;

/* ---------- prototypes */

s_cui_animation_component_definition const * cui_component_get_templated_animation_component_definition(
    s_cui_component_screen_definition const * screen_definition,
    s_cui_component_definition const * component_definition,
    long resolution_name,
    long theme_name,
    long animation_name);

s_cui_animation_component_definition const * cui_component_get_animation_component_definition(
    c_cui_component * component,
    long animation_name);

unsigned long cui_component_get_animation_total_milliseconds(
    c_cui_widget * component,
    long animation_name,
    bool recursive);

void cui_component_start_animation(
    c_cui_widget * component,
    long animation_name,
    bool allow_looping,
    bool auto_stop,
    bool recursive);

void cui_component_start_animation_at(
    c_cui_widget * component,
    long animation_name,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop,
    bool recursive);

void cui_component_restart_animation_at(
    c_cui_widget * component,
    long animation_name,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop,
    bool recursive);

void cui_component_start_or_restart_animation_at(
    c_cui_widget * component,
    long animation_name,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop,
    bool recursive);

void cui_component_start_or_restart_animation_at(
    c_cui_widget * component,
    long animation_name,
    s_cui_animation_component_definition const * definition,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop,
    bool recursive);

void cui_component_finish_animation(
    c_cui_widget * component,
    long animation_name,
    bool allow_looping,
    bool auto_stop,
    bool recursive);

void cui_component_stop_animation(
    c_cui_widget * component,
    long animation_name,
    bool recursive);

/* ---------- globals */

/* ---------- public code */

#if defined(__CSERIES_ASSERTS_H__) && defined(__CUI_WIDGET_H__)
inline void cui_component_restart_animation(
    c_cui_widget * component,
    long animation_name,
    bool allow_looping,
    bool auto_stop,
    bool recursive)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_component_animation.h", 72);
    cui_component_restart_animation_at(component, animation_name, component->get_milliseconds(), allow_looping, auto_stop, recursive);
}

inline void cui_component_start_or_restart_animation(
    c_cui_widget * component,
    long animation_name,
    bool allow_looping,
    bool auto_stop,
    bool recursive)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_component_animation.h", 85);
    cui_component_start_or_restart_animation_at(component, animation_name, component->get_milliseconds(), allow_looping, auto_stop, recursive);
}

template<typename t_predicate>
void cui_component_start_animation_at(
    c_cui_widget * component,
    long animation_name,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop,
    t_predicate predicate)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_component_animation.h", 100);
    cui_component_start_animation_at(component, animation_name, start_milliseconds, allow_looping, auto_stop, false);
    for (c_cui_widget * child = component->get_first_child_widget();
         child != 0;
         child = component->get_next_child_widget(child))
    {
        if (predicate(child))
        {
            cui_component_start_animation_at(child, animation_name, start_milliseconds, allow_looping, auto_stop, predicate);
        }
    }
}

template<typename t_predicate>
void cui_component_start_animation(
    c_cui_widget * component,
    long animation_name,
    bool allow_looping,
    bool auto_stop,
    t_predicate predicate)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_component_animation.h", 171);
    cui_component_start_animation_at(component, animation_name, component->get_milliseconds(), allow_looping, auto_stop, predicate);
}

template<typename t_predicate>
void cui_component_finish_animation(
    c_cui_widget * component,
    long animation_name,
    bool allow_looping,
    bool auto_stop,
    t_predicate predicate)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_component_animation.h", 213);
    cui_component_finish_animation(component, animation_name, allow_looping, auto_stop, false);
    for (c_cui_widget * child = component->get_first_child_widget();
         child != 0;
         child = component->get_next_child_widget(child))
    {
        if (predicate(child))
        {
            cui_component_finish_animation(child, animation_name, allow_looping, auto_stop, predicate);
        }
    }
}

template<typename t_predicate>
void cui_component_stop_animation(
    c_cui_widget * component,
    long animation_name,
    t_predicate predicate)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_component_animation.h", 233);
    cui_component_stop_animation(component, animation_name, false);
    for (c_cui_widget * child = component->get_first_child_widget();
         child != 0;
         child = component->get_next_child_widget(child))
    {
        if (predicate(child))
        {
            cui_component_stop_animation(child, animation_name, predicate);
        }
    }
}
#endif

#endif // __CUI_COMPONENT_ANIMATION_H__


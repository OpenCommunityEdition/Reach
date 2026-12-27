#ifndef __CUI_COMPONENT_ANIMATION_H__
#define __CUI_COMPONENT_ANIMATION_H__
#pragma once

/* ---------- headers */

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

#endif // __CUI_COMPONENT_ANIMATION_H__


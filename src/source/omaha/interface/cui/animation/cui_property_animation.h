#ifndef __CUI_PROPERTY_ANIMATION_H__
#define __CUI_PROPERTY_ANIMATION_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\math\function_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_cui_animation_property_composition_type
{
    _cui_animation_property_composition_relative_to_current = 0,
    _cui_animation_property_composition_absolute_to_screen,
    _cui_animation_property_composition_absolute_to_parent,

    k_cui_animation_property_composition_type_count
};

/* ---------- definitions */

struct s_cui_animation_component_property_definition
{
    long property_name;
    long property_type;
    long total_milliseconds;
};

struct s_cui_animation_property_keyframe_value_real_definition
{
    long duration_milliseconds;
    float value;
    c_function_definition transition_function;
};

struct s_cui_animation_component_property_real_definition : public s_cui_animation_component_property_definition
{
    s_tag_block keyframes;
};

struct s_cui_animation_property_keyframe_value_argb_color_definition
{
    long duration_milliseconds;
    argb_color value;
    c_function_definition transition_function;
};

struct s_cui_animation_component_property_argb_color_definition : public s_cui_animation_component_property_definition
{
    s_tag_block keyframes;
};

/* ---------- prototypes */

extern bool cui_property_animation_is_looping(struct s_cui_animation_component_property_definition const * definition);

extern bool cui_property_animation_animate_long(
    struct s_cui_animation_component_property_real_definition const * definition,
    unsigned long milliseconds,
    bool allow_looping,
    long initial_value,
    long * out_value);

extern bool cui_property_animation_animate_real(
    struct s_cui_animation_component_property_real_definition const * definition,
    unsigned long milliseconds,
    bool allow_looping,
    float initial_value,
    float * out_value);

extern bool cui_property_animation_animate_argb_color(
    struct s_cui_animation_component_property_argb_color_definition const * definition,
    unsigned long milliseconds,
    bool allow_looping,
    union argb_color const * initial_value,
    union argb_color * out_value);

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_animation_is_looping(struct s_cui_animation_component_property_definition const * definition)
{
    assert_decomp(definition, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_property_animation.h", 19);
    return static_cast<bool>(reinterpret_cast<unsigned char const *>(&definition->property_type)[2] & 1);
}

#endif // __CUI_PROPERTY_ANIMATION_H__


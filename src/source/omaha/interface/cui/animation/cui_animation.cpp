/* ---------- headers */

#include "omaha\interface\cui\animation\cui_animation.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\animation\cui_property_animation.h"
#include "omaha\interface\cui\animation\cui_property_animator.h"
#include "omaha\interface\cui\cui_definitions.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\animation\\cui_animation.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void animate_and_composite_long(
    struct s_cui_animation_component_property_real_definition const * property_definition,
    unsigned long start_milliseconds,
    unsigned long elapsed_milliseconds,
    bool allow_looping,
    class c_cui_property_animator * property_animator);

void animate_and_composite_real(
    struct s_cui_animation_component_property_real_definition const * property_definition,
    unsigned long start_milliseconds,
    unsigned long elapsed_milliseconds,
    bool allow_looping,
    class c_cui_property_animator * property_animator);

void animate_and_composite_argb_color(
    struct s_cui_animation_component_property_argb_color_definition const * property_definition,
    unsigned long start_milliseconds,
    unsigned long elapsed_milliseconds,
    bool allow_looping,
    class c_cui_property_animator * property_animator);

/* ---------- globals */

/* ---------- public code */

void cui_component_animation_animate(
    struct s_cui_animation_component_definition const * definition,
    unsigned long start_milliseconds,
    unsigned long current_milliseconds,
    bool allow_looping,
    class c_cui_property_animator * const * property_animators,
    unsigned int property_animator_count,
    bool * out_finished,
    bool * out_looping)
{
    assert_tag_debug_untracked_jul_11_2011(109, definition);
    assert_tag_debug_untracked_jul_11_2011(110, property_animators);
    assert_tag_debug_untracked_jul_11_2011(111, out_finished);
    assert_tag_debug_untracked_jul_11_2011(112, out_looping);

    unsigned long elapsed_milliseconds = current_milliseconds - start_milliseconds;
    bool finished = elapsed_milliseconds >= static_cast<unsigned long>(definition->total_milliseconds);
    bool loop = allow_looping || !finished;
    *out_finished &= finished;

    for (unsigned int index = 0; index < property_animator_count; ++index)
    {
        c_cui_property_animator * property_animator = property_animators[index];
        switch (property_animator->get_property_type())
        {
        case _cui_property_type_long:
            {
                s_cui_animation_component_property_real_definition const * property_definition =
                    cui_definitions_find_animation_component_property_real(&definition->real_properties, property_animator->get_property_name());
                if (property_definition != NULL)
                {
                    bool property_looping = cui_property_animation_is_looping(property_definition);
                    animate_and_composite_long(property_definition, start_milliseconds, elapsed_milliseconds, loop, property_animator);
                    *out_looping &= allow_looping && property_looping && finished;
                }
            }
            break;

        case _cui_property_type_real:
            {
                s_cui_animation_component_property_real_definition const * property_definition =
                    cui_definitions_find_animation_component_property_real(&definition->real_properties, property_animator->get_property_name());
                if (property_definition != NULL)
                {
                    bool property_looping = cui_property_animation_is_looping(property_definition);
                    animate_and_composite_real(property_definition, start_milliseconds, elapsed_milliseconds, loop, property_animator);
                    *out_looping &= allow_looping && property_looping && finished;
                }
            }
            break;

        case _cui_property_type_argb_color:
            {
                s_cui_animation_component_property_argb_color_definition const * property_definition =
                    cui_definitions_find_animation_component_property_argb_color(&definition->argb_color_properties, property_animator->get_property_name());
                if (property_definition != NULL)
                {
                    bool property_looping = cui_property_animation_is_looping(property_definition);
                    animate_and_composite_argb_color(property_definition, start_milliseconds, elapsed_milliseconds, loop, property_animator);
                    *out_looping &= allow_looping && property_looping && finished;
                }
            }
            break;
        }
    }
}

/* ---------- private code */

void animate_and_composite_long(
    struct s_cui_animation_component_property_real_definition const * property_definition,
    unsigned long start_milliseconds,
    unsigned long elapsed_milliseconds,
    bool allow_looping,
    class c_cui_property_animator * property_animator)
{
    bool is_absolute = static_cast<e_cui_animation_property_composition_type>(*reinterpret_cast<c_enum_no_init<e_cui_animation_property_composition_type, short, _cui_animation_property_composition_relative_to_current, k_cui_animation_property_composition_type_count> const *>(&property_definition->property_type)) != _cui_animation_property_composition_relative_to_current;
    long initial_value = is_absolute ? property_animator->get_absolute_long() : property_animator->get_initial_relative_long();
    long value = 0;
    if (cui_property_animation_animate_long(property_definition, elapsed_milliseconds, allow_looping, initial_value, &value))
    {
        if (is_absolute)
        {
            property_animator->composite_absolute_long(start_milliseconds, value);
        }
        else
        {
            property_animator->composite_relative_long(value);
        }
    }
}

void animate_and_composite_real(
    struct s_cui_animation_component_property_real_definition const * property_definition,
    unsigned long start_milliseconds,
    unsigned long elapsed_milliseconds,
    bool allow_looping,
    class c_cui_property_animator * property_animator)
{
    bool is_absolute = static_cast<e_cui_animation_property_composition_type>(*reinterpret_cast<c_enum_no_init<e_cui_animation_property_composition_type, short, _cui_animation_property_composition_relative_to_current, k_cui_animation_property_composition_type_count> const *>(&property_definition->property_type)) != _cui_animation_property_composition_relative_to_current;
    float initial_value = is_absolute ? property_animator->get_absolute_real() : property_animator->get_initial_relative_real();
    float value = 0.0f;
    if (cui_property_animation_animate_real(property_definition, elapsed_milliseconds, allow_looping, initial_value, &value))
    {
        if (is_absolute)
        {
            property_animator->composite_absolute_real(start_milliseconds, value);
        }
        else
        {
            property_animator->composite_relative_real(value);
        }
    }
}

void animate_and_composite_argb_color(
    struct s_cui_animation_component_property_argb_color_definition const * property_definition,
    unsigned long start_milliseconds,
    unsigned long elapsed_milliseconds,
    bool allow_looping,
    class c_cui_property_animator * property_animator)
{
    bool is_absolute = static_cast<e_cui_animation_property_composition_type>(*reinterpret_cast<c_enum_no_init<e_cui_animation_property_composition_type, short, _cui_animation_property_composition_relative_to_current, k_cui_animation_property_composition_type_count> const *>(&property_definition->property_type)) != _cui_animation_property_composition_relative_to_current;
    argb_color initial_value;
    if (is_absolute)
    {
        property_animator->get_absolute_argb_color(&initial_value);
    }
    else
    {
        property_animator->get_initial_relative_argb_color(&initial_value);
    }
    argb_color value;
    if (cui_property_animation_animate_argb_color(property_definition, elapsed_milliseconds, allow_looping, &initial_value, &value))
    {
        if (is_absolute)
        {
            property_animator->composite_absolute_argb_color(start_milliseconds, &value);
        }
        else
        {
            property_animator->composite_relative_argb_color(&value);
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

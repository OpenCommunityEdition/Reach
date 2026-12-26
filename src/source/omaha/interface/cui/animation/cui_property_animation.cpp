/* ---------- headers */

#include "omaha\interface\cui\animation\cui_property_animation.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

long get_effective_milliseconds(
    s_cui_animation_component_property_definition const * definition,
    long milliseconds,
    bool looping);

s_cui_animation_property_keyframe_value_real_definition const * get_real_keyframe_definition(
    s_cui_animation_component_property_real_definition const * definition,
    unsigned long milliseconds,
    float * inout_initial_value,
    float * out_t);

s_cui_animation_property_keyframe_value_argb_color_definition const * get_argb_color_keyframe_definition(
    s_cui_animation_component_property_argb_color_definition const * definition,
    unsigned long milliseconds,
    argb_color * inout_initial_value,
    float * out_t);

/* ---------- globals */

/* ---------- public code */

bool cui_property_animation_animate_long(
    s_cui_animation_component_property_real_definition const * definition,
    unsigned long milliseconds,
    bool allow_looping,
    long initial_value,
    long * out_value)
{
    assert_decomp(definition, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\animation\\cui_property_animation.cpp", 110);
    assert_decomp(out_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\animation\\cui_property_animation.cpp", 111);

    bool is_looping = cui_property_animation_is_looping(definition) && allow_looping;
    long effective_milliseconds = get_effective_milliseconds(definition, milliseconds, is_looping);
    float current_value = static_cast<float>(initial_value);
    float interpolation = 0.0f;
    s_cui_animation_property_keyframe_value_real_definition const * keyframe_definition =
        get_real_keyframe_definition(definition, effective_milliseconds, &current_value, &interpolation);

    bool result = false;
    if (keyframe_definition != 0)
    {
        float evaluated = keyframe_definition->transition_function.evaluate_scalar(interpolation, 1.0f);
        *out_value = static_cast<long>(
            (current_value + (evaluated * (keyframe_definition->value - current_value))) +
            (real_sgn(current_value + (evaluated * (keyframe_definition->value - current_value))) * 0.5f));
        result = true;
    }

    return result;
}

long get_effective_milliseconds(
    s_cui_animation_component_property_definition const * definition,
    long milliseconds,
    bool looping)
{
    long effective_milliseconds = 0;
    if (definition->total_milliseconds > 0)
    {
        effective_milliseconds = looping ? (milliseconds % definition->total_milliseconds) : milliseconds;
    }
    return effective_milliseconds;
}

s_cui_animation_property_keyframe_value_real_definition const * get_real_keyframe_definition(
    s_cui_animation_component_property_real_definition const * definition,
    unsigned long milliseconds,
    float * inout_initial_value,
    float * out_t)
{
    *out_t = 1.0f;
    s_cui_animation_property_keyframe_value_real_definition const * result = 0;
    for (long index = 0; index < definition->keyframes.count; ++index)
    {
        result = static_cast<s_cui_animation_property_keyframe_value_real_definition const *>(
            tag_block_get_element_with_size(&definition->keyframes, index, sizeof(*result)));
        if (milliseconds <= static_cast<unsigned long>(result->duration_milliseconds))
        {
            if (result->duration_milliseconds > 0)
            {
                *out_t = static_cast<float>(milliseconds) / static_cast<float>(result->duration_milliseconds);
            }
            break;
        }
        else
        {
            milliseconds -= result->duration_milliseconds;
            *inout_initial_value = result->value;
        }
    }
    return result;
}

bool cui_property_animation_animate_real(
    s_cui_animation_component_property_real_definition const * definition,
    unsigned long milliseconds,
    bool allow_looping,
    float initial_value,
    float * out_value)
{
    assert_decomp(definition, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\animation\\cui_property_animation.cpp", 142);
    assert_decomp(out_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\animation\\cui_property_animation.cpp", 143);

    bool is_looping = cui_property_animation_is_looping(definition) && allow_looping;
    long effective_milliseconds = get_effective_milliseconds(definition, milliseconds, is_looping);
    float current_value = initial_value;
    float interpolation = 0.0f;
    s_cui_animation_property_keyframe_value_real_definition const * keyframe_definition =
        get_real_keyframe_definition(definition, effective_milliseconds, &current_value, &interpolation);

    bool result = false;
    if (keyframe_definition != 0)
    {
        float evaluated = keyframe_definition->transition_function.evaluate_scalar(interpolation, 1.0f);
        *out_value = current_value + (evaluated * (keyframe_definition->value - current_value));
        result = true;
    }

    return result;
}

bool cui_property_animation_animate_argb_color(
    s_cui_animation_component_property_argb_color_definition const * definition,
    unsigned long milliseconds,
    bool allow_looping,
    argb_color const * initial_value,
    argb_color * out_value)
{
    assert_decomp(definition, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\animation\\cui_property_animation.cpp", 173);
    assert_decomp(initial_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\animation\\cui_property_animation.cpp", 174);
    assert_decomp(out_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\animation\\cui_property_animation.cpp", 175);

    bool is_looping = cui_property_animation_is_looping(definition) && allow_looping;
    long effective_milliseconds = get_effective_milliseconds(definition, milliseconds, is_looping);
    argb_color current_value = *initial_value;
    float interpolation = 0.0f;
    s_cui_animation_property_keyframe_value_argb_color_definition const * keyframe_definition =
        get_argb_color_keyframe_definition(definition, effective_milliseconds, &current_value, &interpolation);

    bool result = false;
    if (keyframe_definition != 0)
    {
        float weight = keyframe_definition->transition_function.evaluate_scalar(interpolation, 1.0f);
        argb_color target_color = keyframe_definition->value;
        real_argb_color_scale(&current_value, 1.0f - weight, &current_value);
        real_argb_color_scale(&target_color, weight, &target_color);
        real_argb_colors_add(&current_value, &target_color, out_value);
        out_value->alpha = PIN(out_value->alpha, 0.0f, 1.0f);
        out_value->red = PIN(out_value->red, 0.0f, 1.0f);
        out_value->green = PIN(out_value->green, 0.0f, 1.0f);
        out_value->blue = PIN(out_value->blue, 0.0f, 1.0f);
        result = true;
    }

    return result;
}

s_cui_animation_property_keyframe_value_argb_color_definition const * get_argb_color_keyframe_definition(
    s_cui_animation_component_property_argb_color_definition const * definition,
    unsigned long milliseconds,
    argb_color * inout_initial_value,
    float * out_t)
{
    *out_t = 1.0f;
    s_cui_animation_property_keyframe_value_argb_color_definition const * result = 0;
    for (long index = 0; index < definition->keyframes.count; ++index)
    {
        result = static_cast<s_cui_animation_property_keyframe_value_argb_color_definition const *>(
            tag_block_get_element_with_size(&definition->keyframes, index, sizeof(*result)));
        if (milliseconds <= static_cast<unsigned long>(result->duration_milliseconds))
        {
            if (result->duration_milliseconds > 0)
            {
                *out_t = static_cast<float>(milliseconds) / static_cast<float>(result->duration_milliseconds);
            }
            break;
        }
        else
        {
            milliseconds -= result->duration_milliseconds;
            *inout_initial_value = result->value;
        }
    }
    return result;
}

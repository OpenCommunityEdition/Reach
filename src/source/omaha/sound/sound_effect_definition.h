#pragma once
#ifndef __SOUND_EFFECT_DEFINITION_H__
#define __SOUND_EFFECT_DEFINITION_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct s_sound_effect_override_parameter_v1
{
    long name;
    long integer_value;
    float real_value;
};

struct s_sound_effect_override_parameter
{
    long name;
    long input;
    long range;
    float time_period;
    long integer_value;
    float real_value;
    c_function_definition function_value;
};

struct s_sound_effect_template_parameter_definition
{
    long name;
    short type;
    unsigned short flags;
    long hardware_offset;
    long default_enum_integer_value;
    float default_scalar_value;
    c_function_definition default_function;
    float minimum_scalar_value;
    float maximum_scalar_value;
};

struct s_sound_effect_template_sound_input_definition
{
    long dsp_effect;
    c_function_definition low_frequency_sound;
    float time_period;
};

struct s_sound_effect_template_definition
{
    long dsp_effect;
    s_tag_data explanation;
    unsigned long flags;
    short dsp_state_offset;
    short dsp_state_size;
    s_tag_block parameters;
};

struct s_sound_effect_component_definition
{
    s_tag_reference sound;
    float gain;
    unsigned long flags;
};

struct s_sound_effect_override_collection
{
    long name;
    s_tag_block overrides;
};

struct s_sound_effect_definition
{
    s_tag_reference effect_template;
    s_tag_block components;
    s_tag_block template_overrides;
    s_tag_data hardware_format;
    s_tag_block platform_effect;
};

struct s_sound_effect_template_collection
{
    s_tag_block template_collection;
    long internal_dsp_effect_name;
    s_tag_block additional_sound_inputs;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_EFFECT_DEFINITION_H__


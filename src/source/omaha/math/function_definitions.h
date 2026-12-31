#pragma once
#ifndef __FUNCTION_DEFINITIONS_H__
#define __FUNCTION_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_function_definition
{
public:
    enum e_function_type
    {
        _function_type_identity = 0,
        _function_type_constant = 1,
        _function_type_periodic = 3,
        _function_type_linear = 4,
        _function_type_exponent = 9
    };

    enum e_color_graph_type
    {
        _color_graph_type_scalar = 0,
        _color_graph_one_color = 1,
        _color_graph_three_colors = 3,
        _color_graph_two_colors = 2
    };

    e_function_type get_function_type() const;
    unsigned long get_color(unsigned char index) const;
    float evaluate_legacy(float input, float range) const;
    float map_to_output_range_legacy(float value) const;
    void evaluate_color(float input, float range, union rgb_color *color) const;
    unsigned long evaluate_color(float input, float range) const;
    void rescale(float scale);
    void clone(c_function_definition const & source);
    float get_exponent() const;
    void set_exponent(float value);
    float evaluate_scalar(float input, float range) const;
    s_tag_data const * get_data() const { return &m_data; }

private:
    s_tag_data m_data;
};

class c_function_definition_editor
{
public:
    c_function_definition_editor(c_function_definition *definition) :
        m_definition(definition)
    {
    }

    void set_function_type(c_function_definition::e_function_type type);
    void set_ranged(bool ranged);
    void set_clamped(bool clamped);
    c_function_definition::e_color_graph_type get_color_graph_type(void) const;
    void calc_default_values(void);
    void set_control_point_y(unsigned char curve_index, unsigned char point_index, float value);
    void set_function_index(unsigned char index, unsigned char function_index);
    void set_amplitude_range_min(unsigned char index, float minimum);
    void set_amplitude_range_max(unsigned char index, float maximum);
    void set_clamp_range_min(float value);
    void set_clamp_range_max(float value);
    void set_color_graph_type(c_function_definition::e_color_graph_type type);
    void set_color(unsigned char index, unsigned long color);
    void set_exponent(unsigned char index, float value);
    c_function_definition::e_function_type get_function_type() const;
    float evaluate_scalar(float input, float range) const;
    unsigned long get_color(unsigned char index) const;
    void set_constant(unsigned char index, float value);

private:
    c_function_definition *m_definition;
};

/* ---------- prototypes */

/* ---------- globals */

extern s_tag_struct_definition mapping_function;

/* ---------- public code */

#endif // __FUNCTION_DEFINITIONS_H__


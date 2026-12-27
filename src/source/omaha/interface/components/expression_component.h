#pragma once
#ifndef __EXPRESSION_COMPONENT_H__
#define __EXPRESSION_COMPONENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_object_component.h"

enum e_cui_expression_step_type
{
    _cui_expression_step_type_operator = 0,
    _cui_expression_step_type_variable,
    _cui_expression_step_type_real,
    _cui_expression_step_type_string_id,
    k_cui_expression_step_type_count
};

enum e_cui_expression_operator
{
    _cui_expression_operator_add = 0,
    _cui_expression_operator_subtract,
    _cui_expression_operator_multiply,
    _cui_expression_operator_divide,
    _cui_expression_operator_negate,
    _cui_expression_operator_not,
    _cui_expression_operator_less_than,
    _cui_expression_operator_less_than_or_equal,
    _cui_expression_operator_greater_than,
    _cui_expression_operator_greater_than_or_equal,
    _cui_expression_operator_equal,
    _cui_expression_operator_not_equal,
    _cui_expression_operator_and,
    _cui_expression_operator_or,
    _cui_expression_operator_modulo,
    k_cui_expression_operator_count
};

enum e_cui_expression_variable
{
    _cui_expression_variable_a = 0,
    _cui_expression_variable_b,
    _cui_expression_variable_c,
    _cui_expression_variable_d,
    _cui_expression_variable_e,
    _cui_expression_variable_f,
    _cui_expression_variable_g,
    _cui_expression_variable_h,
    k_cui_expression_variable_count
};

class c_expression_component : public c_cui_object_component
{
public:
    c_cui_string_id get_expression_name() const;
    s_cui_expression_definition const * get_expression_definition() const;
    void set_expression_definition(s_cui_expression_definition const * definition);

    static c_cui_component * create(void);
    static c_cui_component * clone(c_cui_component const * source);
    static void destroy(c_cui_component * component);

    c_expression_component(void);

    void set_expression_name(c_cui_string_id expression_name);

    bool get_result_value(long element_index, s_cui_property_value * out_value) const;
    bool set_result_value(long element_index, s_cui_property_value const * value);

    bool get_variable_a(long element_index, s_cui_property_value * out_value) const;
    bool set_variable_a(long element_index, s_cui_property_value const * value);
    bool get_variable_b(long element_index, s_cui_property_value * out_value) const;
    bool set_variable_b(long element_index, s_cui_property_value const * value);
    bool get_variable_c(long element_index, s_cui_property_value * out_value) const;
    bool set_variable_c(long element_index, s_cui_property_value const * value);
    bool get_variable_d(long element_index, s_cui_property_value * out_value) const;
    bool set_variable_d(long element_index, s_cui_property_value const * value);
    bool get_variable_e(long element_index, s_cui_property_value * out_value) const;
    bool set_variable_e(long element_index, s_cui_property_value const * value);
    bool get_variable_f(long element_index, s_cui_property_value * out_value) const;
    bool set_variable_f(long element_index, s_cui_property_value const * value);
    bool get_variable_g(long element_index, s_cui_property_value * out_value) const;
    bool set_variable_g(long element_index, s_cui_property_value const * value);
    bool get_variable_h(long element_index, s_cui_property_value * out_value) const;
    bool set_variable_h(long element_index, s_cui_property_value const * value);

protected:
    c_expression_component(c_expression_component const & other);
    virtual void do_update(c_cui_update_context * update_context);

private:
    bool get_variable(e_cui_expression_variable variable_index, long element_index, s_cui_property_value * out_value) const;
    bool set_variable(e_cui_expression_variable variable_index, long element_index, s_cui_property_value const * value);
    void recompute_result(void);

    long m_expression_name;
    s_cui_expression_definition const * m_expression_definition;
    bool m_dirty;
    float m_result_value;
    float m_variables[k_cui_expression_variable_count];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EXPRESSION_COMPONENT_H__


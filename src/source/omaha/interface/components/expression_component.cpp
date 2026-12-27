/* ---------- headers */

#include "omaha\interface\components\expression_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_load.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\tag_files\string_ids.h"

extern float cui_property_value_get_real(s_cui_property_value const * value);

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\expression_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_expression_component_property_entries[] =
{
    {
        { 0x000E020C, _cui_property_type_string_id, 5, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_expression_component, c_cui_string_id, &c_expression_component::get_expression_name>,
        cui_set_scalar_property_by_value<c_expression_component, c_cui_string_id, &c_expression_component::set_expression_name>,
    },
    {
        { 0x000E0546, _cui_property_type_real, 2, NULL },
        NULL,
        cui_object_component_get_property<c_expression_component, &c_expression_component::get_result_value>,
        cui_object_component_set_property<c_expression_component, &c_expression_component::set_result_value>,
    },
    {
        { 0x000E0678, _cui_property_type_real, 1, NULL },
        NULL,
        cui_object_component_get_property<c_expression_component, &c_expression_component::get_variable_a>,
        cui_object_component_set_property<c_expression_component, &c_expression_component::set_variable_a>,
    },
    {
        { 0x000E0679, _cui_property_type_real, 1, NULL },
        NULL,
        cui_object_component_get_property<c_expression_component, &c_expression_component::get_variable_b>,
        cui_object_component_set_property<c_expression_component, &c_expression_component::set_variable_b>,
    },
    {
        { 0x000E067A, _cui_property_type_real, 1, NULL },
        NULL,
        cui_object_component_get_property<c_expression_component, &c_expression_component::get_variable_c>,
        cui_object_component_set_property<c_expression_component, &c_expression_component::set_variable_c>,
    },
    {
        { 0x000E067B, _cui_property_type_real, 1, NULL },
        NULL,
        cui_object_component_get_property<c_expression_component, &c_expression_component::get_variable_d>,
        cui_object_component_set_property<c_expression_component, &c_expression_component::set_variable_d>,
    },
    {
        { 0x000E067C, _cui_property_type_real, 1, NULL },
        NULL,
        cui_object_component_get_property<c_expression_component, &c_expression_component::get_variable_e>,
        cui_object_component_set_property<c_expression_component, &c_expression_component::set_variable_e>,
    },
    {
        { 0x000E067D, _cui_property_type_real, 1, NULL },
        NULL,
        cui_object_component_get_property<c_expression_component, &c_expression_component::get_variable_f>,
        cui_object_component_set_property<c_expression_component, &c_expression_component::set_variable_f>,
    },
    {
        { 0x000E067E, _cui_property_type_real, 1, NULL },
        NULL,
        cui_object_component_get_property<c_expression_component, &c_expression_component::get_variable_g>,
        cui_object_component_set_property<c_expression_component, &c_expression_component::set_variable_g>,
    },
    {
        { 0x000E067F, _cui_property_type_real, 1, NULL },
        NULL,
        cui_object_component_get_property<c_expression_component, &c_expression_component::get_variable_h>,
        cui_object_component_set_property<c_expression_component, &c_expression_component::set_variable_h>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_expression_component>::g_instance(
    g_expression_component_property_entries,
    NUMBEROF(g_expression_component_property_entries));

/* ---------- public code */

c_cui_component * c_expression_component::create(void)
{
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 134, _ui_allocation_marker) c_expression_component();
}

c_cui_component * c_expression_component::clone(c_cui_component const * source)
{
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 140, _ui_allocation_marker) c_expression_component(*static_cast<c_expression_component const *>(source));
}

void c_expression_component::destroy(c_cui_component * component)
{
    ui_track_delete(component);
}

c_expression_component::c_expression_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_expression_component>::get(),
        c_cui_class_property_table<c_expression_component>::get_instance()),
    m_expression_name(k_string_id_invalid),
    m_expression_definition(NULL),
    m_dirty(true),
    m_result_value(0.0f)
{
    for (long variable_index = 0; variable_index < k_cui_expression_variable_count; ++variable_index)
    {
        m_variables[variable_index] = 0.0f;
    }
}

c_expression_component::c_expression_component(c_expression_component const & other) :
    c_cui_object_component(other),
    m_expression_name(other.m_expression_name),
    m_expression_definition(other.m_expression_definition),
    m_dirty(other.m_dirty),
    m_result_value(other.m_result_value)
{
    for (long variable_index = 0; variable_index < k_cui_expression_variable_count; ++variable_index)
    {
        m_variables[variable_index] = other.m_variables[variable_index];
    }
}

void c_expression_component::set_expression_name(c_cui_string_id expression_name)
{
    m_expression_name = expression_name;
}

bool c_expression_component::get_result_value(long element_index, s_cui_property_value * out_value) const
{
    cui_property_value_set_real(out_value, m_result_value);
    return true;
}

bool c_expression_component::set_result_value(long element_index, s_cui_property_value const * value)
{
    m_result_value = cui_property_value_get_real(value);
    return true;
}

bool c_expression_component::get_variable(e_cui_expression_variable variable_index, long element_index, s_cui_property_value * out_value) const
{
    assert_tag_debug_untracked_jul_11_2011(200, VALID_INDEX(variable_index, k_cui_expression_variable_count));
    cui_property_value_set_real(out_value, m_variables[variable_index]);
    return true;
}

bool c_expression_component::set_variable(e_cui_expression_variable variable_index, long element_index, s_cui_property_value const * value)
{
    assert_tag_debug_untracked_jul_11_2011(210, VALID_INDEX(variable_index, k_cui_expression_variable_count));
    m_variables[variable_index] = cui_property_value_get_real(value);
    m_dirty = true;
    return true;
}

bool c_expression_component::get_variable_a(long element_index, s_cui_property_value * out_value) const
{
    return get_variable(_cui_expression_variable_a, element_index, out_value);
}

bool c_expression_component::set_variable_a(long element_index, s_cui_property_value const * value)
{
    return set_variable(_cui_expression_variable_a, element_index, value);
}

bool c_expression_component::get_variable_b(long element_index, s_cui_property_value * out_value) const
{
    return get_variable(_cui_expression_variable_b, element_index, out_value);
}

bool c_expression_component::set_variable_b(long element_index, s_cui_property_value const * value)
{
    return set_variable(_cui_expression_variable_b, element_index, value);
}

bool c_expression_component::get_variable_c(long element_index, s_cui_property_value * out_value) const
{
    return get_variable(_cui_expression_variable_c, element_index, out_value);
}

bool c_expression_component::set_variable_c(long element_index, s_cui_property_value const * value)
{
    return set_variable(_cui_expression_variable_c, element_index, value);
}

bool c_expression_component::get_variable_d(long element_index, s_cui_property_value * out_value) const
{
    return get_variable(_cui_expression_variable_d, element_index, out_value);
}

bool c_expression_component::set_variable_d(long element_index, s_cui_property_value const * value)
{
    return set_variable(_cui_expression_variable_d, element_index, value);
}

bool c_expression_component::get_variable_e(long element_index, s_cui_property_value * out_value) const
{
    return get_variable(_cui_expression_variable_e, element_index, out_value);
}

bool c_expression_component::set_variable_e(long element_index, s_cui_property_value const * value)
{
    return set_variable(_cui_expression_variable_e, element_index, value);
}

bool c_expression_component::get_variable_f(long element_index, s_cui_property_value * out_value) const
{
    return get_variable(_cui_expression_variable_f, element_index, out_value);
}

bool c_expression_component::set_variable_f(long element_index, s_cui_property_value const * value)
{
    return set_variable(_cui_expression_variable_f, element_index, value);
}

bool c_expression_component::get_variable_g(long element_index, s_cui_property_value * out_value) const
{
    return get_variable(_cui_expression_variable_g, element_index, out_value);
}

bool c_expression_component::set_variable_g(long element_index, s_cui_property_value const * value)
{
    return set_variable(_cui_expression_variable_g, element_index, value);
}

bool c_expression_component::get_variable_h(long element_index, s_cui_property_value * out_value) const
{
    return get_variable(_cui_expression_variable_h, element_index, out_value);
}

bool c_expression_component::set_variable_h(long element_index, s_cui_property_value const * value)
{
    return set_variable(_cui_expression_variable_h, element_index, value);
}

void c_expression_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (m_dirty)
    {
        recompute_result();
        m_dirty = false;
    }
}

void c_expression_component::recompute_result(void)
{
    m_result_value = 0.0f;
    long stack_count;
    float stack[s_cui_expression_step_definition::k_maximum_step_count];
    if (m_expression_definition != NULL)
    {
        stack_count = 0;
        bool valid = true;

        for (long step_index = 0; valid && step_index < m_expression_definition->steps.count; ++step_index)
        {
            s_cui_expression_step_definition const * step = static_cast<s_cui_expression_step_definition const *>(
                tag_block_get_element_with_size(&m_expression_definition->steps, step_index, sizeof(s_cui_expression_step_definition)));

            switch (*reinterpret_cast<c_enum_no_init<e_cui_expression_step_type, char, 0, k_cui_expression_step_type_count> const *>(&step->step_type))
            {
            case _cui_expression_step_type_real:
                valid = (stack_count < NUMBEROF(stack));
                if (valid)
                {
                    stack[stack_count] = step->real_value;
                    ++stack_count;
                }
                break;

            case _cui_expression_step_type_string_id:
                valid = (stack_count < NUMBEROF(stack));
                if (valid)
                {
                    stack[stack_count] = static_cast<float>(step->string_id_value);
                    ++stack_count;
                }
                break;

            case _cui_expression_step_type_variable:
                valid = (stack_count < NUMBEROF(stack));
                if (valid)
                {
                    s_cui_property_value variable_value;
                    valid = get_variable(*reinterpret_cast<c_enum_no_init<e_cui_expression_variable, char, 0, k_cui_expression_variable_count> const *>(&step->variable), 0, &variable_value);
                    if (valid)
                    {
                        stack[stack_count] = variable_value.real_value;
                        ++stack_count;
                    }
                }
                break;

            case _cui_expression_step_type_operator:
                switch (*reinterpret_cast<c_enum_no_init<e_cui_expression_operator, char, 0, k_cui_expression_operator_count> const *>(&step->step_operator))
                {
                case _cui_expression_operator_add:
                case _cui_expression_operator_subtract:
                case _cui_expression_operator_multiply:
                case _cui_expression_operator_divide:
                case _cui_expression_operator_less_than:
                case _cui_expression_operator_less_than_or_equal:
                case _cui_expression_operator_greater_than:
                case _cui_expression_operator_greater_than_or_equal:
                case _cui_expression_operator_equal:
                case _cui_expression_operator_not_equal:
                case _cui_expression_operator_and:
                case _cui_expression_operator_or:
                case _cui_expression_operator_modulo:
                    if (stack_count >= 2)
                    {
                        float right = stack[--stack_count];
                        float left = stack[--stack_count];
                        float result = 0.0f;
                        switch (*reinterpret_cast<c_enum_no_init<e_cui_expression_operator, char, 0, k_cui_expression_operator_count> const *>(&step->step_operator))
                        {
                        case _cui_expression_operator_add:
                            result = left + right;
                            break;
                        case _cui_expression_operator_subtract:
                            result = left - right;
                            break;
                        case _cui_expression_operator_multiply:
                            result = left * right;
                            break;
                        case _cui_expression_operator_divide:
                            result = left / right;
                            break;
                        case _cui_expression_operator_less_than:
                            result = static_cast<float>(left < right ? 1 : 0);
                            break;
                        case _cui_expression_operator_less_than_or_equal:
                            result = static_cast<float>(left <= right ? 1 : 0);
                            break;
                        case _cui_expression_operator_greater_than:
                            result = static_cast<float>(left > right ? 1 : 0);
                            break;
                        case _cui_expression_operator_greater_than_or_equal:
                            result = static_cast<float>(left >= right ? 1 : 0);
                            break;
                        case _cui_expression_operator_equal:
                            result = static_cast<float>(left == right ? 1 : 0);
                            break;
                        case _cui_expression_operator_not_equal:
                            result = static_cast<float>(left != right ? 1 : 0);
                            break;
                        case _cui_expression_operator_and:
                            result = static_cast<float>((left != 0.0f) && (right != 0.0f) ? 1 : 0);
                            break;
                        case _cui_expression_operator_or:
                            result = static_cast<float>((left != 0.0f) || (right != 0.0f) ? 1 : 0);
                            break;
                        case _cui_expression_operator_modulo:
                            result = static_cast<float>(static_cast<long>(left) % static_cast<long>(right));
                            break;
                        default:
                            halt_tag_debug_untracked_jul_11_2011(332, "unreachable");
                            break;
                        }
                        stack[stack_count] = result;
                        ++stack_count;
                    }
                    break;

                case _cui_expression_operator_negate:
                case _cui_expression_operator_not:
                {
                    float result;
                    if (stack_count >= 1)
                    {
                        float operand = stack[--stack_count];
                        result = 0.0f;
                        switch (*reinterpret_cast<c_enum_no_init<e_cui_expression_operator, char, 0, k_cui_expression_operator_count> const *>(&step->step_operator))
                        {
                        case _cui_expression_operator_negate:
                            result = -operand;
                            break;
                        case _cui_expression_operator_not:
                            result = static_cast<float>(operand == 0.0f ? 1 : 0);
                            break;
                        default:
                            halt_tag_debug_untracked_jul_11_2011(350, "unreachable");
                            break;
                        }
                        stack[stack_count] = result;
                        ++stack_count;
                    }
                    break;
                }

                default:
                    valid = false;
                    break;
                }
                break;

            default:
                halt_tag_debug_untracked_jul_11_2011(362, "unreachable");
                break;
            }
        }

        if (valid && stack_count == 1)
        {
            m_result_value = stack[0];
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

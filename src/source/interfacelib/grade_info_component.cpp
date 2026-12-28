/* ---------- headers */

#include "interfacelib\grade_info_component.h"

#include "interfacelib\cui_bool_property.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_grade_info_component_type_name = 0x00100091,
    k_grade_info_component_category = 9,

    k_grade_info_property_cookie_count = 0x000E02F9,
    k_grade_info_property_player_grade = 0x000E04B1,
    k_grade_info_property_player_sub_grade = 0x000E04F2,
    k_grade_info_property_grade_name = 0x000E028E,
    k_grade_info_property_grade_image_index = 0x000E028D,
    k_grade_info_property_grade_cookie_count = 0x000E019F,
    k_grade_info_property_next_grade_name = 0x000E0463,
    k_grade_info_property_next_grade_cookie_count = 0x000E0462,
    k_grade_info_property_next_grade_remaining_cookie_count = 0x000E0464,
    k_grade_info_property_is_max_grade = 0x000E0420
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_grade_info_component_properties[] =
{
    {
        { k_grade_info_property_cookie_count, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_grade_info_component, long, &c_grade_info_component::get_cookie_count>,
        cui_set_scalar_property_by_value<c_grade_info_component, long, &c_grade_info_component::set_cookie_count>
    },
    {
        { k_grade_info_property_player_grade, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_grade_info_component, c_grade_info_component::t_player_grade_enum, &c_grade_info_component::get_player_grade>,
        cui_set_scalar_property_by_value<c_grade_info_component, c_grade_info_component::t_player_grade_enum, &c_grade_info_component::set_player_grade>
    },
    {
        { k_grade_info_property_player_sub_grade, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_grade_info_component, c_grade_info_component::t_player_sub_grade_enum, &c_grade_info_component::get_player_sub_grade>,
        cui_set_scalar_property_by_value<c_grade_info_component, c_grade_info_component::t_player_sub_grade_enum, &c_grade_info_component::set_player_sub_grade>
    },
    {
        { k_grade_info_property_grade_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_grade_info_component, c_cui_string_id, &c_grade_info_component::get_grade_name>,
        NULL
    },
    {
        { k_grade_info_property_grade_image_index, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_grade_info_component, long, &c_grade_info_component::get_grade_image_index>,
        NULL
    },
    {
        { k_grade_info_property_grade_cookie_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_grade_info_component, long, &c_grade_info_component::get_grade_cookie_count>,
        NULL
    },
    {
        { k_grade_info_property_next_grade_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_grade_info_component, c_cui_string_id, &c_grade_info_component::get_next_grade_name>,
        NULL
    },
    {
        { k_grade_info_property_next_grade_cookie_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_grade_info_component, long, &c_grade_info_component::get_next_grade_cookie_count>,
        NULL
    },
    {
        { k_grade_info_property_next_grade_remaining_cookie_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_grade_info_component, long, &c_grade_info_component::get_next_grade_remaining_cookie_count>,
        NULL
    },
    {
        { k_grade_info_property_is_max_grade, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_grade_info_component, bool, &c_grade_info_component::is_max_grade>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_grade_info_component>::g_instance =
{
    NULL,
    k_grade_info_component_type_name,
    k_grade_info_component_category,
    cui_component_create<c_grade_info_component>,
    cui_component_clone<c_grade_info_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_grade_info_component>::g_instance(
    g_grade_info_component_properties,
    sizeof(g_grade_info_component_properties) / sizeof(g_grade_info_component_properties[0]));

/* ---------- public code */

c_grade_info_component::c_grade_info_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_grade_info_component>::get(),
        c_cui_class_property_table<c_grade_info_component>::get_instance()),
    m_cookie_count(NONE),
    m_player_grade(static_cast<e_player_grade>(k_player_grade_count)),
    m_player_sub_grade(k_player_sub_grade_count),
    m_grade_name(NONE),
    m_grade_image_index(NONE),
    m_grade_cookie_count(0),
    m_next_grade_name(NONE),
    m_next_grade_cookie_count(0)
{
}

c_grade_info_component::c_grade_info_component(c_grade_info_component const & other) :
    c_cui_object_component(other),
    m_cookie_count(other.m_cookie_count),
    m_player_grade(other.m_player_grade),
    m_player_sub_grade(other.m_player_sub_grade),
    m_is_max_grade(other.m_is_max_grade),
    m_grade_name(other.m_grade_name),
    m_grade_image_index(other.m_grade_image_index),
    m_grade_cookie_count(other.m_grade_cookie_count),
    m_next_grade_name(other.m_next_grade_name),
    m_next_grade_cookie_count(other.m_next_grade_cookie_count)
{
}

long c_grade_info_component::get_cookie_count(void) const
{
    return m_cookie_count;
}

void c_grade_info_component::set_cookie_count(long cookie_count)
{
    m_cookie_count = cookie_count;
    update_cookie_info();
}

c_grade_info_component::t_player_grade_enum c_grade_info_component::get_player_grade(void) const
{
    return m_player_grade;
}

void c_grade_info_component::set_player_grade(t_player_grade_enum player_grade)
{
    m_player_grade = player_grade;
    update_cookie_info();
}

c_grade_info_component::t_player_sub_grade_enum c_grade_info_component::get_player_sub_grade(void) const
{
    return m_player_sub_grade;
}

void c_grade_info_component::set_player_sub_grade(t_player_sub_grade_enum player_sub_grade)
{
    m_player_sub_grade = player_sub_grade;
    update_cookie_info();
}

c_cui_string_id c_grade_info_component::get_grade_name(void) const
{
    return m_grade_name;
}

long c_grade_info_component::get_grade_image_index(void) const
{
    return m_grade_image_index;
}

long c_grade_info_component::get_grade_cookie_count(void) const
{
    return m_grade_cookie_count;
}

c_cui_string_id c_grade_info_component::get_next_grade_name(void) const
{
    return m_next_grade_name;
}

long c_grade_info_component::get_next_grade_cookie_count(void) const
{
    return m_next_grade_cookie_count;
}

long c_grade_info_component::get_next_grade_remaining_cookie_count(void) const
{
    return m_next_grade_cookie_count - m_grade_cookie_count;
}

bool c_grade_info_component::is_max_grade(void) const
{
    return m_is_max_grade;
}

/* ---------- private code */

void c_grade_info_component::update_cookie_info(void)
{
    if (get_mode() == _cui_component_mode_running)
    {
        m_is_max_grade = false;
        m_grade_name = NONE;
        m_grade_cookie_count = 0;
        m_next_grade_name = NONE;
        m_next_grade_cookie_count = 0;
        m_grade_image_index = NONE;

        if (m_cookie_count != NONE)
        {
            m_player_grade = player_rewards_get_grade(m_cookie_count);
            m_player_sub_grade = player_rewards_get_sub_grade(m_cookie_count);
        }

        if (m_player_grade >= _player_grade_0 &&
            m_player_grade < k_player_grade_count &&
            m_player_sub_grade >= _player_sub_grade_0 &&
            m_player_sub_grade < k_player_sub_grade_count)
        {
            s_player_sub_grade_definition current_cookie_definition;
            s_player_sub_grade_definition next_cookie_definition;
            bool has_current_grade = player_rewards_get_grade_cookie_definition(
                m_player_grade,
                m_player_sub_grade,
                &current_cookie_definition);
            bool has_next_grade = player_rewards_get_next_grade_cookie_definition(
                m_player_grade,
                m_player_sub_grade,
                &next_cookie_definition);
            bool exceeds_max_grade = player_rewards_grade_is_or_exceeds_max_grade(
                m_player_grade,
                m_player_sub_grade);

            if (has_current_grade)
            {
                m_grade_name = current_cookie_definition.name;
                m_grade_cookie_count = m_cookie_count - current_cookie_definition.cookie_threshold;
                m_grade_image_index = current_cookie_definition.sprite_index;

                if (has_next_grade && !exceeds_max_grade)
                {
                    m_next_grade_name = next_cookie_definition.name;
                    m_next_grade_cookie_count =
                        next_cookie_definition.cookie_threshold - current_cookie_definition.cookie_threshold;
                    if (next_cookie_definition.cookie_threshold <= m_cookie_count)
                    {
                        m_is_max_grade = true;
                    }
                }
                else
                {
                    m_next_grade_name = current_cookie_definition.name;
                    m_next_grade_cookie_count = m_grade_cookie_count;
                    m_is_max_grade = true;
                }
            }
        }
    }
}

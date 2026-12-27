/* ---------- headers */

#include "interfacelib\active_challenge_details_list_data_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\challenges\challenges.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

enum
{
    k_active_challenge_details_list_data_component_type_name = 0x00100000,
    k_active_challenge_details_list_data_component_category = 9,

    k_property_driving_controller_index = 0x000E01F0,
    k_property_challenge_index = 0x000E00BB,
    k_property_game_type_count = 0x000E0276,
    k_property_game_type = 0x000E0275,
    k_property_game_activity_type_count = 0x000E0256,
    k_property_game_activity_type = 0x000E0255,
    k_property_skull_count = 0x000E05BA,
    k_property_skull_type = 0x000E05BF
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_active_challenge_details_list_data_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_challenge_details_list_data_component, t_controller_index_enum, &c_active_challenge_details_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_active_challenge_details_list_data_component, t_controller_index_enum, &c_active_challenge_details_list_data_component::set_driving_controller_index>
    },
    {
        { k_property_challenge_index, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_challenge_details_list_data_component, long, &c_active_challenge_details_list_data_component::get_challenge_index>,
        cui_set_scalar_property_by_value<c_active_challenge_details_list_data_component, long, &c_active_challenge_details_list_data_component::set_challenge_index>
    },
    {
        { k_property_game_type_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_challenge_details_list_data_component, long, &c_active_challenge_details_list_data_component::get_game_type_count>,
        NULL
    },
    {
        { k_property_game_type, _cui_property_type_long, 2, &g_game_type_enum_table },
        cui_object_component_get_property_element_count<c_active_challenge_details_list_data_component, &c_active_challenge_details_list_data_component::get_game_type_count>,
        cui_get_array_property_element_by_return_value<c_active_challenge_details_list_data_component, t_game_type_enum, &c_active_challenge_details_list_data_component::get_game_type_count, &c_active_challenge_details_list_data_component::get_game_type>,
        NULL
    },
    {
        { k_property_game_activity_type_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_challenge_details_list_data_component, long, &c_active_challenge_details_list_data_component::get_game_activity_type_count>,
        NULL
    },
    {
        { k_property_game_activity_type, _cui_property_type_long, 2, &g_game_activity_type_enum_table },
        cui_object_component_get_property_element_count<c_active_challenge_details_list_data_component, &c_active_challenge_details_list_data_component::get_game_activity_type_count>,
        cui_get_array_property_element_by_return_value<c_active_challenge_details_list_data_component, t_game_activity_type_enum, &c_active_challenge_details_list_data_component::get_game_activity_type_count, &c_active_challenge_details_list_data_component::get_game_activity_type>,
        NULL
    },
    {
        { k_property_skull_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_challenge_details_list_data_component, long, &c_active_challenge_details_list_data_component::get_skull_count>,
        NULL
    },
    {
        { k_property_skull_type, _cui_property_type_long, 2, &g_game_skull_enum_table },
        cui_object_component_get_property_element_count<c_active_challenge_details_list_data_component, &c_active_challenge_details_list_data_component::get_skull_count>,
        cui_get_array_property_element_by_return_value<c_active_challenge_details_list_data_component, t_game_skull_enum, &c_active_challenge_details_list_data_component::get_skull_count, &c_active_challenge_details_list_data_component::get_skull_type>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_active_challenge_details_list_data_component>::g_instance =
{
    NULL,
    k_active_challenge_details_list_data_component_type_name,
    k_active_challenge_details_list_data_component_category,
    cui_component_create<c_active_challenge_details_list_data_component>,
    cui_component_clone<c_active_challenge_details_list_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_active_challenge_details_list_data_component>::g_instance(
    g_active_challenge_details_list_data_component_properties,
    sizeof(g_active_challenge_details_list_data_component_properties) / sizeof(g_active_challenge_details_list_data_component_properties[0]));

/* ---------- public code */

c_active_challenge_details_list_data_component::c_active_challenge_details_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_active_challenge_details_list_data_component>::get(),
        c_cui_class_property_table<c_active_challenge_details_list_data_component>::get_instance()),
    m_driving_controller_index(k_no_controller),
    m_challenge_index(NONE),
    m_game_type_count(0),
    m_game_activity_type_count(0),
    m_skull_count(0)
{
}

/* ---------- private code */

void c_active_challenge_details_list_data_component::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_active_challenge_iterator iterator;
        bool found_challenge = false;
        s_active_challenge active_challenge;

        m_game_type_count = 0;
        m_game_activity_type_count = 0;
        m_skull_count = 0;

        for (long challenge_index = 0; iterator.next(); challenge_index++)
        {
            if (challenge_index == m_challenge_index)
            {
                found_challenge = iterator.get(&active_challenge);
                break;
            }
        }

        if (found_challenge)
        {
            for (long game_type_index = 0; game_type_index < k_game_type_count && m_game_type_count < k_game_type_count; game_type_index++)
            {
                e_game_type game_type = static_cast<e_game_type>(game_type_index);
                if (active_challenge.definition->permitted_game_types.game_types.test(game_type))
                {
                    m_game_types[m_game_type_count] = game_type;
                    m_game_type_count++;
                }
            }

            for (long activity_type_index = 0; activity_type_index < k_game_activity_type_count && activity_type_index < k_game_activity_type_count; activity_type_index++)
            {
                e_game_activity_type activity_type = static_cast<e_game_activity_type>(activity_type_index);
                if (active_challenge.definition->permitted_game_types.activity_types.test(activity_type))
                {
                    m_game_activity_types[m_game_activity_type_count] = activity_type;
                    m_game_activity_type_count++;
                }
            }

            for (long skull_index = 0; skull_index < k_game_skulls_count && m_skull_count < k_game_skulls_count; skull_index++)
            {
                e_game_skulls skull = static_cast<e_game_skulls>(skull_index);
                if (active_challenge.definition->skulls.test(skull))
                {
                    m_skulls[m_skull_count] = skull;
                    m_skull_count++;
                }
            }
        }
    }
}

/* ---------- headers */

#include "interfacelib\campaign_skull_list_data_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

enum
{
    k_cui_component_type_campaign_skull_list_data = 0x00100019,
    k_cui_component_category_data = 9,

    k_cui_property_controller_index = 0x000E017E,
    k_cui_property_primary_skull_count = 0x000E0513,
    k_cui_property_primary_skull_type = 0x000E0515,
    k_cui_property_primary_skull_locked = 0x000E0514,
    k_cui_property_primary_skull_active = 0x000E0512,
    k_cui_property_secondary_skull_count = 0x000E0585,
    k_cui_property_secondary_skull_type = 0x000E0587,
    k_cui_property_secondary_skull_locked = 0x000E0586,
    k_cui_property_secondary_skull_active = 0x000E0584,
    k_cui_property_custom_skull_count = 0x000E01C6,
    k_cui_property_custom_skull_type = 0x000E01C8,
    k_cui_property_custom_skull_locked = 0x000E01C7,
    k_cui_property_custom_skull_active = 0x000E01C5,

    k_cui_property_flag_read_only = 2,
    k_cui_property_flag_read_write = 3,
};

/* ---------- definitions */

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
typedef c_enum<e_game_skulls, char, -1, k_game_skulls_count> t_game_skull_enum;

/* ---------- prototypes */

extern c_flags<e_game_skulls, unsigned long, k_game_skulls_count> user_interface_squad_get_active_skulls(void);

/* ---------- globals */

static s_cui_object_property_table_entry g_campaign_skull_list_data_properties[] =
{
    {
        { k_cui_property_controller_index, _cui_property_type_long, k_cui_property_flag_read_write, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_campaign_skull_list_data_component,
            t_controller_index_enum,
            &c_campaign_skull_list_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_campaign_skull_list_data_component,
            t_controller_index_enum,
            &c_campaign_skull_list_data_component::set_controller_index>,
    },
    {
        { k_cui_property_primary_skull_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_campaign_skull_list_data_component,
            long,
            &c_campaign_skull_list_data_component::get_primary_skull_count>,
        NULL,
    },
    {
        { k_cui_property_primary_skull_type, _cui_property_type_long, k_cui_property_flag_read_only, &g_game_skull_enum_table },
        cui_object_component_get_property_element_count<
            c_campaign_skull_list_data_component,
            &c_campaign_skull_list_data_component::get_primary_skull_count>,
        cui_get_array_property_element_by_return_value<
            c_campaign_skull_list_data_component,
            t_game_skull_enum,
            &c_campaign_skull_list_data_component::get_primary_skull_count,
            &c_campaign_skull_list_data_component::get_primary_skull_type>,
        NULL,
    },
    {
        { k_cui_property_primary_skull_locked, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<
            c_campaign_skull_list_data_component,
            &c_campaign_skull_list_data_component::get_primary_skull_count>,
        cui_get_array_property_element_by_return_value<
            c_campaign_skull_list_data_component,
            bool,
            &c_campaign_skull_list_data_component::get_primary_skull_count,
            &c_campaign_skull_list_data_component::get_primary_skull_locked>,
        NULL,
    },
    {
        { k_cui_property_primary_skull_active, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<
            c_campaign_skull_list_data_component,
            &c_campaign_skull_list_data_component::get_primary_skull_count>,
        cui_get_array_property_element_by_return_value<
            c_campaign_skull_list_data_component,
            bool,
            &c_campaign_skull_list_data_component::get_primary_skull_count,
            &c_campaign_skull_list_data_component::get_primary_skull_active>,
        NULL,
    },
    {
        { k_cui_property_secondary_skull_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_campaign_skull_list_data_component,
            long,
            &c_campaign_skull_list_data_component::get_secondary_skull_count>,
        NULL,
    },
    {
        { k_cui_property_secondary_skull_type, _cui_property_type_long, k_cui_property_flag_read_only, &g_game_skull_enum_table },
        cui_object_component_get_property_element_count<
            c_campaign_skull_list_data_component,
            &c_campaign_skull_list_data_component::get_secondary_skull_count>,
        cui_get_array_property_element_by_return_value<
            c_campaign_skull_list_data_component,
            t_game_skull_enum,
            &c_campaign_skull_list_data_component::get_secondary_skull_count,
            &c_campaign_skull_list_data_component::get_secondary_skull_type>,
        NULL,
    },
    {
        { k_cui_property_secondary_skull_locked, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<
            c_campaign_skull_list_data_component,
            &c_campaign_skull_list_data_component::get_secondary_skull_count>,
        cui_get_array_property_element_by_return_value<
            c_campaign_skull_list_data_component,
            bool,
            &c_campaign_skull_list_data_component::get_secondary_skull_count,
            &c_campaign_skull_list_data_component::get_secondary_skull_locked>,
        NULL,
    },
    {
        { k_cui_property_secondary_skull_active, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<
            c_campaign_skull_list_data_component,
            &c_campaign_skull_list_data_component::get_secondary_skull_count>,
        cui_get_array_property_element_by_return_value<
            c_campaign_skull_list_data_component,
            bool,
            &c_campaign_skull_list_data_component::get_secondary_skull_count,
            &c_campaign_skull_list_data_component::get_secondary_skull_active>,
        NULL,
    },
    {
        { k_cui_property_custom_skull_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_campaign_skull_list_data_component,
            long,
            &c_campaign_skull_list_data_component::get_custom_skull_count>,
        NULL,
    },
    {
        { k_cui_property_custom_skull_type, _cui_property_type_long, k_cui_property_flag_read_only, &g_game_skull_enum_table },
        cui_object_component_get_property_element_count<
            c_campaign_skull_list_data_component,
            &c_campaign_skull_list_data_component::get_custom_skull_count>,
        cui_get_array_property_element_by_return_value<
            c_campaign_skull_list_data_component,
            t_game_skull_enum,
            &c_campaign_skull_list_data_component::get_custom_skull_count,
            &c_campaign_skull_list_data_component::get_custom_skull_type>,
        NULL,
    },
    {
        { k_cui_property_custom_skull_locked, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<
            c_campaign_skull_list_data_component,
            &c_campaign_skull_list_data_component::get_custom_skull_count>,
        cui_get_array_property_element_by_return_value<
            c_campaign_skull_list_data_component,
            bool,
            &c_campaign_skull_list_data_component::get_custom_skull_count,
            &c_campaign_skull_list_data_component::get_custom_skull_locked>,
        NULL,
    },
    {
        { k_cui_property_custom_skull_active, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<
            c_campaign_skull_list_data_component,
            &c_campaign_skull_list_data_component::get_custom_skull_count>,
        cui_get_array_property_element_by_return_value<
            c_campaign_skull_list_data_component,
            bool,
            &c_campaign_skull_list_data_component::get_custom_skull_count,
            &c_campaign_skull_list_data_component::get_custom_skull_active>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_campaign_skull_list_data_component>::g_instance(
    g_campaign_skull_list_data_properties,
    sizeof(g_campaign_skull_list_data_properties) / sizeof(g_campaign_skull_list_data_properties[0]));

s_cui_component_description const c_cui_class_component_description<c_campaign_skull_list_data_component>::g_instance =
{
    NULL,
    k_cui_component_type_campaign_skull_list_data,
    k_cui_component_category_data,
    &cui_component_create<c_campaign_skull_list_data_component>,
    &cui_component_clone<c_campaign_skull_list_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_campaign_skull_list_data_component::c_campaign_skull_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_campaign_skull_list_data_component>::get(),
        c_cui_class_property_table<c_campaign_skull_list_data_component>::get_instance()),
    m_primary_skulls(),
    m_secondary_skulls(),
    m_custom_skulls(),
    m_controller_index(k_no_controller),
    m_selected_skull_index(-1)
{
}

t_controller_index_enum c_campaign_skull_list_data_component::get_controller_index(void) const
{
    return m_controller_index;
}

void c_campaign_skull_list_data_component::set_controller_index(t_controller_index_enum controller_index)
{
    m_controller_index = controller_index;
}

long c_campaign_skull_list_data_component::get_primary_skull_count(void) const
{
    return m_primary_skulls.count();
}

t_game_skull_enum c_campaign_skull_list_data_component::get_primary_skull_type(long index) const
{
    return m_primary_skulls[index].type;
}

bool c_campaign_skull_list_data_component::get_primary_skull_locked(long index) const
{
    return m_primary_skulls[index].locked;
}

bool c_campaign_skull_list_data_component::get_primary_skull_active(long index) const
{
    return m_primary_skulls[index].active;
}

long c_campaign_skull_list_data_component::get_secondary_skull_count(void) const
{
    return m_secondary_skulls.count();
}

t_game_skull_enum c_campaign_skull_list_data_component::get_secondary_skull_type(long index) const
{
    return m_secondary_skulls[index].type;
}

bool c_campaign_skull_list_data_component::get_secondary_skull_locked(long index) const
{
    return m_secondary_skulls[index].locked;
}

bool c_campaign_skull_list_data_component::get_secondary_skull_active(long index) const
{
    return m_secondary_skulls[index].active;
}

long c_campaign_skull_list_data_component::get_custom_skull_count(void) const
{
    return m_custom_skulls.count();
}

t_game_skull_enum c_campaign_skull_list_data_component::get_custom_skull_type(long index) const
{
    return m_custom_skulls[index].type;
}

bool c_campaign_skull_list_data_component::get_custom_skull_locked(long index) const
{
    return m_custom_skulls[index].locked;
}

bool c_campaign_skull_list_data_component::get_custom_skull_active(long index) const
{
    return m_custom_skulls[index].active;
}

void c_campaign_skull_list_data_component::do_update(c_cui_update_context * context)
{
    if (VALID_CONTROLLER(m_controller_index))
    {
        c_controller_interface * controller = controller_get(m_controller_index);
        c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
        if (player_profile != NULL)
        {
            c_flags<e_game_skulls, unsigned long, k_game_skulls_count> hidden_skulls;
            c_flags<e_game_skulls, unsigned long, k_game_skulls_count> unlocked_skulls;
            c_flags<e_game_skulls, unsigned long, k_game_skulls_count> active_skulls;

            unlocked_skulls = player_profile->get_campaign_awarded_skull_bitvector();
            active_skulls = user_interface_squad_get_active_skulls();

            m_primary_skulls.clear();
            m_secondary_skulls.clear();
            m_custom_skulls.clear();

            hidden_skulls.set(_skull_assassin, true);

            for (long skull_index = _skull_iron; skull_index <= _skull_mythic; skull_index++)
            {
                e_game_skulls skull = static_cast<e_game_skulls>(skull_index);
                if (!hidden_skulls.test(skull))
                {
                    s_skull & entry = m_primary_skulls.add_element();
                    entry.type = skull;
                    entry.locked = !unlocked_skulls.test(skull);
                    entry.active = active_skulls.test(skull);
                }
            }

            for (long skull_index = _skull_assassin; skull_index <= _skull_daddy; skull_index++)
            {
                e_game_skulls skull = static_cast<e_game_skulls>(skull_index);
                if (!hidden_skulls.test(skull))
                {
                    s_skull & entry = m_secondary_skulls.add_element();
                    entry.type = skull;
                    entry.locked = !unlocked_skulls.test(skull);
                    entry.active = active_skulls.test(skull);
                }
            }

            for (long skull_index = _skull_red; skull_index <= _skull_blue; skull_index++)
            {
                e_game_skulls skull = static_cast<e_game_skulls>(skull_index);
                if (!hidden_skulls.test(skull))
                {
                    s_skull & entry = m_custom_skulls.add_element();
                    entry.type = skull;
                    entry.locked = !unlocked_skulls.test(skull);
                    entry.active = active_skulls.test(skull);
                }
            }
        }
    }
}

/* ---------- private code */

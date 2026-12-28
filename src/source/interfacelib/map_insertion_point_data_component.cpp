/* ---------- headers */

#include "interfacelib\map_insertion_point_data_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\main\levels.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_map_insertion_point_data_component_property_controller_index = 0x000E017E,
    k_map_insertion_point_data_component_property_map_id = 0x000E03CC,
    k_map_insertion_point_data_component_property_item_count = 0x000E032F,
    k_map_insertion_point_data_component_property_item_locked = 0x000E035F,
    k_map_insertion_point_data_component_property_item_insertion_point_index = 0x000E034C,
    k_map_insertion_point_data_component_property_item_name = 0x000E036B,
    k_map_insertion_point_data_component_property_item_description = 0x000E0336,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_map_insertion_point_data_component_properties[] =
{
    {
        {
            k_map_insertion_point_data_component_property_controller_index,
            _cui_property_type_long,
            3,
            &g_controller_index_enum_table,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_map_insertion_point_data_component,
            t_map_insertion_controller_index,
            &c_map_insertion_point_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_map_insertion_point_data_component,
            t_map_insertion_controller_index,
            &c_map_insertion_point_data_component::set_controller_index>,
    },
    {
        {
            k_map_insertion_point_data_component_property_map_id,
            _cui_property_type_long,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_map_insertion_point_data_component,
            long,
            &c_map_insertion_point_data_component::get_map_id>,
        cui_set_scalar_property_by_value<
            c_map_insertion_point_data_component,
            long,
            &c_map_insertion_point_data_component::set_map_id>,
    },
    {
        {
            k_map_insertion_point_data_component_property_item_count,
            _cui_property_type_long,
            2,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_map_insertion_point_data_component,
            long,
            &c_map_insertion_point_data_component::get_item_count>,
        0,
    },
    {
        {
            k_map_insertion_point_data_component_property_item_locked,
            _cui_property_type_bool,
            2,
            0,
        },
        cui_object_component_get_property_element_count<
            c_map_insertion_point_data_component,
            &c_map_insertion_point_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_map_insertion_point_data_component,
            bool,
            &c_map_insertion_point_data_component::get_item_count,
            &c_map_insertion_point_data_component::get_item_locked>,
        0,
    },
    {
        {
            k_map_insertion_point_data_component_property_item_insertion_point_index,
            _cui_property_type_long,
            2,
            0,
        },
        cui_object_component_get_property_element_count<
            c_map_insertion_point_data_component,
            &c_map_insertion_point_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_map_insertion_point_data_component,
            long,
            &c_map_insertion_point_data_component::get_item_count,
            &c_map_insertion_point_data_component::get_item_insertion_point_index>,
        0,
    },
    {
        {
            k_map_insertion_point_data_component_property_item_name,
            _cui_property_type_const_wchar_ptr,
            2,
            0,
        },
        cui_object_component_get_property_element_count<
            c_map_insertion_point_data_component,
            &c_map_insertion_point_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_map_insertion_point_data_component,
            wchar_t const *,
            &c_map_insertion_point_data_component::get_item_count,
            &c_map_insertion_point_data_component::get_item_name>,
        0,
    },
    {
        {
            k_map_insertion_point_data_component_property_item_description,
            _cui_property_type_const_wchar_ptr,
            2,
            0,
        },
        cui_object_component_get_property_element_count<
            c_map_insertion_point_data_component,
            &c_map_insertion_point_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_map_insertion_point_data_component,
            wchar_t const *,
            &c_map_insertion_point_data_component::get_item_count,
            &c_map_insertion_point_data_component::get_item_description>,
        0,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_map_insertion_point_data_component>::g_instance(
    g_map_insertion_point_data_component_properties,
    7);

/* ---------- public code */

c_map_insertion_point_data_component::s_item::s_item(wchar_t const * name, wchar_t const * description, short insertion_point_index, bool locked) :
    m_name(name),
    m_description(description),
    m_insertion_point_index(insertion_point_index),
    m_locked(locked)
{
}

c_map_insertion_point_data_component::c_map_insertion_point_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_map_insertion_point_data_component>::get(),
        c_cui_class_property_table<c_map_insertion_point_data_component>::get_instance()),
    m_items(),
    m_controller_index(static_cast<e_controller_index>(NONE)),
    m_map_id(NONE)
{
}

c_map_insertion_point_data_component::c_map_insertion_point_data_component(c_map_insertion_point_data_component const & other) :
    c_cui_object_component(other),
    m_items(other.m_items),
    m_controller_index(other.m_controller_index),
    m_map_id(other.m_map_id)
{
}

template c_cui_component * cui_component_create<c_map_insertion_point_data_component>(void);
template c_cui_component * cui_component_clone<c_map_insertion_point_data_component>(c_cui_component const *);

t_map_insertion_controller_index c_map_insertion_point_data_component::get_controller_index(void) const
{
    return m_controller_index;
}

void c_map_insertion_point_data_component::set_controller_index(t_map_insertion_controller_index controller_index)
{
    m_controller_index = controller_index;
}

long c_map_insertion_point_data_component::get_map_id(void) const
{
    return m_map_id;
}

void c_map_insertion_point_data_component::set_map_id(long map_id)
{
    m_map_id = map_id;
}

long c_map_insertion_point_data_component::get_item_count(void) const
{
    return m_items.size();
}

bool c_map_insertion_point_data_component::get_item_locked(long index) const
{
    return m_items[index].m_locked;
}

long c_map_insertion_point_data_component::get_item_insertion_point_index(long index) const
{
    return m_items[index].m_insertion_point_index;
}

wchar_t const * c_map_insertion_point_data_component::get_item_name(long index) const
{
    return m_items[index].m_name.get_string();
}

wchar_t const * c_map_insertion_point_data_component::get_item_description(long index) const
{
    return m_items[index].m_description.get_string();
}

/* ---------- private code */

void c_map_insertion_point_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        e_map_id map_ids[64];
        s_level_insertion_datum insertion_datum;
        long level_index = NONE;
        long level_count = 64;
        levels_get_campaign_map_ids(static_cast<e_campaign_id>(1), map_ids, &level_count);
        for (long map_index = level_count - 1; map_index >= 0; map_index--)
        {
            s_level_datum level_datum;
            if (levels_try_and_get_campaign_map(map_ids[map_index], &level_datum) && level_datum.map_id == m_map_id)
            {
                level_index = map_index;
                break;
            }
        }
        m_items.clear();
        if (level_index != NONE && m_controller_index >= 0 && m_controller_index < 4)
        {
            if (levels_try_and_get_campaign_insertion(static_cast<e_map_id>(m_map_id), &insertion_datum))
            {
                c_controller_interface * controller = controller_get(m_controller_index);
                c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
                if (profile != 0)
                {
                    for (long insertion_index = 0; insertion_index < insertion_datum.insertion_point_count; insertion_index++)
                    {
                        if (insertion_datum.flags[insertion_index].test(_level_insertion_flag_visible))
                        {
                            bool map_unlocked = (level_index == 0) || profile->player_campaign_progress_test_map(static_cast<short>(level_index));
                            bool insertion_unlocked = m_items.empty() ? map_unlocked : profile->player_campaign_progress_test_insertion_point(static_cast<short>(level_index), static_cast<short>(insertion_index));
                            m_items.push_back(s_item(insertion_datum.names[insertion_index], insertion_datum.descriptions[insertion_index], static_cast<short>(insertion_index), !insertion_unlocked));
                        }
                    }
                }
            }
        }
    }
}

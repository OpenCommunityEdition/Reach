/* ---------- headers */

#include "interfacelib\change_privacy_list_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\logic\network_session_parameter_interface.h"
#include "omaha\input\controllers.h"
#include "omaha\game\player_control.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/change_privacy_list_data_component.h"

/* ---------- constants */

enum
{
    k_cui_component_type_change_privacy_list_data = 0x00100020,
    k_cui_component_category_data = 9,
    k_cui_property_item_count = 0x000E032F,
    k_cui_property_item_name = 0x000E036B,
    k_cui_property_item_privacy = 0x000E037A,
    k_cui_property_current_privacy_index = 0x000E01AF,
    k_cui_property_current_privacy_name = 0x000E01B0,
    k_cui_property_current_privacy = 0x000E01AE,
    k_cui_property_flag_read_only = 2,
    k_cui_property_flag_read_write = 3,
    k_string_id_gui_privacy_closed = 0x0002038F,
    k_string_id_gui_privacy_invite_only = 0x00020390,
    k_string_id_gui_privacy_open_to_friends = 0x00020391,
    k_string_id_gui_privacy_open_to_public = 0x00020392,
    k_string_id_gui_privacy_full = 0x00020393,
    k_string_id_gui_privacy_offline = 0x00020394,
    k_string_id_gui_privacy_system_link = 0x00020395,
    k_string_id_empty = -1,
};

typedef c_enum<e_network_session_privacy, char, 0, k_network_session_privacy_count> t_privacy_enum;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_change_privacy_list_data_component_property_entries[] =
{
    {
        { k_cui_property_item_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_privacy_list_data_component, long, &c_change_privacy_list_data_component::get_item_count>,
        NULL,
    },
    {
        { k_cui_property_item_name, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_change_privacy_list_data_component, &c_change_privacy_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_change_privacy_list_data_component, c_cui_string_id, &c_change_privacy_list_data_component::get_item_count, &c_change_privacy_list_data_component::get_item_name>,
        NULL,
    },
    {
        { k_cui_property_item_privacy, _cui_property_type_long, k_cui_property_flag_read_only, &g_network_session_privacy_enum_table },
        cui_object_component_get_property_element_count<c_change_privacy_list_data_component, &c_change_privacy_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_change_privacy_list_data_component, t_privacy_enum, &c_change_privacy_list_data_component::get_item_count, &c_change_privacy_list_data_component::get_item_privacy>,
        NULL,
    },
    {
        { k_cui_property_current_privacy_index, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_privacy_list_data_component, long, &c_change_privacy_list_data_component::get_current_privacy_index>,
        NULL,
    },
    {
        { k_cui_property_current_privacy_name, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_privacy_list_data_component, c_cui_string_id, &c_change_privacy_list_data_component::get_current_privacy_name>,
        NULL,
    },
    {
        { k_cui_property_current_privacy, _cui_property_type_long, k_cui_property_flag_read_write, &g_network_session_privacy_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_privacy_list_data_component, t_privacy_enum, &c_change_privacy_list_data_component::get_current_privacy>,
        cui_set_scalar_property_by_value<c_change_privacy_list_data_component, t_privacy_enum, &c_change_privacy_list_data_component::set_current_privacy>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_change_privacy_list_data_component>::g_instance =
{
    NULL,
    k_cui_component_type_change_privacy_list_data,
    k_cui_component_category_data,
    cui_component_create<c_change_privacy_list_data_component>,
    cui_component_clone<c_change_privacy_list_data_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_change_privacy_list_data_component>::g_instance(
    g_change_privacy_list_data_component_property_entries,
    NUMBEROF(g_change_privacy_list_data_component_property_entries));

/* ---------- public code */

c_change_privacy_list_data_component::c_change_privacy_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_change_privacy_list_data_component>::get(),
        c_cui_class_property_table<c_change_privacy_list_data_component>::get_instance()),
    m_item_count(0)
{
    memset(m_items, 0, sizeof(m_items));
    update_items();
}

long c_change_privacy_list_data_component::get_item_count(void) const
{
    return m_item_count;
}

c_cui_string_id c_change_privacy_list_data_component::get_item_name(long item_index) const
{
    return m_items[item_index].name;
}

t_privacy_enum c_change_privacy_list_data_component::get_item_privacy(long item_index) const
{
    return m_items[item_index].privacy;
}

long c_change_privacy_list_data_component::get_current_privacy_index(void) const
{
    long current_privacy_index = NONE;
    {
        e_network_session_privacy current_privacy = get_current_privacy();
        for (long item_index = 0; item_index < m_item_count; item_index++)
        {
            if (m_items[item_index].privacy == current_privacy)
            {
                return item_index;
            }
        }
    }
    return current_privacy_index;
}

t_privacy_enum c_change_privacy_list_data_component::get_current_privacy(void) const
{
    return network_squad_session_get_session_privacy_mode();
}

c_cui_string_id c_change_privacy_list_data_component::get_current_privacy_name(void) const
{
    long privacy_string_id = k_string_id_empty;
    if (user_interface_squad_exists())
    {
        if (user_interface_squad_get_player_count() >= user_interface_squad_get_maximum_player_count())
        {
            privacy_string_id = k_string_id_gui_privacy_full;
        }
        else if (user_interface_squad_get_session_class() == static_cast<e_network_session_class>(2))
        {
            privacy_string_id = k_string_id_gui_privacy_system_link;
        }
        else if (user_interface_squad_get_session_class() == static_cast<e_network_session_class>(1))
        {
            privacy_string_id = k_string_id_gui_privacy_offline;
        }
        else if (user_interface_squad_get_closed())
        {
            // Matches user_interface_utilities.cpp closed-squad branch (stores the string ID twice).
            privacy_string_id = privacy_string_id = k_string_id_gui_privacy_closed;
        }
        else
        {
            switch (user_interface_squad_get_join_permission())
            {
            case _squad_join_permission_open:
                privacy_string_id = k_string_id_gui_privacy_open_to_public;
                break;
            case _squad_join_permission_friends:
                privacy_string_id = k_string_id_gui_privacy_open_to_friends;
                break;
            case _squad_join_permission_invite:
                privacy_string_id = k_string_id_gui_privacy_invite_only;
                break;
            case _squad_join_permission_closed:
                privacy_string_id = k_string_id_gui_privacy_closed;
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(125, "unreachable");
                break;
            }
        }
    }
    return privacy_string_id;
}

void c_change_privacy_list_data_component::set_current_privacy(t_privacy_enum privacy)
{
    if (get_mode() == _cui_component_mode_running && privacy != _network_session_privacy_none)
    {
        network_squad_session_set_session_privacy_mode(privacy);
    }
}

/* ---------- private code */

void c_change_privacy_list_data_component::update_items(void)
{
    clear_items();
    add_item(static_cast<e_network_session_privacy>(1), k_string_id_gui_privacy_open_to_public);
    add_item(static_cast<e_network_session_privacy>(2), k_string_id_gui_privacy_open_to_friends);
    add_item(static_cast<e_network_session_privacy>(3), k_string_id_gui_privacy_invite_only);
}

void c_change_privacy_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

void c_change_privacy_list_data_component::add_item(e_network_session_privacy privacy, long name)
{
    if (static_cast<unsigned long>(m_item_count) < k_maximum_item_count)
    {
        m_items[m_item_count].privacy = privacy;
        m_items[m_item_count].name = name;
        m_item_count++;
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

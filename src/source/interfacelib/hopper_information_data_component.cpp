/* ---------- headers */

#include "interfacelib\hopper_information_data_component.h"
#include "interfacelib\available_rosters_list_data_component.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_network_file_load_status_enum_entries[k_network_file_load_count] =
{
    { _network_file_load_none, 0x00080062 },
    { _network_file_load_in_progress, 0x00080063 },
    { _network_files_load_complete, 0x00080064 },
    { _network_files_load_error, 0x00080065 },
};

c_cui_long_property_enum_table g_network_file_load_status_enum_table(
    g_network_file_load_status_enum_entries,
    NUMBEROF(g_network_file_load_status_enum_entries));

static s_cui_object_property_table_entry g_hopper_information_data_component_properties[] =
{
    {
        { 0x000E02CD, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_information_data_component, unsigned short, &c_hopper_information_data_component::get_hopper_id>,
        cui_set_scalar_property_by_value<c_hopper_information_data_component, unsigned short, &c_hopper_information_data_component::set_hopper_id>,
    },
    {
        { 0x000E03BB, _cui_property_type_long, 2, &g_network_file_load_status_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_hopper_information_data_component,
            c_enum<e_network_file_load_status, char, _network_file_load_none, k_network_file_load_count>,
            &c_hopper_information_data_component::get_load_status>,
        0,
    },
    {
        { 0x000E03BE, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_information_data_component, bool, &c_hopper_information_data_component::is_load_status_in_progress>,
        0,
    },
    {
        { 0x000E03BC, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_information_data_component, bool, &c_hopper_information_data_component::is_load_status_complete>,
        0,
    },
    {
        { 0x000E03BD, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_information_data_component, bool, &c_hopper_information_data_component::is_load_status_error>,
        0,
    },
    {
        { 0x000E02CE, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_information_data_component, wchar_t const *, &c_hopper_information_data_component::get_hopper_name>,
        0,
    },
    {
        { 0x000E02CC, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_information_data_component, short, &c_hopper_information_data_component::get_hopper_category_id>,
        0,
    },
    {
        { 0x000E02DB, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_information_data_component, long, &c_hopper_information_data_component::get_image_index>,
        0,
    },
    {
        { 0x000E0684, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_information_data_component, bool, &c_hopper_information_data_component::is_visible>,
        0,
    },
    {
        { 0x000E0484, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_information_data_component, bool, &c_hopper_information_data_component::is_playable>,
        0,
    },
    {
        { 0x000E05B7, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_information_data_component, bool, &c_hopper_information_data_component::is_skill_visible>,
        0,
    },
    {
        { 0x000E029C, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_information_data_component, bool, &c_hopper_information_data_component::get_has_xp_penalty>,
        0,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_hopper_information_data_component>::g_instance(
    g_hopper_information_data_component_properties,
    NUMBEROF(g_hopper_information_data_component_properties));

s_cui_component_description const c_cui_class_component_description<c_hopper_information_data_component>::g_instance =
{
    0,
    0x00100094,
    9,
    &cui_component_create<c_hopper_information_data_component>,
    &cui_component_clone<c_hopper_information_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_hopper_information_data_component::c_hopper_information_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_hopper_information_data_component>::get(),
        c_cui_class_property_table<c_hopper_information_data_component>::get_instance()),
    m_hopper_id(0xFFFF),
    m_load_status(_network_file_load_none)
{
    clear_hopper_information(&m_hopper_information);
}

unsigned short c_hopper_information_data_component::get_hopper_id(void) const
{
    return m_hopper_id;
}

void c_hopper_information_data_component::set_hopper_id(unsigned short hopper_id)
{
    m_hopper_id = hopper_id;
}

c_enum<e_network_file_load_status, char, _network_file_load_none, k_network_file_load_count> c_hopper_information_data_component::get_load_status(void) const
{
    return m_load_status;
}

bool c_hopper_information_data_component::is_load_status_in_progress(void) const
{
    return m_load_status == _network_file_load_in_progress;
}

bool c_hopper_information_data_component::is_load_status_complete(void) const
{
    return m_load_status == _network_files_load_complete;
}

bool c_hopper_information_data_component::is_load_status_error(void) const
{
    return m_load_status == _network_files_load_error;
}

wchar_t const * c_hopper_information_data_component::get_hopper_name(void) const
{
    return m_hopper_information.name;
}

short c_hopper_information_data_component::get_hopper_category_id(void) const
{
    return static_cast<short>(m_hopper_information.category_identifier);
}

long c_hopper_information_data_component::get_image_index(void) const
{
    return m_hopper_information.field_44;
}

bool c_hopper_information_data_component::is_visible(void) const
{
    return *reinterpret_cast<bool const *>(&m_hopper_information.field_48);
}

bool c_hopper_information_data_component::is_playable(void) const
{
    return *reinterpret_cast<bool const *>(&m_hopper_information.field_49);
}

bool c_hopper_information_data_component::is_skill_visible(void) const
{
    return *reinterpret_cast<bool const *>(&m_hopper_information.field_4A);
}

bool c_hopper_information_data_component::get_has_xp_penalty(void) const
{
    return *reinterpret_cast<bool const *>(&m_hopper_information.field_4B);
}

void clear_hopper_information(s_hopper_information * hopper_information)
{
    memset(hopper_information, 0, sizeof(*hopper_information));
    hopper_information->hopper_identifier = 0xFFFF;
    hopper_information->category_identifier = 0xFFFF;
    hopper_information->field_44 = NONE;
}

/* ---------- private code */

void c_hopper_information_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        e_gui_network_session_advertisement_mode advertisement_mode = user_interface_squad_get_session_advertisement();
        bool is_live_advertisement =
            advertisement_mode == _gui_network_session_advertisement_mode_1 ||
            advertisement_mode == _gui_network_session_advertisement_mode_2 ||
            advertisement_mode == _gui_network_session_advertisement_mode_xbox_live_friends;
        bool has_hopper_information = false;

        if (!is_live_advertisement)
        {
            m_load_status = _network_file_load_none;
        }
        else
        {
            m_load_status = user_interface_matchmaking_hopper_catalog_load_status();
            if (m_load_status == _network_files_load_complete)
            {
                if (user_interface_matchmaking_get_hopper_information(m_hopper_id, &m_hopper_information))
                {
                    has_hopper_information = true;
                }
                else
                {
                    m_load_status = _network_files_load_error;
                }
            }
        }

        if (!has_hopper_information)
        {
            clear_hopper_information(&m_hopper_information);
        }
    }
}

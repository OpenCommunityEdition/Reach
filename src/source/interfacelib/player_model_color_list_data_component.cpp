#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\player_model_color_list_data_component.cpp"

/* ---------- headers */

#include "interfacelib\player_model_color_list_data_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\player_control.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_model_color_list_data_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_color_list_data_component, t_color_list_controller_index, &c_player_model_color_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_player_model_color_list_data_component, t_color_list_controller_index, &c_player_model_color_list_data_component::set_driving_controller_index>,
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_color_list_data_component, s_player_configuration const *, &c_player_model_color_list_data_component::get_player_configuration>,
        cui_set_scalar_property_by_value<c_player_model_color_list_data_component, s_player_configuration const *, &c_player_model_color_list_data_component::set_player_configuration>,
    },
    {
        { 0x000E00F2, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_color_list_data_component, long, &c_player_model_color_list_data_component::get_color_count>,
        NULL,
    },
    {
        { 0x000E00F3, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_player_model_color_list_data_component, &c_player_model_color_list_data_component::get_color_count>,
        cui_get_array_property_element_by_return_value<c_player_model_color_list_data_component, t_player_color_index_enum, &c_player_model_color_list_data_component::get_color_count, &c_player_model_color_list_data_component::get_color_index>,
        NULL,
    },
    {
        { 0x000E00F7, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_player_model_color_list_data_component, &c_player_model_color_list_data_component::get_color_count>,
        cui_get_array_property_element_by_out_pointer<c_player_model_color_list_data_component, argb_color, &c_player_model_color_list_data_component::get_color_count, &c_player_model_color_list_data_component::get_color_rgb>,
        NULL,
    },
    {
        { 0x000E0687, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_color_list_data_component, long, &c_player_model_color_list_data_component::get_visor_color_count>,
        NULL,
    },
    {
        { 0x000E0688, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_player_model_color_list_data_component, &c_player_model_color_list_data_component::get_visor_color_count>,
        cui_get_array_property_element_by_return_value<c_player_model_color_list_data_component, t_player_color_index_enum, &c_player_model_color_list_data_component::get_visor_color_count, &c_player_model_color_list_data_component::get_visor_color_index>,
        NULL,
    },
    {
        { 0x000E068B, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_player_model_color_list_data_component, &c_player_model_color_list_data_component::get_visor_color_count>,
        cui_get_array_property_element_by_out_pointer<c_player_model_color_list_data_component, argb_color, &c_player_model_color_list_data_component::get_visor_color_count, &c_player_model_color_list_data_component::get_visor_color_rgb>,
        NULL,
    },
    {
        { 0x000E0689, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_player_model_color_list_data_component, &c_player_model_color_list_data_component::get_visor_color_count>,
        cui_get_array_property_element_by_return_value<c_player_model_color_list_data_component, bool, &c_player_model_color_list_data_component::get_visor_color_count, &c_player_model_color_list_data_component::get_visor_color_locked>,
        NULL,
    },
    {
        { 0x000E068A, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_player_model_color_list_data_component, &c_player_model_color_list_data_component::get_visor_color_count>,
        cui_get_array_property_element_by_return_value<c_player_model_color_list_data_component, bool, &c_player_model_color_list_data_component::get_visor_color_count, &c_player_model_color_list_data_component::get_visor_color_new>,
        NULL,
    },
    {
        { 0x000E02EA, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_color_list_data_component, long, &c_player_model_color_list_data_component::get_initial_primary_color_index>,
        NULL,
    },
    {
        { 0x000E02EC, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_color_list_data_component, long, &c_player_model_color_list_data_component::get_initial_secondary_color_index>,
        NULL,
    },
    {
        { 0x000E02F2, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_color_list_data_component, long, &c_player_model_color_list_data_component::get_initial_tertiary_color_index>,
        NULL,
    },
    {
        { 0x000E02F6, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_color_list_data_component, long, &c_player_model_color_list_data_component::get_initial_visor_color_index>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_player_model_color_list_data_component>::g_instance =
{
    NULL,
    0x001000F7,
    9,
    cui_component_create<c_player_model_color_list_data_component>,
    cui_component_clone<c_player_model_color_list_data_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_player_model_color_list_data_component>::g_instance(
    g_player_model_color_list_data_component_properties,
    sizeof(g_player_model_color_list_data_component_properties) / sizeof(g_player_model_color_list_data_component_properties[0]));

/* ---------- public code */

c_player_model_color_list_data_component::c_player_model_color_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_player_model_color_list_data_component>::get(),
        c_cui_class_property_table<c_player_model_color_list_data_component>::get_instance()),
    m_color_count(NONE),
    m_visor_color_count(NONE),
    m_driving_controller_index(k_any_controller),
    m_initial_primary_color_index(NONE),
    m_initial_secondary_color_index(NONE),
    m_initial_tertiary_color_index(NONE),
    m_initial_visor_color_index(NONE)
{
    memset(m_colors, 0, sizeof(m_colors));
    memset(m_visor_colors, 0, sizeof(m_visor_colors));
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
    update_items();
}

c_player_model_color_list_data_component::c_player_model_color_list_data_component(
    c_player_model_color_list_data_component const & other) :
    c_cui_object_component(other),
    m_color_count(other.m_color_count),
    m_visor_color_count(other.m_visor_color_count),
    m_driving_controller_index(other.m_driving_controller_index),
    m_initial_primary_color_index(other.m_initial_primary_color_index),
    m_initial_secondary_color_index(other.m_initial_secondary_color_index),
    m_initial_tertiary_color_index(other.m_initial_tertiary_color_index),
    m_initial_visor_color_index(other.m_initial_visor_color_index)
{
    memcpy(m_colors, other.m_colors, sizeof(m_colors));
    memcpy(m_visor_colors, other.m_visor_colors, sizeof(m_visor_colors));
    memcpy(&m_player_configuration, &other.m_player_configuration, sizeof(m_player_configuration));
}

t_color_list_controller_index c_player_model_color_list_data_component::get_driving_controller_index(void) const
{
    return t_color_list_controller_index(m_driving_controller_index);
}

void c_player_model_color_list_data_component::set_driving_controller_index(t_color_list_controller_index driving_controller_index)
{
    m_driving_controller_index = driving_controller_index;
}

s_player_configuration const * c_player_model_color_list_data_component::get_player_configuration(void) const
{
    return &m_player_configuration;
}

void c_player_model_color_list_data_component::set_player_configuration(s_player_configuration const * player_configuration)
{
    if (player_configuration != NULL)
    {
        memcpy(&m_player_configuration, player_configuration, sizeof(m_player_configuration));
        update_initial_indices();
    }
}

long c_player_model_color_list_data_component::get_color_count(void) const
{
    return m_color_count;
}

t_player_color_index_enum c_player_model_color_list_data_component::get_color_index(long index) const
{
    return m_colors[index].color_index;
}

void c_player_model_color_list_data_component::get_color_rgb(long index, argb_color * out_rgb) const
{
    memcpy(out_rgb, &m_colors[index].rgb, sizeof(argb_color));
}

long c_player_model_color_list_data_component::get_visor_color_count(void) const
{
    return m_visor_color_count;
}

t_player_color_index_enum c_player_model_color_list_data_component::get_visor_color_index(long index) const
{
    return m_visor_colors[index].color_index;
}

void c_player_model_color_list_data_component::get_visor_color_rgb(long index, argb_color * out_rgb) const
{
    memcpy(out_rgb, &m_visor_colors[index].rgb, sizeof(argb_color));
}

bool c_player_model_color_list_data_component::get_visor_color_locked(long index) const
{
    return m_visor_colors[index].locked;
}

bool c_player_model_color_list_data_component::get_visor_color_new(long index) const
{
    return m_visor_colors[index].is_new;
}

long c_player_model_color_list_data_component::get_initial_primary_color_index(void) const
{
    return m_initial_primary_color_index;
}

long c_player_model_color_list_data_component::get_initial_secondary_color_index(void) const
{
    return m_initial_secondary_color_index;
}

long c_player_model_color_list_data_component::get_initial_tertiary_color_index(void) const
{
    return m_initial_tertiary_color_index;
}

long c_player_model_color_list_data_component::get_initial_visor_color_index(void) const
{
    return m_initial_visor_color_index;
}

/* ---------- private code */

void c_player_model_color_list_data_component::update_items(void)
{
    if (m_driving_controller_index < _controller_0 || m_driving_controller_index >= k_number_of_controllers)
    {
        static long s_event_count = 0;
        if (s_event_count++ < 1)
        {
            generate_event(_event_warning, "UI:Start Menu Options: no driving controller bound, your options will be borked");
        }
    }
    clear_items();
    update_color();
    update_visor_color();
    update_initial_indices();
}

void c_player_model_color_list_data_component::clear_items(void)
{
    m_color_count = 0;
    m_visor_color_count = 0;
}

void c_player_model_color_list_data_component::update_color(void)
{
    long color_count = player_profile_number_of_available_primary_colors();
    for (long i = 0; i < color_count; ++i)
    {
        add_color(static_cast<e_player_color_index>(i));
    }
}

void c_player_model_color_list_data_component::update_visor_color(void)
{
    long visor_color_count = player_visor_number_of_available_colors();
    for (long i = 0; i < visor_color_count; ++i)
    {
        add_visor_color(static_cast<e_player_color_index>(i), false, false);
    }
}

void c_player_model_color_list_data_component::update_initial_indices(void)
{
    m_initial_primary_color_index = NONE;
    m_initial_secondary_color_index = NONE;
    m_initial_tertiary_color_index = NONE;
    m_initial_visor_color_index = NONE;

    for (long i = 0; i < m_color_count; ++i)
    {
        if (m_colors[i].color_index == m_player_configuration.client.appearance.change_color_index[0])
        {
            m_initial_primary_color_index = i;
        }
        if (m_colors[i].color_index == m_player_configuration.client.appearance.change_color_index[1])
        {
            m_initial_secondary_color_index = i;
        }
        if (m_colors[i].color_index == m_player_configuration.client.appearance.change_color_index[2])
        {
            m_initial_tertiary_color_index = i;
        }
    }

    for (long j = 0; j < m_visor_color_count; ++j)
    {
        if (m_visor_colors[j].color_index == m_player_configuration.client.appearance.change_color_index[0])
        {
            m_initial_visor_color_index = j;
        }
    }
}

void c_player_model_color_list_data_component::add_color(e_player_color_index color_index)
{
    if (static_cast<unsigned long>(m_color_count) < k_max_colors)
    {
        m_colors[m_color_count].color_index = color_index;
        m_colors[m_color_count].rgb = player_profile_get_argb_color(color_index);
        ++m_color_count;
    }
}

void c_player_model_color_list_data_component::add_visor_color(e_player_color_index color_index, bool locked, bool is_new)
{
    if (static_cast<unsigned long>(m_visor_color_count) < k_max_colors)
    {
        m_visor_colors[m_visor_color_count].color_index = color_index;
        m_visor_colors[m_visor_color_count].rgb = player_visor_get_argb_color(color_index);
        m_visor_colors[m_visor_color_count].locked = locked;
        m_visor_colors[m_visor_color_count].is_new = is_new;
        ++m_visor_color_count;
    }
}

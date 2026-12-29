/* ---------- headers */

#include "interfacelib\playlist_data_component.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_playlist_data_component_properties[] =
{
    {
        { 0x000E02CB, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_playlist_data_component, short, &c_playlist_data_component::get_hopper_category>,
        cui_set_scalar_property_by_value<c_playlist_data_component, short, &c_playlist_data_component::set_hopper_category>,
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_playlist_data_component, long, &c_playlist_data_component::get_item_count>,
        0,
    },
    {
        { 0x000E0336, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_data_component, &c_playlist_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_data_component, wchar_t const *, &c_playlist_data_component::get_item_count, &c_playlist_data_component::get_item_description>,
        0,
    },
    {
        { 0x000E0349, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_data_component, &c_playlist_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_data_component, unsigned short, &c_playlist_data_component::get_item_count, &c_playlist_data_component::get_item_identifier>,
        0,
    },
    {
        { 0x000E034A, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_data_component, &c_playlist_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_data_component, long, &c_playlist_data_component::get_item_count, &c_playlist_data_component::get_item_image_index>,
        0,
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_data_component, &c_playlist_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_data_component, wchar_t const *, &c_playlist_data_component::get_item_count, &c_playlist_data_component::get_item_name>,
        0,
    },
    {
        { 0x000E0347, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_data_component, &c_playlist_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_data_component, bool, &c_playlist_data_component::get_item_count, &c_playlist_data_component::item_has_xp_penalty>,
        0,
    },
    {
        { 0x000E0355, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_data_component, &c_playlist_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_data_component, bool, &c_playlist_data_component::get_item_count, &c_playlist_data_component::item_is_playable>,
        0,
    },
    {
        { 0x000E0356, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_data_component, &c_playlist_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_data_component, bool, &c_playlist_data_component::get_item_count, &c_playlist_data_component::item_is_ranked>,
        0,
    },
    {
        { 0x000E035B, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_data_component, &c_playlist_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_data_component, bool, &c_playlist_data_component::get_item_count, &c_playlist_data_component::item_is_visible>,
        0,
    },
    {
        { 0x000E0377, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_data_component, &c_playlist_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_data_component, long, &c_playlist_data_component::get_item_count, &c_playlist_data_component::get_item_population>,
        0,
    },
    {
        { 0x000E0375, _cui_property_type_long, 2, &g_hopper_player_investment_category_enum_table },
        cui_object_component_get_property_element_count<c_playlist_data_component, &c_playlist_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_data_component, c_playlist_data_component::t_player_investment_category_enum, &c_playlist_data_component::get_item_count, &c_playlist_data_component::get_item_player_investment_category>,
        0,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_playlist_data_component>::g_instance(
    g_playlist_data_component_properties,
    NUMBEROF(g_playlist_data_component_properties));

s_cui_component_description const c_cui_class_component_description<c_playlist_data_component>::g_instance =
{
    0,
    0x00100109,
    9,
    &cui_component_create<c_playlist_data_component>,
    &cui_component_clone<c_playlist_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_playlist_data_component::c_playlist_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_playlist_data_component>::get(),
        c_cui_class_property_table<c_playlist_data_component>::get_instance()),
    m_dirty(false),
    m_hopper_category(NONE),
    m_hoppers()
{
}

c_playlist_data_component::c_playlist_data_component(
    c_playlist_data_component const & other) :
    c_cui_object_component(other),
    m_dirty(true),
    m_hopper_category(other.m_hopper_category),
    m_hoppers()
{
}

short c_playlist_data_component::get_hopper_category(void) const
{
    return m_hopper_category;
}

void c_playlist_data_component::set_hopper_category(short hopper_category)
{
    if (m_hopper_category != hopper_category)
    {
        m_hopper_category = hopper_category;
        m_dirty = true;
    }
}

long c_playlist_data_component::get_item_count(void) const
{
    return m_hoppers.count();
}

wchar_t const * c_playlist_data_component::get_item_description(long index) const
{
    return m_hoppers[index].description;
}

unsigned short c_playlist_data_component::get_item_identifier(long index) const
{
    return m_hoppers[index].info.hopper_identifier;
}

long c_playlist_data_component::get_item_image_index(long index) const
{
    return m_hoppers[index].info.field_44;
}

wchar_t const * c_playlist_data_component::get_item_name(long index) const
{
    return m_hoppers[index].info.name;
}

bool c_playlist_data_component::item_has_xp_penalty(long index) const
{
    return *reinterpret_cast<bool const *>(&m_hoppers[index].info.field_4B);
}

bool c_playlist_data_component::item_is_playable(long index) const
{
    return *reinterpret_cast<bool const *>(&m_hoppers[index].info.field_49);
}

bool c_playlist_data_component::item_is_ranked(long index) const
{
    return *reinterpret_cast<bool const *>(&m_hoppers[index].info.field_4A);
}

bool c_playlist_data_component::item_is_visible(long index) const
{
    return *reinterpret_cast<bool const *>(&m_hoppers[index].info.field_48);
}

long c_playlist_data_component::get_item_population(long index) const
{
    return m_hoppers[index].population;
}

c_playlist_data_component::t_player_investment_category_enum c_playlist_data_component::get_item_player_investment_category(long index) const
{
    return m_hoppers[index].info.player_investment_category;
}

/* ---------- private code */

void c_playlist_data_component::do_update(c_cui_update_context * update_context)
{
    if (m_dirty && static_cast<unsigned short>(m_hopper_category) != 0xFFFF)
    {
        m_hoppers.clear();

        unsigned short hopper_ids[k_maximum_hoppers];
        long hopper_count = user_interface_matchmaking_get_hopper_ids(m_hopper_category, hopper_ids);

        for (long index = 0; index < hopper_count; index++)
        {
            s_hopper_information hopper_info;
            s_matchmaking_single_hopper_statistics statistics;
            if (user_interface_matchmaking_get_hopper_information(hopper_ids[index], &hopper_info) && hopper_info.field_48)
            {
                s_hopper_info_with_description & entry = m_hoppers.add_element();
                entry.info = hopper_info;

                wchar_t description[256];
                if (user_interface_matchmaking_get_hopper_description(hopper_info.hopper_identifier, description))
                {
                    entry.description.set(description);
                }
                else
                {
                    entry.description.set(L" ");
                }

                if (user_interface_squad_get_hopper_statistics(hopper_info.hopper_identifier, &statistics))
                {
                    entry.population = statistics.hopper_population;
                }
                else
                {
                    entry.population = NONE;
                }
            }
        }

        m_dirty = false;
    }
}

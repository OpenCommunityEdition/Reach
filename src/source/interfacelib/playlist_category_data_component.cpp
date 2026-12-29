/* ---------- headers */

#include "interfacelib\playlist_category_data_component.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_game_type, char, _game_type_campaign, k_game_type_count> t_game_type_filter_enum;
typedef c_enum<e_game_activity_type, char, _game_activity_type_custom_game, k_game_activity_type_count> t_game_activity_type_filter_enum;

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_playlist_category_data_component_properties[] =
{
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_playlist_category_data_component, long, &c_playlist_category_data_component::get_item_count>,
        0,
    },
    {
        { 0x000E0336, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_category_data_component, &c_playlist_category_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_category_data_component, wchar_t const *, &c_playlist_category_data_component::get_item_count, &c_playlist_category_data_component::get_item_description>,
        0,
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_category_data_component, &c_playlist_category_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_category_data_component, wchar_t const *, &c_playlist_category_data_component::get_item_count, &c_playlist_category_data_component::get_item_name>,
        0,
    },
    {
        { 0x000E0349, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_category_data_component, &c_playlist_category_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_category_data_component, short, &c_playlist_category_data_component::get_item_count, &c_playlist_category_data_component::get_item_identifier>,
        0,
    },
    {
        { 0x000E034A, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_playlist_category_data_component, &c_playlist_category_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_playlist_category_data_component, long, &c_playlist_category_data_component::get_item_count, &c_playlist_category_data_component::get_item_image_index>,
        0,
    },
    {
        { 0x000E0277, _cui_property_type_long, 3, &g_game_type_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_playlist_category_data_component, t_game_type_filter_enum, &c_playlist_category_data_component::get_game_type_filter>,
        cui_set_scalar_property_by_value<c_playlist_category_data_component, t_game_type_filter_enum, &c_playlist_category_data_component::set_game_type_filter>,
    },
    {
        { 0x000E0257, _cui_property_type_long, 3, &g_game_activity_type_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_playlist_category_data_component, t_game_activity_type_filter_enum, &c_playlist_category_data_component::get_game_activity_type_filter>,
        cui_set_scalar_property_by_value<c_playlist_category_data_component, t_game_activity_type_filter_enum, &c_playlist_category_data_component::set_game_activity_type_filter>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_playlist_category_data_component>::g_instance(
    g_playlist_category_data_component_properties,
    NUMBEROF(g_playlist_category_data_component_properties));

s_cui_component_description const c_cui_class_component_description<c_playlist_category_data_component>::g_instance =
{
    0,
    0x00100108,
    9,
    &cui_component_create<c_playlist_category_data_component>,
    &cui_component_clone<c_playlist_category_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_playlist_category_data_component::c_playlist_category_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_playlist_category_data_component>::get(),
        c_cui_class_property_table<c_playlist_category_data_component>::get_instance()),
    m_dirty(true),
    m_categories(),
    m_game_type_filter(k_game_type_count),
    m_game_activity_type_filter(k_game_activity_type_count)
{
}

c_playlist_category_data_component::c_playlist_category_data_component(
    c_playlist_category_data_component const & other) :
    c_cui_object_component(other),
    m_dirty(true),
    m_categories(),
    m_game_type_filter(k_game_type_count),
    m_game_activity_type_filter(k_game_activity_type_count)
{
}

long c_playlist_category_data_component::get_item_count(void) const
{
    return m_categories.count();
}

wchar_t const * c_playlist_category_data_component::get_item_description(long index) const
{
    return m_categories[index].description;
}

wchar_t const * c_playlist_category_data_component::get_item_name(long index) const
{
    return m_categories[index].name;
}

short c_playlist_category_data_component::get_item_identifier(long index) const
{
    return m_categories[index].identifier;
}

long c_playlist_category_data_component::get_item_image_index(long index) const
{
    return m_categories[index].image_index;
}

t_game_type_filter_enum c_playlist_category_data_component::get_game_type_filter(void) const
{
    return m_game_type_filter;
}

void c_playlist_category_data_component::set_game_type_filter(t_game_type_filter_enum game_type_filter)
{
    m_game_type_filter = game_type_filter;
}

t_game_activity_type_filter_enum c_playlist_category_data_component::get_game_activity_type_filter(void) const
{
    return m_game_activity_type_filter;
}

void c_playlist_category_data_component::set_game_activity_type_filter(t_game_activity_type_filter_enum game_activity_type_filter)
{
    m_game_activity_type_filter = game_activity_type_filter;
}

/* ---------- private code */

void c_playlist_category_data_component::do_update(c_cui_update_context * update_context)
{
    if (m_dirty)
    {
        m_categories.clear();

        long category_count;
        short category_ids[k_maximum_categories];
        category_count = user_interface_matchmaking_get_category_ids(category_ids);

        for (long index = 0; index < category_count; index++)
        {
            s_hopper_category_data category_data;
            category_data.identifier = category_ids[index];
            if (!user_interface_matchmaking_get_category_name(category_data.identifier, category_data.name))
            {
                continue;
            }
            if (!user_interface_matchmaking_get_category_description(category_ids[index], category_data.description))
            {
                continue;
            }
            category_data.image_index = user_interface_matchmaking_get_category_image_index(category_ids[index]);
            m_categories.add_element() = category_data;
        }

        m_dirty = false;
    }
}

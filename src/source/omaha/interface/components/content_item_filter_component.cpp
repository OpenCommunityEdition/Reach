/* ---------- headers */

#include "omaha\interface\components\content_item_filter_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"

/* ---------- constants */

/* ---------- definitions */

struct s_content_item_filter_property_entry
{
    long name;
    e_cui_property_type type;
    unsigned long flags;
    c_cui_property_enum_table const * enum_table;
    long (*get_element_count)(void const *);
    bool (*get_value)(void const *, long, s_cui_property_value *);
    bool (*set_value)(void *, long, s_cui_property_value const *);
};

/* ---------- prototypes */

/* ---------- globals */

static s_content_item_filter_property_entry g_content_item_filter_component_properties[] =
{
    {
        0x000E0221,
        _cui_property_type_long,
        3,
        &g_content_item_category_enum_table,
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_filter_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver>,
            &c_content_item_filter_component::get_filter_content_item_category>,
        cui_set_scalar_property_by_value<
            c_content_item_filter_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver>,
            &c_content_item_filter_component::set_filter_content_item_category>,
    },
    {
        0x000E0220,
        _cui_property_type_long,
        3,
        &g_gui_game_mode_enum_table,
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_filter_component,
            c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count, s_default_enum_string_resolver>,
            &c_content_item_filter_component::get_filter_activity>,
        cui_set_scalar_property_by_value<
            c_content_item_filter_component,
            c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count, s_default_enum_string_resolver>,
            &c_content_item_filter_component::set_filter_activity>,
    },
    {
        0x000E0222,
        _cui_property_type_long,
        3,
        &g_game_engine_type_enum_table,
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_filter_component,
            c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>,
            &c_content_item_filter_component::get_filter_game_engine_type>,
        cui_set_scalar_property_by_value<
            c_content_item_filter_component,
            c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>,
            &c_content_item_filter_component::set_filter_game_engine_type>,
    },
    {
        0x000E0224,
        _cui_property_type_long,
        3,
        0,
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_filter_component,
            long,
            &c_content_item_filter_component::get_filter_map_id>,
        cui_set_scalar_property_by_value<
            c_content_item_filter_component,
            long,
            &c_content_item_filter_component::set_filter_map_id>,
    },
    {
        0x000E0225,
        _cui_property_type_long,
        3,
        0,
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_filter_component,
            char,
            &c_content_item_filter_component::get_filter_megalo_category_index>,
        cui_set_scalar_property_by_value<
            c_content_item_filter_component,
            char,
            &c_content_item_filter_component::set_filter_megalo_category_index>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_content_item_filter_component>::g_instance(
    reinterpret_cast<s_cui_object_property_table_entry *>(g_content_item_filter_component_properties),
    5);

/* ---------- public code */

c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver>
c_content_item_filter_component::get_filter_content_item_category(void) const
{
    return c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver>(m_filter_content_item_category);
}

void c_content_item_filter_component::set_filter_content_item_category(
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver> category)
{
    m_filter_content_item_category = category;
}

c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count, s_default_enum_string_resolver>
c_content_item_filter_component::get_filter_activity(void) const
{
    return c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count, s_default_enum_string_resolver>(m_filter_activity);
}

void c_content_item_filter_component::set_filter_activity(
    c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count, s_default_enum_string_resolver> activity)
{
    m_filter_activity = activity;
}

c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>
c_content_item_filter_component::get_filter_game_engine_type(void) const
{
    return c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>(m_filter_game_engine_type);
}

void c_content_item_filter_component::set_filter_game_engine_type(
    c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> game_engine_type)
{
    m_filter_game_engine_type = game_engine_type;
}

long c_content_item_filter_component::get_filter_map_id(void) const
{
    return m_filter_map_id;
}

void c_content_item_filter_component::set_filter_map_id(long map_id)
{
    m_filter_map_id = map_id;
}

char c_content_item_filter_component::get_filter_megalo_category_index(void) const
{
    return m_filter_megalo_category_index;
}

void c_content_item_filter_component::set_filter_megalo_category_index(char megalo_category_index)
{
    m_filter_megalo_category_index = megalo_category_index;
}

/* ---------- private code */

c_content_item_filter_component::c_content_item_filter_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_content_item_data_component_base(description, property_table),
    m_filter_content_item_category(k_content_item_category_none),
    m_filter_activity(k_gui_game_mode_none),
    m_filter_game_engine_type(_game_engine_type_none),
    m_filter_map_id(-1),
    m_filter_megalo_category_index(-2)
{
}

bool c_content_item_filter_component::filter_mini_metadata(s_content_item_mini_metadata const * mini_metadata) const
{
    assert_decomp(
        mini_metadata,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\content_item_filter_component.cpp",
        119);
    e_content_item_category item_category = content_item_metadata_get_category(mini_metadata->type);
    return (m_filter_content_item_category != k_content_item_category_none ? item_category == m_filter_content_item_category : true) &&
           (m_filter_activity != k_gui_game_mode_none ? mini_metadata->activity == m_filter_activity : true) &&
           (m_filter_game_engine_type != _game_engine_type_none ? mini_metadata->game_engine_type == m_filter_game_engine_type : true) &&
           (m_filter_map_id != -1 ? mini_metadata->map_id == m_filter_map_id : true) &&
           (m_filter_megalo_category_index != -2 ? mini_metadata->megalo_category_index == m_filter_megalo_category_index : true);
}

/* ---------- headers */

#include "interfacelib\saved_search_options_list_data_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\online\files\online_file_search.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_saved_search_options_list_data_component_type_name = 0x00100123,
    k_saved_search_options_list_data_component_category = 9,
    k_string_id_invalid = -1,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_search_field_type_enum_entries[c_saved_search_options_list_data_component::k_field_count] =
{
    { c_saved_search_options_list_data_component::_field_file_type, k_string_id_invalid },
    { c_saved_search_options_list_data_component::_field_game_engine_type, k_string_id_invalid },
    { c_saved_search_options_list_data_component::_field_age, k_string_id_invalid },
    { c_saved_search_options_list_data_component::_field_sort_criteria, k_string_id_invalid },
    { c_saved_search_options_list_data_component::_field_map, k_string_id_invalid },
    { c_saved_search_options_list_data_component::_field_author, k_string_id_invalid },
    { c_saved_search_options_list_data_component::_field_tag, k_string_id_invalid },
    { c_saved_search_options_list_data_component::_field_bookmark_author, k_string_id_invalid },
    { c_saved_search_options_list_data_component::_field_megalo_category, k_string_id_invalid },
};

static c_cui_long_property_enum_table g_search_field_type_enum_table(
    g_search_field_type_enum_entries,
    c_saved_search_options_list_data_component::k_field_count);

static s_cui_object_property_table_entry g_saved_search_options_list_data_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 1, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_options_list_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_saved_search_options_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_saved_search_options_list_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_saved_search_options_list_data_component::set_driving_controller_index>
    },
    {
        { 0x000E0568, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_options_list_data_component,
            c_screen_pipe_component *,
            &c_saved_search_options_list_data_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_saved_search_options_list_data_component,
            c_screen_pipe_component *,
            &c_saved_search_options_list_data_component::set_pipe_component>
    },
    {
        { 0x000E0572, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_options_list_data_component,
            long,
            &c_saved_search_options_list_data_component::get_search_index>,
        cui_set_scalar_property_by_value<
            c_saved_search_options_list_data_component,
            long,
            &c_saved_search_options_list_data_component::set_search_index>
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_options_list_data_component,
            long,
            &c_saved_search_options_list_data_component::get_item_count>,
        0
    },
    {
        { 0x000E033F, _cui_property_type_long, 2, &g_search_field_type_enum_table },
        cui_object_component_get_property_element_count<
            c_saved_search_options_list_data_component,
            &c_saved_search_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_saved_search_options_list_data_component,
            c_enum<c_saved_search_options_list_data_component::e_field, unsigned char, c_saved_search_options_list_data_component::_field_file_type, c_saved_search_options_list_data_component::k_field_count>,
            &c_saved_search_options_list_data_component::get_item_count,
            &c_saved_search_options_list_data_component::get_item_field>,
        0
    },
    {
        { 0x000E036B, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<
            c_saved_search_options_list_data_component,
            &c_saved_search_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_saved_search_options_list_data_component,
            c_cui_string_id,
            &c_saved_search_options_list_data_component::get_item_count,
            &c_saved_search_options_list_data_component::get_item_name>,
        0
    },
    {
        { 0x000E0336, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<
            c_saved_search_options_list_data_component,
            &c_saved_search_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_saved_search_options_list_data_component,
            c_cui_string_id,
            &c_saved_search_options_list_data_component::get_item_count,
            &c_saved_search_options_list_data_component::get_item_description>,
        0
    },
    {
        { 0x000E033E, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<
            c_saved_search_options_list_data_component,
            &c_saved_search_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_saved_search_options_list_data_component,
            bool,
            &c_saved_search_options_list_data_component::get_item_count,
            &c_saved_search_options_list_data_component::get_item_enabled>,
        0
    }
};

s_cui_component_description const c_cui_class_component_description<c_saved_search_options_list_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_object_component>::get()),
    k_saved_search_options_list_data_component_type_name,
    k_saved_search_options_list_data_component_category,
    &cui_component_create<c_saved_search_options_list_data_component>,
    &cui_component_clone<c_saved_search_options_list_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_saved_search_options_list_data_component>::g_instance(
    g_saved_search_options_list_data_component_properties,
    sizeof(g_saved_search_options_list_data_component_properties) / sizeof(g_saved_search_options_list_data_component_properties[0]));

/* ---------- public code */

c_saved_search_options_list_data_component::c_saved_search_options_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_saved_search_options_list_data_component>::get(),
        c_cui_class_property_table<c_saved_search_options_list_data_component>::get_instance()),
    m_item_count(0),
    m_driving_controller_index(k_no_controller),
    m_search_index(NONE),
    m_pipe_component(0)
{
    memset(m_items, 0, sizeof(m_items));
}

c_saved_search_options_list_data_component::c_saved_search_options_list_data_component(
    c_saved_search_options_list_data_component const & other) :
    c_cui_object_component(other),
    m_item_count(other.m_item_count),
    m_driving_controller_index(other.m_driving_controller_index),
    m_search_index(other.m_search_index),
    m_pipe_component(other.m_pipe_component)
{
    memcpy(m_items, other.m_items, sizeof(m_items));
}

c_screen_pipe_component * c_saved_search_options_list_data_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_saved_search_options_list_data_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(pipe_component);
}

/* ---------- private code */

void c_saved_search_options_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items();
    }
}

void c_saved_search_options_list_data_component::update_items(void)
{
    s_online_file_search_query const * query = 0;
    {
        c_file_browser_pipe * pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;

        if (m_search_index == NONE)
        {
            query = pipe != 0 ? pipe->get_custom_search_entry() : 0;
        }
        else if (VALID_CONTROLLER(m_driving_controller_index))
        {
            c_player_profile_interface const * player_profile;
            c_controller_interface * controller = controller_get(m_driving_controller_index);
            if (controller->in_use())
            {
                player_profile = controller->get_player_profile_interface();
                if (player_profile != 0)
                {
                    long count = player_profile->get_saved_search_count();
                    if (m_search_index >= 0 && m_search_index < count)
                    {
                        query = player_profile->get_saved_search_query(m_search_index);
                    }
                }
            }
        }
        else
        {
            generate_event(_event_warning, "c_saved_search_values_list_data_component: saved search was specified but invalid controller was supplied");
        }
    }

    clear_items();
    if (query != 0)
    {
        bool enabled = true;
        if (query->filter_by_author)
        {
            add_item(_field_file_type, 0x00020203, 0x00020204, enabled);
            if (query->file_type != _content_item_type_map_variant)
            {
                add_item(_field_game_engine_type, 0x00020205, 0x00020206, enabled);
                if (query->game_engine_type == _game_engine_type_megalogamengine)
                {
                    add_item(_field_megalo_category, 0x00020207, 0x00020208, enabled);
                }
            }
            add_item(_field_age, 0x000001EB, 0x00020209, enabled);
            add_item(_field_sort_criteria, 0x0002020A, 0x0002020B, enabled);
            if (query->file_type != _content_item_type_game_variant)
            {
                add_item(_field_map, 0x00020029, 0x0002020C, enabled);
            }
            add_item(_field_author, 0x000201AC, 0x0002020D, enabled);
            add_item(_field_tag, 0x0002020E, 0x0002020F, enabled);
        }
        else
        {
            add_item(_field_bookmark_author, 0x00020229, 0x0002022A, enabled);
        }
    }
}

void c_saved_search_options_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

void c_saved_search_options_list_data_component::add_item(
    e_field field,
    long name,
    long description,
    bool enabled)
{
    if (m_item_count < k_field_count)
    {
        m_items[m_item_count].field = field;
        m_items[m_item_count].name = name;
        m_items[m_item_count].description = description;
        m_items[m_item_count].enabled = enabled;
        m_item_count++;
    }
}

/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include <xtl.h>

#include "interfacelib\saved_search_value_writer_component.h"

#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\file_browser_remote_search_data.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\online\files\online_file_search.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

enum
{
    k_saved_search_value_writer_component_type_name = 0x00100127,
    k_saved_search_value_writer_component_category = 9,

    k_property_pipe_component = 0x000E0568,
    k_property_search_field = 0x000E01B3,
    k_property_current_field_value = 0x000E01B6,
    k_property_current_gamertag_string = 0x000E01B4,
    k_property_current_tag_string = 0x000E01B5,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_search_field_type_entries[] =
{
    { c_saved_search_options_list_data_component::_field_file_type, NONE },
    { c_saved_search_options_list_data_component::_field_game_engine_type, NONE },
    { c_saved_search_options_list_data_component::_field_age, NONE },
    { c_saved_search_options_list_data_component::_field_sort_criteria, NONE },
    { c_saved_search_options_list_data_component::_field_map, NONE },
    { c_saved_search_options_list_data_component::_field_author, NONE },
    { c_saved_search_options_list_data_component::_field_tag, NONE },
    { c_saved_search_options_list_data_component::_field_bookmark_author, NONE },
    { c_saved_search_options_list_data_component::_field_megalo_category, NONE },
};

static c_cui_long_property_enum_table g_search_field_type_enum_table(
    g_search_field_type_entries,
    NUMBEROF(g_search_field_type_entries));

static s_cui_object_property_table_entry g_saved_search_value_writer_component_properties[] =
{
    {
        { k_property_pipe_component, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_saved_search_value_writer_component, c_screen_pipe_component *, &c_saved_search_value_writer_component::get_pipe_component>,
        cui_set_scalar_property_by_value<c_saved_search_value_writer_component, c_screen_pipe_component *, &c_saved_search_value_writer_component::set_pipe_component>,
    },
    {
        { k_property_search_field, _cui_property_type_long, 3, &g_search_field_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_saved_search_value_writer_component, c_saved_search_value_writer_component::t_search_field, &c_saved_search_value_writer_component::get_search_field>,
        cui_set_scalar_property_by_value<c_saved_search_value_writer_component, c_saved_search_value_writer_component::t_search_field, &c_saved_search_value_writer_component::set_search_field>,
    },
    {
        { k_property_current_field_value, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_saved_search_value_writer_component, long, &c_saved_search_value_writer_component::get_current_field_value>,
        cui_set_scalar_property_by_value<c_saved_search_value_writer_component, long, &c_saved_search_value_writer_component::set_current_field_value>,
    },
    {
        { k_property_current_gamertag_string, _cui_property_type_const_wchar_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_saved_search_value_writer_component, wchar_t const *, &c_saved_search_value_writer_component::get_current_gamertag_string>,
        cui_set_scalar_property_by_value<c_saved_search_value_writer_component, wchar_t const *, &c_saved_search_value_writer_component::set_current_gamertag_string>,
    },
    {
        { k_property_current_tag_string, _cui_property_type_const_wchar_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_saved_search_value_writer_component, wchar_t const *, &c_saved_search_value_writer_component::get_current_tag_string>,
        cui_set_scalar_property_by_value<c_saved_search_value_writer_component, wchar_t const *, &c_saved_search_value_writer_component::set_current_tag_string>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_saved_search_value_writer_component>::g_instance =
{
    NULL,
    k_saved_search_value_writer_component_type_name,
    k_saved_search_value_writer_component_category,
    cui_component_create<c_saved_search_value_writer_component>,
    cui_component_clone<c_saved_search_value_writer_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_saved_search_value_writer_component>::g_instance(
    g_saved_search_value_writer_component_properties,
    NUMBEROF(g_saved_search_value_writer_component_properties));

/* ---------- public code */

c_saved_search_value_writer_component::c_saved_search_value_writer_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_saved_search_value_writer_component>::get(),
        c_cui_class_property_table<c_saved_search_value_writer_component>::get_instance()),
    m_pipe_component(NULL),
    m_search_field(c_saved_search_options_list_data_component::k_field_count),
    m_current_field_value(NONE),
    m_current_gamertag_string(),
    m_current_tag_string(),
    m_gamertag_dirty(false),
    m_tag_dirty(false)
{
}

c_saved_search_value_writer_component::c_saved_search_value_writer_component(
    c_saved_search_value_writer_component const & other) :
    c_cui_object_component(other),
    m_pipe_component(other.m_pipe_component),
    m_search_field(other.m_search_field),
    m_current_field_value(other.m_current_field_value),
    m_gamertag_dirty(other.m_gamertag_dirty),
    m_tag_dirty(other.m_tag_dirty)
{
    m_current_gamertag_string.set(other.m_current_gamertag_string.get_string());
    m_current_tag_string.set(other.m_current_tag_string.get_string());
}

c_screen_pipe_component * c_saved_search_value_writer_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_saved_search_value_writer_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(pipe_component);
}

c_saved_search_value_writer_component::t_search_field c_saved_search_value_writer_component::get_search_field(void) const
{
    return static_cast<c_saved_search_options_list_data_component::e_field>(m_search_field);
}

void c_saved_search_value_writer_component::set_search_field(t_search_field search_field)
{
    m_search_field = search_field;
}

long c_saved_search_value_writer_component::get_current_field_value(void) const
{
    return m_current_field_value;
}

void c_saved_search_value_writer_component::set_current_field_value(long current_field_value)
{
    m_current_field_value = current_field_value;
}

wchar_t const * c_saved_search_value_writer_component::get_current_gamertag_string(void) const
{
    return m_current_gamertag_string.get_string();
}

void c_saved_search_value_writer_component::set_current_gamertag_string(wchar_t const * current_gamertag_string)
{
    if (current_gamertag_string != NULL)
    {
        m_current_gamertag_string.set(current_gamertag_string);
        m_gamertag_dirty = true;
    }
}

wchar_t const * c_saved_search_value_writer_component::get_current_tag_string(void) const
{
    return m_current_tag_string.get_string();
}

void c_saved_search_value_writer_component::set_current_tag_string(wchar_t const * current_tag_string)
{
    if (current_tag_string != NULL)
    {
        m_current_tag_string.set(current_tag_string);
        m_tag_dirty = true;
    }
}

void c_file_browser_pipe::set_custom_search_entry(s_online_file_search_query const * query)
{
    *reinterpret_cast<c_online_file_search_query *>(reinterpret_cast<unsigned char *>(this) + 0x816F0) = *query;
}

c_online_file_search_query & c_online_file_search_query::operator=(s_online_file_search_query const & query)
{
    *static_cast<s_online_file_search_query *>(this) = query;
    return *this;
}

/* ---------- protected code */

void c_saved_search_value_writer_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_value();
    }
}

/* ---------- private code */

void c_saved_search_value_writer_component::update_value(void)
{
    c_file_browser_pipe * pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
    s_online_file_search_query const * current_query = pipe != NULL ? pipe->get_custom_search_entry() : NULL;
    c_file_browser_remote_search_data * remote_search_data = pipe != NULL ? pipe->get_remote_search_data() : NULL;
    if (remote_search_data != NULL)
    {
        remote_search_data->request_megalo_categories();
    }

    if (current_query != NULL)
    {
        s_online_file_search_query query = *current_query;
        switch (m_search_field)
        {
        case c_saved_search_options_list_data_component::_field_file_type:
            query.file_type = static_cast<e_content_item_type>(m_current_field_value);
            break;

        case c_saved_search_options_list_data_component::_field_game_engine_type:
            query.game_engine_type = static_cast<e_game_engine_type>(m_current_field_value);
            break;

        case c_saved_search_options_list_data_component::_field_megalo_category:
            query.megalo_category_index = static_cast<char>(m_current_field_value);
            break;

        case c_saved_search_options_list_data_component::_field_age:
            query.age = static_cast<s_online_file_search_query::e_age>(m_current_field_value);
            break;

        case c_saved_search_options_list_data_component::_field_sort_criteria:
            query.sort_criteria = static_cast<s_online_file_search_query::e_sort_criteria>(m_current_field_value);
            break;

        case c_saved_search_options_list_data_component::_field_map:
            query.map_id = m_current_field_value;
            break;

        case c_saved_search_options_list_data_component::_field_author:
        case c_saved_search_options_list_data_component::_field_bookmark_author:
            if (m_gamertag_dirty)
            {
                m_current_gamertag_string.trim();
                wchar_string_to_ascii_string(
                    m_current_gamertag_string.get_string(),
                    query.gamertag,
                    NUMBEROF(query.gamertag),
                    NULL);
                query.filter_by_author = (m_search_field == c_saved_search_options_list_data_component::_field_author);
            }
            break;

        case c_saved_search_options_list_data_component::_field_tag:
            if (m_tag_dirty)
            {
                m_current_tag_string.trim();
                wchar_string_to_ascii_string(
                    m_current_tag_string.get_string(),
                    query.tag_set.tags[0].value,
                    NUMBEROF(query.tag_set.tags[0].value),
                    NULL);
            }
            break;
        }

        m_gamertag_dirty = false;
        m_tag_dirty = false;
        pipe->set_custom_search_entry(&query);
    }
}

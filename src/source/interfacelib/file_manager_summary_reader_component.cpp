/* ---------- headers */

#include "interfacelib\file_manager_summary_reader_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\file_manager_summary_component.h"
#include "interfacelib\file_share_summary_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_file_manager_summary_reader_component_type_name = 0x00100066,
    k_file_manager_summary_reader_component_category = 9,

    k_string_id_empty = 0x00000138,
    k_string_id_screenshot_singular = 0x000201C2,
    k_string_id_screenshot_plural = 0x000201C7,
    k_string_id_film_singular = 0x000201B7,
    k_string_id_film_plural = 0x000201C4,
    k_string_id_map_variant_singular = 0x000001CA,
    k_string_id_map_variant_plural = 0x000201C5,
    k_string_id_game_variant_singular = 0x000001C9,
    k_string_id_game_variant_plural = 0x000201C6,

    k_property_file_manager_component = 0x000E0215,
    k_property_locked_category = 0x000E03C6,
    k_property_enumeration_state = 0x000E0201,
    k_property_is_busy = 0x000E02FE,
    k_property_is_failed = 0x000E0303,
    k_property_is_my_file_share = 0x000E030E,
    k_property_has_new_items = 0x000E045C,
    k_property_category_count = 0x000E00A7,
    k_property_category_category = 0x000E00B0,
    k_property_category_display_name = 0x000E00A9,
    k_property_category_name = 0x000E00AF,
    k_property_category_item_count = 0x000E00AC,
    k_property_category_item_count2 = 0x000E00AD,
    k_property_category_enabled = 0x000E00AB,
    k_property_total_item_count = 0x000E0649,
};

static s_summary_category_description const k_summary_categories[] =
{
    { _content_item_category_screenshot, k_string_id_screenshot_singular, k_string_id_screenshot_plural },
    { _content_item_category_film, k_string_id_film_singular, k_string_id_film_plural },
    { _content_item_category_map_variant, k_string_id_map_variant_singular, k_string_id_map_variant_plural },
    { _content_item_category_game_variant, k_string_id_game_variant_singular, k_string_id_game_variant_plural },
};

static c_cui_long_property_enum_table::s_entry const g_enumeration_state_enum_entries[] =
{
    { c_file_manager_summary_component::_enumeration_state_none, -1 },
    { c_file_manager_summary_component::_enumeration_state_busy, -1 },
    { c_file_manager_summary_component::_enumeration_state_ready, -1 },
    { c_file_manager_summary_component::_enumeration_state_failed, -1 },
};

static c_cui_long_property_enum_table g_enumeration_state_enum_table(
    g_enumeration_state_enum_entries,
    sizeof(g_enumeration_state_enum_entries) / sizeof(g_enumeration_state_enum_entries[0]));

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_file_manager_summary_reader_component_properties[] =
{
    {
        { k_property_file_manager_component, _cui_property_type_component_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_summary_reader_component, c_cui_component *, &c_file_manager_summary_reader_component::get_file_manager_component>,
        cui_set_scalar_property_by_value<c_file_manager_summary_reader_component, c_cui_component *, &c_file_manager_summary_reader_component::set_file_manager_component>,
    },
    {
        { k_property_locked_category, _cui_property_type_long, 1, &g_content_item_category_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_summary_reader_component, c_file_manager_summary_reader_component::t_content_item_category_enum, &c_file_manager_summary_reader_component::get_locked_category>,
        cui_set_scalar_property_by_value<c_file_manager_summary_reader_component, c_file_manager_summary_reader_component::t_content_item_category_enum, &c_file_manager_summary_reader_component::set_locked_category>,
    },
    {
        { k_property_enumeration_state, _cui_property_type_long, 2, &g_enumeration_state_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_summary_reader_component, c_file_manager_summary_reader_component::t_enumeration_state_enum, &c_file_manager_summary_reader_component::get_enumeration_state>,
        NULL,
    },
    {
        { k_property_is_busy, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_summary_reader_component, bool, &c_file_manager_summary_reader_component::is_busy>,
        NULL,
    },
    {
        { k_property_is_failed, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_summary_reader_component, bool, &c_file_manager_summary_reader_component::is_failed>,
        NULL,
    },
    {
        { k_property_is_my_file_share, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_summary_reader_component, bool, &c_file_manager_summary_reader_component::is_my_file_share>,
        NULL,
    },
    {
        { k_property_has_new_items, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_summary_reader_component, bool, &c_file_manager_summary_reader_component::has_new_items>,
        NULL,
    },
    {
        { k_property_category_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_summary_reader_component, long, &c_file_manager_summary_reader_component::get_category_count>,
        NULL,
    },
    {
        { k_property_category_category, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        cui_object_component_get_property_element_count<c_file_manager_summary_reader_component, &c_file_manager_summary_reader_component::get_category_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_summary_reader_component, c_file_manager_summary_reader_component::t_content_item_category_enum, &c_file_manager_summary_reader_component::get_category_count, &c_file_manager_summary_reader_component::get_category_category>,
        NULL,
    },
    {
        { k_property_category_display_name, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_summary_reader_component, &c_file_manager_summary_reader_component::get_category_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_summary_reader_component, c_cui_string_id, &c_file_manager_summary_reader_component::get_category_count, &c_file_manager_summary_reader_component::get_category_display_name>,
        NULL,
    },
    {
        { k_property_category_name, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_summary_reader_component, &c_file_manager_summary_reader_component::get_category_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_summary_reader_component, c_cui_string_id, &c_file_manager_summary_reader_component::get_category_count, &c_file_manager_summary_reader_component::get_category_name>,
        NULL,
    },
    {
        { k_property_category_item_count, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_summary_reader_component, &c_file_manager_summary_reader_component::get_category_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_summary_reader_component, long, &c_file_manager_summary_reader_component::get_category_count, &c_file_manager_summary_reader_component::get_category_item_count>,
        NULL,
    },
    {
        { k_property_category_item_count2, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_summary_reader_component, &c_file_manager_summary_reader_component::get_category_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_summary_reader_component, long, &c_file_manager_summary_reader_component::get_category_count, &c_file_manager_summary_reader_component::get_category_item_count2>,
        NULL,
    },
    {
        { k_property_category_enabled, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_summary_reader_component, &c_file_manager_summary_reader_component::get_category_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_summary_reader_component, bool, &c_file_manager_summary_reader_component::get_category_count, &c_file_manager_summary_reader_component::get_category_enabled>,
        NULL,
    },
    {
        { k_property_total_item_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_summary_reader_component, long, &c_file_manager_summary_reader_component::get_total_item_count>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_file_manager_summary_reader_component>::g_instance =
{
    NULL,
    k_file_manager_summary_reader_component_type_name,
    k_file_manager_summary_reader_component_category,
    cui_component_create<c_file_manager_summary_reader_component>,
    cui_component_clone<c_file_manager_summary_reader_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_file_manager_summary_reader_component>::g_instance(
    g_file_manager_summary_reader_component_properties,
    sizeof(g_file_manager_summary_reader_component_properties) / sizeof(g_file_manager_summary_reader_component_properties[0]));

/* ---------- public code */

c_file_manager_summary_reader_component::c_file_manager_summary_reader_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_file_manager_summary_reader_component>::get(),
        c_cui_class_property_table<c_file_manager_summary_reader_component>::get_instance()),
    m_file_manager_summary_component(NULL),
    m_file_share_summary_component(NULL),
    m_locked_category(k_content_item_category_none)
{
}

c_file_manager_summary_reader_component::c_file_manager_summary_reader_component(c_file_manager_summary_reader_component const & other) :
    c_cui_object_component(other),
    m_file_manager_summary_component(other.m_file_manager_summary_component),
    m_file_share_summary_component(other.m_file_share_summary_component),
    m_locked_category(other.m_locked_category)
{
}

c_cui_component * c_file_manager_summary_reader_component::get_file_manager_component(void) const
{
    c_cui_component * result = NULL;
    if (m_file_manager_summary_component != NULL)
    {
        result = m_file_manager_summary_component;
    }
    return result;
}

void c_file_manager_summary_reader_component::set_file_manager_component(c_cui_component * component)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_file_manager_summary_component * file_manager_summary = cui_dynamic_cast<c_file_manager_summary_component *>(component);
        c_file_share_summary_component * file_share_summary = cui_dynamic_cast<c_file_share_summary_component *>(component);
        m_file_manager_summary_component = file_manager_summary;
        m_file_share_summary_component = file_share_summary;
    }
}

c_file_manager_summary_reader_component::t_enumeration_state_enum c_file_manager_summary_reader_component::get_enumeration_state(void) const
{
    c_file_manager_summary_component::e_enumeration_state result = c_file_manager_summary_component::_enumeration_state_none;
    if (m_file_manager_summary_component != NULL)
    {
        result = m_file_manager_summary_component->get_enumeration_state();
    }
    return t_enumeration_state_enum(result);
}

bool c_file_manager_summary_reader_component::is_busy(void) const
{
    bool result = false;
    if (m_file_manager_summary_component != NULL)
    {
        result = m_file_manager_summary_component->get_enumeration_state() == c_file_manager_summary_component::_enumeration_state_busy;
    }
    return result;
}

bool c_file_manager_summary_reader_component::is_failed(void) const
{
    bool result = false;
    if (m_file_manager_summary_component != NULL)
    {
        result = m_file_manager_summary_component->get_enumeration_state() == c_file_manager_summary_component::_enumeration_state_failed;
    }
    return result;
}

bool c_file_manager_summary_reader_component::is_my_file_share(void) const
{
    bool result = false;
    if (m_file_share_summary_component != NULL)
    {
        result = m_file_share_summary_component->file_share_is_owned_by_current_user();
    }
    return result;
}

bool c_file_manager_summary_reader_component::has_new_items(void) const
{
    bool result = false;
    if (m_file_manager_summary_component != NULL)
    {
        result = m_file_manager_summary_component->has_new_items();
    }
    return result;
}

long c_file_manager_summary_reader_component::get_category_count(void) const
{
    return sizeof(k_summary_categories) / sizeof(k_summary_categories[0]);
}

c_file_manager_summary_reader_component::t_content_item_category_enum c_file_manager_summary_reader_component::get_category_category(long index) const
{
    e_content_item_category result = k_content_item_category_none;
    if (index >= 0 && index < (sizeof(k_summary_categories) / sizeof(k_summary_categories[0])))
    {
        result = k_summary_categories[index].category;
    }
    return t_content_item_category_enum(result);
}

c_cui_string_id c_file_manager_summary_reader_component::get_category_display_name(long index) const
{
    long result = k_string_id_empty;
    long item_count = get_category_item_count(index);
    if (index >= 0 && index < (sizeof(k_summary_categories) / sizeof(k_summary_categories[0])))
    {
        result = (item_count == 1) ? k_summary_categories[index].singular_name : k_summary_categories[index].plural_name;
    }
    return c_cui_string_id(result);
}

c_cui_string_id c_file_manager_summary_reader_component::get_category_name(long index) const
{
    long result = k_string_id_empty;
    if (index >= 0 && index < (sizeof(k_summary_categories) / sizeof(k_summary_categories[0])))
    {
        result = k_summary_categories[index].singular_name;
    }
    return c_cui_string_id(result);
}

long c_file_manager_summary_reader_component::get_category_item_count(long index) const
{
    long result = -1;
    if (m_file_manager_summary_component != NULL && index >= 0 && index < (sizeof(k_summary_categories) / sizeof(k_summary_categories[0])))
    {
        e_content_item_category category = k_summary_categories[index].category;
        result = m_file_manager_summary_component->get_item_count(category);
    }
    return result;
}

long c_file_manager_summary_reader_component::get_category_item_count2(long index) const
{
    long result = -1;
    if (m_file_manager_summary_component != NULL && index >= 0 && index < (sizeof(k_summary_categories) / sizeof(k_summary_categories[0])))
    {
        e_content_item_category category = k_summary_categories[index].category;
        switch (index)
        {
        case 1:
            result = m_file_manager_summary_component->get_item_count(category);
            break;
        }
    }
    return result;
}

bool c_file_manager_summary_reader_component::get_category_enabled(long index) const
{
    bool result = false;
    if (m_file_manager_summary_component != NULL && index >= 0 && index < (sizeof(k_summary_categories) / sizeof(k_summary_categories[0])))
    {
        e_content_item_category category = k_summary_categories[index].category;
        result = m_file_manager_summary_component->get_item_count(category) > 0;
        if (m_locked_category != k_content_item_category_none)
        {
            result = result && (category == m_locked_category);
        }
    }
    return result;
}

long c_file_manager_summary_reader_component::get_total_item_count(void) const
{
    long result = 0;
    if (m_file_manager_summary_component != NULL)
    {
        long category_count = get_category_count();
        for (long index = 0; index < category_count; index++)
        {
            e_content_item_category category = k_summary_categories[index].category;
            result += m_file_manager_summary_component->get_item_count(category);
        }
    }
    return result;
}

/* ---------- private code */

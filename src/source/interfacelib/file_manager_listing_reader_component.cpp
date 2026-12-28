/* ---------- headers */

#include "omaha\interface\components\file_manager_listing_reader_component.h"

#include <wchar.h>

#include "foundation\baselib\files\file_path.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\online\files\online_file_metadata.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_file_manager_listing_reader_component_type_name = 0x0010005F,
    k_file_manager_listing_reader_component_category = 9,

    k_string_id_empty = 0x00000138,
    k_string_id_category_screenshot = 0x000201C2,
    k_string_id_category_film = 0x000201B7,
    k_string_id_category_map_variant = 0x000001CA,
    k_string_id_category_game_variant = 0x000001C9,
    k_string_id_action_default = 0x000201FD,
    k_string_id_action_forward = 0x000001B0,
    k_string_id_action_back = 0x000000BF,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_enumeration_state_enum_entries[c_file_manager_listing_component::k_enumeration_state_count] =
{
    { c_file_manager_listing_component::_enumeration_state_none, -1 },
    { c_file_manager_listing_component::_enumeration_state_in_progress, -1 },
    { c_file_manager_listing_component::_enumeration_state_succeeded, -1 },
    { c_file_manager_listing_component::_enumeration_state_failed, -1 }
};

static c_cui_long_property_enum_table g_enumeration_state_enum_table(
    g_enumeration_state_enum_entries,
    c_file_manager_listing_component::k_enumeration_state_count);

static c_cui_long_property_enum_table::s_entry const g_slot_type_enum_entries[c_file_manager_listing_component::k_transfer_state_count] =
{
    { c_file_manager_listing_component::_transfer_state_empty, -1 },
    { c_file_manager_listing_component::_transfer_state_occupied, -1 },
    { c_file_manager_listing_component::_transfer_state_busy, -1 }
};

static c_cui_long_property_enum_table g_slot_type_enum_table(
    g_slot_type_enum_entries,
    c_file_manager_listing_component::k_transfer_state_count);

static s_cui_object_property_table_entry g_file_manager_listing_reader_component_properties[] =
{
    {
        { 0x000E0215, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_listing_reader_component, c_cui_component *, &c_file_manager_listing_reader_component::get_file_manager_component>,
        cui_set_scalar_property_by_value<c_file_manager_listing_reader_component, c_cui_component *, &c_file_manager_listing_reader_component::set_file_manager_component>
    },
    {
        { 0x000E0201, _cui_property_type_long, 2, &g_enumeration_state_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_listing_reader_component, c_file_manager_listing_component::t_enumeration_state_enum, &c_file_manager_listing_reader_component::get_enumeration_state>,
        NULL
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_listing_reader_component, bool, &c_file_manager_listing_reader_component::is_busy>,
        NULL
    },
    {
        { 0x000E0303, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_listing_reader_component, bool, &c_file_manager_listing_reader_component::is_failed>,
        NULL
    },
    {
        { 0x000E030E, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_listing_reader_component, bool, &c_file_manager_listing_reader_component::is_my_file_share>,
        NULL
    },
    {
        { 0x000E01ED, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_listing_reader_component, long, &c_file_manager_listing_reader_component::get_display_page_index>,
        NULL
    },
    {
        { 0x000E047C, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_listing_reader_component, long, &c_file_manager_listing_reader_component::get_page_count>,
        NULL
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_listing_reader_component, long, &c_file_manager_listing_reader_component::get_item_count>,
        NULL
    },
    {
        { 0x000E0354, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, bool, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::is_item_new>,
        NULL
    },
    {
        { 0x000E034E, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, bool, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::is_item_busy>,
        NULL
    },
    {
        { 0x000E0352, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, bool, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::is_item_forward>,
        NULL
    },
    {
        { 0x000E034D, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, bool, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::is_item_back>,
        NULL
    },
    {
        { 0x000E0353, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, bool, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::is_item_listing>,
        NULL
    },
    {
        { 0x000E0386, _cui_property_type_long, 2, &g_slot_type_enum_table },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, c_file_manager_listing_component::t_transfer_state_enum, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_slot_type>,
        NULL
    },
    {
        { 0x000E0340, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, c_file_manager_listing_component::t_content_item_category_enum, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_file_category>,
        NULL
    },
    {
        { 0x000E0342, _cui_property_type_long, 2, &g_content_item_type_enum_table },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, c_file_manager_listing_component::t_content_item_type_enum, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_file_type>,
        NULL
    },
    {
        { 0x000E031D, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, c_cui_string_id, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_action>,
        NULL
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, wchar_t const *, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_name>,
        NULL
    },
    {
        { 0x000E0336, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, wchar_t const *, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_description>,
        NULL
    },
    {
        { 0x000E0350, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, bool, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::is_item_description_blank>,
        NULL
    },
    {
        { 0x000E0320, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, char const *, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_authored_by>,
        NULL
    },
    {
        { 0x000E036A, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, char const *, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_modified_by>,
        NULL
    },
    {
        { 0x000E0381, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, char const *, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_recommended_by>,
        NULL
    },
    {
        { 0x000E0328, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, long, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_bungie_rating>,
        NULL
    },
    {
        { 0x000E033C, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, long, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_downloads>,
        NULL
    },
    {
        { 0x000E0385, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, long, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_size>,
        NULL
    },
    {
        { 0x000E0335, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, long, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_date>,
        NULL
    },
    {
        { 0x000E035E, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, long, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_length>,
        NULL
    },
    {
        { 0x000E0361, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, long, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_map_id>,
        NULL
    },
    {
        { 0x000E0348, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, char, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_game_engine_icon_index>,
        NULL
    },
    {
        { 0x000E035A, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, bool, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::is_item_transferring>,
        NULL
    },
    {
        { 0x000E0359, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, bool, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::is_item_transfer_type_upload>,
        NULL
    },
    {
        { 0x000E03A0, _cui_property_type_long, 2, &g_online_file_transfer_type_enum_table },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, c_file_manager_listing_component::t_transfer_type_enum, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_transfer_type>,
        NULL
    },
    {
        { 0x000E039F, _cui_property_type_long, 2, &g_online_file_transfer_status_enum_table },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, c_file_manager_listing_component::t_transfer_status_enum, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_transfer_status>,
        NULL
    },
    {
        { 0x000E039E, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_listing_reader_component, &c_file_manager_listing_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_listing_reader_component, long, &c_file_manager_listing_reader_component::get_item_count, &c_file_manager_listing_reader_component::get_item_transfer_progress>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_file_manager_listing_reader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_list_item_selectable_list_data_base>::get()),
    k_file_manager_listing_reader_component_type_name,
    k_file_manager_listing_reader_component_category,
    cui_component_create<c_file_manager_listing_reader_component>,
    cui_component_clone<c_file_manager_listing_reader_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_file_manager_listing_reader_component>::g_instance(
    g_file_manager_listing_reader_component_properties,
    sizeof(g_file_manager_listing_reader_component_properties) / sizeof(g_file_manager_listing_reader_component_properties[0]));

/* ---------- public code */

c_file_manager_listing_reader_component::c_file_manager_listing_reader_component(void) :
    c_list_item_selectable_list_data_base(
        c_cui_class_component_description<c_file_manager_listing_reader_component>::get(),
        c_cui_class_property_table<c_file_manager_listing_reader_component>::get_instance()),
    m_file_manager_component(NULL)
{
}

c_file_manager_listing_reader_component::c_file_manager_listing_reader_component(
    c_file_manager_listing_reader_component const & other) :
    c_list_item_selectable_list_data_base(other),
    m_file_manager_component(other.m_file_manager_component)
{
}

long c_file_manager_listing_reader_component::get_element_selectable(long element_index) const
{
    return is_item_listing(element_index);
}

c_cui_component * c_file_manager_listing_reader_component::get_file_manager_component(void) const
{
    c_cui_component * result = NULL;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component;
    }
    return result;
}

void c_file_manager_listing_reader_component::set_file_manager_component(c_cui_component * component)
{
    if (get_mode() == _cui_component_mode_running)
    {
        m_file_manager_component = cui_dynamic_cast<c_file_manager_listing_component *>(component);
    }
}

wchar_t const * c_file_manager_listing_reader_component::get_caption(void) const
{
    wchar_t const * result = NULL;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_caption();
    }
    return result;
}

c_cui_string_id c_file_manager_listing_reader_component::get_category_name(void) const
{
    long string_id = k_string_id_empty;
    if (m_file_manager_component != NULL &&
        m_file_manager_component->get_category() >= 0 &&
        m_file_manager_component->get_category() < k_content_item_category_count)
    {
        switch (m_file_manager_component->get_category())
        {
        case _content_item_category_screenshot:
            string_id = k_string_id_category_screenshot;
            break;
        case _content_item_category_film:
            string_id = k_string_id_category_film;
            break;
        case _content_item_category_map_variant:
            string_id = k_string_id_category_map_variant;
            break;
        case _content_item_category_game_variant:
            string_id = k_string_id_category_game_variant;
            break;
        }
    }
    return c_cui_string_id(string_id);
}

c_file_manager_listing_component::t_enumeration_state_enum c_file_manager_listing_reader_component::get_enumeration_state(void) const
{
    c_file_manager_listing_component::e_enumeration_state state = c_file_manager_listing_component::_enumeration_state_none;
    if (m_file_manager_component != NULL)
    {
        state = m_file_manager_component->get_enumeration_state();
    }
    return c_file_manager_listing_component::t_enumeration_state_enum(state);
}

bool c_file_manager_listing_reader_component::is_busy(void) const
{
    bool result = false;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_enumeration_state() == c_file_manager_listing_component::_enumeration_state_in_progress;
    }
    return result;
}

bool c_file_manager_listing_reader_component::is_failed(void) const
{
    bool result = false;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_enumeration_state() == c_file_manager_listing_component::_enumeration_state_failed;
    }
    return result;
}

bool c_file_manager_listing_reader_component::is_my_file_share(void) const
{
    bool result = false;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->file_share_is_owned_by_current_user();
    }
    return result;
}

void c_file_manager_listing_reader_component::page_forward(void)
{
    if (m_file_manager_component != NULL && can_page_forward())
    {
        m_file_manager_component->set_page_index(m_file_manager_component->get_page_index() + 1);
    }
}

void c_file_manager_listing_reader_component::page_back(void)
{
    if (m_file_manager_component != NULL && can_page_back())
    {
        m_file_manager_component->set_page_index(m_file_manager_component->get_page_index() - 1);
    }
}

bool c_file_manager_listing_reader_component::can_page_forward(void) const
{
    bool result = false;
    if (m_file_manager_component != NULL)
    {
        if (m_file_manager_component->get_page_index() < m_file_manager_component->get_page_count() - 1)
        {
            result = true;
        }
    }
    return result;
}

bool c_file_manager_listing_reader_component::can_page_back(void) const
{
    bool result = false;
    if (m_file_manager_component != NULL)
    {
        if (m_file_manager_component->get_page_index() > 0)
        {
            result = true;
        }
    }
    return result;
}

long c_file_manager_listing_reader_component::get_item_index_offset(void) const
{
    long offset = 0;
    if (m_file_manager_component != NULL)
    {
        offset = m_file_manager_component->get_page_index() * m_file_manager_component->get_page_item_count();
        if (can_page_back())
        {
            --offset;
        }
    }
    return offset;
}

long c_file_manager_listing_reader_component::get_display_page_index(void) const
{
    long result = 0;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_page_index() + 1;
    }
    return result;
}

long c_file_manager_listing_reader_component::get_page_count(void) const
{
    long result = 0;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_page_count();
    }
    return result;
}

long c_file_manager_listing_reader_component::get_item_count(void) const
{
    long count = -1;
    if (m_file_manager_component != NULL)
    {
        long first_item_index = m_file_manager_component->get_page_index() * m_file_manager_component->get_page_item_count();
        count = int_min(m_file_manager_component->get_item_count() - first_item_index, m_file_manager_component->get_page_item_count());
        if (count > 0)
        {
            if (can_page_back())
            {
                ++count;
            }
            if (can_page_forward())
            {
                ++count;
            }
        }
    }
    return int_max(count, 0);
}

bool c_file_manager_listing_reader_component::is_item_new(long item_index) const
{
    bool result = false;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_is_new(get_item_index_offset() + item_index);
    }
    return result;
}

bool c_file_manager_listing_reader_component::is_item_busy(long item_index) const
{
    bool result = false;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_slot_type(item_index) != c_file_manager_listing_component::_transfer_state_busy;
    }
    return result;
}

bool c_file_manager_listing_reader_component::is_item_forward(long item_index) const
{
    return can_page_forward() && item_index == get_item_count() - 1;
}

bool c_file_manager_listing_reader_component::is_item_back(long item_index) const
{
    return can_page_back() && item_index == 0;
}

bool c_file_manager_listing_reader_component::is_item_listing(long item_index) const
{
    return !is_item_forward(item_index) && !is_item_back(item_index);
}

c_file_manager_listing_component::t_transfer_state_enum c_file_manager_listing_reader_component::get_item_slot_type(long item_index) const
{
    c_file_manager_listing_component::e_transfer_state slot_type = c_file_manager_listing_component::_transfer_state_empty;
    if (m_file_manager_component != NULL)
    {
        slot_type = m_file_manager_component->get_item_slot_type(get_item_index_offset() + item_index);
    }
    return c_file_manager_listing_component::t_transfer_state_enum(slot_type);
}

c_file_manager_listing_component::t_content_item_category_enum c_file_manager_listing_reader_component::get_item_file_category(long item_index) const
{
    e_content_item_category category = k_content_item_category_none;
    if (m_file_manager_component != NULL)
    {
        category = m_file_manager_component->get_item_file_category(get_item_index_offset() + item_index);
    }
    return c_file_manager_listing_component::t_content_item_category_enum(category);
}

c_file_manager_listing_component::t_content_item_type_enum c_file_manager_listing_reader_component::get_item_file_type(long item_index) const
{
    e_content_item_type type = k_content_item_type_none;
    if (m_file_manager_component != NULL)
    {
        type = m_file_manager_component->get_item_type(get_item_index_offset() + item_index);
    }
    return c_file_manager_listing_component::t_content_item_type_enum(type);
}

c_cui_string_id c_file_manager_listing_reader_component::get_item_action(long item_index) const
{
    long string_id = k_string_id_action_default;
    if (is_item_forward(item_index))
    {
        string_id = k_string_id_action_forward;
    }
    if (is_item_back(item_index))
    {
        string_id = k_string_id_action_back;
    }
    return c_cui_string_id(string_id);
}

wchar_t const * c_file_manager_listing_reader_component::get_item_name(long item_index) const
{
    wchar_t const * result = NULL;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_name(get_item_index_offset() + item_index);
    }
    return result;
}

wchar_t const * c_file_manager_listing_reader_component::get_item_description(long item_index) const
{
    wchar_t const * result = NULL;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_description(get_item_index_offset() + item_index);
    }
    return result;
}

bool c_file_manager_listing_reader_component::is_item_description_blank(long item_index) const
{
    bool result = true;
    if (m_file_manager_component != NULL)
    {
        wchar_t const * description = NULL;
        description = m_file_manager_component->get_item_description(get_item_index_offset() + item_index);
        if (description != NULL && wcslen(description) > 0)
        {
            result = false;
        }
    }
    return result;
}

char const * c_file_manager_listing_reader_component::get_item_authored_by(long item_index) const
{
    char const * result = NULL;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_authored_by(get_item_index_offset() + item_index);
    }
    return result;
}

char const * c_file_manager_listing_reader_component::get_item_modified_by(long item_index) const
{
    char const * result = NULL;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_modified_by(get_item_index_offset() + item_index);
    }
    return result;
}

char const * c_file_manager_listing_reader_component::get_item_recommended_by(long item_index) const
{
    char const * result = NULL;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_recommended_by(get_item_index_offset() + item_index);
    }
    return result;
}

long c_file_manager_listing_reader_component::get_item_size(long item_index) const
{
    long result = -1;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_size(get_item_index_offset() + item_index);
    }
    return result;
}

long c_file_manager_listing_reader_component::get_item_date(long item_index) const
{
    long result = -1;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_date(get_item_index_offset() + item_index);
    }
    return result;
}

long c_file_manager_listing_reader_component::get_item_length(long item_index) const
{
    long result = -1;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_length(get_item_index_offset() + item_index);
    }
    return result;
}

long c_file_manager_listing_reader_component::get_item_map_id(long item_index) const
{
    long result = -1;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_map_id(get_item_index_offset() + item_index);
    }
    return result;
}

char c_file_manager_listing_reader_component::get_item_game_engine_icon_index(long item_index) const
{
    char result = -1;
    if (m_file_manager_component != NULL)
    {
        s_online_file_metadata const * metadata = m_file_manager_component->get_item_metadata(get_item_index_offset() + item_index);
        if (metadata != NULL)
        {
            result = static_cast<char>(online_file_metadata_get_game_engine_icon_index(metadata));
        }
    }
    return result;
}

long c_file_manager_listing_reader_component::get_item_bungie_rating(long item_index) const
{
    long result = -1;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_bungie_rating(get_item_index_offset() + item_index);
    }
    return result;
}

long c_file_manager_listing_reader_component::get_item_downloads(long item_index) const
{
    long result = -1;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component->get_item_downloads(get_item_index_offset() + item_index);
    }
    return result;
}

bool c_file_manager_listing_reader_component::is_item_transferring(long item_index) const
{
    return get_item_transfer_type(item_index) != s_online_file_transfer_types::_type_none;
}

bool c_file_manager_listing_reader_component::is_item_transfer_type_upload(long item_index) const
{
    return get_item_transfer_type(item_index) == s_online_file_transfer_types::_type_upload;
}

c_file_manager_listing_component::t_transfer_type_enum c_file_manager_listing_reader_component::get_item_transfer_type(long item_index) const
{
    s_online_file_transfer_types::e_type type = s_online_file_transfer_types::_type_none;
    if (m_file_manager_component != NULL)
    {
        type = m_file_manager_component->get_item_transfer_type(get_item_index_offset() + item_index);
    }
    return c_file_manager_listing_component::t_transfer_type_enum(type);
}

c_file_manager_listing_component::t_transfer_status_enum c_file_manager_listing_reader_component::get_item_transfer_status(long item_index) const
{
    s_online_file_transfer_types::e_status status = s_online_file_transfer_types::_status_none;
    if (m_file_manager_component != NULL)
    {
        status = m_file_manager_component->get_item_transfer_status(get_item_index_offset() + item_index);
    }
    return c_file_manager_listing_component::t_transfer_status_enum(status);
}

long c_file_manager_listing_reader_component::get_item_transfer_progress(long item_index) const
{
    long result = 0;
    if (m_file_manager_component != NULL)
    {
        result = static_cast<long>(
            m_file_manager_component->get_item_transfer_progress(get_item_index_offset() + item_index) * 100.0f +
            real_sgn(m_file_manager_component->get_item_transfer_progress(get_item_index_offset() + item_index) * 100.0f) * 0.5f);
    }
    return result;
}

/* ---------- private code */

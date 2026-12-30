/* ---------- headers */

#include "omaha\interface\components\file_manager_options_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\components\file_share_listing_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_file_manager_options_component_type_name = 0x00100060,
    k_file_manager_options_component_category = 9,
};

enum e_file_manager_option
{
    _file_manager_option_upload = 0,
    _file_manager_option_download,
    _file_manager_option_cancel_upload,
    _file_manager_option_cancel_download,
    _file_manager_option_delete,
    _file_manager_option_edit_title,
    _file_manager_option_edit_description,
    _file_manager_option_recommend,
    _file_manager_option_find_similar,
    k_file_manager_option_count,
};

enum
{
    k_string_id_upload = 0x000201C8,
    k_string_id_cancel_upload = 0x000201C9,
    k_string_id_cancel_download = 0x000201CA,
    k_string_id_find_similar = 0x000201CB,
    k_string_id_download = 0x000201DD,
    k_string_id_recommend = 0x000201DE,
    k_string_id_delete = 0x000201DF,
    k_string_id_edit_title = 0x000202F2,
    k_string_id_edit_description = 0x000202F3,
};

#define SET_OPTION_BIT(flags, bit, condition) ((condition) ? ((flags) |= FLAG(bit)) : ((flags) &= ~FLAG(bit)))
#define TEST_OPTION_BIT(flags, bit) (((flags) & FLAG(bit)) != 0)

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_file_manager_options_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 1, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_options_component, c_file_manager_options_component::t_controller_index_enum, &c_file_manager_options_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_file_manager_options_component, c_file_manager_options_component::t_controller_index_enum, &c_file_manager_options_component::set_driving_controller_index>,
    },
    {
        { 0x000E0215, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_options_component, c_cui_component *, &c_file_manager_options_component::get_file_manager_component>,
        cui_set_scalar_property_by_value<c_file_manager_options_component, c_cui_component *, &c_file_manager_options_component::set_file_manager_component>,
    },
    {
        { 0x000E021C, _cui_property_type_long, 1, &g_content_item_category_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_options_component, c_file_manager_options_component::t_content_item_category_enum, &c_file_manager_options_component::get_file_type>,
        cui_set_scalar_property_by_value<c_file_manager_options_component, c_file_manager_options_component::t_content_item_category_enum, &c_file_manager_options_component::set_file_type>,
    },
    {
        { 0x000E0214, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_options_component, long, &c_file_manager_options_component::get_file_index>,
        cui_set_scalar_property_by_value<c_file_manager_options_component, long, &c_file_manager_options_component::set_file_index>,
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_options_component, long, &c_file_manager_options_component::get_item_count>,
        NULL,
    },
    {
        { 0x000E036B, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<c_file_manager_options_component, &c_file_manager_options_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_file_manager_options_component, c_cui_string_id, &c_file_manager_options_component::get_item_count, &c_file_manager_options_component::get_item_name>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_file_manager_options_component>::g_instance =
{
    NULL,
    k_file_manager_options_component_type_name,
    k_file_manager_options_component_category,
    cui_component_create<c_file_manager_options_component>,
    cui_component_clone<c_file_manager_options_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_file_manager_options_component>::g_instance(
    g_file_manager_options_component_properties,
    NUMBEROF(g_file_manager_options_component_properties));

/* ---------- public code */

c_file_manager_options_component::c_file_manager_options_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_file_manager_options_component>::get(),
        c_cui_class_property_table<c_file_manager_options_component>::get_instance()),
    m_file_manager_component(NULL),
    m_file_type(k_content_item_category_none),
    m_file_index(-1),
    m_item_count(0),
    m_driving_controller_index(k_any_controller)
{
}

c_file_manager_options_component::c_file_manager_options_component(
    c_file_manager_options_component const & other) :
    c_cui_object_component(other),
    m_file_manager_component(other.m_file_manager_component),
    m_file_type(other.m_file_type),
    m_file_index(other.m_file_index),
    m_item_count(other.m_item_count),
    m_driving_controller_index(other.m_driving_controller_index)
{
    memcpy(m_items, other.m_items, sizeof(m_items));
}

c_cui_component * c_file_manager_options_component::get_file_manager_component(void) const
{
    c_cui_component * result = NULL;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component;
    }
    return result;
}

void c_file_manager_options_component::set_file_manager_component(c_cui_component * component)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_file_share_listing_component * listing = cui_dynamic_cast<c_file_share_listing_component *>(component);
        m_file_manager_component = listing;
    }
}

c_file_manager_options_component::t_content_item_category_enum c_file_manager_options_component::get_file_type(void) const
{
    return t_content_item_category_enum(m_file_type);
}

void c_file_manager_options_component::set_file_type(t_content_item_category_enum file_type)
{
    m_file_type = file_type;
}

long c_file_manager_options_component::get_file_index(void) const
{
    return m_file_index;
}

void c_file_manager_options_component::set_file_index(long file_index)
{
    m_file_index = file_index;
}

c_file_manager_options_component::t_controller_index_enum c_file_manager_options_component::get_driving_controller_index(void) const
{
    return t_controller_index_enum(m_driving_controller_index);
}

void c_file_manager_options_component::set_driving_controller_index(t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

long c_file_manager_options_component::get_item_count(void) const
{
    return m_item_count;
}

c_cui_string_id c_file_manager_options_component::get_item_name(long element_index) const
{
    assert_decomp(
        VALID_INDEX(element_index, m_item_count),
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\file_manager_options_component.cpp",
        305);
    return c_cui_string_id(m_items[element_index]);
}

/* ---------- private code */

void c_file_manager_options_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items();
    }
}

long c_file_manager_options_component::test_items_local_files(void)
{
    long option_flags = 0;
    SET_OPTION_BIT(option_flags, _file_manager_option_upload, true);
    SET_OPTION_BIT(option_flags, _file_manager_option_cancel_upload, true);
    SET_OPTION_BIT(option_flags, _file_manager_option_delete, true);
    SET_OPTION_BIT(option_flags, _file_manager_option_edit_title, true);
    SET_OPTION_BIT(option_flags, _file_manager_option_edit_description, true);
    return option_flags;
}

long c_file_manager_options_component::test_items_my_file_manager(void)
{
    long option_flags = 0;
    SET_OPTION_BIT(option_flags, _file_manager_option_download, true);
    SET_OPTION_BIT(option_flags, _file_manager_option_cancel_download, true);
    SET_OPTION_BIT(option_flags, _file_manager_option_delete, true);
    SET_OPTION_BIT(option_flags, _file_manager_option_recommend, true);
    SET_OPTION_BIT(option_flags, _file_manager_option_find_similar, true);
    return option_flags;
}

long c_file_manager_options_component::test_items_not_my_file_manager(void)
{
    long option_flags = 0;
    SET_OPTION_BIT(option_flags, _file_manager_option_download, true);
    SET_OPTION_BIT(option_flags, _file_manager_option_cancel_download, true);
    SET_OPTION_BIT(option_flags, _file_manager_option_recommend, true);
    SET_OPTION_BIT(option_flags, _file_manager_option_find_similar, true);
    return option_flags;
}

void c_file_manager_options_component::update_items(void)
{
    long option_flags = 0;
    if (!VALID_CONTROLLER(m_driving_controller_index))
    {
        static long warning_count = 0;
        if (warning_count++ < 1)
        {
            generate_event(_event_warning, "UI:Start Menu Options: no driving controller bound, your options will be borked");
        }
    }

    if (VALID_CONTROLLER(m_driving_controller_index) && m_file_manager_component != NULL)
    {
        if (m_file_manager_component->file_share_is_owned_by_current_user())
        {
            option_flags = test_items_my_file_manager();
        }
        else
        {
            option_flags = test_items_not_my_file_manager();
        }
    }

    clear_items();
    add_item(k_string_id_upload, TEST_OPTION_BIT(option_flags, _file_manager_option_upload));
    add_item(k_string_id_download, TEST_OPTION_BIT(option_flags, _file_manager_option_download));
    add_item(k_string_id_cancel_upload, TEST_OPTION_BIT(option_flags, _file_manager_option_cancel_upload));
    add_item(k_string_id_cancel_download, TEST_OPTION_BIT(option_flags, _file_manager_option_cancel_download));
    add_item(k_string_id_delete, TEST_OPTION_BIT(option_flags, _file_manager_option_delete));
    add_item(k_string_id_edit_title, TEST_OPTION_BIT(option_flags, _file_manager_option_edit_title));
    add_item(k_string_id_edit_description, TEST_OPTION_BIT(option_flags, _file_manager_option_edit_description));
    add_item(k_string_id_recommend, TEST_OPTION_BIT(option_flags, _file_manager_option_recommend));
    add_item(k_string_id_find_similar, TEST_OPTION_BIT(option_flags, _file_manager_option_find_similar));
}

void c_file_manager_options_component::clear_items(void)
{
    m_item_count = 0;
}

void c_file_manager_options_component::add_item(long item_name, bool enabled)
{
    if (enabled && m_item_count < NUMBEROF(m_items))
    {
        m_items[m_item_count] = item_name;
        m_item_count++;
    }
}

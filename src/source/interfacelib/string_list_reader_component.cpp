/* ---------- headers */

#include "interfacelib\string_list_reader_component.h"

#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\text\text_group.h"

/* ---------- constants */

enum
{
    k_cui_component_type_string_list_reader = 0x00100154,
    k_cui_component_category_event_handler = 13,
    k_cui_property_tag_reference = 0x000E061B,
    k_cui_property_text_id = 0x000E0636,
    k_cui_property_text = 0x000E0634,
    k_cui_property_flag_read = 1,
    k_cui_property_flag_write = 2,
    k_cui_property_flag_read_write = 3,
    k_cui_property_flag_read_only = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_string_list_reader_properties[] =
{
    {
        { k_cui_property_tag_reference, _cui_property_type_tag_reference, k_cui_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_string_list_reader_component,
            s_tag_reference const &,
            &c_string_list_reader_component::get_tag_reference>,
        cui_try_set_scalar_property_by_const_reference<
            c_string_list_reader_component,
            s_tag_reference,
            &c_string_list_reader_component::set_tag_reference>,
    },
    {
        { k_cui_property_text_id, _cui_property_type_string_id, k_cui_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_string_list_reader_component,
            c_cui_string_id,
            &c_string_list_reader_component::get_text_id>,
        cui_set_scalar_property_by_value<
            c_string_list_reader_component,
            c_cui_string_id,
            &c_string_list_reader_component::set_text_id>,
    },
    {
        { k_cui_property_text, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_string_list_reader_component,
            wchar_t const *,
            &c_string_list_reader_component::get_text>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_string_list_reader_component>::g_instance(
    g_string_list_reader_properties,
    NUMBEROF(g_string_list_reader_properties));

s_cui_component_description const c_cui_class_component_description<c_string_list_reader_component>::g_instance =
{
    NULL,
    k_cui_component_type_string_list_reader,
    k_cui_component_category_event_handler,
    &cui_component_create<c_string_list_reader_component>,
    &cui_component_clone<c_string_list_reader_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_string_list_reader_component::c_string_list_reader_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_string_list_reader_component>::get(),
        c_cui_class_property_table<c_string_list_reader_component>::get_instance()),
    m_text_id(NONE),
    m_text()
{
    cui_tag_reference_initialize(&m_tag_reference);
}

c_string_list_reader_component::c_string_list_reader_component(
    c_string_list_reader_component const & other) :
    c_cui_object_component(other),
    m_tag_reference(other.m_tag_reference),
    m_text_id(other.m_text_id),
    m_text(other.m_text)
{
}

s_tag_reference const & c_string_list_reader_component::get_tag_reference(void) const
{
    return m_tag_reference;
}

bool c_string_list_reader_component::set_tag_reference(s_tag_reference const & tag_reference)
{
    bool success = false;
    if (cui_tag_reference_property_valid(get_name(), "c_string_list_reader_component::set_tag_reference", &tag_reference, 'unic'))
    {
        m_tag_reference = tag_reference;
        success = true;
    }
    return success;
}

c_cui_string_id c_string_list_reader_component::get_text_id(void) const
{
    return m_text_id;
}

void c_string_list_reader_component::set_text_id(c_cui_string_id text_id)
{
    m_text_id = text_id;
}

wchar_t const * c_string_list_reader_component::get_text(void) const
{
    return m_text.get_string();
}

void c_string_list_reader_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    m_text.clear();
    if (m_tag_reference.index != NONE && m_text_id != -1 && m_text_id != 0)
    {
        string_list_get_string(m_tag_reference.index, m_text_id, m_text.get_buffer(), 1024, NULL);
    }
}

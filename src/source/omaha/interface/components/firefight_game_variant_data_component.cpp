/* ---------- headers */

#include <xtl.h>
#include <string.h>

#include "omaha\interface\components\firefight_game_variant_data_component.h"

#include "blamlib\game_engine_survival_traits.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game_engine_group.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\variant_definitions.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

static char const k_source_file[] = "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\firefight_game_variant_data_component.cpp";

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_firefight_game_variant_data_component_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_firefight_game_variant_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_firefight_game_variant_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_firefight_game_variant_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_firefight_game_variant_data_component::set_controller_index>,
    },
    {
        { 0x000E0160, _cui_property_type_long, 2, &g_content_controller_state_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_firefight_game_variant_data_component,
            c_enum<e_content_controller_state, char, 0, k_content_controller_state_count, s_default_enum_string_resolver>,
            &c_firefight_game_variant_data_component::get_controller_content_state>,
        NULL,
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_firefight_game_variant_data_component,
            bool,
            &c_firefight_game_variant_data_component::is_busy>,
        NULL,
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_firefight_game_variant_data_component,
            long,
            &c_firefight_game_variant_data_component::get_item_count>,
        NULL,
    },
    {
        { 0x000E0327, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<
            c_firefight_game_variant_data_component,
            &c_firefight_game_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_firefight_game_variant_data_component,
            bool,
            &c_firefight_game_variant_data_component::get_item_count,
            &c_firefight_game_variant_data_component::is_item_built_in>,
        NULL,
    },
    {
        { 0x000E0366, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_firefight_game_variant_data_component,
            &c_firefight_game_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_firefight_game_variant_data_component,
            char const *,
            &c_firefight_game_variant_data_component::get_item_count,
            &c_firefight_game_variant_data_component::get_item_modification_author_gamertag>,
        NULL,
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_firefight_game_variant_data_component,
            &c_firefight_game_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_firefight_game_variant_data_component,
            wchar_t const *,
            &c_firefight_game_variant_data_component::get_item_count,
            &c_firefight_game_variant_data_component::get_item_name>,
        NULL,
    },
    {
        { 0x000E0336, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_firefight_game_variant_data_component,
            &c_firefight_game_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_firefight_game_variant_data_component,
            wchar_t const *,
            &c_firefight_game_variant_data_component::get_item_count,
            &c_firefight_game_variant_data_component::get_item_description>,
        NULL,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_firefight_game_variant_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_content_item_data_component_base>::get()),
    0x0010007B,
    9,
    &cui_component_create<c_firefight_game_variant_data_component>,
    0,
    &cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_firefight_game_variant_data_component>::g_instance(
    g_firefight_game_variant_data_component_properties,
    sizeof(g_firefight_game_variant_data_component_properties) / sizeof(g_firefight_game_variant_data_component_properties[0]));

/* ---------- public code */

bool c_firefight_game_variant_data_component::s_on_enumerate_content::operator()(
    s_content_enumeration_result const * enumeration_result)
{
    assert_decomp(enumeration_result, k_source_file, 168);
    return m_data->on_enumerate_content(*enumeration_result);
}

void c_firefight_game_variant_data_component::c_content_change_listener::handle_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_data != 0)
    {
        m_data->handle_content_addition(controller_index, enumeration_result);
    }
}

void c_firefight_game_variant_data_component::c_content_change_listener::handle_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_data != 0)
    {
        m_data->handle_content_deletion(controller_index, enumeration_result);
    }
}

c_firefight_game_variant_data_component::s_built_in_metadata::s_built_in_metadata(
    long definition_index,
    wchar_t const * name,
    wchar_t const * description) :
    m_definition_index(definition_index),
    m_name(name),
    m_description(description)
{
    assert_decomp(definition_index != NONE, k_source_file, 195);
    assert_decomp(name, k_source_file, 196);
    assert_decomp(description, k_source_file, 197);
}

c_firefight_game_variant_data_component::s_item::s_item(
    s_built_in_metadata const * built_in_metadata) :
    m_type(_type_built_in)
{
    assert_decomp(built_in_metadata, k_source_file, 204);
    m_built_in_metadata = built_in_metadata;
}

c_firefight_game_variant_data_component::s_item::s_item(
    s_content_enumeration_result const & enumeration_result) :
    m_type(_type_content_item)
{
    *m_enumeration_result.get() = enumeration_result;
}

c_firefight_game_variant_data_component::c_firefight_game_variant_data_component(void) :
    c_content_item_data_component_base(
        c_cui_class_component_description<c_firefight_game_variant_data_component>::get(),
        c_cui_class_property_table<c_firefight_game_variant_data_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_state(_state_enumerate_defaults),
    m_enumerated_controller_index(k_no_controller),
    m_controller_content_state(_content_controller_state_invalid),
    m_built_in_metadatas(),
    m_items(),
    m_default_item_count(0),
    m_content_enumerator(),
    m_content_change_listener()
{
    m_content_change_listener.set_data(this);
}

c_firefight_game_variant_data_component::c_content_change_listener::c_content_change_listener(void) :
    c_ui_content_change_listener(),
    m_data(0)
{
}

void c_firefight_game_variant_data_component::c_content_change_listener::set_data(
    c_firefight_game_variant_data_component * data)
{
    m_data = data;
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>
c_firefight_game_variant_data_component::get_controller_index(void) const
{
    return m_controller_index;
}

void c_firefight_game_variant_data_component::set_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index)
{
    m_controller_index = controller_index;
}

c_enum<e_content_controller_state, char, 0, k_content_controller_state_count, s_default_enum_string_resolver>
c_firefight_game_variant_data_component::get_controller_content_state(void) const
{
    return m_controller_content_state;
}

bool c_firefight_game_variant_data_component::is_busy(void) const
{
    return m_content_enumerator.is_busy();
}

long c_firefight_game_variant_data_component::get_item_count(void) const
{
    long item_count;
    if (m_state == _state_enumerate_content_items && m_content_enumerator.is_complete())
    {
        item_count = static_cast<long>(m_items.size());
    }
    else
    {
        item_count = m_default_item_count;
    }
    return item_count;
}

bool c_firefight_game_variant_data_component::get_default_game_variant(
    long item_index,
    c_game_variant * out_game_variant) const
{
    assert_decomp(out_game_variant, k_source_file, 249);
    bool succeeded = false;
    if (item_index >= 0 && static_cast<unsigned int>(item_index) < m_items.size())
    {
        s_item const & item = m_items[static_cast<unsigned int>(item_index)];
        s_game_engine_settings_definition const * settings = game_engine_settings_try_and_get();
        if (item.m_type == s_item::_type_built_in &&
            settings != 0 &&
            item.m_built_in_metadata->m_definition_index >= 0 &&
            item.m_built_in_metadata->m_definition_index < settings->survival_variants.count)
        {
            s_game_engine_survival_variant_definition const * definition =
                static_cast<s_game_engine_survival_variant_definition const *>(
                    tag_block_get_element_with_size(
                        &settings->survival_variants,
                        item.m_built_in_metadata->m_definition_index,
                        sizeof(s_game_engine_survival_variant_definition)));
            build_default_game_variant(out_game_variant, _game_engine_type_survival);
            set_variant(definition, out_game_variant->get_active_variant_writeable());
            game_variant_update_built_in_metadata(out_game_variant);
            succeeded = true;
        }
    }
    return succeeded;
}

bool c_firefight_game_variant_data_component::get_content_enumeration_result(
    long item_index,
    s_content_enumeration_result * out_enumeration_result) const
{
    assert_decomp(out_enumeration_result, k_source_file, 281);
    bool succeeded = false;
    if (item_index >= 0 && static_cast<unsigned int>(item_index) < m_items.size())
    {
        s_item const & item = m_items[static_cast<unsigned int>(item_index)];
        if (item.m_type == s_item::_type_content_item)
        {
            *out_enumeration_result = *item.m_enumeration_result.get_const();
            succeeded = true;
        }
    }
    return succeeded;
}

bool c_firefight_game_variant_data_component::is_item_built_in(long item_index) const
{
    return m_items[static_cast<unsigned int>(item_index)].m_type == s_item::_type_built_in;
}

char const * c_firefight_game_variant_data_component::get_item_modification_author_gamertag(long item_index) const
{
    s_item const & item = m_items[static_cast<unsigned int>(item_index)];
    return item.m_type == s_item::_type_built_in
        ? ""
        : static_cast<char const *>(
            *reinterpret_cast<c_static_string<16> const *>(
                reinterpret_cast<unsigned char const *>(&item.m_enumeration_result.get_const()->mini_metadata) - (-0x0C)));
}

wchar_t const * c_firefight_game_variant_data_component::get_item_name(long item_index) const
{
    s_item const & item = m_items[static_cast<unsigned int>(item_index)];
    return item.m_type == s_item::_type_built_in
        ? item.m_built_in_metadata->m_name.get_string()
        : item.m_enumeration_result.get_const()->platform_handle.content_data.get_const()->szDisplayName;
}

wchar_t const * c_firefight_game_variant_data_component::get_item_description(long item_index) const
{
    s_item const & item = m_items[static_cast<unsigned int>(item_index)];
    return item.m_type == s_item::_type_built_in
        ? item.m_built_in_metadata->m_description.get_string()
        : L"";
}

/* ---------- private code */

void c_firefight_game_variant_data_component::do_update(c_cui_update_context * context)
{
    c_cui_component::do_update(context);
    if (m_state == _state_enumerate_defaults)
    {
        update_enumerate_defaults();
    }
    else if (m_state == _state_enumerate_content_items)
    {
        update_enumerate_content_items();
    }
}

long c_firefight_game_variant_data_component::compare_items(s_item const * left, s_item const * right)
{
    long result = static_cast<long>(left->m_type) - static_cast<long>(right->m_type);
    if (result == 0)
    {
        if (left->m_type == s_item::_type_built_in)
        {
            result = ustrncmp(
                left->m_built_in_metadata->m_name.get_string(),
                right->m_built_in_metadata->m_name.get_string(),
                s_built_in_metadata::k_max_name_length);
        }
        else
        {
            result = content_enumeration_result_compare(
                left->m_enumeration_result.get_const(),
                right->m_enumeration_result.get_const());
        }
    }
    return result;
}

bool c_firefight_game_variant_data_component::compare_items_sort(
    void const * left,
    void const * right,
    void const * user_data)
{
    s_item const * left_item = static_cast<s_item const *>(left);
    s_item const * right_item = static_cast<s_item const *>(right);
    return compare_items(left_item, right_item) > 0;
}

void c_firefight_game_variant_data_component::sort_items(s_item * begin, s_item * end)
{
    assert_decomp(end >= begin, k_source_file, 388);
    unsigned int count = static_cast<unsigned int>(end - begin);
    if (count != 0)
    {
        qsort_elements(begin, count, sizeof(s_item), &compare_items_sort, 0);
    }
}

void c_firefight_game_variant_data_component::add_default_items(void)
{
    s_game_engine_settings_definition const * settings = game_engine_settings_try_and_get();
    if (settings != 0)
    {
        for (long index = 0; index < settings->survival_variants.count; index++)
        {
            s_game_engine_survival_variant_definition const * definition =
                static_cast<s_game_engine_survival_variant_definition const *>(
                    tag_block_get_element_with_size(
                        &settings->survival_variants,
                        index,
                        sizeof(s_game_engine_survival_variant_definition)));
            c_static_wchar_string<1024> name;
            c_static_wchar_string<1024> description;
            game_engine_get_string(definition->name, &name);
            game_engine_get_string(definition->description, &description);
            if (cui_static_vector_push_back(
                    m_built_in_metadatas,
                    s_built_in_metadata(index, name.get_string(), description.get_string())))
            {
                m_items.push_back(s_item(&m_built_in_metadatas.back()));
            }
        }
    }
}

void c_firefight_game_variant_data_component::update_enumerate_defaults(void)
{
    add_default_items();
    m_default_item_count = static_cast<long>(m_items.size());
    m_state = _state_enumerate_content_items;
}

void c_firefight_game_variant_data_component::update_enumerate_content_items(void)
{
    e_content_controller_state controller_state = VALID_CONTROLLER(m_controller_index)
        ? content_get_controller_state(m_controller_index)
        : _content_controller_state_invalid;

    if (m_controller_index != m_enumerated_controller_index || controller_state != m_controller_content_state)
    {
        m_enumerated_controller_index = m_controller_index;
        m_controller_content_state = controller_state;
        restart_content_item_enumeration();
    }

    if (!m_content_enumerator.is_busy() &&
        !m_content_enumerator.is_complete() &&
        VALID_CONTROLLER(m_controller_index) &&
        controller_state == _content_controller_state_ready)
    {
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types;
        types.set(_content_item_type_game_variant, true);
        m_content_enumerator.start(m_controller_index, types);
    }

    if (m_content_enumerator.update(s_on_enumerate_content(this)))
    {
        sort_items(m_items.begin(), m_items.end());
    }
}

void c_firefight_game_variant_data_component::restart_content_item_enumeration(void)
{
    if (m_items.size() > static_cast<unsigned int>(m_default_item_count))
    {
        m_items.erase(m_items.begin() + m_default_item_count, m_items.end());
    }
    m_content_enumerator.reset();
}

bool c_firefight_game_variant_data_component::on_enumerate_content(
    s_content_enumeration_result const & enumeration_result)
{
    bool should_continue = true;
    if (*reinterpret_cast<c_content_item_game_engine_type const *>(
            reinterpret_cast<unsigned char const *>(&enumeration_result.mini_metadata) - (-0x02)) == _game_engine_type_survival)
    {
        should_continue = cui_static_vector_push_back(m_items, s_item(enumeration_result));
    }
    return should_continue;
}

void c_firefight_game_variant_data_component::handle_content_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_state == _state_enumerate_content_items &&
        controller_index == m_controller_index &&
        enumeration_result.mini_metadata.type == _content_item_type_game_variant &&
        *reinterpret_cast<c_content_item_game_engine_type const *>(
            reinterpret_cast<unsigned char const *>(&enumeration_result.mini_metadata) - (-0x02)) == _game_engine_type_survival)
    {
        if (m_content_enumerator.is_busy())
        {
            restart_content_item_enumeration();
        }
        else
        {
            bool exists = false;
            for (s_item * iterator = m_items.begin(); iterator != m_items.end(); ++iterator)
            {
                if (iterator->m_type == s_item::_type_content_item &&
                    iterator->m_enumeration_result.get_const()->platform_handle == enumeration_result.platform_handle)
                {
                    exists = true;
                    break;
                }
            }
            if (!exists)
            {
                on_enumerate_content(enumeration_result);
            }
        }
    }
}

void c_firefight_game_variant_data_component::handle_content_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_state == _state_enumerate_content_items &&
        controller_index == m_controller_index &&
        enumeration_result.mini_metadata.type == _content_item_type_game_variant &&
        *reinterpret_cast<c_content_item_game_engine_type const *>(
            reinterpret_cast<unsigned char const *>(&enumeration_result.mini_metadata) - (-0x02)) == _game_engine_type_survival)
    {
        if (m_content_enumerator.is_busy())
        {
            restart_content_item_enumeration();
        }
        else
        {
            for (s_item * iterator = m_items.begin(); iterator != m_items.end(); ++iterator)
            {
                if (iterator->m_type == s_item::_type_content_item &&
                    iterator->m_enumeration_result.get_const()->platform_handle == enumeration_result.platform_handle)
                {
                    m_items.erase(iterator);
                    break;
                }
            }
        }
    }
}

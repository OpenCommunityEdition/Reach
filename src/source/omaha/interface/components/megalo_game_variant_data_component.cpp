#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
/* ---------- headers */

#include "omaha\interface\components\megalo_game_variant_data_component.h"

#include "blamlib\megalogamengine.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\game\variant_definitions.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\text\unicode.h"

#include <xtl.h>

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\megalo_game_variant_data_component.cpp"

/* ---------- constants */

enum
{
    k_game_engine_type_maximum_count = 16,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_megalo_game_variant_data_component_properties[] =
{
    {
        { 0x000E0225, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_megalo_game_variant_data_component,
            char,
            &c_megalo_game_variant_data_component::get_filter_category_index>,
        cui_set_scalar_property_by_value<
            c_megalo_game_variant_data_component,
            char,
            &c_megalo_game_variant_data_component::set_filter_category_index>,
    },
    {
        { 0x000E05AC, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_megalo_game_variant_data_component,
            bool,
            &c_megalo_game_variant_data_component::get_show_built_ins>,
        cui_set_scalar_property_by_value<
            c_megalo_game_variant_data_component,
            bool,
            &c_megalo_game_variant_data_component::set_show_built_ins>,
    },
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_megalo_game_variant_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_megalo_game_variant_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_megalo_game_variant_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_megalo_game_variant_data_component::set_controller_index>,
    },
    {
        { 0x000E0160, _cui_property_type_long, 2, &g_content_controller_state_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_megalo_game_variant_data_component,
            c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver>,
            &c_megalo_game_variant_data_component::get_controller_content_state>,
        NULL,
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_megalo_game_variant_data_component,
            bool,
            &c_megalo_game_variant_data_component::is_busy>,
        NULL,
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_megalo_game_variant_data_component,
            long,
            &c_megalo_game_variant_data_component::get_item_count>,
        NULL,
    },
    {
        { 0x000E0327, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<
            c_megalo_game_variant_data_component,
            &c_megalo_game_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_megalo_game_variant_data_component,
            bool,
            &c_megalo_game_variant_data_component::get_item_count,
            &c_megalo_game_variant_data_component::is_item_built_in>,
        NULL,
    },
    {
        { 0x000E0366, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_megalo_game_variant_data_component,
            &c_megalo_game_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_megalo_game_variant_data_component,
            char const *,
            &c_megalo_game_variant_data_component::get_item_count,
            &c_megalo_game_variant_data_component::get_item_modification_author_gamertag>,
        NULL,
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_megalo_game_variant_data_component,
            &c_megalo_game_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_megalo_game_variant_data_component,
            wchar_t const *,
            &c_megalo_game_variant_data_component::get_item_count,
            &c_megalo_game_variant_data_component::get_item_name>,
        NULL,
    },
    {
        { 0x000E0336, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_megalo_game_variant_data_component,
            &c_megalo_game_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_megalo_game_variant_data_component,
            wchar_t const *,
            &c_megalo_game_variant_data_component::get_item_count,
            &c_megalo_game_variant_data_component::get_item_description>,
        NULL,
    },
    {
        { 0x000E0348, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_megalo_game_variant_data_component,
            &c_megalo_game_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_megalo_game_variant_data_component,
            char,
            &c_megalo_game_variant_data_component::get_item_count,
            &c_megalo_game_variant_data_component::get_item_game_engine_icon_index>,
        NULL,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_megalo_game_variant_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_content_item_data_component_base>::get()),
    0x001000BF,
    9,
    cui_component_create<c_megalo_game_variant_data_component>,
    NULL,
    cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_megalo_game_variant_data_component>::g_instance(
    g_megalo_game_variant_data_component_properties,
    NUMBEROF(g_megalo_game_variant_data_component_properties));

/* ---------- public code */

c_megalo_game_variant_data_component::c_item::c_item(
    e_game_engine_type game_engine_type,
    wchar_t const * name,
    wchar_t const * description,
    char game_engine_icon_index) :
    m_type(_type_default)
{
    assert_tag_debug_untracked_jul_11_2011(219, VALID_INDEX(game_engine_type, k_game_engine_type_maximum_count));
    assert_tag_debug_untracked_jul_11_2011(220, name);
    assert_tag_debug_untracked_jul_11_2011(221, description);
    m_default.game_engine_type = game_engine_type;
    m_default.name.set(name);
    m_default.description.set(description);
    m_default.game_engine_icon_index = game_engine_icon_index;
}

c_megalo_game_variant_data_component::c_item::c_item(
    long definition_index,
    wchar_t const * name,
    wchar_t const * description,
    char game_engine_icon_index) :
    m_type(_type_tag_mglo)
{
    assert_tag_debug_untracked_jul_11_2011(236, definition_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(237, name);
    assert_tag_debug_untracked_jul_11_2011(238, description);
    m_tag_mglo.definition_index = definition_index;
    m_tag_mglo.name.set(name);
    m_tag_mglo.description.set(description);
    m_tag_mglo.game_engine_icon_index = game_engine_icon_index;
}

c_megalo_game_variant_data_component::c_item::c_item(
    char const * filename,
    wchar_t const * name,
    wchar_t const * description,
    char game_engine_icon_index) :
    m_type(_type_mglo_file)
{
    assert_tag_debug_untracked_jul_11_2011(255, filename);
    assert_tag_debug_untracked_jul_11_2011(256, name);
    assert_tag_debug_untracked_jul_11_2011(257, description);
    m_mglo_file.filename.set(filename);
    m_mglo_file.name.set(name);
    m_mglo_file.description.set(description);
    m_mglo_file.game_engine_icon_index = game_engine_icon_index;
}

c_megalo_game_variant_data_component::c_item::c_item(
    s_content_enumeration_result const & enumeration_result) :
    m_type(_type_content_item)
{
    *m_enumeration_result.get() = enumeration_result;
}

wchar_t const * c_megalo_game_variant_data_component::c_item::get_name(void) const
{
    wchar_t const * result = NULL;
    switch (m_type)
    {
    case _type_default:
        result = m_default.name.get_string();
        break;
    case _type_tag_mglo:
        result = m_tag_mglo.name.get_string();
        break;
    case _type_mglo_file:
        result = m_mglo_file.name.get_string();
        break;
    case _type_content_item:
        result = m_enumeration_result.get_const()->platform_handle.content_data.get_const()->szDisplayName;
        break;
    }
    return result;
}

wchar_t const * c_megalo_game_variant_data_component::c_item::get_description(void) const
{
    wchar_t const * result = NULL;
    switch (m_type)
    {
    case _type_default:
        result = m_default.description.get_string();
        break;
    case _type_tag_mglo:
        result = m_tag_mglo.description.get_string();
        break;
    case _type_mglo_file:
        result = m_mglo_file.description.get_string();
        break;
    }
    return result;
}

char c_megalo_game_variant_data_component::c_item::get_game_engine_icon_index(void) const
{
    char result = static_cast<char>(-1);
    switch (m_type)
    {
    case _type_default:
        result = m_default.game_engine_icon_index;
        break;
    case _type_tag_mglo:
        result = m_tag_mglo.game_engine_icon_index;
        break;
    case _type_mglo_file:
        result = m_mglo_file.game_engine_icon_index;
        break;
    case _type_content_item:
        result = content_item_mini_metadata_get_game_engine_icon_index(&m_enumeration_result.get_const()->mini_metadata);
        break;
    }
    return result;
}

void c_megalo_game_variant_data_component::c_item::get_file_reference(
    s_file_reference * out_file_reference) const
{
    assert_tag_debug_untracked_jul_11_2011(354, is_mglo_file());
    s_static_string<256> path;
    path.print("%s\\%s.mglo", k_megalogamengine_directory, m_mglo_file.filename.get_string());
    file_reference_create_from_path(out_file_reference, path.get_string(), false);
}

e_async_pending_bool c_megalo_game_variant_data_component::c_enumerate_mglo_file_async::update(
    s_file_reference * file_reference,
    c_synchronized_int32 * cancel)
{
    assert_tag_debug_untracked_jul_11_2011(370, file_reference);
    e_async_pending_bool result = m_load_task.update(file_reference, cancel);
    if (result == _async_pending_bool_true && !m_data->m_items.full())
    {
        c_game_engine_custom_variant const * custom_variant = m_load_task.get_game_variant().get_custom_variant();
        char category_index = static_cast<char>(custom_variant->get_category_index());
        if (static_cast<unsigned char>(m_data->m_filter_category_index) == 0xFEu ||
            category_index == m_data->m_filter_category_index)
        {
            c_static_wchar_string<128> name;
            c_static_wchar_string<128> description;
            s_static_string<256> filename;
            file_reference_get_name(file_reference, 4, filename.get_buffer(), 256);
            utf8_string_to_wchar_string(custom_variant->get_engine_name(), name.get_buffer(), 128, NULL);
            utf8_string_to_wchar_string(custom_variant->get_engine_description(), description.get_buffer(), 128, NULL);
            if (name.length() == 0)
            {
                s_static_string<256> temp_name;
                temp_name.print("### %s ###", filename.get_string());
                ascii_string_to_wchar_string(temp_name.get_string(), name.get_buffer(), 128, NULL);
            }
            m_data->m_items.push_back(c_item(
                filename.get_string(),
                name.get_string(),
                description.get_string(),
                static_cast<char>(custom_variant->get_engine_icon_index())));
        }
    }
    return result;
}

bool c_megalo_game_variant_data_component::s_on_enumerate_content::operator()(
    s_content_enumeration_result const * enumeration_result)
{
    assert_tag_debug_untracked_jul_11_2011(423, enumeration_result);
    return data->on_enumerate_content(*enumeration_result);
}

void c_megalo_game_variant_data_component::c_content_change_listener::handle_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_data != NULL)
    {
        m_data->handle_content_addition(controller_index, enumeration_result);
    }
}

void c_megalo_game_variant_data_component::c_content_change_listener::handle_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_data != NULL)
    {
        m_data->handle_content_deletion(controller_index, enumeration_result);
    }
}

c_megalo_game_variant_data_component::c_megalo_game_variant_data_component(void) :
    c_content_item_data_component_base(
        c_cui_class_component_description<c_megalo_game_variant_data_component>::get(),
        c_cui_class_property_table<c_megalo_game_variant_data_component>::get_instance()),
    m_filter_category_index(static_cast<char>(0xFE)),
    m_show_built_ins(true),
    m_controller_index(k_no_controller),
    m_state(g_mglo_files_enabled ? _state_enumerate_mglo_files : _state_enumerate_tag_mglos),
    m_enumerating_controller_index(k_no_controller),
    m_controller_content_state(_content_controller_state_none),
    m_items(),
    m_built_in_item_count(0),
    m_mglo_file_enumeration(),
    m_enumerator(),
    m_content_change_listener()
{
    m_content_change_listener.set_data(this);
}

c_megalo_game_variant_data_component::~c_megalo_game_variant_data_component(void)
{
    if (m_mglo_file_enumeration.task.is_busy())
    {
        m_mglo_file_enumeration.cancel.set(1);
        m_mglo_file_enumeration.task.yield_until_done();
    }
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> c_megalo_game_variant_data_component::get_controller_index(void) const
{
    return m_controller_index;
}

bool c_megalo_game_variant_data_component::is_busy(void) const
{
    return m_state == _state_enumerate_tag_mglos
        || m_state == _state_enumerate_mglo_files
        || (m_state == _state_enumerate_content_items && m_enumerator.is_busy());
}

long c_megalo_game_variant_data_component::get_item_count(void) const
{
    return (m_state == _state_enumerate_content_items && m_enumerator.is_complete())
        ? m_items.size()
        : m_built_in_item_count;
}

bool c_megalo_game_variant_data_component::get_default_game_variant(
    long item_index,
    c_game_variant * out_game_variant) const
{
    assert_tag_debug_untracked_jul_11_2011(491, out_game_variant);
    bool result = false;
    if (item_index >= 0 && static_cast<unsigned int>(item_index) < m_items.size())
    {
        c_item const & item = m_items[item_index];
        if (item.is_default())
        {
            e_game_engine_type game_engine_type = item.get_game_engine_type();
            if (game_engine_tag_defined_variant_get_default_variant_count(game_engine_type) > 0)
            {
                game_engine_tag_defined_variant_get_built_in_variant(game_engine_type, 0, out_game_variant);
            }
            else if (game_engine_type != _game_engine_type_megalo)
            {
                build_default_game_variant(out_game_variant, game_engine_type);
            }
            result = true;
        }
        else if (item.is_tag_mglo())
        {
            s_variant_globals_definition const * variant_globals = variant_globals_try_and_get();
            if (variant_globals == NULL)
            {
                generate_event(_event_error, "cui:megalo_game_variant_data_component: variant globals inaccessible");
            }
            else if (item.get_definition_index() < 0 || item.get_definition_index() >= variant_globals->game_variants.count)
            {
                generate_event(_event_error, "cui:megalo_game_variant_data_component: invalid definition index %d", item.get_definition_index());
            }
            else
            {
                s_single_variant_definition const * variant =
                    static_cast<s_single_variant_definition const *>(tag_block_get_element_with_size(
                        &variant_globals->game_variants,
                        item.get_definition_index(),
                        sizeof(s_single_variant_definition)));
                if (variant_definition_decode_custom_game_variant(variant, out_game_variant))
                {
                    game_variant_update_built_in_localized_metadata(out_game_variant);
                    result = true;
                }
                else
                {
                    generate_event(_event_error, "cui:megalo_game_variant_data_component: failed to decode variant %d", item.get_definition_index());
                }
            }
        }
    }
    return result;
}

bool c_megalo_game_variant_data_component::get_content_enumeration_result(
    long item_index,
    s_content_enumeration_result * out_enumeration_result) const
{
    assert_tag_debug_untracked_jul_11_2011(556, out_enumeration_result);
    bool result = false;
    if (item_index >= 0 && static_cast<unsigned int>(item_index) < m_items.size())
    {
        c_item const & item = m_items[item_index];
        if (item.is_content_item())
        {
            *out_enumeration_result = item.get_content_enumeration_result();
            result = true;
        }
    }
    return result;
}

bool c_megalo_game_variant_data_component::get_mglo_file_reference(
    long item_index,
    s_file_reference * out_file_reference) const
{
    assert_tag_debug_untracked_jul_11_2011(580, out_file_reference);
    bool result = false;
    if (item_index >= 0 && static_cast<unsigned int>(item_index) < m_items.size())
    {
        c_item const & item = m_items[item_index];
        if (item.is_mglo_file())
        {
            item.get_file_reference(out_file_reference);
            result = true;
        }
    }
    return result;
}

char c_megalo_game_variant_data_component::get_filter_category_index(void) const
{
    return m_filter_category_index;
}

void c_megalo_game_variant_data_component::set_filter_category_index(char filter_category_index)
{
    m_filter_category_index = filter_category_index;
}

bool c_megalo_game_variant_data_component::get_show_built_ins(void) const
{
    return m_show_built_ins;
}

void c_megalo_game_variant_data_component::set_show_built_ins(bool show_built_ins)
{
    m_show_built_ins = show_built_ins;
}

void c_megalo_game_variant_data_component::set_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index)
{
    m_controller_index = controller_index;
}

c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver> c_megalo_game_variant_data_component::get_controller_content_state(void) const
{
    return m_controller_content_state;
}

bool c_megalo_game_variant_data_component::is_item_built_in(long item_index) const
{
    return m_items[item_index].is_built_in();
}

char const * c_megalo_game_variant_data_component::get_item_modification_author_gamertag(long item_index) const
{
    c_item const & item = m_items[item_index];
    return item.is_content_item()
        ? *reinterpret_cast<c_static_string<16> const *>(
            reinterpret_cast<unsigned char const *>(&item.get_content_enumeration_result().mini_metadata) - (-0x0C))
        : c_static_string<16>("");
}

wchar_t const * c_megalo_game_variant_data_component::get_item_name(long item_index) const
{
    return m_items[item_index].get_name();
}

wchar_t const * c_megalo_game_variant_data_component::get_item_description(long item_index) const
{
    return m_items[item_index].get_description();
}

char c_megalo_game_variant_data_component::get_item_game_engine_icon_index(long item_index) const
{
    return m_items[item_index].get_game_engine_icon_index();
}

/* ---------- private code */

void c_megalo_game_variant_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (m_state == _state_enumerate_tag_mglos || m_state == _state_enumerate_mglo_files)
    {
        if (m_show_built_ins)
        {
            if (!is_initialized() &&
                (static_cast<unsigned char>(m_filter_category_index) == 0xFEu ||
                 static_cast<unsigned char>(m_filter_category_index) == 32u))
            {
                add_sandbox_item();
            }
        }
        else
        {
            m_state = _state_enumerate_content_items;
        }
    }

    if (m_state == _state_enumerate_tag_mglos)
    {
        update_enumerate_tag_mglos();
    }
    else if (m_state == _state_enumerate_mglo_files)
    {
        update_enumerate_mglo_files();
    }
    else if (m_state == _state_enumerate_content_items)
    {
        update_enumerate_content_items();
    }
}

long c_megalo_game_variant_data_component::compare_items(c_item const * left, c_item const * right)
{
    long result = right->is_built_in() - left->is_built_in();
    if (result == 0)
    {
        if (left->is_built_in())
        {
            result = ustrcmp(left->get_name(), right->get_name());
        }
        else
        {
            result = content_enumeration_result_compare(
                &left->get_content_enumeration_result(),
                &right->get_content_enumeration_result());
        }
    }
    return result;
}

bool c_megalo_game_variant_data_component::compare_items_sort(
    void const * left,
    void const * right,
    void const * data)
{
    c_item const * left_item = static_cast<c_item const *>(left);
    c_item const * right_item = static_cast<c_item const *>(right);
    return compare_items(left_item, right_item) > 0;
}

void c_megalo_game_variant_data_component::sort_items(c_item * begin, c_item * end)
{
    assert_tag_debug_untracked_jul_11_2011(684, end >= begin);
    unsigned int count = end - begin;
    if (count != 0)
    {
        qsort_elements(begin, count, sizeof(c_item), &compare_items_sort, NULL);
    }
}

void c_megalo_game_variant_data_component::add_sandbox_item(void)
{
    s_game_engine_settings_definition const * settings = game_engine_settings_try_and_get();
    long const * sandbox_variant;
    if (settings != NULL && settings->sandbox_variants.count != 0)
    {
        sandbox_variant = static_cast<long const *>(tag_block_get_element_with_size(
            &settings->sandbox_variants,
            0,
            92));
        c_static_wchar_string<1024> name;
        c_static_wchar_string<1024> description;
        game_engine_get_string(sandbox_variant[0], &name);
        game_engine_get_string(sandbox_variant[1], &description);
        m_items.push_back(c_item(
            _game_engine_type_sandbox,
            name.get_string(),
            description.get_string(),
            38));
    }
}

void c_megalo_game_variant_data_component::update_enumerate_tag_mglos(void)
{
    s_variant_globals_definition const * variant_globals = variant_globals_try_and_get();
    if (variant_globals != NULL)
    {
        for (long index = 0; index < variant_globals->game_variants.count; ++index)
        {
            s_single_variant_definition const * variant =
                static_cast<s_single_variant_definition const *>(tag_block_get_element_with_size(
                    &variant_globals->game_variants,
                    index,
                    sizeof(s_single_variant_definition)));
            c_game_variant game_variant;
            if (variant_definition_decode_custom_game_variant(variant, &game_variant))
            {
                c_game_engine_custom_variant const * custom_variant = game_variant.get_custom_variant();
                char category_index = static_cast<char>(custom_variant->get_category_index());
                if (static_cast<unsigned char>(m_filter_category_index) == 0xFEu ||
                    category_index == m_filter_category_index)
                {
                    c_static_wchar_string<128> name;
                    c_static_wchar_string<128> description;
                    utf8_string_to_wchar_string(custom_variant->get_engine_name(), name.get_buffer(), 128, NULL);
                    utf8_string_to_wchar_string(custom_variant->get_engine_description(), description.get_buffer(), 128, NULL);
                    if (name.length() == 0)
                    {
                        s_static_string<256> temp_name;
                        temp_name.print("### %s ###", reinterpret_cast<s_static_string<256> const *>(variant->filename)->get_string());
                        ascii_string_to_wchar_string(temp_name.get_string(), name.get_buffer(), 128, NULL);
                    }
                    m_items.push_back(c_item(
                        index,
                        name.get_string(),
                        description.get_string(),
                        static_cast<char>(custom_variant->get_engine_icon_index())));
                }
            }
            else
            {
                generate_event(_event_error, "cui:megalo_game_variant_category_bucket_data: failed to decode game variant %d", index);
            }
        }
    }
    sort_items(m_items.begin(), m_items.end());
    m_built_in_item_count = m_items.size();
    m_state = _state_enumerate_content_items;
}

void c_megalo_game_variant_data_component::update_enumerate_mglo_files(void)
{
    if (!m_mglo_file_enumeration.task.is_valid())
    {
        c_enumerate_mglo_file_async enumerate_task(this);
        m_mglo_file_enumeration.task_data.construct(&enumerate_task);
        file_reference_create_from_path(&m_mglo_file_enumeration.directory, k_megalogamengine_directory, true);
        if (!c_find_files_async<c_enumerate_mglo_file_async>::submit(
            m_mglo_file_enumeration.task_data.get(),
            0,
            &m_mglo_file_enumeration.directory,
            "*.mglo",
            &m_mglo_file_enumeration.cancel,
            &m_mglo_file_enumeration.task))
        {
            m_mglo_file_enumeration.task_data.destruct();
        }
    }
    else if (m_mglo_file_enumeration.task.is_complete())
    {
        m_mglo_file_enumeration.task.reset();
        m_mglo_file_enumeration.task_data.destruct();
        sort_items(m_items.begin(), m_items.end());
        m_built_in_item_count = m_items.size();
        m_state = _state_enumerate_content_items;
    }
}

void c_megalo_game_variant_data_component::update_enumerate_content_items(void)
{
    e_content_controller_state controller_content_state =
        VALID_CONTROLLER(m_controller_index) ?
            content_get_controller_state(m_controller_index) :
            _content_controller_state_none;

    if (m_controller_index != m_enumerating_controller_index ||
        controller_content_state != m_controller_content_state)
    {
        m_enumerating_controller_index = m_controller_index;
        m_controller_content_state = controller_content_state;
        restart_content_item_enumeration();
    }

    if (!m_enumerator.is_busy() &&
        !m_enumerator.is_complete() &&
        VALID_CONTROLLER(m_controller_index) &&
        controller_content_state == _content_controller_state_ready)
    {
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types;
        types.set(_content_item_type_game_variant, true);
        m_enumerator.start(m_controller_index, types);
    }

    if (m_enumerator.update(s_on_enumerate_content(this)))
    {
        sort_items(m_items.begin() + m_built_in_item_count, m_items.end());
    }
}

void c_megalo_game_variant_data_component::restart_content_item_enumeration(void)
{
    if (m_items.size() > m_built_in_item_count)
    {
        m_items.erase(m_items.begin() + m_built_in_item_count, m_items.end());
    }
    m_enumerator.reset();
}

bool c_megalo_game_variant_data_component::on_enumerate_content(
    s_content_enumeration_result const & enumeration_result)
{
    bool result = true;
    if (*reinterpret_cast<c_content_item_game_engine_type const *>(
            reinterpret_cast<unsigned char const *>(&enumeration_result.mini_metadata) - (-0x02)) == _game_engine_type_megalo &&
        (static_cast<unsigned char>(m_filter_category_index) == 0xFEu ||
         enumeration_result.mini_metadata.megalo_category_index == m_filter_category_index))
    {
        result = cui_static_vector_push_back(m_items, c_item(enumeration_result));
    }
    return result;
}

void c_megalo_game_variant_data_component::handle_content_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_state == _state_enumerate_content_items &&
        controller_index == m_controller_index &&
        enumeration_result.mini_metadata.type == _content_item_type_game_variant &&
        *reinterpret_cast<c_content_item_game_engine_type const *>(
            reinterpret_cast<unsigned char const *>(&enumeration_result.mini_metadata) - (-0x02)) == _game_engine_type_megalo &&
        (static_cast<unsigned char>(m_filter_category_index) == 0xFEu ||
         enumeration_result.mini_metadata.megalo_category_index == m_filter_category_index))
    {
        if (m_enumerator.is_busy())
        {
            restart_content_item_enumeration();
        }
        else
        {
            bool found = false;
            for (c_item * iterator = m_items.begin(); iterator != m_items.end(); ++iterator)
            {
                if (iterator->is_content_item() &&
                    iterator->get_content_enumeration_result().platform_handle == enumeration_result.platform_handle)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                on_enumerate_content(enumeration_result);
            }
        }
    }
}

void c_megalo_game_variant_data_component::handle_content_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_state == _state_enumerate_content_items &&
        controller_index == m_controller_index &&
        enumeration_result.mini_metadata.type == _content_item_type_game_variant &&
        *reinterpret_cast<c_content_item_game_engine_type const *>(
            reinterpret_cast<unsigned char const *>(&enumeration_result.mini_metadata) - (-0x02)) == _game_engine_type_megalo &&
        (static_cast<unsigned char>(m_filter_category_index) == 0xFEu ||
         enumeration_result.mini_metadata.megalo_category_index == m_filter_category_index))
    {
        if (m_enumerator.is_busy())
        {
            restart_content_item_enumeration();
        }
        else
        {
            for (c_item * iterator = m_items.begin(); iterator != m_items.end(); ++iterator)
            {
                if (iterator->is_content_item() &&
                    iterator->get_content_enumeration_result().platform_handle == enumeration_result.platform_handle)
                {
                    m_items.erase(iterator);
                    break;
                }
            }
        }
    }
}


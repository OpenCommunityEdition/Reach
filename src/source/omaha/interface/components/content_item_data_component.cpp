/* ---------- headers */

#include <xtl.h>
#include <string.h>

#include "omaha\interface\components\content_item_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\saved_games\content\content_item_metadata.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\content_item_data_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_content_item_data_component_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_content_item_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_content_item_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_content_item_data_component::set_controller_index>,
    },
    {
        { 0x000E0160, _cui_property_type_long, 2, &g_content_controller_state_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_data_component,
            c_enum<e_content_controller_state, char, _content_controller_state_invalid, k_content_controller_state_count, s_default_enum_string_resolver>,
            &c_content_item_data_component::get_controller_content_state>,
        0,
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_data_component,
            bool,
            &c_content_item_data_component::is_busy>,
        0,
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_data_component,
            long,
            &c_content_item_data_component::get_item_count>,
        0,
    },
    {
        { 0x000E03A1, _cui_property_type_long, 2, &g_content_item_type_enum_table },
        cui_object_component_get_property_element_count<
            c_content_item_data_component,
            &c_content_item_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_content_item_data_component,
            c_enum<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count, s_default_enum_string_resolver>,
            &c_content_item_data_component::get_item_count,
            &c_content_item_data_component::get_item_type>,
        0,
    },
    {
        { 0x000E032C, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        cui_object_component_get_property_element_count<
            c_content_item_data_component,
            &c_content_item_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_content_item_data_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver>,
            &c_content_item_data_component::get_item_count,
            &c_content_item_data_component::get_item_category>,
        0,
    },
    {
        { 0x000E0345, _cui_property_type_long, 2, &g_game_engine_type_enum_table },
        cui_object_component_get_property_element_count<
            c_content_item_data_component,
            &c_content_item_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_content_item_data_component,
            c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>,
            &c_content_item_data_component::get_item_count,
            &c_content_item_data_component::get_item_game_engine_type>,
        0,
    },
    {
        { 0x000E0361, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_content_item_data_component,
            &c_content_item_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_content_item_data_component,
            long,
            &c_content_item_data_component::get_item_count,
            &c_content_item_data_component::get_item_map_id>,
        0,
    },
    {
        { 0x000E0348, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_content_item_data_component,
            &c_content_item_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_content_item_data_component,
            char,
            &c_content_item_data_component::get_item_count,
            &c_content_item_data_component::get_item_game_engine_icon_index>,
        0,
    },
    {
        { 0x000E0366, _cui_property_type_const_char_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_content_item_data_component,
            &c_content_item_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_content_item_data_component,
            char const *,
            &c_content_item_data_component::get_item_count,
            &c_content_item_data_component::get_item_modification_author_gamertag>,
        0,
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_content_item_data_component,
            &c_content_item_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_content_item_data_component,
            wchar_t const *,
            &c_content_item_data_component::get_item_count,
            &c_content_item_data_component::get_item_name>,
        0,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_content_item_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_content_item_data_component_base>::get()),
    0x0010002A,
    9,
    cui_component_create<c_content_item_data_component>,
    0,
    cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_content_item_data_component>::g_instance(
    c_cui_class_property_table<c_content_item_filter_component>::get_instance(),
    g_content_item_data_component_properties,
    NUMBEROF(g_content_item_data_component_properties));

/* ---------- public code */

c_content_item_data_component::s_enumerate_function::s_enumerate_function(c_content_item_data_component * data) :
    m_data(data)
{
    assert_tag_debug_untracked_jul_11_2011(211, data);
}

bool c_content_item_data_component::s_enumerate_function::operator()(s_content_enumeration_result const * enumeration_result)
{
    assert_tag_debug_untracked_jul_11_2011(217, enumeration_result);
    return m_data->on_enumerate_content(*enumeration_result);
}

void c_content_item_data_component::c_change_listener::handle_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_data != NULL)
    {
        m_data->handle_content_addition(controller_index, enumeration_result);
    }
}

void c_content_item_data_component::c_change_listener::handle_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_data != NULL)
    {
        m_data->handle_content_deletion(controller_index, enumeration_result);
    }
}

c_content_item_data_component::c_content_item_data_component(void) :
    c_content_item_filter_component(
        c_cui_class_component_description<c_content_item_data_component>::get(),
        c_cui_class_property_table<c_content_item_data_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_enumerated_controller_index(k_no_controller),
    m_controller_content_state(_content_controller_state_invalid),
    m_items(),
    m_enumerator(),
    m_change_listener()
{
    m_change_listener.set_data(this);
}

c_content_item_data_component::c_change_listener::c_change_listener(void) :
    c_ui_content_change_listener(),
    m_data(NULL)
{
}

void c_content_item_data_component::c_change_listener::set_data(c_content_item_data_component * data)
{
    m_data = data;
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>
c_content_item_data_component::get_controller_index(void) const
{
    return c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>(m_controller_index);
}

void c_content_item_data_component::set_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index)
{
    m_controller_index = controller_index;
}

c_enum<e_content_controller_state, char, _content_controller_state_invalid, k_content_controller_state_count, s_default_enum_string_resolver>
c_content_item_data_component::get_controller_content_state(void) const
{
    return c_enum<e_content_controller_state, char, _content_controller_state_invalid, k_content_controller_state_count, s_default_enum_string_resolver>(m_controller_content_state);
}

bool c_content_item_data_component::is_busy(void) const
{
    return m_enumerator.is_busy();
}

long c_content_item_data_component::get_item_count(void) const
{
    return m_enumerator.is_complete() ? m_items.size() : 0;
}

bool c_content_item_data_component::get_content_enumeration_result(
    long item_index,
    s_content_enumeration_result * out_enumeration_result) const
{
    assert_tag_debug_untracked_jul_11_2011(266, out_enumeration_result);
    bool result = false;
    if (item_index >= 0 && static_cast<unsigned int>(item_index) < m_items.size())
    {
        *out_enumeration_result = m_items[item_index];
        result = true;
    }
    return result;
}

s_content_enumeration_result const * c_content_item_data_component::get_item(long item_index) const
{
    return &m_items[item_index];
}

c_enum<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count, s_default_enum_string_resolver>
c_content_item_data_component::get_item_type(long item_index) const
{
    return c_enum<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count, s_default_enum_string_resolver>(
        get_item(item_index)->mini_metadata.type);
}

c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver>
c_content_item_data_component::get_item_category(long item_index) const
{
    return c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver>(
        content_item_metadata_get_category(get_item(item_index)->mini_metadata.type));
}

c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>
c_content_item_data_component::get_item_game_engine_type(long item_index) const
{
    // Matches the split addi r11, r3, 0x138; addi r3, r11, 0x02 pattern in Reach (see firefight/megalo_game_variant_data_component.cpp).
    return c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>(
        *reinterpret_cast<c_content_item_game_engine_type const *>(
            reinterpret_cast<unsigned char const *>(&get_item(item_index)->mini_metadata) - (-0x02)));
}

long c_content_item_data_component::get_item_map_id(long item_index) const
{
    return get_item(item_index)->mini_metadata.map_id;
}

char c_content_item_data_component::get_item_game_engine_icon_index(long item_index) const
{
    return content_item_mini_metadata_get_game_engine_icon_index(&get_item(item_index)->mini_metadata);
}

char const * c_content_item_data_component::get_item_modification_author_gamertag(long item_index) const
{
    // Matches the split addi r11, r3, 0x138; addi r3, r11, 0x0C pattern in Reach (see firefight/megalo_game_variant_data_component.cpp).
    return reinterpret_cast<c_static_string<16> const *>(
        reinterpret_cast<unsigned char const *>(&get_item(item_index)->mini_metadata) - (-0x0C))->get_string();
}

wchar_t const * c_content_item_data_component::get_item_name(long item_index) const
{
    return get_item(item_index)->platform_handle.content_data.get_const()->szDisplayName;
}

/* ---------- private code */

void c_content_item_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    e_content_controller_state controller_state = VALID_CONTROLLER(m_controller_index)
        ? content_get_controller_state(m_controller_index)
        : _content_controller_state_invalid;

    if (m_controller_index != m_enumerated_controller_index || controller_state != m_controller_content_state)
    {
        m_enumerated_controller_index = m_controller_index;
        m_controller_content_state = controller_state;
        restart_enumeration();
    }

    if (!m_enumerator.is_busy() &&
        !m_enumerator.is_complete() &&
        VALID_CONTROLLER(m_controller_index) &&
        controller_state == _content_controller_state_ready)
    {
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types;
        types.set(_content_item_type_screenshot, true);
        types.set(_content_item_type_film, true);
        types.set(_content_item_type_film_clip, true);
        types.set(_content_item_type_map_variant, true);
        types.set(_content_item_type_game_variant, true);
        m_enumerator.start(m_controller_index, types);
    }

    if (m_enumerator.update(s_enumerate_function(this)))
    {
        sort_items(m_items.begin(), m_items.end());
    }
}

bool c_content_item_data_component::compare_items_sort(
    void const * item_a,
    void const * item_b,
    void const * user_data)
{
    s_content_enumeration_result const * left_item = static_cast<s_content_enumeration_result const *>(item_a);
    s_content_enumeration_result const * right_item = static_cast<s_content_enumeration_result const *>(item_b);
    return content_enumeration_result_compare(left_item, right_item) > 0;
}

void c_content_item_data_component::sort_items(
    s_content_enumeration_result * begin,
    s_content_enumeration_result * end)
{
    assert_tag_debug_untracked_jul_11_2011(334, end >= begin);
    unsigned int count = end - begin;
    if (count != 0)
    {
        qsort_elements(begin, count, sizeof(s_content_enumeration_result), compare_items_sort, NULL);
    }
}

void c_content_item_data_component::restart_enumeration(void)
{
    m_items.clear();
    m_enumerator.reset();
}

bool c_content_item_data_component::on_enumerate_content(s_content_enumeration_result const & enumeration_result)
{
    bool should_continue = true;
    if (filter_mini_metadata(&enumeration_result.mini_metadata))
    {
        should_continue = cui_static_vector_push_back(m_items, enumeration_result);
    }
    return should_continue;
}

void c_content_item_data_component::handle_content_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (controller_index == m_controller_index && filter_mini_metadata(&enumeration_result.mini_metadata))
    {
        if (m_enumerator.is_busy())
        {
            restart_enumeration();
        }
        else
        {
            bool found = false;
            for (s_content_enumeration_result * item = m_items.begin(); item != m_items.end(); ++item)
            {
                if (item->platform_handle == enumeration_result.platform_handle)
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

void c_content_item_data_component::handle_content_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (controller_index == m_controller_index && filter_mini_metadata(&enumeration_result.mini_metadata))
    {
        if (m_enumerator.is_busy())
        {
            restart_enumeration();
        }
        else
        {
            for (s_content_enumeration_result * item = m_items.begin(); item != m_items.end(); ++item)
            {
                if (item->platform_handle == enumeration_result.platform_handle)
                {
                    m_items.erase(item);
                    break;
                }
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

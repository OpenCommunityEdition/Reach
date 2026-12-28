/* ---------- headers */

#include "omaha\interface\components\content_map_bucket_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\algorithms\binary_search.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\language.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\main\levels.h"
#include "omaha\networking\logic\network_lsp_dlc.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\content_map_bucket_data_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_content_map_bucket_data_component_properties[] =
{
    {
        {
            0x000E017E,
            _cui_property_type_long,
            3,
            &g_controller_index_enum_table,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_map_bucket_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_content_map_bucket_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_content_map_bucket_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_content_map_bucket_data_component::set_controller_index>,
    },
    {
        {
            0x000E0160,
            _cui_property_type_long,
            2,
            &g_content_controller_state_enum_table,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_map_bucket_data_component,
            c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver>,
            &c_content_map_bucket_data_component::get_controller_content_state>,
        0,
    },
    {
        {
            0x000E02FE,
            _cui_property_type_bool,
            2,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_map_bucket_data_component,
            bool,
            &c_content_map_bucket_data_component::is_busy>,
        0,
    },
    {
        {
            0x000E0059,
            _cui_property_type_long,
            2,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_map_bucket_data_component,
            long,
            &c_content_map_bucket_data_component::get_bucket_count>,
        0,
    },
    {
        {
            0x000E0060,
            _cui_property_type_long,
            2,
            0,
        },
        cui_object_component_get_property_element_count<
            c_content_map_bucket_data_component,
            &c_content_map_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_content_map_bucket_data_component,
            long,
            &c_content_map_bucket_data_component::get_bucket_count,
            &c_content_map_bucket_data_component::get_bucket_map_id>,
        0,
    },
    {
        {
            0x000E0061,
            _cui_property_type_const_wchar_ptr,
            2,
            0,
        },
        cui_object_component_get_property_element_count<
            c_content_map_bucket_data_component,
            &c_content_map_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_content_map_bucket_data_component,
            wchar_t const *,
            &c_content_map_bucket_data_component::get_bucket_count,
            &c_content_map_bucket_data_component::get_bucket_name>,
        0,
    },
    {
        {
            0x000E005A,
            _cui_property_type_const_wchar_ptr,
            2,
            0,
        },
        cui_object_component_get_property_element_count<
            c_content_map_bucket_data_component,
            &c_content_map_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_content_map_bucket_data_component,
            wchar_t const *,
            &c_content_map_bucket_data_component::get_bucket_count,
            &c_content_map_bucket_data_component::get_bucket_description>,
        0,
    },
    {
        {
            0x000E005F,
            _cui_property_type_long,
            2,
            0,
        },
        cui_object_component_get_property_element_count<
            c_content_map_bucket_data_component,
            &c_content_map_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_content_map_bucket_data_component,
            unsigned long,
            &c_content_map_bucket_data_component::get_bucket_count,
            &c_content_map_bucket_data_component::get_bucket_item_count>,
        0,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_content_map_bucket_data_component>::g_instance(
    c_cui_class_property_table<c_content_item_filter_component>::get_instance(),
    g_content_map_bucket_data_component_properties,
    NUMBEROF(g_content_map_bucket_data_component_properties));

static c_cui_component * (*s_force_instantiate_create)(void) = &cui_component_create<c_content_map_bucket_data_component>;

/* ---------- public code */

bool c_content_map_bucket_data_component::s_on_enumerate_content::operator()(
    s_content_enumeration_result const * enumeration_result)
{
    assert_tag_debug_untracked_jul_11_2011(161, enumeration_result);
    data->on_enumerate_content(*enumeration_result);
    return true;
}

void c_content_map_bucket_data_component::c_content_change_listener::handle_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_data != 0)
    {
        m_data->handle_content_addition(controller_index, enumeration_result);
    }
}

void c_content_map_bucket_data_component::c_content_change_listener::handle_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_data != 0)
    {
        m_data->handle_content_deletion(controller_index, enumeration_result);
    }
}

c_content_map_bucket_data_component::s_bucket::s_bucket(
    e_map_id map_id_,
    wchar_t const * name_,
    wchar_t const * description_) :
    map_id(map_id_),
    count(0)
{
    assert_tag_debug_untracked_jul_11_2011(189, name_);
    assert_tag_debug_untracked_jul_11_2011(190, description_);
    ustrnzcpy(name, name_, NUMBEROF(name));
    ustrnzcpy(description, description_, NUMBEROF(description));
}

c_content_map_bucket_data_component::c_content_map_bucket_data_component(void) :
    c_content_item_filter_component(
        c_cui_class_component_description<c_content_map_bucket_data_component>::get(),
        c_cui_class_property_table<c_content_map_bucket_data_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_enumerating_controller_index(k_no_controller),
    m_controller_content_state(_content_controller_state_none),
    m_buckets(),
    m_enumerator(),
    m_content_change_listener()
{
    m_content_change_listener.set_data(this);
}

c_content_map_bucket_data_component::c_content_change_listener::c_content_change_listener(void) :
    c_ui_content_change_listener(),
    m_data(0)
{
}

void c_content_map_bucket_data_component::c_content_change_listener::set_data(
    c_content_map_bucket_data_component * data)
{
    m_data = data;
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>
c_content_map_bucket_data_component::get_controller_index(void) const
{
    return c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>(m_controller_index);
}

bool c_content_map_bucket_data_component::is_busy(void) const
{
    return m_enumerator.is_busy();
}

void c_content_map_bucket_data_component::set_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index)
{
    m_controller_index = controller_index;
}

c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver>
c_content_map_bucket_data_component::get_controller_content_state(void) const
{
    return c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver>(m_controller_content_state);
}

long c_content_map_bucket_data_component::get_bucket_count(void) const
{
    return m_enumerator.is_busy() ? 0 : m_buckets.size();
}

long c_content_map_bucket_data_component::get_bucket_map_id(long bucket_index) const
{
    return m_buckets[bucket_index].map_id;
}

wchar_t const * c_content_map_bucket_data_component::get_bucket_name(long bucket_index) const
{
    return m_buckets[bucket_index].name;
}

wchar_t const * c_content_map_bucket_data_component::get_bucket_description(long bucket_index) const
{
    return m_buckets[bucket_index].description;
}

unsigned long c_content_map_bucket_data_component::get_bucket_item_count(long bucket_index) const
{
    return m_buckets[bucket_index].count;
}

/* ---------- private code */

void c_content_map_bucket_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    e_content_controller_state controller_content_state =
        VALID_CONTROLLER(m_controller_index) ?
            content_get_controller_state(m_controller_index) :
            _content_controller_state_none;

    if (m_controller_index != m_enumerating_controller_index ||
        controller_content_state != m_controller_content_state)
    {
        m_enumerating_controller_index = m_controller_index;
        m_controller_content_state = controller_content_state;
        m_buckets.clear();
        m_enumerator.reset();
    }

    if (!m_enumerator.is_busy() &&
        !m_enumerator.is_complete() &&
        VALID_CONTROLLER(m_controller_index) &&
        controller_content_state == _content_controller_state_ready)
    {
        initialize_buckets();
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types;
        types.set(_content_item_type_screenshot, true);
        types.set(_content_item_type_film, true);
        types.set(_content_item_type_film_clip, true);
        types.set(_content_item_type_map_variant, true);
        types.set(_content_item_type_game_variant, true);
        m_enumerator.start(m_controller_index, types);
    }

    if (m_enumerator.update(s_on_enumerate_content(this)))
    {
        for (s_bucket * iterator = m_buckets.begin(); iterator != m_buckets.end(); )
        {
            if (iterator->count == 0)
            {
                iterator = m_buckets.erase(iterator);
            }
            else
            {
                ++iterator;
            }
        }
        sort_buckets_by_name(m_buckets.begin(), m_buckets.end());
    }
}

bool c_content_map_bucket_data_component::compare_bucket_sort_by_map_id(
    void const * left,
    void const * right,
    void const * data)
{
    s_bucket const * left_bucket = static_cast<s_bucket const *>(left);
    s_bucket const * right_bucket = static_cast<s_bucket const *>(right);
    return left_bucket->map_id > right_bucket->map_id;
}

long c_content_map_bucket_data_component::compare_bucket_search_by_map_id(
    void const * key,
    void const * element,
    void const * data)
{
    e_map_id map_id = static_cast<e_map_id>(reinterpret_cast<long>(key));
    s_bucket const * bucket = static_cast<s_bucket const *>(element);
    return map_id - bucket->map_id;
}

void c_content_map_bucket_data_component::sort_buckets_by_map_id(
    s_bucket * begin,
    s_bucket * end)
{
    assert_tag_debug_untracked_jul_11_2011(290, end >= begin);
    unsigned int count = end - begin;
    if (count != 0)
    {
        qsort_elements(begin, count, sizeof(s_bucket), &compare_bucket_sort_by_map_id, 0);
    }
}

c_content_map_bucket_data_component::s_bucket * c_content_map_bucket_data_component::find_bucket_by_map_id(
    s_bucket * begin,
    s_bucket * end,
    e_map_id map_id)
{
    assert_tag_debug_untracked_jul_11_2011(305, end >= begin);
    long index = binary_search_elements(
        reinterpret_cast<void const *>(map_id),
        begin,
        end - begin,
        sizeof(s_bucket),
        &compare_bucket_search_by_map_id,
        0);
    return index != NONE ? begin + index : end;
}

bool c_content_map_bucket_data_component::compare_bucket_sort_by_name(
    void const * left,
    void const * right,
    void const * data)
{
    s_bucket const * left_bucket = static_cast<s_bucket const *>(left);
    s_bucket const * right_bucket = static_cast<s_bucket const *>(right);
    return ustrncmp(left_bucket->name, right_bucket->name, NUMBEROF(left_bucket->name)) > 0;
}

void c_content_map_bucket_data_component::sort_buckets_by_name(
    s_bucket * begin,
    s_bucket * end)
{
    assert_tag_debug_untracked_jul_11_2011(328, end >= begin);
    unsigned int count = end - begin;
    if (count != 0)
    {
        qsort_elements(begin, count, sizeof(s_bucket), &compare_bucket_sort_by_name, 0);
    }
}

void c_content_map_bucket_data_component::initialize_buckets(void)
{
    long const k_max_map_ids = 64;
    e_map_id map_ids[k_max_map_ids];
    s_level_datum level_datum;
    long map_count = k_max_map_ids;
    e_language language = get_current_language();

    levels_get_campaign_map_ids(_campaign_id_default, map_ids, &map_count);
    for (long index = 0; index < map_count; ++index)
    {
        e_map_id map_id = map_ids[index];
        if (levels_try_and_get_campaign_map(map_id, &level_datum))
        {
            m_buckets.push_back(s_bucket(map_id, level_datum.name, level_datum.description));
        }
    }

    map_count = k_max_map_ids;
    levels_get_firefight_map_ids(map_ids, &map_count);
    for (long index = 0; index < map_count; ++index)
    {
        e_map_id map_id = map_ids[index];
        if (levels_try_and_get_firefight_map(map_id, &level_datum))
        {
            m_buckets.push_back(s_bucket(map_id, level_datum.name, level_datum.description));
        }
    }

    map_count = k_max_map_ids;
    levels_get_multiplayer_map_ids(map_ids, &map_count);
    for (long index = 0; index < map_count; ++index)
    {
        e_map_id map_id = map_ids[index];
        if (levels_try_and_get_multiplayer_map(map_id, &level_datum))
        {
            m_buckets.push_back(s_bucket(map_id, level_datum.name, level_datum.description));
        }
    }

    if (network_lsp_dlc_map_manifest_ready())
    {
        long map_pack_count = network_lsp_dlc_get_manifest_map_pack_count();
        for (long map_pack_index = 0; map_pack_index < map_pack_count; ++map_pack_index)
        {
            s_network_lsp_dlc_map_pack map_pack;
            if (network_lsp_dlc_get_manifest_map_pack_data(map_pack_index, &map_pack))
            {
                for (long map_index = 0; map_index < map_pack.map_count; ++map_index)
                {
                    e_map_id map_id = map_pack.map_ids[map_index];
                    s_network_lsp_dlc_map dlc_map;
                    if (!levels_try_and_get_campaign_map(map_id, &level_datum) &&
                        !levels_try_and_get_firefight_map(map_id, &level_datum) &&
                        !levels_try_and_get_multiplayer_map(map_id, &level_datum) &&
                        network_lsp_dlc_get_map_data(map_id, &dlc_map))
                    {
                        m_buckets.push_back(s_bucket(map_id, dlc_map.names[language], dlc_map.descriptions[language]));
                    }
                }
            }
        }
    }

    sort_buckets_by_map_id(m_buckets.begin(), m_buckets.end());
}

void c_content_map_bucket_data_component::on_enumerate_content(
    s_content_enumeration_result const & enumeration_result)
{
    if (filter_mini_metadata(&enumeration_result.mini_metadata) &&
        enumeration_result.mini_metadata.map_id != -1)
    {
        s_bucket * iterator = find_bucket_by_map_id(
            m_buckets.begin(),
            m_buckets.end(),
            static_cast<e_map_id>(enumeration_result.mini_metadata.map_id));
        if (iterator != m_buckets.end())
        {
            ++iterator->count;
        }
    }
}

void c_content_map_bucket_data_component::handle_content_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (controller_index == m_controller_index && !m_enumerator.is_busy())
    {
        on_enumerate_content(enumeration_result);
    }
}

void c_content_map_bucket_data_component::handle_content_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (controller_index == m_controller_index && !m_enumerator.is_busy())
    {
        if (filter_mini_metadata(&enumeration_result.mini_metadata) &&
            enumeration_result.mini_metadata.map_id != -1)
        {
            for (s_bucket * iterator = m_buckets.begin(); iterator != m_buckets.end(); ++iterator)
            {
                if (iterator->map_id == enumeration_result.mini_metadata.map_id)
                {
                    assert_tag_debug_untracked_jul_11_2011(456, iterator->count);
                    unsigned long remaining = iterator->count - 1;
                    iterator->count = remaining;
                    if (remaining == 0)
                    {
                        m_buckets.erase(iterator);
                    }
                    break;
                }
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- reverse engineering */

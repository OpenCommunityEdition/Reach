#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
/* ---------- headers */

#include "omaha\interface\components\multiplayer_map_variant_bucket_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\language.h"
#include "omaha\game\variant_definitions.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\main\levels.h"
#include "omaha\networking\logic\network_lsp_dlc.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\multiplayer_map_variant_bucket_data_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_multiplayer_map_variant_bucket_data_component_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_multiplayer_map_variant_bucket_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_multiplayer_map_variant_bucket_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_multiplayer_map_variant_bucket_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_multiplayer_map_variant_bucket_data_component::set_controller_index>,
    },
    {
        { 0x000E0160, _cui_property_type_long, 2, &g_content_controller_state_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_multiplayer_map_variant_bucket_data_component,
            c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count>,
            &c_multiplayer_map_variant_bucket_data_component::get_controller_content_state>,
        0,
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_multiplayer_map_variant_bucket_data_component,
            bool,
            &c_multiplayer_map_variant_bucket_data_component::is_busy>,
        0,
    },
    {
        { 0x000E0059, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_multiplayer_map_variant_bucket_data_component,
            long,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_count>,
        0,
    },
    {
        { 0x000E0060, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_multiplayer_map_variant_bucket_data_component,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_multiplayer_map_variant_bucket_data_component,
            long,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_count,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_map_id>,
        0,
    },
    {
        { 0x000E005B, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<
            c_multiplayer_map_variant_bucket_data_component,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_multiplayer_map_variant_bucket_data_component,
            bool,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_count,
            &c_multiplayer_map_variant_bucket_data_component::is_bucket_dlc>,
        0,
    },
    {
        { 0x000E0061, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_multiplayer_map_variant_bucket_data_component,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_multiplayer_map_variant_bucket_data_component,
            wchar_t const *,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_count,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_name>,
        0,
    },
    {
        { 0x000E005A, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_multiplayer_map_variant_bucket_data_component,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_multiplayer_map_variant_bucket_data_component,
            wchar_t const *,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_count,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_description>,
        0,
    },
    {
        { 0x000E005F, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_multiplayer_map_variant_bucket_data_component,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_multiplayer_map_variant_bucket_data_component,
            unsigned long,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_count,
            &c_multiplayer_map_variant_bucket_data_component::get_bucket_item_count>,
        0,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_multiplayer_map_variant_bucket_data_component>::g_instance =
{
    0,
    0x001000C4,
    9,
    cui_component_create<c_multiplayer_map_variant_bucket_data_component>,
    0,
    cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_multiplayer_map_variant_bucket_data_component>::g_instance(
    g_multiplayer_map_variant_bucket_data_component_properties,
    NUMBEROF(g_multiplayer_map_variant_bucket_data_component_properties));

/* ---------- public code */

c_multiplayer_map_variant_bucket_data_component::c_enumerate_mvar_file_async::c_enumerate_mvar_file_async(
    c_cui_static_vector<s_bucket, k_max_bucket_count> * buckets) :
    m_buckets(buckets),
    m_load_task()
{
}

c_multiplayer_map_variant_bucket_data_component::c_enumerate_mvar_file_async::c_enumerate_mvar_file_async(
    c_enumerate_mvar_file_async const & other) :
    m_buckets(other.m_buckets),
    m_load_task()
{
}

c_multiplayer_map_variant_bucket_data_component::c_enumerate_mvar_file_async::~c_enumerate_mvar_file_async(void)
{
}

e_async_pending_bool c_multiplayer_map_variant_bucket_data_component::c_enumerate_mvar_file_async::update(
    s_file_reference * file_reference,
    c_synchronized_int32 * cancel)
{
    assert_tag_debug_untracked_jul_11_2011(180, file_reference);
    e_async_pending_bool result = m_load_task.update(file_reference, cancel);
    if (result == _async_pending_bool_true)
    {
        c_map_variant const & map_variant = m_load_task.get_map_variant();
        {
            s_bucket * bucket = find_bucket_by_map_id(m_buckets->begin(), m_buckets->end(), map_variant.get_map_id());
            if (bucket != m_buckets->end())
            {
                ++bucket->built_in_count;
            }
        }
    }
    return result;
}

bool c_multiplayer_map_variant_bucket_data_component::s_on_enumerate_content::operator()(
    s_content_enumeration_result const * enumeration_result)
{
    assert_tag_debug_untracked_jul_11_2011(204, enumeration_result);
    data->on_enumerate_content(*enumeration_result);
    return true;
}

c_multiplayer_map_variant_bucket_data_component::c_content_change_listener::c_content_change_listener(void) :
    c_ui_content_change_listener(),
    m_bucket_data(0)
{
}

void c_multiplayer_map_variant_bucket_data_component::c_content_change_listener::set_bucket_data(
    c_multiplayer_map_variant_bucket_data_component * bucket_data)
{
    m_bucket_data = bucket_data;
}

void c_multiplayer_map_variant_bucket_data_component::c_content_change_listener::handle_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_bucket_data != 0)
    {
        m_bucket_data->handle_content_addition(controller_index, enumeration_result);
    }
}

void c_multiplayer_map_variant_bucket_data_component::c_content_change_listener::handle_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_bucket_data != 0)
    {
        m_bucket_data->handle_content_deletion(controller_index, enumeration_result);
    }
}

c_multiplayer_map_variant_bucket_data_component::s_bucket::s_bucket(
    e_map_id map_id_,
    wchar_t const * name_,
    wchar_t const * description_) :
    map_id(map_id_),
    name(name_),
    description(description_),
    built_in_count(1),
    content_item_count(0),
    is_dlc(false)
{
}

c_multiplayer_map_variant_bucket_data_component::s_bucket::s_bucket(
    e_map_id map_id_,
    wchar_t const * name_,
    wchar_t const * description_,
    bool is_dlc_) :
    map_id(map_id_),
    name(name_),
    description(description_),
    built_in_count(1),
    content_item_count(0),
    is_dlc(is_dlc_)
{
}

c_multiplayer_map_variant_bucket_data_component::c_multiplayer_map_variant_bucket_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_multiplayer_map_variant_bucket_data_component>::get(),
        c_cui_class_property_table<c_multiplayer_map_variant_bucket_data_component>::get_instance()),
    m_state(g_mvar_files_enabled ? _state_enumerate_mvar_files : _state_enumerate_tag_mvars),
    m_controller_index(k_no_controller),
    m_enumerating_controller_index(k_no_controller),
    m_controller_content_state(_content_controller_state_none),
    m_buckets(),
    m_mvar_file_enumeration(),
    m_enumerator(),
    m_content_change_listener()
{
    m_content_change_listener.set_bucket_data(this);
    add_default_buckets();
    sort_buckets_by_name(m_buckets.begin(), m_buckets.end());
}

c_multiplayer_map_variant_bucket_data_component::~c_multiplayer_map_variant_bucket_data_component(void)
{
    if (m_mvar_file_enumeration.task.is_busy())
    {
        m_mvar_file_enumeration.cancel.set(1);
        m_mvar_file_enumeration.task.yield_until_done();
    }
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_multiplayer_map_variant_bucket_data_component::get_controller_index(void) const
{
    return m_controller_index;
}

void c_multiplayer_map_variant_bucket_data_component::set_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
{
    m_controller_index = controller_index;
}

c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count> c_multiplayer_map_variant_bucket_data_component::get_controller_content_state(void) const
{
    return m_controller_content_state;
}

bool c_multiplayer_map_variant_bucket_data_component::is_busy(void) const
{
    return m_state == _state_enumerate_tag_mvars
        || m_state == _state_enumerate_mvar_files
        || (m_state == _state_enumerate_content_items && m_enumerator.is_busy());
}

long c_multiplayer_map_variant_bucket_data_component::get_bucket_count(void) const
{
    return m_buckets.size();
}

long c_multiplayer_map_variant_bucket_data_component::get_bucket_map_id(long bucket_index) const
{
    return m_buckets[bucket_index].map_id;
}

bool c_multiplayer_map_variant_bucket_data_component::is_bucket_dlc(long bucket_index) const
{
    return m_buckets[bucket_index].is_dlc;
}

wchar_t const * c_multiplayer_map_variant_bucket_data_component::get_bucket_name(long bucket_index) const
{
    return m_buckets[bucket_index].name.get_string();
}

wchar_t const * c_multiplayer_map_variant_bucket_data_component::get_bucket_description(long bucket_index) const
{
    return m_buckets[bucket_index].description.get_string();
}

unsigned long c_multiplayer_map_variant_bucket_data_component::get_bucket_item_count(long bucket_index) const
{
    return m_buckets[bucket_index].get_total_count();
}

/* ---------- private code */

void c_multiplayer_map_variant_bucket_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (m_state == _state_enumerate_tag_mvars)
    {
        update_enumerate_tag_mvars();
    }
    else if (m_state == _state_enumerate_mvar_files)
    {
        update_enumerate_mvar_files();
    }
    else if (m_state == _state_enumerate_content_items)
    {
        update_enumerate_content_items();
    }
}

c_multiplayer_map_variant_bucket_data_component::s_bucket * c_multiplayer_map_variant_bucket_data_component::find_bucket_by_map_id(
    s_bucket * begin,
    s_bucket * end,
    e_map_id map_id)
{
    s_bucket * result = end;
    for (s_bucket * iterator = begin; iterator != end; ++iterator)
    {
        if (iterator->map_id == map_id)
        {
            result = iterator;
            break;
        }
    }
    return result;
}

bool c_multiplayer_map_variant_bucket_data_component::compare_bucket_sort_by_name(
    void const * left,
    void const * right,
    void const * data)
{
    s_bucket const * left_bucket = static_cast<s_bucket const *>(left);
    s_bucket const * right_bucket = static_cast<s_bucket const *>(right);
    return ustrcmp(left_bucket->name.get_string(), right_bucket->name.get_string()) > 0;
}

void c_multiplayer_map_variant_bucket_data_component::sort_buckets_by_name(
    s_bucket * begin,
    s_bucket * end)
{
    assert_tag_debug_untracked_jul_11_2011(349, end >= begin);
    unsigned int count = end - begin;
    if (count != 0)
    {
        qsort_elements(begin, count, sizeof(s_bucket), &compare_bucket_sort_by_name, 0);
    }
}

void c_multiplayer_map_variant_bucket_data_component::add_default_buckets(void)
{
    e_map_id map_ids[k_max_bucket_count];
    long map_count = k_max_bucket_count;
    e_language language = get_current_language();
    levels_get_multiplayer_map_ids(map_ids, &map_count);
    for (long map_index = 0; map_index < map_count; ++map_index)
    {
        e_map_id map_id = map_ids[map_index];
        s_level_datum level_datum;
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
            long map_index;
            if (network_lsp_dlc_get_manifest_map_pack_data(map_pack_index, &map_pack))
            {
                s_level_datum level_datum;
                for (map_index = 0; map_index < map_pack.map_count; ++map_index)
                {
                    e_map_id map_id = map_pack.map_ids[map_index];
                    s_network_lsp_dlc_map dlc_map;
                    if (!levels_try_and_get_multiplayer_map(map_id, &level_datum) &&
                        network_lsp_dlc_get_map_data(map_id, &dlc_map) &&
                        dlc_map.map_type == 2)
                    {
                        m_buckets.push_back(s_bucket(map_id, dlc_map.names[language], dlc_map.descriptions[language], true));
                    }
                }
            }
        }
    }
}

void c_multiplayer_map_variant_bucket_data_component::update_enumerate_tag_mvars(void)
{
    s_variant_globals_definition const * variant_globals = variant_globals_try_and_get();
    if (variant_globals != 0)
    {
        for (long index = 0; index < variant_globals->map_variants.count; ++index)
        {
            s_single_variant_definition const * variant =
                static_cast<s_single_variant_definition const *>(tag_block_get_element_with_size(&variant_globals->map_variants, index, sizeof(s_single_variant_definition)));
            c_content_item_metadata metadata;
            if (variant->get_metadata(&metadata))
            {
                s_bucket * bucket = find_bucket_by_map_id(m_buckets.begin(), m_buckets.end(), static_cast<e_map_id>(metadata.general.map_id));
                if (bucket != m_buckets.end())
                {
                    ++bucket->built_in_count;
                }
            }
        }
    }
    m_state = _state_enumerate_content_items;
}

void c_multiplayer_map_variant_bucket_data_component::update_enumerate_mvar_files(void)
{
    if (!m_mvar_file_enumeration.task.is_valid())
    {
        c_enumerate_mvar_file_async enumerate_task(&m_buckets);
        m_mvar_file_enumeration.task_data.construct(&enumerate_task);
        file_reference_create_from_path(&m_mvar_file_enumeration.directory, k_shipping_map_variants_directory, true);
        if (!c_find_files_async<c_enumerate_mvar_file_async>::submit(
            m_mvar_file_enumeration.task_data.get(),
            0,
            &m_mvar_file_enumeration.directory,
            k_shipping_map_variants_search_spec,
            &m_mvar_file_enumeration.cancel,
            &m_mvar_file_enumeration.task))
        {
            m_mvar_file_enumeration.task_data.destruct();
            generate_event(_event_error, "cui:multiplayer_map_variant_bucket_data_component: failed to submit .mvar file enumeration task");
        }
    }
    else if (m_mvar_file_enumeration.task.is_complete())
    {
        m_mvar_file_enumeration.task.reset();
        m_mvar_file_enumeration.task_data.destruct();
        m_state = _state_enumerate_content_items;
    }
}

void c_multiplayer_map_variant_bucket_data_component::update_enumerate_content_items(void)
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
        for (s_bucket * iterator = m_buckets.begin(); iterator != m_buckets.end(); ++iterator)
        {
            iterator->content_item_count = 0;
        }
        m_enumerator.reset();
    }

    if (!m_enumerator.is_busy() &&
        !m_enumerator.is_complete() &&
        VALID_CONTROLLER(m_controller_index) &&
        controller_content_state == _content_controller_state_ready)
    {
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types;
        types.set(_content_item_type_map_variant, true);
        m_enumerator.start(m_controller_index, types);
    }

    m_enumerator.update(s_on_enumerate_content(this));
}

void c_multiplayer_map_variant_bucket_data_component::on_enumerate_content(
    s_content_enumeration_result const & enumeration_result)
{
    if (enumeration_result.mini_metadata.map_id != -1)
    {
        s_bucket * bucket = find_bucket_by_map_id(
            m_buckets.begin(),
            m_buckets.end(),
            static_cast<e_map_id>(enumeration_result.mini_metadata.map_id));
        if (bucket != m_buckets.end())
        {
            ++bucket->content_item_count;
        }
    }
}

void c_multiplayer_map_variant_bucket_data_component::handle_content_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_state == _state_enumerate_content_items &&
        controller_index == m_controller_index &&
        !m_enumerator.is_busy() &&
        enumeration_result.mini_metadata.type == _content_item_type_map_variant &&
        enumeration_result.mini_metadata.map_id != -1)
    {
        on_enumerate_content(enumeration_result);
    }
}

void c_multiplayer_map_variant_bucket_data_component::handle_content_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_state == _state_enumerate_content_items &&
        controller_index == m_controller_index &&
        !m_enumerator.is_busy() &&
        enumeration_result.mini_metadata.type == _content_item_type_map_variant &&
        enumeration_result.mini_metadata.map_id != -1)
    {
        for (s_bucket * bucket_iterator = m_buckets.begin(); bucket_iterator != m_buckets.end(); ++bucket_iterator)
        {
            if (bucket_iterator->map_id == enumeration_result.mini_metadata.map_id)
            {
                assert_tag_debug_untracked_jul_11_2011(603, bucket_iterator->content_item_count);
                --bucket_iterator->content_item_count;
                if (bucket_iterator->get_total_count() == 0)
                {
                    m_buckets.erase(bucket_iterator);
                }
                break;
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

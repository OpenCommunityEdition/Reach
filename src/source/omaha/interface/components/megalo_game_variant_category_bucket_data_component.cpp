/* ---------- headers */

#include "omaha\interface\components\megalo_game_variant_category_bucket_data_component.h"

#include "blamlib\megalogamengine.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game_engine_sandbox_traits.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_options.h"
#include "omaha\game\variant_definitions.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\megalo_game_variant_category_bucket_data_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_megalo_game_variant_category_bucket_data_component_properties[] =
{
    {
        {
            0x000E05AC,
            _cui_property_type_bool,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_megalo_game_variant_category_bucket_data_component,
            bool,
            &c_megalo_game_variant_category_bucket_data_component::get_show_built_ins>,
        cui_set_scalar_property_by_value<
            c_megalo_game_variant_category_bucket_data_component,
            bool,
            &c_megalo_game_variant_category_bucket_data_component::set_show_built_ins>,
    },
    {
        {
            0x000E017E,
            _cui_property_type_long,
            3,
            &g_controller_index_enum_table,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_megalo_game_variant_category_bucket_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_megalo_game_variant_category_bucket_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_megalo_game_variant_category_bucket_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_megalo_game_variant_category_bucket_data_component::set_controller_index>,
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
            c_megalo_game_variant_category_bucket_data_component,
            c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver>,
            &c_megalo_game_variant_category_bucket_data_component::get_controller_content_state>,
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
            c_megalo_game_variant_category_bucket_data_component,
            bool,
            &c_megalo_game_variant_category_bucket_data_component::is_busy>,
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
            c_megalo_game_variant_category_bucket_data_component,
            long,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_count>,
        0,
    },
    {
        {
            0x000E0058,
            _cui_property_type_long,
            2,
            0,
        },
        cui_object_component_get_property_element_count<
            c_megalo_game_variant_category_bucket_data_component,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_megalo_game_variant_category_bucket_data_component,
            char,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_count,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_category_index>,
        0,
    },
    {
        {
            0x000E005E,
            _cui_property_type_long,
            2,
            0,
        },
        cui_object_component_get_property_element_count<
            c_megalo_game_variant_category_bucket_data_component,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_megalo_game_variant_category_bucket_data_component,
            char,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_count,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_icon_index>,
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
            c_megalo_game_variant_category_bucket_data_component,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_megalo_game_variant_category_bucket_data_component,
            wchar_t const *,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_count,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_name>,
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
            c_megalo_game_variant_category_bucket_data_component,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_megalo_game_variant_category_bucket_data_component,
            unsigned long,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_count,
            &c_megalo_game_variant_category_bucket_data_component::get_bucket_item_count>,
        0,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_megalo_game_variant_category_bucket_data_component>::g_instance(
    g_megalo_game_variant_category_bucket_data_component_properties,
    NUMBEROF(g_megalo_game_variant_category_bucket_data_component_properties));

static c_cui_component * (*s_force_instantiate_create)(void) = &cui_component_create<c_megalo_game_variant_category_bucket_data_component>;

/* ---------- public code */

c_megalo_game_variant_category_bucket_data_component::c_bucket c_megalo_game_variant_category_bucket_data_component::c_bucket::make_built_in(
    char category_index,
    char icon_index,
    wchar_t const * name)
{
    return c_bucket(category_index, icon_index, name, true, s_content_item_platform_handle(), 1, 0);
}

c_megalo_game_variant_category_bucket_data_component::c_bucket c_megalo_game_variant_category_bucket_data_component::c_bucket::make_content(
    char category_index,
    char icon_index,
    wchar_t const * name,
    s_content_item_platform_handle const & content_item_platform_handle)
{
    return c_bucket(category_index, icon_index, name, false, content_item_platform_handle, 0, 1);
}

c_megalo_game_variant_category_bucket_data_component::c_bucket::c_bucket(
    char category_index,
    char icon_index,
    wchar_t const * name,
    bool name_valid,
    s_content_item_platform_handle const & content_item_platform_handle,
    unsigned long built_in_count,
    unsigned long content_item_count) :
    m_category_index(category_index),
    m_icon_index(icon_index),
    m_name(name),
    m_name_valid(name_valid),
    m_content_item_platform_handle(content_item_platform_handle),
    m_built_in_count(built_in_count),
    m_content_item_count(content_item_count)
{
}

char c_megalo_game_variant_category_bucket_data_component::c_bucket::get_category_index(void) const
{
    return m_category_index;
}

char c_megalo_game_variant_category_bucket_data_component::c_bucket::get_icon_index(void) const
{
    return m_icon_index;
}

wchar_t const * c_megalo_game_variant_category_bucket_data_component::c_bucket::get_name(void) const
{
    return m_name.get_string();
}

bool c_megalo_game_variant_category_bucket_data_component::c_bucket::is_name_valid(void) const
{
    return m_name_valid;
}

void c_megalo_game_variant_category_bucket_data_component::c_bucket::set_name_valid(bool name_valid)
{
    m_name_valid = name_valid;
}

s_content_item_platform_handle const & c_megalo_game_variant_category_bucket_data_component::c_bucket::get_content_item_platform_handle(void) const
{
    return m_content_item_platform_handle;
}

unsigned long c_megalo_game_variant_category_bucket_data_component::c_bucket::get_total_count(void) const
{
    return m_built_in_count + m_content_item_count;
}

void c_megalo_game_variant_category_bucket_data_component::c_bucket::increment_built_in_count(void)
{
    ++m_built_in_count;
}

void c_megalo_game_variant_category_bucket_data_component::c_bucket::increment_content_item_count(void)
{
    ++m_content_item_count;
}

void c_megalo_game_variant_category_bucket_data_component::c_bucket::decrement_content_item_count(void)
{
    --m_content_item_count;
}

void c_megalo_game_variant_category_bucket_data_component::c_bucket::clear_content_item_count(void)
{
    m_content_item_count = 0;
}

c_megalo_game_variant_category_bucket_data_component::c_enumerate_mglo_file_async::c_enumerate_mglo_file_async(
    c_cui_static_vector<c_bucket, 32> * buckets) :
    m_buckets(buckets),
    m_load_task()
{
}

c_megalo_game_variant_category_bucket_data_component::c_enumerate_mglo_file_async::~c_enumerate_mglo_file_async(void)
{
}

e_async_pending_bool c_megalo_game_variant_category_bucket_data_component::c_enumerate_mglo_file_async::update(
    s_file_reference * file_reference,
    c_synchronized_int32 * cancel)
{
    assert_tag_debug_untracked_jul_11_2011(232, file_reference);
    e_async_pending_bool result = m_load_task.update(file_reference, cancel);
    if (result == _async_pending_bool_true)
    {
        c_game_engine_custom_variant const * custom_variant = m_load_task.get_game_variant().get_custom_variant();
        char category_index = static_cast<char>(custom_variant->get_category_index());
        {
            c_bucket * bucket = find_bucket_by_category_index(m_buckets->begin(), m_buckets->end(), category_index);
            if (bucket != m_buckets->end())
            {
                bucket->increment_built_in_count();
            }
            else
            {
                c_static_wchar_string<32> category_name;
                utf8_string_to_wchar_string(custom_variant->get_category_name(), category_name.get_buffer(), 32, 0);
                if (category_name.length() == 0)
                {
                    s_static_string<256> filename;
                    file_reference_get_filename(file_reference, filename.get_buffer(), 256);
                    s_static_string<256> formatted;
                    formatted.print("### %s ###", filename.get_string());
                    ascii_string_to_wchar_string(formatted.get_string(), category_name.get_buffer(), 32, 0);
                }
                m_buckets->push_back(c_bucket::make_built_in(
                    category_index,
                    static_cast<char>(custom_variant->get_engine_icon_index()),
                    category_name.get_string()));
            }
        }
    }
    return result;
}

bool c_megalo_game_variant_category_bucket_data_component::s_on_enumerate_content::operator()(
    s_content_enumeration_result const * enumeration_result)
{
    assert_tag_debug_untracked_jul_11_2011(279, enumeration_result);
    m_bucket_data->on_enumerate_content(*enumeration_result);
    return true;
}

c_megalo_game_variant_category_bucket_data_component::c_content_change_listener::c_content_change_listener(void) :
    c_ui_content_change_listener(),
    m_bucket_data(0)
{
}

void c_megalo_game_variant_category_bucket_data_component::c_content_change_listener::handle_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_bucket_data != 0)
    {
        m_bucket_data->handle_content_addition(controller_index, enumeration_result);
    }
}

void c_megalo_game_variant_category_bucket_data_component::c_content_change_listener::handle_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_bucket_data != 0)
    {
        m_bucket_data->handle_content_deletion(controller_index, enumeration_result);
    }
}

void c_megalo_game_variant_category_bucket_data_component::c_content_change_listener::set_bucket_data(
    c_megalo_game_variant_category_bucket_data_component * bucket_data)
{
    m_bucket_data = bucket_data;
}

c_megalo_game_variant_category_bucket_data_component::c_megalo_game_variant_category_bucket_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_megalo_game_variant_category_bucket_data_component>::get(),
        c_cui_class_property_table<c_megalo_game_variant_category_bucket_data_component>::get_instance()),
    m_show_built_ins(true),
    m_state(g_mglo_files_enabled ? _state_enumerate_mglo_files : _state_enumerate_tag_mglos),
    m_controller_index(k_no_controller),
    m_enumerating_controller_index(k_no_controller),
    m_controller_content_state(_content_controller_state_none),
    m_buckets(),
    m_default_name(),
    m_mglo_file_enumeration(),
    m_built_in_bucket_count(0),
    m_enumerator(),
    m_content_change_listener(),
    m_mglo_loading()
{
    m_content_change_listener.set_bucket_data(this);
}

c_megalo_game_variant_category_bucket_data_component::~c_megalo_game_variant_category_bucket_data_component(void)
{
    if (m_mglo_file_enumeration.async_task.is_busy())
    {
        m_mglo_file_enumeration.cancel.set(1);
        m_mglo_file_enumeration.async_task.yield_until_done();
    }
    if (m_mglo_loading.async_task.is_busy())
    {
        m_mglo_loading.cancel.set(1);
        m_mglo_loading.async_task.yield_until_done();
    }
}

bool c_megalo_game_variant_category_bucket_data_component::get_show_built_ins(void) const
{
    return m_show_built_ins;
}

void c_megalo_game_variant_category_bucket_data_component::set_show_built_ins(bool show_built_ins)
{
    m_show_built_ins = show_built_ins;
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>
c_megalo_game_variant_category_bucket_data_component::get_controller_index(void) const
{
    return c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>(m_controller_index);
}

void c_megalo_game_variant_category_bucket_data_component::set_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index)
{
    m_controller_index = controller_index;
}

c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver>
c_megalo_game_variant_category_bucket_data_component::get_controller_content_state(void) const
{
    return c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver>(m_controller_content_state);
}

bool c_megalo_game_variant_category_bucket_data_component::is_busy(void) const
{
    return m_state == _state_enumerate_tag_mglos
        || m_state == _state_enumerate_mglo_files
        || (m_state == _state_enumerate_content_items && m_enumerator.is_busy());
}

long c_megalo_game_variant_category_bucket_data_component::get_bucket_count(void) const
{
    long count = 0;
    if (m_state == _state_enumerate_content_items)
    {
        count = m_enumerator.is_busy()
            ? m_built_in_bucket_count
            : static_cast<long>(m_buckets.size());
    }
    return count;
}

char c_megalo_game_variant_category_bucket_data_component::get_bucket_category_index(long bucket_index) const
{
    return m_buckets[bucket_index].get_category_index();
}

char c_megalo_game_variant_category_bucket_data_component::get_bucket_icon_index(long bucket_index) const
{
    return m_buckets[bucket_index].get_icon_index();
}

wchar_t const * c_megalo_game_variant_category_bucket_data_component::get_bucket_name(long bucket_index) const
{
    return m_buckets[bucket_index].get_name();
}

unsigned long c_megalo_game_variant_category_bucket_data_component::get_bucket_item_count(long bucket_index) const
{
    return m_buckets[bucket_index].get_total_count();
}

void c_megalo_game_variant_category_bucket_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (m_default_name.length() == 0)
    {
        update_context->evaluate_string(this, 312, m_default_name.get_buffer(), 32);
    }
    if (m_state == _state_enumerate_tag_mglos || m_state == _state_enumerate_mglo_files)
    {
        if (m_show_built_ins)
        {
            if (!is_initialized() && user_interface_squad_get_ui_game_mode() == _gui_game_mode_map_editor_lobby)
            {
                add_sandbox_bucket();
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

bool c_megalo_game_variant_category_bucket_data_component::compare_bucket_sort_by_name(
    void const * left,
    void const * right,
    void const * data)
{
    c_bucket const * left_bucket = static_cast<c_bucket const *>(left);
    c_bucket const * right_bucket = static_cast<c_bucket const *>(right);
    return ustrncmp(left_bucket->get_name(), right_bucket->get_name(), 32) > 0;
}

void c_megalo_game_variant_category_bucket_data_component::sort_buckets_by_name(c_bucket * begin, c_bucket * end)
{
    assert_tag_debug_untracked_jul_11_2011(413, end >= begin);
    unsigned int count = end - begin;
    if (count != 0)
    {
        qsort_elements(begin, count, sizeof(c_bucket), &compare_bucket_sort_by_name, 0);
    }
}

c_megalo_game_variant_category_bucket_data_component::c_bucket *
c_megalo_game_variant_category_bucket_data_component::find_bucket_by_category_index(
    c_bucket * begin,
    c_bucket * end,
    char category_index)
{
    c_bucket * result = end;
    for (c_bucket * bucket = begin; bucket != end; ++bucket)
    {
        if (bucket->get_category_index() == category_index)
        {
            result = bucket;
            break;
        }
    }
    return result;
}

void c_megalo_game_variant_category_bucket_data_component::add_sandbox_bucket(void)
{
    s_game_engine_settings_definition const * settings = game_engine_settings_try_and_get();
    if (settings != 0 && settings->sandbox_variants.count != 0)
    {
        s_game_engine_sandbox_variant_definition const * sandbox_definition =
            static_cast<s_game_engine_sandbox_variant_definition const *>(
                tag_block_get_element_with_size(&settings->sandbox_variants, 0, sizeof(s_game_engine_sandbox_variant_definition)));
        {
            c_static_wchar_string<1024> name;
            game_engine_get_string(sandbox_definition->name, &name);
            m_buckets.push_back(c_bucket::make_built_in(32, 38, name.get_string()));
        }
    }
}

void c_megalo_game_variant_category_bucket_data_component::update_enumerate_tag_mglos(void)
{
    s_variant_globals_definition const * variant_globals = variant_globals_try_and_get();
    if (variant_globals != 0)
    {
        for (long index = 0; index < variant_globals->game_variants.count; ++index)
        {
            s_single_variant_definition const * variant =
                static_cast<s_single_variant_definition const *>(
                    tag_block_get_element_with_size(&variant_globals->game_variants, index, sizeof(s_single_variant_definition)));
            c_game_variant game_variant;
            if (variant_definition_decode_custom_game_variant(variant, &game_variant))
            {
                c_game_engine_custom_variant const * custom_variant = game_variant.get_custom_variant();
                char category_index = static_cast<char>(custom_variant->get_category_index());
                {
                    c_bucket * bucket = find_bucket_by_category_index(m_buckets.begin(), m_buckets.end(), category_index);
                    if (bucket != m_buckets.end())
                    {
                        bucket->increment_built_in_count();
                    }
                    else
                    {
                        c_static_wchar_string<32> category_name;
                        utf8_string_to_wchar_string(custom_variant->get_category_name(), category_name.get_buffer(), 32, 0);
                        if (category_name.length() == 0)
                        {
                            s_static_string<256> formatted;
                            formatted.print("### %s ###", reinterpret_cast<s_static_string<256> const *>(variant->filename)->get_string());
                            ascii_string_to_wchar_string(formatted.get_string(), category_name.get_buffer(), 32, 0);
                        }
                        m_buckets.push_back(c_bucket::make_built_in(
                            category_index,
                            static_cast<char>(custom_variant->get_engine_icon_index()),
                            category_name.get_string()));
                    }
                }
            }
            else
            {
                generate_event(_event_error, "cui:megalo_game_variant_category_bucket_data: failed to decode game variant %d", index);
            }
        }
    }
    sort_buckets_by_name(m_buckets.begin(), m_buckets.end());
    m_built_in_bucket_count = static_cast<long>(m_buckets.size());
    m_state = _state_enumerate_content_items;
}

void c_megalo_game_variant_category_bucket_data_component::update_enumerate_mglo_files(void)
{
    if (!m_mglo_file_enumeration.async_task.is_valid())
    {
        c_enumerate_mglo_file_async enumerate_task(&m_buckets);
        file_reference_create_from_path(&m_mglo_file_enumeration.directory_reference, k_megalogamengine_directory, true);
        m_mglo_file_enumeration.task.construct(&enumerate_task);
        if (!c_find_files_async<c_enumerate_mglo_file_async>::submit(
            m_mglo_file_enumeration.task.get(),
            0,
            &m_mglo_file_enumeration.directory_reference,
            "*.mglo",
            &m_mglo_file_enumeration.cancel,
            &m_mglo_file_enumeration.async_task))
        {
            m_mglo_file_enumeration.task.destruct();
        }
    }
    else if (m_mglo_file_enumeration.async_task.is_complete())
    {
        m_mglo_file_enumeration.async_task.reset();
        m_mglo_file_enumeration.task.destruct();
        for (c_bucket * bucket = m_buckets.begin(); bucket != m_buckets.end(); ++bucket)
        {
            if (!bucket->is_name_valid())
            {
                bucket->set_name(m_default_name.get_string());
            }
        }
        sort_buckets_by_name(m_buckets.begin(), m_buckets.end());
        m_built_in_bucket_count = static_cast<long>(m_buckets.size());
        m_state = _state_enumerate_content_items;
    }
}

void c_megalo_game_variant_category_bucket_data_component::update_enumerate_content_items(void)
{
    e_content_controller_state controller_state = VALID_CONTROLLER(m_controller_index)
        ? content_get_controller_state(m_controller_index)
        : _content_controller_state_none;

    if (m_controller_index != m_enumerating_controller_index || controller_state != m_controller_content_state)
    {
        m_enumerating_controller_index = m_controller_index;
        m_controller_content_state = controller_state;
        if (m_mglo_loading.async_task.is_busy())
        {
            m_mglo_loading.cancel.set(1);
        }
        c_bucket * bucket = m_buckets.begin();
        while (bucket != m_buckets.end())
        {
            bucket->clear_content_item_count();
            if (bucket->get_total_count() == 0)
            {
                bucket = m_buckets.erase(bucket);
            }
            else
            {
                ++bucket;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(605, m_buckets.size() == m_built_in_bucket_count);
        m_enumerator.reset();
    }

    if (!m_enumerator.is_busy() &&
        !m_enumerator.is_complete() &&
        VALID_CONTROLLER(m_controller_index) &&
        controller_state == _content_controller_state_ready)
    {
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types;
        types.set(_content_item_type_game_variant, true);
        m_enumerator.start(m_controller_index, types);
    }

    if (m_enumerator.update(s_on_enumerate_content(this)))
    {
        sort_buckets_by_name(m_buckets.begin() + m_built_in_bucket_count, m_buckets.end());
    }

    if (VALID_CONTROLLER(m_controller_index))
    {
        if (!m_mglo_loading.async_task.is_valid())
        {
            c_bucket * target_bucket = 0;
            for (c_bucket * bucket = m_buckets.begin(); bucket != m_buckets.end(); ++bucket)
            {
                if (!bucket->is_name_valid() && bucket->get_content_item_platform_handle().is_valid())
                {
                    target_bucket = bucket;
                    break;
                }
            }
            if (target_bucket != 0)
            {
                m_mglo_loading.platform_handle = target_bucket->get_content_item_platform_handle();
                c_saved_game_file_load_buffer_from_content_item_async load_buffer_task(
                    &m_mglo_loading.blf_file,
                    sizeof(m_mglo_loading.blf_file),
                    8192);
                m_mglo_loading.task.construct(
                    m_controller_index,
                    &m_mglo_loading.platform_handle,
                    c_flags<e_content_open_close_async_configuration_flag, unsigned char, k_content_open_close_async_configuration_flag_count>(),
                    &load_buffer_task);
                if (!c_content_open_close_item_async<c_saved_game_file_load_buffer_from_content_item_async>::submit(
                    m_mglo_loading.task.get(),
                    &m_mglo_loading.cancel,
                    &m_mglo_loading.async_task))
                {
                    m_mglo_loading.task.destruct();
                    generate_event(_event_error, "cui:megalo_game_variant_category_bucket_data: failed to submit load game variant BLF from content item task");
                }
            }
        }
        else if (m_mglo_loading.async_task.is_complete())
        {
            c_bucket * target_bucket = 0;
            for (c_bucket * bucket = m_buckets.begin(); bucket != m_buckets.end(); ++bucket)
            {
                if (bucket->get_content_item_platform_handle() == m_mglo_loading.platform_handle)
                {
                    target_bucket = bucket;
                    break;
                }
            }
            if (target_bucket != 0)
            {
                if (m_mglo_loading.async_task.get_result() != _async_pending_bool_false)
                {
                    if (m_mglo_loading.cancel.peek() == 0)
                    {
                        c_game_variant game_variant;
                        bool is_valid = false;
                        if (m_mglo_loading.blf_file.copy_to_and_validate(&game_variant, &is_valid) &&
                            is_valid &&
                            (game_variant.get_game_engine_index() == _game_engine_type_megalogamengine ||
                            game_variant.get_game_engine_index() == _game_engine_type_sandbox))
                        {
                            generate_event(
                                _event_message,
                                "cui:megalo_game_variant_category_bucket_data: successfully cracked content item for category name \"%s\"",
                                game_variant.get_custom_variant()->get_category_name());
                            c_static_wchar_string<32> category_name;
                            utf8_string_to_wchar_string(
                                game_variant.get_custom_variant()->get_category_name(),
                                category_name.get_buffer(),
                                32,
                                0);
                            target_bucket->set_name(category_name.length() != 0 ? category_name.get_string() : m_default_name.get_string());
                        }
                        else
                        {
                            generate_event(_event_error, "cui:megalo_game_variant_category_bucket_data: loaded a bogus variant");
                        }
                        target_bucket->set_name_valid(true);
                    }
                }
                else
                {
                    if (m_mglo_loading.cancel.peek() == 0)
                    {
                        target_bucket->set_name_valid(true);
                    }
                    generate_event(_event_error, "cui:megalo_game_variant_category_bucket_data: failed to crack content item for category name");
                }
            }
            m_mglo_loading.async_task.reset();
            m_mglo_loading.task.destruct();
        }
    }
}

void c_megalo_game_variant_category_bucket_data_component::on_enumerate_content(
    s_content_enumeration_result const & enumeration_result)
{
    if (*reinterpret_cast<c_content_item_game_engine_type const *>(
            reinterpret_cast<unsigned char const *>(&enumeration_result.mini_metadata) - (-0x02)) == _game_engine_type_megalogamengine)
    {
        c_bucket * bucket = find_bucket_by_category_index(m_buckets.begin(), m_buckets.end(), enumeration_result.mini_metadata.megalo_category_index);
        if (bucket != m_buckets.end())
        {
            bucket->increment_content_item_count();
        }
        else
        {
            m_buckets.push_back(c_bucket::make_content(
                enumeration_result.mini_metadata.megalo_category_index,
                enumeration_result.mini_metadata.game_engine_icon_index,
                m_default_name.get_string(),
                enumeration_result.platform_handle));
        }
    }
}

void c_megalo_game_variant_category_bucket_data_component::handle_content_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_state == _state_enumerate_content_items &&
        controller_index == m_controller_index &&
        !m_enumerator.is_busy() &&
        enumeration_result.mini_metadata.type == _content_item_type_game_variant)
    {
        on_enumerate_content(enumeration_result);
    }
}

void c_megalo_game_variant_category_bucket_data_component::handle_content_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_state == _state_enumerate_content_items &&
        controller_index == m_controller_index &&
        !m_enumerator.is_busy() &&
        enumeration_result.mini_metadata.type == _content_item_type_game_variant &&
        *reinterpret_cast<c_content_item_game_engine_type const *>(
            reinterpret_cast<unsigned char const *>(&enumeration_result.mini_metadata) - (-0x02)) == _game_engine_type_megalogamengine)
    {
        for (c_bucket * bucket = m_buckets.begin(); bucket != m_buckets.end(); ++bucket)
        {
            if (bucket->get_category_index() == enumeration_result.mini_metadata.megalo_category_index)
            {
                bucket->decrement_content_item_count();
                if (bucket->get_total_count() == 0)
                {
                    m_buckets.erase(bucket);
                }
                break;
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

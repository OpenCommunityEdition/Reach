/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\components\content_category_bucket_data_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- globals */

static s_cui_object_property_table_entry g_content_category_bucket_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_content_category_bucket_data_component,
            c_content_category_bucket_data_component::t_controller_index, &c_content_category_bucket_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<c_content_category_bucket_data_component,
            c_content_category_bucket_data_component::t_controller_index, &c_content_category_bucket_data_component::set_controller_index>
    },
    {
        { 0x000E0160, _cui_property_type_long, 2, &g_content_controller_state_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_content_category_bucket_data_component,
            c_content_category_bucket_data_component::t_controller_state, &c_content_category_bucket_data_component::get_controller_content_state>,
        0
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_content_category_bucket_data_component,
            bool, &c_content_category_bucket_data_component::is_busy>,
        0
    },
    {
        { 0x000E0059, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_content_category_bucket_data_component,
            long, &c_content_category_bucket_data_component::get_bucket_count>,
        0
    },
    {
        { 0x000E0057, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        cui_object_component_get_property_element_count<c_content_category_bucket_data_component, &c_content_category_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<c_content_category_bucket_data_component,
            c_content_category_bucket_data_component::t_item_category, &c_content_category_bucket_data_component::get_bucket_count,
            &c_content_category_bucket_data_component::get_bucket_category>,
        0
    },
    {
        { 0x000E005F, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_content_category_bucket_data_component, &c_content_category_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<c_content_category_bucket_data_component,
            unsigned long, &c_content_category_bucket_data_component::get_bucket_count,
            &c_content_category_bucket_data_component::get_bucket_item_count>,
        0
    },
    {
        { 0x000E056A, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_content_category_bucket_data_component,
            unsigned long, &c_content_category_bucket_data_component::get_screenshot_count>,
        0
    },
    {
        { 0x000E021D, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_content_category_bucket_data_component,
            unsigned long, &c_content_category_bucket_data_component::get_film_count>,
        0
    },
    {
        { 0x000E03CF, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_content_category_bucket_data_component,
            unsigned long, &c_content_category_bucket_data_component::get_map_variant_count>,
        0
    },
    {
        { 0x000E027C, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_content_category_bucket_data_component,
            unsigned long, &c_content_category_bucket_data_component::get_game_variant_count>,
        0
    }
};

s_cui_component_description const c_cui_class_component_description<c_content_category_bucket_data_component>::g_instance =
{
    0,
    0x00100028,
    9,
    cui_component_create<c_content_category_bucket_data_component>,
    0,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_content_category_bucket_data_component>::g_instance(
    c_cui_class_property_table<c_content_item_filter_component>::get_instance(),
    g_content_category_bucket_properties,
    sizeof(g_content_category_bucket_properties) / sizeof(g_content_category_bucket_properties[0]));

unsigned long c_content_category_bucket_data_component::* c_content_category_bucket_data_component::g_bucket_counts[] =
{
    &c_content_category_bucket_data_component::m_screenshot_count,
    &c_content_category_bucket_data_component::m_film_count,
    &c_content_category_bucket_data_component::m_map_variant_count,
    &c_content_category_bucket_data_component::m_game_variant_count
};

/* ---------- public code */

c_ui_content_enumerator::c_ui_content_enumerator(void) :
    m_state(_state_idle),
    m_controller_index(k_no_controller)
{
}

c_ui_content_enumerator::~c_ui_content_enumerator(void)
{
}

bool c_ui_content_enumerator::is_busy(void) const
{
    return m_state == _state_acquire_cache || m_state == _state_enumerate;
}

bool c_ui_content_enumerator::is_complete(void) const
{
    return m_state == _state_complete;
}

void c_ui_content_enumerator::reset(void)
{
    m_state = _state_idle;
    m_cache_ptr.reset();
    m_task_ptr.reset();
}

c_ui_content_cache_ptr::c_ui_content_cache_ptr(void) :
    m_cache(0)
{
}

c_ui_content_cache_ptr::~c_ui_content_cache_ptr(void)
{
    if (m_cache)
    {
        m_cache->release();
    }
}

void c_ui_content_cache_ptr::reset(void)
{
    c_ui_content_cache_ptr().swap(*this);
}

void c_ui_content_cache_ptr::swap(c_ui_content_cache_ptr & other)
{
    c_ui_content_cache * cache = m_cache;
    m_cache = other.m_cache;
    other.m_cache = cache;
}

c_ui_content_cache_ptr::operator t_safe_bool(void) const
{
    return m_cache ? &c_ui_content_cache_ptr::m_cache : 0;
}

c_ui_content_cache * c_ui_content_cache_ptr::operator->(void) const
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content.h"
    vassert_tag_debug_untracked_jul_11_2011(503, m_cache, "m_ptr");
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    return m_cache;
}

void c_ui_content_cache::release(void)
{
    assert_decomp(m_reference_count > 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content.h", 448);
    m_reference_count--;
}

c_ui_content_cache::t_enumeration_results const & c_ui_content_cache::get_enumeration_results(void) const
{
    return *reinterpret_cast<t_enumeration_results const *>(m_cache_storage + 0x14);
}

long c_ui_content_task_detail::get_reference_count(void) const
{
    return m_reference_count;
}

c_content_task * c_ui_content_task_detail::get_content_task(void) const
{
    return m_content_task;
}

c_content_category_bucket_data_component::c_content_category_bucket_data_component(void) :
    c_content_item_filter_component(
        c_cui_class_component_description<c_content_category_bucket_data_component>::get(),
        c_cui_class_property_table<c_content_category_bucket_data_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_previous_controller_index(k_no_controller),
    m_controller_content_state(_content_controller_state_invalid),
    m_screenshot_count(0),
    m_film_count(0),
    m_map_variant_count(0),
    m_game_variant_count(0)
{
    m_listener.set_data(this);
}

c_content_category_bucket_data_component::t_controller_index c_content_category_bucket_data_component::get_controller_index(void) const
{
    return t_controller_index(m_controller_index);
}

void c_content_category_bucket_data_component::set_controller_index(t_controller_index controller_index)
{
    m_controller_index = controller_index;
}

bool c_content_category_bucket_data_component::is_busy(void) const
{
    return m_enumerator.is_busy();
}

c_content_category_bucket_data_component::t_controller_state c_content_category_bucket_data_component::get_controller_content_state(void) const
{
    return t_controller_state(m_controller_content_state);
}

long c_content_category_bucket_data_component::get_bucket_count(void) const
{
    return sizeof(g_bucket_counts) / sizeof(g_bucket_counts[0]);
}

c_content_category_bucket_data_component::t_item_category c_content_category_bucket_data_component::get_bucket_category(long bucket_index) const
{
    assert_decomp(VALID_INDEX(bucket_index, get_bucket_count()), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_category_bucket_data_component.h", 109);
    return t_item_category(static_cast<e_content_item_category>(bucket_index));
}

unsigned long c_content_category_bucket_data_component::get_bucket_item_count(long bucket_index) const
{
    assert_decomp(VALID_INDEX(bucket_index, get_bucket_count()), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_category_bucket_data_component.h", 117);
    return this->*g_bucket_counts[bucket_index];
}

unsigned long c_content_category_bucket_data_component::get_screenshot_count(void) const
{
    return m_screenshot_count;
}

unsigned long c_content_category_bucket_data_component::get_film_count(void) const
{
    return m_film_count;
}

unsigned long c_content_category_bucket_data_component::get_map_variant_count(void) const
{
    return m_map_variant_count;
}

unsigned long c_content_category_bucket_data_component::get_game_variant_count(void) const
{
    return m_game_variant_count;
}

/* ---------- private code */

void c_content_category_bucket_data_component::do_update(c_cui_update_context * update_context)
{
    c_content_item_filter_component::do_update(update_context);
    e_content_controller_state controller_state = VALID_CONTROLLER(m_controller_index)
        ? content_get_controller_state(m_controller_index)
        : _content_controller_state_invalid;
    if (m_controller_index != m_previous_controller_index || controller_state != m_controller_content_state)
    {
        m_previous_controller_index = m_controller_index;
        m_controller_content_state = controller_state;
        m_screenshot_count = 0;
        m_film_count = 0;
        m_map_variant_count = 0;
        m_game_variant_count = 0;
        m_enumerator.reset();
    }
    if (!m_enumerator.is_busy() && !m_enumerator.is_complete() &&
        VALID_CONTROLLER(m_controller_index) && controller_state == _content_controller_state_ready)
    {
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types;
        types.set(_content_item_type_screenshot, true);
        types.set(_content_item_type_film, true);
        types.set(_content_item_type_film_clip, true);
        types.set(_content_item_type_map_variant, true);
        types.set(_content_item_type_game_variant, true);
        m_enumerator.start(m_controller_index, types);
    }
    m_enumerator.update(s_on_enumerate_content(this));
}

c_content_category_bucket_data_component::s_on_enumerate_content::s_on_enumerate_content(c_content_category_bucket_data_component * data) :
    m_data(data)
{
    assert_decomp(data, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_category_bucket_data_component.h", 25);
}

bool c_content_category_bucket_data_component::s_on_enumerate_content::operator()(s_content_enumeration_result const * enumeration_result)
{
    assert_decomp(enumeration_result, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\content_category_bucket_data_component.cpp", 181);
    m_data->on_enumerate_content(*enumeration_result);
    return true;
}

void c_content_category_bucket_data_component::on_enumerate_content(s_content_enumeration_result const & enumeration_result)
{
    e_content_item_category category = content_item_metadata_get_category(enumeration_result.mini_metadata.type);
    if (category != k_content_item_category_none && filter_mini_metadata(&enumeration_result.mini_metadata))
    {
        (this->*g_bucket_counts[category])++;
    }
}

void c_content_category_bucket_data_component::handle_content_addition(
    e_controller_index controller_index, s_content_enumeration_result const & enumeration_result)
{
    if (controller_index == m_controller_index && !m_enumerator.is_busy())
    {
        on_enumerate_content(enumeration_result);
    }
}

void c_content_category_bucket_data_component::handle_content_deletion(
    e_controller_index controller_index, s_content_enumeration_result const & enumeration_result)
{
    e_content_item_category category = content_item_metadata_get_category(enumeration_result.mini_metadata.type);
    if (controller_index == m_controller_index && !m_enumerator.is_busy() &&
        category != k_content_item_category_none && filter_mini_metadata(&enumeration_result.mini_metadata) &&
        (this->*g_bucket_counts[category]) != 0)
    {
        (this->*g_bucket_counts[category])--;
    }
}

c_content_category_bucket_data_component::c_content_change_listener::c_content_change_listener(void) :
    m_data(0)
{
}

void c_content_category_bucket_data_component::c_content_change_listener::set_data(c_content_category_bucket_data_component * data)
{
    m_data = data;
}

void c_content_category_bucket_data_component::c_content_change_listener::handle_addition(
    e_controller_index controller_index, s_content_enumeration_result const & enumeration_result)
{
    if (m_data)
    {
        m_data->handle_content_addition(controller_index, enumeration_result);
    }
}

void c_content_category_bucket_data_component::c_content_change_listener::handle_deletion(
    e_controller_index controller_index, s_content_enumeration_result const & enumeration_result)
{
    if (m_data)
    {
        m_data->handle_content_deletion(controller_index, enumeration_result);
    }
}

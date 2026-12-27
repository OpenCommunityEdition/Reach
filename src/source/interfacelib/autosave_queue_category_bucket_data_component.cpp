#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\autosave_queue_category_bucket_data_component.cpp"
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\interface\components\autosave_queue_category_bucket_data_component.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_autosave_queue_category_bucket_data_component::s_bucket c_autosave_queue_category_bucket_data_component::g_buckets[k_bucket_count] =
{
    { _content_item_category_film, &c_autosave_queue_category_bucket_data_component::m_film_count },
    { _content_item_category_map_variant, &c_autosave_queue_category_bucket_data_component::m_map_variant_count },
    { _content_item_category_game_variant, &c_autosave_queue_category_bucket_data_component::m_game_variant_count }
};

static s_cui_object_property_table_entry g_autosave_queue_category_bucket_data_component_properties[] =
{
    {
        { 0x000E02FE, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_autosave_queue_category_bucket_data_component, bool, &c_autosave_queue_category_bucket_data_component::is_busy>,
        NULL
    },
    {
        { 0x000E0059, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_autosave_queue_category_bucket_data_component, long, &c_autosave_queue_category_bucket_data_component::get_bucket_count>,
        NULL
    },
    {
        { 0x000E0057, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        cui_object_component_get_property_element_count<c_autosave_queue_category_bucket_data_component, &c_autosave_queue_category_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_category_bucket_data_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_autosave_queue_category_bucket_data_component::get_bucket_count,
            &c_autosave_queue_category_bucket_data_component::get_bucket_category>,
        NULL
    },
    {
        { 0x000E005F, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_autosave_queue_category_bucket_data_component, &c_autosave_queue_category_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_category_bucket_data_component,
            unsigned long,
            &c_autosave_queue_category_bucket_data_component::get_bucket_count,
            &c_autosave_queue_category_bucket_data_component::get_bucket_item_count>,
        NULL
    },
    {
        { 0x000E056A, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_autosave_queue_category_bucket_data_component, unsigned long, &c_autosave_queue_category_bucket_data_component::get_screenshot_count>,
        NULL
    },
    {
        { 0x000E021D, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_autosave_queue_category_bucket_data_component, unsigned long, &c_autosave_queue_category_bucket_data_component::get_film_count>,
        NULL
    },
    {
        { 0x000E03CF, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_autosave_queue_category_bucket_data_component, unsigned long, &c_autosave_queue_category_bucket_data_component::get_map_variant_count>,
        NULL
    },
    {
        { 0x000E027C, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_autosave_queue_category_bucket_data_component, unsigned long, &c_autosave_queue_category_bucket_data_component::get_game_variant_count>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_autosave_queue_category_bucket_data_component>::g_instance =
{
    NULL,
    0x0010000D,
    9,
    cui_component_create<c_autosave_queue_category_bucket_data_component>,
    cui_component_clone<c_autosave_queue_category_bucket_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_autosave_queue_category_bucket_data_component>::g_instance(
    g_autosave_queue_category_bucket_data_component_properties,
    sizeof(g_autosave_queue_category_bucket_data_component_properties) / sizeof(g_autosave_queue_category_bucket_data_component_properties[0]));

/* ---------- public code */

c_autosave_queue_category_bucket_data_component::c_autosave_queue_category_bucket_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_autosave_queue_category_bucket_data_component>::get(),
        c_cui_class_property_table<c_autosave_queue_category_bucket_data_component>::get_instance()),
    m_item_count(0),
    m_cancel(0),
    m_enumerate_async(),
    m_enumerate_task(),
    m_film_count(0),
    m_map_variant_count(0),
    m_game_variant_count(0)
{
    memset(m_items, 0, sizeof(m_items));
}

c_autosave_queue_category_bucket_data_component::c_autosave_queue_category_bucket_data_component(
    c_autosave_queue_category_bucket_data_component const & other) :
    c_cui_object_component(other),
    m_item_count(other.m_item_count),
    m_cancel(0),
    m_enumerate_async(),
    m_enumerate_task(),
    m_film_count(other.m_film_count),
    m_map_variant_count(other.m_map_variant_count),
    m_game_variant_count(other.m_game_variant_count)
{
    memcpy(m_items, other.m_items, sizeof(m_items));
}

c_autosave_queue_category_bucket_data_component::~c_autosave_queue_category_bucket_data_component(void)
{
    if (m_enumerate_task.is_busy())
    {
        m_cancel.set(1);
        m_enumerate_task.yield_until_done();
    }
}

/* ---------- private code */

void c_autosave_queue_category_bucket_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (m_enumerate_task.is_valid() && m_enumerate_task.is_complete())
    {
        for (unsigned int item_index = 0; item_index < m_item_count; ++item_index)
        {
            s_autosave_queue_item const * item = &m_items[item_index];
            switch (item->metadata.general.type)
            {
            case _content_item_type_film:
                ++m_film_count;
                break;
            case _content_item_type_map_variant:
                ++m_map_variant_count;
                break;
            case _content_item_type_game_variant:
                ++m_game_variant_count;
                break;
            }
        }
        m_enumerate_task.reset();
    }
}

void c_autosave_queue_category_bucket_data_component::do_initialize(c_cui_update_context * update_context)
{
    c_cui_component::do_initialize(update_context);

    if (!m_enumerate_async.alive())
    {
        m_enumerate_async.construct(
            k_content_item_type_none,
            m_items,
            c_autosave_queue_enumerate_async::k_max_item_count,
            &m_item_count);

        if (!c_autosave_queue_enumerate_async::submit(m_enumerate_async.get(), &m_cancel, &m_enumerate_task))
        {
            m_enumerate_async.destruct();
            generate_event(_event_warning, "cui:autosave_queue_category_bucket_data: failed to submit enumerate task");
        }
    }
}

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\content_item_full_data_component.cpp"
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

/* ---------- headers */

#include <math.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\content_item_full_data_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\content_item_full_data_component.cpp"

/* ---------- constants */

enum
{
    k_content_item_full_data_component_type_name = 0x0010002F,
    k_content_item_full_data_component_category = 9
};

static unsigned int const k_max_item_count = 32;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_content_item_full_data_component_properties[] =
{
    {
        { 0x000E0126, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_content_item_full_data_component, c_content_item_data_component_base *, &c_content_item_full_data_component::get_content_item_data>,
        cui_set_scalar_property_by_value<c_content_item_full_data_component, c_content_item_data_component_base *, &c_content_item_full_data_component::set_content_item_data>
    },
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_content_item_full_data_component, c_enum<e_controller_index, short, k_no_controller, k_any_controller>, &c_content_item_full_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<c_content_item_full_data_component, c_enum<e_controller_index, short, k_no_controller, k_any_controller>, &c_content_item_full_data_component::set_controller_index>
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_content_item_full_data_component, bool, &c_content_item_full_data_component::is_busy>,
        NULL
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_content_item_full_data_component, long, &c_content_item_full_data_component::get_item_count>,
        NULL
    },
    {
        { 0x000E0364, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, bool, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::is_item_metadata_valid>,
        NULL
    },
    {
        { 0x000E032D, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, bool, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::is_item_corrupt>,
        NULL
    },
    {
        { 0x000E0341, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, unsigned long, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_file_size>,
        NULL
    },
    {
        { 0x000E0333, _cui_property_type_qword, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, unsigned __int64, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_creation_timestamp>,
        NULL
    },
    {
        { 0x000E0332, _cui_property_type_qword, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, unsigned __int64, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_creation_author_xuid>,
        NULL
    },
    {
        { 0x000E0330, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_content_item_full_data_component, char const *, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_creation_author_gamertag>,
        NULL
    },
    {
        { 0x000E0331, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, bool, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_creation_author_signed_into_live>,
        NULL
    },
    {
        { 0x000E0369, _cui_property_type_qword, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, unsigned __int64, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_modification_timestamp>,
        NULL
    },
    {
        { 0x000E0368, _cui_property_type_qword, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, unsigned __int64, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_modification_author_xuid>,
        NULL
    },
    {
        { 0x000E0367, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, bool, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_modification_author_signed_into_live>,
        NULL
    },
    {
        { 0x000E0336, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_content_item_full_data_component, wchar_t const *, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_description>,
        NULL
    },
    {
        { 0x000E0343, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, unsigned long, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_film_seconds>,
        NULL
    },
    {
        { 0x000E0329, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, long, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_campaign_id>,
        NULL
    },
    {
        { 0x000E032B, _cui_property_type_long, 2, &g_campaign_metagame_scoring_enum_table },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, c_enum<e_campaign_metagame_scoring, char, 0, 3>, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_campaign_metagame_scoring>,
        NULL
    },
    {
        { 0x000E032A, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, short, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_campaign_insertion_point>,
        NULL
    },
    {
        { 0x000E0337, _cui_property_type_long, 2, &g_campaign_difficulty_level_enum_table },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, c_enum<e_campaign_difficulty_level, char, -1, 4>, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_difficulty_level>,
        NULL
    },
    {
        { 0x000E03A0, _cui_property_type_long, 2, &g_online_file_transfer_type_enum_table },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, c_enum<s_online_file_transfer_types::e_type, char, -1, 2>, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_transfer_type>,
        NULL
    },
    {
        { 0x000E039F, _cui_property_type_long, 2, &g_online_file_transfer_status_enum_table },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, c_enum<s_online_file_transfer_types::e_status, char, -1, 7>, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_transfer_status>,
        NULL
    },
    {
        { 0x000E039E, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_content_item_full_data_component, &c_content_item_full_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_content_item_full_data_component, long, &c_content_item_full_data_component::get_item_count, &c_content_item_full_data_component::get_item_transfer_progress>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_content_item_full_data_component>::g_instance =
{
    NULL,
    k_content_item_full_data_component_type_name,
    k_content_item_full_data_component_category,
    cui_component_create<c_content_item_full_data_component>,
    NULL,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_content_item_full_data_component>::g_instance(
    g_content_item_full_data_component_properties,
    sizeof(g_content_item_full_data_component_properties) / sizeof(g_content_item_full_data_component_properties[0]));

/* ---------- public code */

c_content_item_full_data_component::s_item::s_item(void) :
    flags(0),
    metadata_valid(false),
    corrupt(false),
    platform_handle(),
    metadata(),
    transfer_type(s_online_file_transfer_types::_type_none),
    transfer_status(s_online_file_transfer_types::_status_none),
    transfer_progress(0)
{
}

c_content_item_full_data_component::s_item::s_item(
    unsigned long in_timestamp,
    s_content_item_platform_handle const & in_platform_handle) :
    flags(in_timestamp),
    metadata_valid(false),
    corrupt(false),
    platform_handle(in_platform_handle),
    metadata(),
    transfer_type(s_online_file_transfer_types::_type_none),
    transfer_status(s_online_file_transfer_types::_status_none),
    transfer_progress(0)
{
}

c_content_item_full_data_component::c_change_listener::c_change_listener(void) :
    m_data(NULL)
{
}

void c_content_item_full_data_component::c_change_listener::set_data(c_content_item_full_data_component * data)
{
    m_data = data;
}

void c_content_item_full_data_component::c_change_listener::handle_metadata_change(
    e_controller_index controller_index,
    s_content_item_platform_handle const & platform_handle,
    s_content_item_metadata const & metadata)
{
    if (m_data != NULL)
    {
        m_data->handle_metadata_change(controller_index, platform_handle, metadata);
    }
}

c_content_item_full_data_component::c_content_item_full_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_content_item_full_data_component>::get(),
        c_cui_class_property_table<c_content_item_full_data_component>::get_instance()),
    m_content_item_data(NULL),
    m_items(),
    m_low_item_index(NONE),
    m_high_item_index(NONE),
    m_new_low_item_index(NONE),
    m_new_high_item_index(NONE),
    m_loading_item_handle(),
    m_load_metadata_async(),
    m_cancel(0),
    m_load_metadata_task(),
    m_transfer_enumerator(),
    m_change_listener()
{
    m_change_listener.set_data(this);
}

c_content_item_full_data_component::~c_content_item_full_data_component(void)
{
    if (m_load_metadata_task.is_busy())
    {
        m_cancel.set(1);
        m_load_metadata_task.yield_until_done();
    }
}

c_content_item_full_data_component::s_item const * c_content_item_full_data_component::get_item(long item_index) const
{
    assert_tag_debug_untracked_jul_11_2011(459, VALID_INDEX(item_index, get_item_count()));

    long cache_index = item_index - m_low_item_index;
    m_new_low_item_index = (m_new_low_item_index == NONE) ? item_index : int_min<long>(m_new_low_item_index, item_index);
    m_new_high_item_index = (m_new_high_item_index == NONE) ? item_index : int_max<long>(m_new_high_item_index, item_index);

    return (cache_index >= 0 && static_cast<unsigned int>(cache_index) < m_items.size()) ? &m_items[cache_index] : NULL;
}

void c_content_item_full_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        if (m_new_low_item_index != NONE && m_new_high_item_index != NONE)
        {
            update_new_range();
            update_items(update_context);
            commit_new_range();
        }
    }
    update_metadata();
    update_transfers();
}

void c_content_item_full_data_component::update_new_range(void)
{
    assert_tag_debug_untracked_jul_11_2011(489, m_new_low_item_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(490, m_new_high_item_index != NONE);

    long item_count = get_item_count();
    if (item_count != 0)
    {
        unsigned int current_count = m_new_high_item_index - m_new_low_item_index + 1;
        long remaining = (k_max_item_count - current_count < 0) ? 0 : (k_max_item_count - current_count);
        long expand = remaining / 2;
        m_new_low_item_index -= expand;
        m_new_high_item_index += expand;
        m_new_low_item_index = int_max<long>(m_new_low_item_index, 0L);
        m_new_high_item_index = int_min<long>(m_new_high_item_index, item_count - 1);

        assert_tag_debug_untracked_jul_11_2011(509, m_new_low_item_index >= 0);
        assert_tag_debug_untracked_jul_11_2011(510, m_new_high_item_index >= m_new_low_item_index);
        assert_tag_debug_untracked_jul_11_2011(511, m_new_high_item_index < get_item_count());
        assert_tag_debug_untracked_jul_11_2011(512, m_new_high_item_index - m_new_low_item_index + 1 <= k_max_item_count);
    }
    else
    {
        m_new_low_item_index = NONE;
        m_new_high_item_index = NONE;
    }

    if (m_new_low_item_index != m_low_item_index || m_new_high_item_index != m_high_item_index)
    {
        generate_event(
            _event_status,
            "cui:content_item_full_data: adjusting range from [%d,%d] to [%d,%d]",
            m_low_item_index,
            m_high_item_index,
            m_new_low_item_index,
            m_new_high_item_index);
    }
}

void c_content_item_full_data_component::update_items(c_cui_update_context * update_context)
{
    t_items new_items;
    if (m_new_low_item_index != NONE && m_new_high_item_index != NONE)
    {
        for (long item_index = m_new_low_item_index; item_index <= m_new_high_item_index; ++item_index)
        {
            s_content_enumeration_result enumeration_result;
            if (m_content_item_data != NULL && m_content_item_data->get_content_enumeration_result(item_index, &enumeration_result))
            {
                if (item_index >= m_low_item_index && item_index <= m_high_item_index)
                {
                    s_item & existing = m_items[item_index - m_low_item_index];
                    if (existing.platform_handle == enumeration_result.platform_handle)
                    {
                        new_items.push_back(m_items[item_index - m_low_item_index]);
                    }
                    else
                    {
                        new_items.push_back(s_item(update_context->get_milliseconds(), enumeration_result.platform_handle));
                    }
                }
                else
                {
                    new_items.push_back(s_item(update_context->get_milliseconds(), enumeration_result.platform_handle));
                }
            }
            else
            {
                new_items.push_back(s_item());
            }
        }
    }
    m_items = new_items;
}

void c_content_item_full_data_component::commit_new_range(void)
{
    m_low_item_index = m_new_low_item_index;
    m_high_item_index = m_new_high_item_index;
    m_new_low_item_index = NONE;
    m_new_high_item_index = NONE;
}

void c_content_item_full_data_component::update_metadata(void)
{
    if (!m_load_metadata_task.is_valid() && m_content_item_data != NULL)
    {
        for (s_item * item = m_items.begin(); item != m_items.end(); ++item)
        {
            if (item->platform_handle.is_valid() &&
                !item->metadata_valid &&
                !item->corrupt &&
                !content_item_is_open(&item->platform_handle))
            {
                generate_event(
                    _event_message,
                    "cui:content_item_full_data: fetching full metadata for %s",
                    content_item_platform_handle_to_string(item->platform_handle).get_string());
                m_loading_item_handle = item->platform_handle;
                m_load_metadata_async.construct(
                    m_content_item_data->get_controller_index(),
                    &m_loading_item_handle,
                    c_flags<e_content_open_close_async_configuration_flag, unsigned char, 1>(0),
                    c_saved_game_file_load_metadata_from_content_item_async(&m_loading_metadata));
                if (!t_load_metadata_async::submit(m_load_metadata_async.get(), &m_cancel, &m_load_metadata_task))
                {
                    m_load_metadata_async.destruct();
                    generate_event(
                        _event_warning,
                        "cui:content_item_full_data: failed to submit load metadata task");
                }
                break;
            }
        }
    }
    else if (m_load_metadata_task.is_complete())
    {
        bool succeeded = static_cast<bool>(m_load_metadata_task.get_result());
        for (s_item * item = m_items.begin(); item != m_items.end(); ++item)
        {
            if (item->platform_handle == m_loading_item_handle)
            {
                if (succeeded)
                {
                    item->metadata = m_loading_metadata;
                    item->metadata_valid = true;
                }
                else
                {
                    item->corrupt = true;
                    generate_event(
                        _event_warning,
                        "cui:content_item_full_data: failed to read metadata for %s; marking as corrupt",
                        content_item_platform_handle_to_string(m_loading_item_handle).get_string());
                }
                break;
            }
        }
        m_load_metadata_task.reset();
        m_load_metadata_async.destruct();
    }
}

void c_content_item_full_data_component::update_transfers(void)
{
    m_transfer_enumerator.update();
    for (s_item * item = m_items.begin(); item != m_items.end(); ++item)
    {
        item->transfer_type = s_online_file_transfer_types::_type_none;
        item->transfer_status = s_online_file_transfer_types::_status_none;
        item->transfer_progress = 0;
        if (item->platform_handle.is_valid())
        {
            c_online_file_transfer const * transfer = m_transfer_enumerator.get_by_content_item_platform_handle(&item->platform_handle);
            if (transfer != NULL)
            {
                item->transfer_type = transfer->get_type();
                item->transfer_status = transfer->get_status();
                item->transfer_progress = static_cast<long>(
                    transfer->get_progress() * 100.0f +
                    real_sgn(transfer->get_progress() * 100.0f) * 0.5f);
            }
        }
    }
}

void c_content_item_full_data_component::handle_metadata_change(
    e_controller_index controller_index,
    s_content_item_platform_handle const & platform_handle,
    s_content_item_metadata const & metadata)
{
    if (m_content_item_data != NULL && controller_index == m_content_item_data->get_controller_index())
    {
        for (s_item * item = m_items.begin(); item != m_items.end(); ++item)
        {
            if (item->platform_handle == platform_handle)
            {
                item->metadata = metadata;
                break;
            }
        }
    }
}

/* ---------- private code */

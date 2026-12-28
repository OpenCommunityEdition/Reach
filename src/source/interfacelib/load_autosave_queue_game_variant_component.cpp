/* ---------- headers */

#include "interfacelib\load_autosave_queue_game_variant_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_load_autosave_queue_game_variant_component_type_name = 0x001000A7,
    k_load_autosave_queue_game_variant_component_category = 9,

    k_property_autosave_queue_data = 0x000E0033,
    k_property_item_index = 0x000E034B,
    k_property_game_variant_component = 0x000E0279,
    k_property_result_event_component = 0x000E0545,

    k_string_id_in_progress_title = 0x00020114,
    k_string_id_in_progress_message = 0x00020115,
    k_string_id_error_failed_to_load_game_variant = 0x000400A0,
    k_string_id_error_corrupt_game_variant = 0x0004006A,
    k_string_id_result_success = 0x0008009F,
    k_string_id_result_failure = 0x000800A0,

    k_load_buffer_block_size = 0x2000,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_load_autosave_queue_game_variant_component_properties[] =
{
    {
        { k_property_autosave_queue_data, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_load_autosave_queue_game_variant_component, c_autosave_queue_data_component *, &c_load_autosave_queue_game_variant_component::get_autosave_queue_data>,
        cui_set_scalar_property_by_value<c_load_autosave_queue_game_variant_component, c_autosave_queue_data_component *, &c_load_autosave_queue_game_variant_component::set_autosave_queue_data>,
    },
    {
        { k_property_item_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_load_autosave_queue_game_variant_component, long, &c_load_autosave_queue_game_variant_component::get_item_index>,
        cui_set_scalar_property_by_value<c_load_autosave_queue_game_variant_component, long, &c_load_autosave_queue_game_variant_component::set_item_index>,
    },
    {
        { k_property_game_variant_component, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_load_autosave_queue_game_variant_component, c_game_variant_component *, &c_load_autosave_queue_game_variant_component::get_game_variant_component>,
        NULL,
    },
    {
        { k_property_result_event_component, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_load_autosave_queue_game_variant_component, c_input_event_component *, &c_load_autosave_queue_game_variant_component::get_result_event_component>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_load_autosave_queue_game_variant_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_load_autosave_queue_game_variant_component_type_name,
    k_load_autosave_queue_game_variant_component_category,
    &cui_component_create<c_load_autosave_queue_game_variant_component>,
    &cui_component_clone<c_load_autosave_queue_game_variant_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_load_autosave_queue_game_variant_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_load_autosave_queue_game_variant_component_properties,
    sizeof(g_load_autosave_queue_game_variant_component_properties) / sizeof(g_load_autosave_queue_game_variant_component_properties[0]));

/* ---------- public code */

c_load_autosave_queue_game_variant_component::c_load_autosave_queue_game_variant_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_load_autosave_queue_game_variant_component>::get(),
        c_cui_class_property_table<c_load_autosave_queue_game_variant_component>::get_instance()),
    m_autosave_queue_data(NULL),
    m_item_index(NONE),
    m_cancel(0),
    m_blf_file(),
    m_load_buffer_task(),
    m_load_task(),
    m_in_progress_reference(),
    m_game_variant_component(),
    m_result_event_component()
{
    memset(&m_item, 0, sizeof(m_item));
}

c_load_autosave_queue_game_variant_component::c_load_autosave_queue_game_variant_component(
    c_load_autosave_queue_game_variant_component const & other) :
    c_event_handler_component(other),
    m_autosave_queue_data(other.m_autosave_queue_data),
    m_item_index(other.m_item_index),
    m_cancel(0),
    m_blf_file(),
    m_load_buffer_task(),
    m_load_task(),
    m_in_progress_reference(),
    m_game_variant_component(),
    m_result_event_component()
{
    memset(&m_item, 0, sizeof(m_item));
}

c_load_autosave_queue_game_variant_component::~c_load_autosave_queue_game_variant_component(void)
{
    if (m_load_task.is_busy())
    {
        m_cancel.set(1);
        m_load_task.yield_until_done();
    }
}

/* ---------- private code */

void c_load_autosave_queue_game_variant_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    if (m_load_task.is_valid() && m_load_task.is_complete())
    {
        bool succeeded = m_load_task.get_result();
        if (succeeded)
        {
            bool valid = false;
            if (!m_blf_file.copy_to_and_validate(m_game_variant_component.get_variant(), &valid) || !valid)
            {
                user_interface_error_manager_get()->post_error(
                    k_string_id_error_corrupt_game_variant,
                    m_result_event_component.get_controller_index(),
                    false);
                generate_event(_event_warning, "cui:load_autosave_queue_game_variant_component: s_blffile_game_variant::copy_to_and_validate failed!");
                succeeded = false;
            }
        }
        else
        {
            user_interface_error_manager_get()->post_error(
                k_string_id_error_failed_to_load_game_variant,
                m_result_event_component.get_controller_index(),
                false);
            generate_event(_event_warning, "cui:load_autosave_queue_game_variant_component: game variant load task failed");
        }

        m_result_event_component.set_event_name(succeeded ? k_string_id_result_success : k_string_id_result_failure);
        m_in_progress_reference.destroy();
        m_load_task.reset();
        m_load_buffer_task.destruct();
        m_cancel.set(0);
    }
    else
    {
        m_result_event_component.set_event_name(k_string_id_invalid);
    }
}

void c_load_autosave_queue_game_variant_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
    if (input_event != NULL &&
        !m_load_task.is_valid() &&
        m_autosave_queue_data != NULL &&
        m_item_index >= 0 &&
        m_item_index < m_autosave_queue_data->get_item_count())
    {
        s_autosave_queue_item const * item = m_autosave_queue_data->get_item(m_item_index);
        if (item != NULL && item->metadata.general.type == _content_item_type_game_variant)
        {
            m_item = *item;
            m_cancel.set(0);
            m_load_buffer_task.construct(&m_blf_file, static_cast<unsigned int>(sizeof(m_blf_file)), static_cast<unsigned int>(k_load_buffer_block_size));
            if (c_saved_game_file_load_buffer_async::submit(
                m_load_buffer_task.get(),
                &m_item.file,
                &m_cancel,
                &m_load_task))
            {
                cui_in_progress_reference_create(
                    &m_in_progress_reference,
                    update_context,
                    input_event->get_controller_index(),
                    k_string_id_in_progress_title,
                    k_string_id_in_progress_message);
                m_result_event_component.set_input_event(input_event->get_input_event());
            }
            else
            {
                m_load_buffer_task.destruct();
                generate_event(_event_warning, "cui:load_autosave_queue_game_variant_component: failed to submit load game variant task");
            }
        }
    }
}

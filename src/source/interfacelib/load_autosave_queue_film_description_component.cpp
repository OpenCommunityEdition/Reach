/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif
#include "omaha\memory\wrapped_arrays.h"

// TU-local specialization for 4-byte aligned s_saved_film_reference temporary (avoids global wrapped_arrays.h edit)
template<typename t_type, long k_size>
class c_opaque_data<t_type, k_size, 4>
{
public:
    t_type * get(void)
    {
        t_type * result = reinterpret_cast<t_type *>((reinterpret_cast<unsigned long>(m_storage) + (__alignof(t_type) - 1)) & ~(__alignof(t_type) - 1));
        return result;
    }

    t_type const * get_const(void) const
    {
        t_type const * result = reinterpret_cast<t_type const *>((reinterpret_cast<unsigned long>(m_storage) + (4 - 1)) & ~(4 - 1));
        return result;
    }

protected:
    __declspec(align(4)) unsigned char m_storage[k_size];
};

#include "interfacelib\load_autosave_queue_film_description_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_load_autosave_queue_film_description_component_type_name = 0x001000A6,
    k_load_autosave_queue_film_description_component_category = 9,

    k_property_autosave_queue_data = 0x000E0033,
    k_property_item_index = 0x000E034B,
    k_property_film_description_component = 0x000E021E,
    k_property_result_event_component = 0x000E0545,

    k_string_id_in_progress_title = 0x00020116,
    k_string_id_in_progress_message = 0x00020117,
    k_string_id_error_failed_to_load_film_description = 0x000400A1,
    k_string_id_error_corrupt_film_description = 0x0004006B,
    k_string_id_result_success = 0x0008009F,
    k_string_id_result_failure = 0x000800A0,

    k_load_buffer_block_size = 0x2000,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_load_autosave_queue_film_description_component_properties[] =
{
    {
        { k_property_autosave_queue_data, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_load_autosave_queue_film_description_component, c_autosave_queue_data_component *, &c_load_autosave_queue_film_description_component::get_autosave_queue_data>,
        cui_set_scalar_property_by_value<c_load_autosave_queue_film_description_component, c_autosave_queue_data_component *, &c_load_autosave_queue_film_description_component::set_autosave_queue_data>,
    },
    {
        { k_property_item_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_load_autosave_queue_film_description_component, long, &c_load_autosave_queue_film_description_component::get_item_index>,
        cui_set_scalar_property_by_value<c_load_autosave_queue_film_description_component, long, &c_load_autosave_queue_film_description_component::set_item_index>,
    },
    {
        { k_property_film_description_component, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_load_autosave_queue_film_description_component, c_film_description_component *, &c_load_autosave_queue_film_description_component::get_film_description_component>,
        NULL,
    },
    {
        { k_property_result_event_component, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_load_autosave_queue_film_description_component, c_input_event_component *, &c_load_autosave_queue_film_description_component::get_result_event_component>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_load_autosave_queue_film_description_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_load_autosave_queue_film_description_component_type_name,
    k_load_autosave_queue_film_description_component_category,
    &cui_component_create<c_load_autosave_queue_film_description_component>,
    &cui_component_clone<c_load_autosave_queue_film_description_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_load_autosave_queue_film_description_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_load_autosave_queue_film_description_component_properties,
    sizeof(g_load_autosave_queue_film_description_component_properties) / sizeof(g_load_autosave_queue_film_description_component_properties[0]));

/* ---------- public code */

c_load_autosave_queue_film_description_component::c_load_autosave_queue_film_description_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_load_autosave_queue_film_description_component>::get(),
        c_cui_class_property_table<c_load_autosave_queue_film_description_component>::get_instance()),
    m_autosave_queue_data(NULL),
    m_item_index(NONE),
    m_cancel(0),
    m_blf_file(),
    m_load_buffer_task(),
    m_load_task(),
    m_in_progress_reference(),
    m_film_description_component(),
    m_result_event_component()
{
    memset(&m_item, 0, sizeof(m_item));
}

c_load_autosave_queue_film_description_component::c_load_autosave_queue_film_description_component(
    c_load_autosave_queue_film_description_component const & other) :
    c_event_handler_component(other),
    m_autosave_queue_data(other.m_autosave_queue_data),
    m_item_index(other.m_item_index),
    m_cancel(0),
    m_blf_file(),
    m_load_buffer_task(),
    m_load_task(),
    m_in_progress_reference(),
    m_film_description_component(),
    m_result_event_component()
{
    memset(&m_item, 0, sizeof(m_item));
}

c_load_autosave_queue_film_description_component::~c_load_autosave_queue_film_description_component(void)
{
    if (m_load_task.is_busy())
    {
        m_cancel.set(1);
        m_load_task.yield_until_done();
    }
}

/* ---------- private code */

void c_load_autosave_queue_film_description_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    if (m_load_task.is_valid() && m_load_task.is_complete())
    {
        bool succeeded = m_load_task.get_result();
        if (succeeded)
        {
            long length_in_ticks = 0;
            long start_tick = 0;
            bool valid = false;
            if (!m_blf_file.copy_to_and_validate(
                    m_film_description_component.get_options(),
                    &length_in_ticks,
                    &start_tick,
                    &valid) || !valid)
            {
                user_interface_error_manager_get()->post_error(
                    k_string_id_error_corrupt_film_description,
                    m_result_event_component.get_controller_index(),
                    false);
                generate_event(_event_warning, "cui:load_autosave_queue_film_description_component: s_blf_saved_film::copy_to_and_validate failed!");
                succeeded = false;
            }
            else
            {
                c_static_string<256> full_path;
                s_saved_film_description * description = m_film_description_component.get_description();
                s_content_item_metadata const * metadata = &m_blf_file.content_header.metadata;
                file_reference_get_fullpath(&m_item.file, full_path.get_buffer(), 256);
                description->reference = s_saved_film_reference(full_path, metadata->display.name);
                description->category = 1;
                description->campaign_id = NONE;
                description->map_id = metadata->general.map_id;
                description->field_210 = 0;
                description->field_214 = metadata->film.length_seconds;
                description->field_218 = length_in_ticks;
                description->field_21C = start_tick;
                description->field_220 = m_film_description_component.get_options()->determinism_version;
                if (metadata->general.game_mode == _game_mode_campaign)
                {
                    description->campaign_id = metadata->campaign.campaign_id;
                    description->field_210 = metadata->campaign.difficulty;
                }
                else if (metadata->general.game_mode == _game_mode_survival)
                {
                    description->field_210 = metadata->firefight.difficulty;
                }
            }
        }
        else
        {
            user_interface_error_manager_get()->post_error(
                k_string_id_error_failed_to_load_film_description,
                m_result_event_component.get_controller_index(),
                false);
            generate_event(_event_warning, "cui:load_autosave_queue_film_description_component: film description load task failed");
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

void c_load_autosave_queue_film_description_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
    if (input_event != NULL &&
        !m_load_task.is_valid() &&
        m_autosave_queue_data != NULL &&
        m_item_index >= 0 &&
        m_item_index < m_autosave_queue_data->get_item_count())
    {
        s_autosave_queue_item const * item = m_autosave_queue_data->get_item(m_item_index);
        if (item != NULL && content_item_metadata_get_category(&item->metadata) == _content_item_category_film)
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
                generate_event(_event_warning, "cui:load_autosave_queue_film_description_component: failed to submit load film description task");
            }
        }
    }
}

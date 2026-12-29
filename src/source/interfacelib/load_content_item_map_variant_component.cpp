/* ---------- headers */

#include "interfacelib\load_content_item_map_variant_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\online\online_guide.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <new>

/* ---------- constants */

enum
{
    k_load_content_item_map_variant_component_type_name = 0x001000AB,
    k_load_content_item_map_variant_component_category = 9,

    k_property_content_item_data = 0x000E0126,
    k_property_item_index = 0x000E034B,
    k_property_map_variant_component = 0x000E03CE,
    k_property_result_event_component = 0x000E0545,

    k_string_id_in_progress_title = 0x00020112,
    k_string_id_in_progress_message = 0x00020113,
    k_string_id_error_failed_to_load_map_variant = 0x0004009F,
    k_string_id_error_corrupt_map_variant = 0x00040069,
    k_string_id_error_marketplace_temp_profile = 0x00040038,
    k_string_id_result_success = 0x0008009F,
    k_string_id_result_failure = 0x000800A0,

    k_load_buffer_block_size = 0x2000,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_load_content_item_map_variant_component_properties[] =
{
    {
        { k_property_content_item_data, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_load_content_item_map_variant_component, c_content_item_data_component_base *, &c_load_content_item_map_variant_component::get_content_item_data>,
        cui_set_scalar_property_by_value<c_load_content_item_map_variant_component, c_content_item_data_component_base *, &c_load_content_item_map_variant_component::set_content_item_data>,
    },
    {
        { k_property_item_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_load_content_item_map_variant_component, long, &c_load_content_item_map_variant_component::get_item_index>,
        cui_set_scalar_property_by_value<c_load_content_item_map_variant_component, long, &c_load_content_item_map_variant_component::set_item_index>,
    },
    {
        { k_property_map_variant_component, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_load_content_item_map_variant_component, c_map_variant_component *, &c_load_content_item_map_variant_component::get_map_variant_component>,
        NULL,
    },
    {
        { k_property_result_event_component, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_load_content_item_map_variant_component, c_input_event_component *, &c_load_content_item_map_variant_component::get_result_event_component>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_load_content_item_map_variant_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_load_content_item_map_variant_component_type_name,
    k_load_content_item_map_variant_component_category,
    &cui_component_create<c_load_content_item_map_variant_component>,
    &cui_component_clone<c_load_content_item_map_variant_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_load_content_item_map_variant_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_load_content_item_map_variant_component_properties,
    sizeof(g_load_content_item_map_variant_component_properties) / sizeof(g_load_content_item_map_variant_component_properties[0]));

/* ---------- public code */

c_load_content_item_map_variant_component::c_load_content_item_map_variant_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_load_content_item_map_variant_component>::get(),
        c_cui_class_property_table<c_load_content_item_map_variant_component>::get_instance()),
    m_content_item_data(NULL),
    m_item_index(NONE),
    m_state(_state_none),
    m_in_progress_reference(),
    m_map_variant_component(),
    m_result_event_component()
{
}

c_load_content_item_map_variant_component::c_load_content_item_map_variant_component(
    c_load_content_item_map_variant_component const & other) :
    c_event_handler_component(other),
    m_content_item_data(other.m_content_item_data),
    m_item_index(other.m_item_index),
    m_state(_state_none),
    m_in_progress_reference(),
    m_map_variant_component(),
    m_result_event_component()
{
}

c_load_content_item_map_variant_component::~c_load_content_item_map_variant_component(void)
{
    switch (m_state)
    {
    case _state_mvar_file:
        {
            s_mvar_file_state * state = m_mvar_file_state.get();
            if (state->async_task.is_busy())
            {
                state->cancel.set(1);
                state->async_task.yield_until_done();
            }
            state->~s_mvar_file_state();
        }
        break;
    case _state_content_item:
        {
            s_content_item_state * state = m_content_item_state.get();
            if (state->async_task.is_busy())
            {
                state->cancel.set(1);
                state->async_task.yield_until_done();
            }
            state->~s_content_item_state();
        }
        break;
    }
}

c_load_content_item_map_variant_component::s_mvar_file_state::s_mvar_file_state(void) :
    task(),
    async_task()
{
}

c_load_content_item_map_variant_component::s_content_item_state::s_content_item_state(void) :
    enumeration_result(),
    blf_file(),
    task(),
    async_task()
{
}

/* ---------- private code */

void c_load_content_item_map_variant_component::do_update(c_cui_update_context * update_context)
{
    m_result_event_component.set_event_name(k_string_id_invalid);
    c_event_handler_component::do_update(update_context);

    if (m_state == _state_mvar_file)
    {
        s_mvar_file_state * state = m_mvar_file_state.get();
        if (state->async_task.is_complete())
        {
            bool succeeded = state->async_task.get_result();
            if (succeeded)
            {
                m_map_variant_component.set_variant(&state->task.get_const()->get_map_variant());
                m_map_variant_component.set_owned_content_item(s_owned_content_item());
            }
            else
            {
                user_interface_error_manager_get()->post_error(
                    k_string_id_error_failed_to_load_map_variant,
                    m_result_event_component.get_controller_index(),
                    false);
                generate_event(_event_warning, "cui:load_content_item_map_variant_component: map variant load task failed");
            }

            m_result_event_component.set_event_name(succeeded ? k_string_id_result_success : k_string_id_result_failure);
            m_in_progress_reference.destroy();
            state->task.destruct();
            state->~s_mvar_file_state();
            m_state = _state_none;
        }
    }

    if (m_state == _state_content_item)
    {
        s_content_item_state * state = m_content_item_state.get();
        if (state->async_task.is_complete())
        {
            bool succeeded = state->async_task.get_result();
            if (succeeded)
            {
                bool valid = false;
                if (!state->blf_file.copy_to_and_validate(m_map_variant_component.get_variant(), &valid) || !valid)
                {
                    user_interface_error_manager_get()->post_error(
                        k_string_id_error_corrupt_map_variant,
                        m_result_event_component.get_controller_index(),
                        false);
                    generate_event(_event_warning, "cui:load_content_item_map_variant_component: s_blffile_map_variant::copy_to_and_validate failed!");
                    succeeded = false;
                }
                else
                {
                    if (state->blf_file.content_header.metadata != *m_map_variant_component.get_variant()->get_metadata())
                    {
                        m_map_variant_component.get_variant()->set_metadata(&state->blf_file.content_header.metadata);
                    }
                    m_map_variant_component.set_owned_content_item(
                        s_owned_content_item(
                            m_result_event_component.get_controller_index(),
                            state->enumeration_result.platform_handle));
                }
            }
            else
            {
                user_interface_error_manager_get()->post_error(
                    k_string_id_error_failed_to_load_map_variant,
                    m_result_event_component.get_controller_index(),
                    false);
                generate_event(_event_warning, "cui:load_content_item_map_variant_component: map variant load task failed");
            }

            m_result_event_component.set_event_name(succeeded ? k_string_id_result_success : k_string_id_result_failure);
            m_in_progress_reference.destroy();
            state->task.destruct();
            state->~s_content_item_state();
            m_state = _state_none;
        }
    }
}

void c_load_content_item_map_variant_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (input_event != NULL && m_state == _state_none && m_content_item_data != NULL)
    {
        e_controller_index controller_index = input_event->get_controller_index();
        unsigned __int64 offer_id = 0;
        {
            s_content_enumeration_result enumeration_result;
            s_file_reference file_reference;

        if (m_content_item_data->get_default_map_variant(m_item_index, m_map_variant_component.get_variant()))
        {
            m_map_variant_component.set_owned_content_item(s_owned_content_item());
            m_result_event_component.set_input_event(input_event->get_input_event());
            m_result_event_component.set_event_name(k_string_id_result_success);
        }
        else if (m_content_item_data->get_mvar_file_reference(m_item_index, &file_reference))
        {
            s_mvar_file_state * state = m_mvar_file_state.get();
            new (state) s_mvar_file_state();
            state->file_reference = file_reference;
            state->task.construct();
            if (c_load_map_variant_from_mvar_async::submit(
                    state->task.get(),
                    &state->file_reference,
                    &state->cancel,
                    &state->async_task))
            {
                cui_in_progress_reference_create(
                    &m_in_progress_reference,
                    update_context,
                    input_event->get_controller_index(),
                    k_string_id_in_progress_title,
                    k_string_id_in_progress_message);
                m_result_event_component.set_input_event(input_event->get_input_event());
                m_state = _state_mvar_file;
            }
            else
            {
                state->~s_mvar_file_state();
                generate_event(_event_warning, "cui:load_content_item_map_variant_component: failed to submit load map variant from mvar file task");
            }
        }
        else if (m_content_item_data->get_marketplace_offer_id(m_item_index, &offer_id))
        {
            e_controller_index ctrl = input_event->get_controller_index();
            c_controller_interface * controller = controller_get(ctrl);
            if (controller->is_unsigned_in_user() || controller->is_guest())
            {
                user_interface_error_manager_get()->post_error(
                    k_string_id_error_marketplace_temp_profile,
                    ctrl,
                    false);
                generate_event(_event_warning, "cui:load_content_item_map_variant_component: temp profile (controller %d) can't access marketplace", ctrl);
            }
            else
            {
                online_guide_show_marketplace_offer(ctrl, offer_id);
            }
        }
        else if (m_content_item_data->get_content_enumeration_result(m_item_index, &enumeration_result))
        {
            s_content_item_state * state = m_content_item_state.get();
            new (state) s_content_item_state();
            state->enumeration_result = enumeration_result;
            state->task.construct(
                controller_index,
                &state->enumeration_result.platform_handle,
                c_flags<e_content_open_close_async_configuration_flag, unsigned char, k_content_open_close_async_configuration_flag_count>(0),
                c_saved_game_file_load_buffer_from_content_item_async(
                    &state->blf_file,
                    static_cast<unsigned int>(sizeof(state->blf_file)),
                    static_cast<unsigned int>(k_load_buffer_block_size)));
            if (c_content_open_close_item_async<c_saved_game_file_load_buffer_from_content_item_async>::submit(
                    state->task.get(),
                    &state->cancel,
                    &state->async_task))
            {
                cui_in_progress_reference_create(
                    &m_in_progress_reference,
                    update_context,
                    input_event->get_controller_index(),
                    k_string_id_in_progress_title,
                    k_string_id_in_progress_message);
                m_result_event_component.set_input_event(input_event->get_input_event());
                m_state = _state_content_item;
            }
            else
            {
                state->~s_content_item_state();
                generate_event(_event_warning, "cui:load_content_item_map_variant_component: failed to submit load map variant from content item task");
            }
        }
        }
    }
}

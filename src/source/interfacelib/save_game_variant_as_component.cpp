/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include <xtl.h>

#include "interfacelib\save_game_variant_as_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\content_item_data_component_base.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\main\game_preferences.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_save_game_variant_as_component_type_name = 0x0010011D,
    k_save_game_variant_as_component_category = 9,

    k_property_game_settings_pipe_component = 0x000E0568,
    k_property_result_event_component = 0x000E0545,
    k_property_display_name = 0x000E01EC,
    k_property_display_description = 0x000E01EA,

    k_string_id_in_progress_title = 0x000200FA,
    k_string_id_in_progress_message = 0x000200FB,
    k_string_id_error_success = 0x000400C2,
    k_string_id_error_failure = 0x0004006E,
    k_string_id_error_temp_or_guest = 0x000400A5,
    k_string_id_result_success = 0x0008009F,
    k_string_id_result_failure = 0x000800A0,

    k_save_buffer_block_size = 0x2000,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_save_game_variant_as_component_properties[] =
{
    {
        { k_property_game_settings_pipe_component, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_save_game_variant_as_component, c_game_settings_pipe_component *, &c_save_game_variant_as_component::get_game_settings_pipe_component>,
        cui_set_scalar_property_by_value<c_save_game_variant_as_component, c_game_settings_pipe_component *, &c_save_game_variant_as_component::set_game_settings_pipe_component>,
    },
    {
        { k_property_result_event_component, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_save_game_variant_as_component, c_input_event_component *, &c_save_game_variant_as_component::get_result_event_component>,
        NULL,
    },
    {
        { k_property_display_name, _cui_property_type_const_wchar_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_save_game_variant_as_component, wchar_t const *, &c_save_game_variant_as_component::get_display_name>,
        cui_set_scalar_property_by_value<c_save_game_variant_as_component, wchar_t const *, &c_save_game_variant_as_component::set_display_name>,
    },
    {
        { k_property_display_description, _cui_property_type_const_wchar_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_save_game_variant_as_component, wchar_t const *, &c_save_game_variant_as_component::get_display_description>,
        cui_set_scalar_property_by_value<c_save_game_variant_as_component, wchar_t const *, &c_save_game_variant_as_component::set_display_description>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_save_game_variant_as_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_save_game_variant_as_component_type_name,
    k_save_game_variant_as_component_category,
    cui_component_create<c_save_game_variant_as_component>,
    cui_component_clone<c_save_game_variant_as_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_save_game_variant_as_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_save_game_variant_as_component_properties,
    NUMBEROF(g_save_game_variant_as_component_properties));

/* ---------- public code */

c_save_game_variant_as_component::c_save_game_variant_as_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_save_game_variant_as_component>::get(),
        c_cui_class_property_table<c_save_game_variant_as_component>::get_instance()),
    m_game_settings_pipe_component(NULL),
    m_display_name(),
    m_display_description(),
    m_mini_metadata(),
    m_blf_file(),
    m_cancel(),
    m_task(),
    m_async_task(),
    m_in_progress_reference(),
    m_result_event_component()
{
}

c_save_game_variant_as_component::c_save_game_variant_as_component(
    c_save_game_variant_as_component const & other) :
    c_event_handler_component(other),
    m_game_settings_pipe_component(other.m_game_settings_pipe_component),
    m_display_name(other.m_display_name),
    m_display_description(other.m_display_description),
    m_mini_metadata(),
    m_blf_file(),
    m_cancel(),
    m_task(),
    m_async_task(),
    m_in_progress_reference(),
    m_result_event_component()
{
}

c_save_game_variant_as_component::~c_save_game_variant_as_component(void)
{
    if (m_async_task.is_busy())
    {
        m_cancel.set(1);
        m_async_task.yield_until_done();
    }
}

c_game_settings_pipe_component * c_save_game_variant_as_component::get_game_settings_pipe_component(void) const
{
    return m_game_settings_pipe_component;
}

void c_save_game_variant_as_component::set_game_settings_pipe_component(
    c_game_settings_pipe_component * game_settings_pipe_component)
{
    m_game_settings_pipe_component = game_settings_pipe_component;
}

wchar_t const * c_save_game_variant_as_component::get_display_name(void) const
{
    return m_display_name.get_string();
}

void c_save_game_variant_as_component::set_display_name(wchar_t const * display_name)
{
    m_display_name.set(display_name != NULL ? display_name : L"");
}

wchar_t const * c_save_game_variant_as_component::get_display_description(void) const
{
    return m_display_description.get_string();
}

void c_save_game_variant_as_component::set_display_description(wchar_t const * display_description)
{
    m_display_description.set(display_description != NULL ? display_description : L"");
}

/* ---------- protected code */

void c_save_game_variant_as_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);
    if (m_async_task.is_complete())
    {
        long error_name = k_string_id_error_success;
        long result_event_name = k_string_id_result_success;
        if (m_async_task.get_result() != _async_pending_bool_false)
        {
            s_content_enumeration_result result;
            result.mini_metadata = m_mini_metadata;
            result.platform_handle = *m_task.get_const()->get_platform_handle();
            user_interface_content_broadcast_addition_change(
                m_result_event_component.get_controller_index(),
                result);

            {
                s_owned_content_item owned_item(
                m_result_event_component.get_controller_index(),
                *m_task.get_const()->get_platform_handle());
            c_game_settings_pipe * pipe = m_game_settings_pipe_component != NULL
                ? m_game_settings_pipe_component->get_pipe()
                : NULL;
            if (pipe == NULL)
            {
                generate_event(_event_error, "cui:save_game_variant_component: invalid game settings pipe");
            }
            else
            {
                global_preferences_set_game_variant(pipe->get_edited_game_variant(), owned_item);
                pipe->set_revert_game_variant(pipe->get_edited_game_variant());
            }
            }
        }
        else
        {
            error_name = k_string_id_error_failure;
            result_event_name = k_string_id_result_failure;
        }

        user_interface_error_manager_get()->post_error(
            error_name,
            m_result_event_component.get_controller_index(),
            false);
        m_result_event_component.set_event_name(result_event_name);
        m_in_progress_reference.destroy();
        m_async_task.reset();
        m_task.destruct();
    }
    else
    {
        m_result_event_component.set_event_name(k_string_id_invalid);
    }
}

void c_save_game_variant_as_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event_component)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event_component);
    {
        c_game_settings_pipe * pipe = m_game_settings_pipe_component != NULL
            ? m_game_settings_pipe_component->get_pipe()
            : NULL;

    if (input_event == NULL)
    {
        generate_event(_event_error, "cui:save_game_variant_as_component: invalid event");
    }
    else if (pipe == NULL)
    {
        generate_event(_event_error, "cui:save_game_variant_as_component: invalid game settings pipe");
    }
    else if (m_async_task.is_valid())
    {
        generate_event(_event_error, "cui:save_game_variant_as_component: already in process of saving; cannot proceed");
    }
    else
    {
        e_controller_index controller_index = input_event->get_controller_index();
        c_controller_interface * controller = controller_get(controller_index);
        c_game_variant * game_variant = pipe->get_edited_game_variant();
        s_content_item_metadata metadata = *game_variant->get_active_variant()->get_metadata();

        if (controller->is_unsigned_in_user() || controller->is_guest())
        {
            user_interface_error_manager_get()->post_error(k_string_id_error_temp_or_guest, controller_index, false);
            generate_event(_event_error, "cui:save_game_variant_as_component: temp or guest profiles can't save content");
        }
        else if (content_get_controller_state(controller_index) != _content_controller_state_ready)
        {
            user_interface_offer_opportunity_to_select_storage_device(controller_index, NONE, NONE);
        }
        else if (!content_item_metadata_valid(&metadata))
        {
            generate_event(_event_error, "cui:save_game_variant_as_component: metadata invalid; cannot save");
        }
        else
        {
            content_item_metadata_set_display_information(
                &metadata,
                m_display_name.get_string(),
                m_display_description.get_string());
            content_item_metadata_create_or_modify(
                &metadata,
                game_variant->get_active_variant()->get_built_in(),
                controller_index);
            game_variant->get_active_variant_writeable()->set_metadata(&metadata);
            global_preferences_set_game_variant(game_variant, s_owned_content_item());

            content_item_build_mini_metadata_from_metadata(&m_mini_metadata, &metadata);
            m_blf_file.content_header.metadata = metadata;
            m_blf_file.end_of_file.authentication_data_size =
                reinterpret_cast<unsigned char *>(&m_blf_file.end_of_file) - reinterpret_cast<unsigned char *>(&m_blf_file);
            m_blf_file.variant.encode_from(game_variant);

            c_saved_game_file_save_buffer_to_content_item_async save_task(
                &m_blf_file,
                sizeof(m_blf_file),
                k_save_buffer_block_size);
            m_task.construct(
                controller_index,
                &m_mini_metadata,
                &m_display_name,
                static_cast<unsigned int>(sizeof(m_blf_file)),
                true,
                &save_task);

            if (c_content_create_close_item_async<c_saved_game_file_save_buffer_to_content_item_async>::submit(
                m_task.get(),
                &m_cancel,
                &m_async_task))
            {
                cui_in_progress_reference_create(
                    &m_in_progress_reference,
                    update_context,
                    controller_index,
                    k_string_id_in_progress_title,
                    k_string_id_in_progress_message);
                m_result_event_component.set_input_event(input_event->get_input_event());
                m_result_event_component.set_event_name(k_string_id_invalid);
            }
            else
            {
                m_task.destruct();
                generate_event(_event_error, "cui:save_game_variant_as_component: failed to submit save to content item task");
            }
        }
    }
    }
}

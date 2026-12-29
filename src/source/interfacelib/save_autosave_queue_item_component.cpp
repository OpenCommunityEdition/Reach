/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include <xtl.h>

#include "omaha\interface\components\save_autosave_queue_item_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\content_item_data_component_base.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_save_autosave_queue_item_component_type_name = 0x0010011A,
    k_save_autosave_queue_item_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_save_autosave_queue_item_component_properties[] =
{
    {
        { 0x000E0033, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_save_autosave_queue_item_component, c_autosave_queue_data_component *, &c_save_autosave_queue_item_component::get_autosave_queue_data>,
        cui_set_scalar_property_by_value<c_save_autosave_queue_item_component, c_autosave_queue_data_component *, &c_save_autosave_queue_item_component::set_autosave_queue_data>,
    },
    {
        { 0x000E034B, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_save_autosave_queue_item_component, long, &c_save_autosave_queue_item_component::get_item_index>,
        cui_set_scalar_property_by_value<c_save_autosave_queue_item_component, long, &c_save_autosave_queue_item_component::set_item_index>,
    },
    {
        { 0x000E0545, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_save_autosave_queue_item_component, c_input_event_component *, &c_save_autosave_queue_item_component::get_result_event_component>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_save_autosave_queue_item_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_save_autosave_queue_item_component_type_name,
    k_save_autosave_queue_item_component_category,
    cui_component_create<c_save_autosave_queue_item_component>,
    cui_component_clone<c_save_autosave_queue_item_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_save_autosave_queue_item_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_save_autosave_queue_item_component_properties,
    NUMBEROF(g_save_autosave_queue_item_component_properties));

/* ---------- public code */

c_save_autosave_queue_item_component::c_save_autosave_queue_item_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_save_autosave_queue_item_component>::get(),
        c_cui_class_property_table<c_save_autosave_queue_item_component>::get_instance()),
    m_autosave_queue_data(NULL),
    m_item_index(-1),
    m_mini_metadata(),
    m_display_name(),
    m_cancel(0),
    m_task(),
    m_async_task(),
    m_in_progress_reference(),
    m_result_event_component()
{
}

c_save_autosave_queue_item_component::c_save_autosave_queue_item_component(
    c_save_autosave_queue_item_component const & other) :
    c_event_handler_component(other),
    m_autosave_queue_data(other.m_autosave_queue_data),
    m_item_index(other.m_item_index),
    m_mini_metadata(),
    m_display_name(),
    m_cancel(0),
    m_task(),
    m_async_task(),
    m_in_progress_reference(),
    m_result_event_component()
{
}

c_save_autosave_queue_item_component::~c_save_autosave_queue_item_component(void)
{
    if (m_async_task.is_busy())
    {
        m_cancel.set(1);
        m_async_task.yield_until_done();
    }
}

/* ---------- protected code */

void c_save_autosave_queue_item_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);
    if (m_async_task.is_valid() && m_async_task.is_complete())
    {
        bool const task_succeeded = (m_async_task.get_result() != 0);
        long error_name = -1;
        if (task_succeeded)
        {
            s_content_enumeration_result result;
            result.mini_metadata = m_mini_metadata;
            result.platform_handle = *m_task.get_const()->get_platform_handle();
            user_interface_content_broadcast_addition_change(
                m_result_event_component.get_controller_index(),
                result);
            switch (m_item.metadata.general.type)
            {
            case 6:
                error_name = 0x000400C2;
                break;
            case 5:
                error_name = 0x000400C3;
                break;
            case 3:
                error_name = 0x000400C1;
                break;
            default:
                break;
            }
        }
        else
        {
            switch (m_item.metadata.general.type)
            {
            case 6:
                error_name = 0x0004006E;
                break;
            case 5:
                error_name = 0x0004006F;
                break;
            case 3:
                error_name = 0x0004006D;
                break;
            default:
                break;
            }
            generate_event(_event_error, "cui:save_autosave_queue_item_component: failed to copy into content item");
        }
        if (error_name != -1)
        {
            user_interface_error_manager_get()->post_error(
                error_name,
                m_result_event_component.get_controller_index(),
                false);
        }
        m_result_event_component.set_event_name(task_succeeded ? 0x0008009F : 0x000800A0);
        m_in_progress_reference.destroy();
        m_async_task.reset();
        m_task.destruct();
        m_cancel.set(0);
    }
    else
    {
        m_result_event_component.set_event_name(k_string_id_invalid);
    }
}

void c_save_autosave_queue_item_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event_component)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event_component);
    if (input_event != NULL &&
        !m_async_task.is_valid() &&
        m_autosave_queue_data != NULL &&
        m_item_index >= 0 &&
        m_item_index < m_autosave_queue_data->get_item_count())
    {
        e_controller_index controller_index = input_event->get_controller_index();
        c_controller_interface * controller = controller_get(controller_index);
        s_autosave_queue_item const * item = m_autosave_queue_data->get_item(m_item_index);
        if (controller->is_unsigned_in_user() || controller->is_guest())
        {
            user_interface_error_manager_get()->post_error(0x000400A5, controller_index, false);
            generate_event(_event_error, "cui:save_autosave_queue_item_component: Temp and guest profiles cannot save data.");
        }
        else if (content_get_controller_state(controller_index) != _content_controller_state_ready)
        {
            user_interface_offer_opportunity_to_select_storage_device(controller_index, NONE, NONE);
        }
        else
        {
            m_item = *item;
            m_cancel.set(0);
            content_item_build_mini_metadata_from_metadata(&m_mini_metadata, &m_item.metadata);
            m_display_name.set(m_item.metadata.display.name);
            m_task.construct(
                controller_index,
                &m_mini_metadata,
                &m_display_name,
                m_item.file_size,
                true,
                c_saved_game_file_copy_to_content_item_async(
                    m_block_buffer,
                    sizeof(m_block_buffer),
                    &m_item.file));
            if (!c_content_create_close_item_async<c_saved_game_file_copy_to_content_item_async>::submit(
                m_task.get(),
                &m_cancel,
                &m_async_task))
            {
                m_task.destruct();
                generate_event(_event_warning, "cui:save_autosave_queue_item_component: failed to submit save to content item teask");
            }
            else
            {
                long title_id = NONE;
                long message_id = NONE;
                switch (m_item.metadata.general.type)
                {
                case 6:
                    title_id = 0x000200FA;
                    message_id = 0x000200FB;
                    break;
                case 5:
                    title_id = 0x000200FC;
                    message_id = 0x000200FD;
                    break;
                case 3:
                    title_id = 0x000200FE;
                    message_id = 0x000200FF;
                    break;
                default:
                    break;
                }
                cui_in_progress_reference_create(
                    &m_in_progress_reference,
                    update_context,
                    controller_index,
                    title_id,
                    message_id);
                m_result_event_component.set_input_event(input_event->get_input_event());
            }
        }
    }
}

/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include <new>

#include "omaha\interface\components\save_game_variant_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\gui_pregame_setup_manager.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\main\game_preferences.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

enum
{
    k_save_game_variant_component_type_name = 0x0010011C,
    k_save_game_variant_component_category = 9,
    k_save_game_variant_options_dialog = 0x00060027,
    k_save_game_variant_options_dirty_dialog = 0x00060028,
    k_save_game_variant_options_nonwriteable_dialog = 0x00060029,
    k_save_game_variant_in_progress_title = 0x000200FA,
    k_save_game_variant_in_progress_message = 0x000200FB,
    k_save_game_variant_succeeded_error = 0x000400C2,
    k_save_game_variant_failed_error = 0x0004006E,
    k_save_game_variant_need_profile_error = 0x000400A5,
    k_save_game_variant_result_true = 0x0008009F,
    k_save_game_variant_result_false = 0x000800A0,
    k_save_game_variant_property_screen_pipe = 0x000E0568,
    k_save_game_variant_property_result_event = 0x000E0545,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_save_game_variant_component_properties[] =
{
    {
        { k_save_game_variant_property_screen_pipe, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_save_game_variant_component, c_game_settings_pipe_component *, &c_save_game_variant_component::get_game_settings_pipe_component>,
        cui_set_scalar_property_by_value<c_save_game_variant_component, c_game_settings_pipe_component *, &c_save_game_variant_component::set_game_settings_pipe_component>,
    },
    {
        { k_save_game_variant_property_result_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_save_game_variant_component, c_input_event_component *, &c_save_game_variant_component::get_result_event_component>,
        NULL,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_save_game_variant_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_save_game_variant_component_type_name,
    k_save_game_variant_component_category,
    cui_component_create<c_save_game_variant_component>,
    cui_component_clone<c_save_game_variant_component>,
    cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_save_game_variant_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_save_game_variant_component_properties,
    NUMBEROF(g_save_game_variant_component_properties));

/* ---------- public code */

c_save_game_variant_component::c_save_game_variant_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_save_game_variant_component>::get(),
        c_cui_class_property_table<c_save_game_variant_component>::get_instance()),
    m_game_settings_pipe_component(NULL),
    m_dialog_reference(),
    m_owned_content_item(),
    m_platform_handle(),
    m_blffile_game_variant(),
    m_cancel(),
    m_open_close_task_data(),
    m_async_task(),
    m_in_progress_reference(),
    m_result_event_component()
{
}

c_save_game_variant_component::c_save_game_variant_component(c_save_game_variant_component const & other) :
    c_event_handler_component(other),
    m_game_settings_pipe_component(other.m_game_settings_pipe_component),
    m_dialog_reference(),
    m_owned_content_item(),
    m_platform_handle(),
    m_blffile_game_variant(),
    m_cancel(),
    m_open_close_task_data(),
    m_async_task(),
    m_in_progress_reference(),
    m_result_event_component()
{
}

c_save_game_variant_component::~c_save_game_variant_component(void)
{
    if (m_async_task.is_busy())
    {
        m_cancel.set(1);
        m_async_task.yield_until_done();
    }
}

/* ---------- private code */

void c_save_game_variant_component::do_update(c_cui_update_context * update_context)
{
    m_result_event_component.set_event_name(-1);
    c_event_handler_component::do_update(update_context);

    s_cui_dialog_result dialog_result;
    if (m_dialog_reference.get_result(&dialog_result))
    {
        bool keep_changes = false;
        bool save_changes = false;
        bool revert_changes = false;

        if (dialog_result.dialog_name == k_save_game_variant_options_nonwriteable_dialog)
        {
            revert_changes = (dialog_result.selection_index == 1);
        }
        else if (dialog_result.dialog_name == k_save_game_variant_options_dirty_dialog)
        {
            keep_changes = (dialog_result.selection_index == 0);
            save_changes = (dialog_result.selection_index == 1);
            revert_changes = (dialog_result.selection_index == 2);
        }
        else if (dialog_result.dialog_name == k_save_game_variant_options_dialog)
        {
            keep_changes = (dialog_result.selection_index == 0);
        }

        if (save_changes)
        {
            save(update_context, dialog_result.selection_event);
        }
        else
        {
            if (revert_changes)
            {
                c_game_settings_pipe * pipe =
                    m_game_settings_pipe_component != NULL ? m_game_settings_pipe_component->get_pipe() : NULL;
                if (pipe == NULL)
                {
                    generate_event(_event_error, "cui:save_game_variant_component: invalid game settings pipe");
                }
                else
                {
                    pipe->revert();
                    update_context->close_root_screen();
                }
            }

            m_result_event_component.set_event_name(dialog_result.selection_value);
        }
    }

    if (m_async_task.is_complete())
    {
        long error_name = k_save_game_variant_succeeded_error;
        long result_event_name = k_save_game_variant_result_true;

        if (m_async_task.get_result() != _async_pending_bool_false)
        {
            c_game_settings_pipe * pipe =
                m_game_settings_pipe_component != NULL ? m_game_settings_pipe_component->get_pipe() : NULL;
            if (pipe == NULL)
            {
                generate_event(_event_error, "cui:save_game_variant_component: invalid game settings pipe");
            }
            else
            {
                pipe->set_revert_game_variant(pipe->get_edited_game_variant());
            }
        }
        else
        {
            error_name = k_save_game_variant_failed_error;
            result_event_name = k_save_game_variant_result_false;
        }

        user_interface_error_manager_get()->post_error(
            error_name,
            m_result_event_component.get_controller_index(),
            false);
        m_result_event_component.set_event_name(result_event_name);
        m_in_progress_reference.destroy();
        m_async_task.reset();
        m_open_close_task_data.destruct();
    }
}

void c_save_game_variant_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(get_event());
    if (input_event == NULL)
    {
        generate_event(_event_error, "cui:save_game_variant_component: invalid event");
    }
    else
    {
        e_controller_index controller_index = input_event->get_controller_index();
        c_controller_interface const * controller = controller_get(controller_index);
        long dialog_name = -1;

        if (controller->is_unsigned_in_user() || controller->is_guest())
        {
            dialog_name = k_save_game_variant_options_nonwriteable_dialog;
        }
        else
        {
            c_game_settings_pipe const * pipe =
                m_game_settings_pipe_component != NULL ? m_game_settings_pipe_component->get_pipe() : NULL;
            if (pipe == NULL)
            {
                generate_event(_event_error, "cui:save_game_variant_component: invalid game settings pipe");
            }
            else
            {
                c_game_variant const * edited_game_variant = pipe->get_edited_game_variant();
                global_preferences_get_game_variant_owned_content_item(
                    edited_game_variant->get_game_engine_index(),
                    &m_owned_content_item);
                if (pregame_setup_manager_owned_content_item_matches_controller(m_owned_content_item, controller_index))
                {
                    dialog_name = k_save_game_variant_options_dirty_dialog;
                }
                else
                {
                    dialog_name = k_save_game_variant_options_dialog;
                }
            }
        }

        if (dialog_name != -1)
        {
            m_result_event_component.set_input_event(input_event->get_input_event());
            cui_dialog_reference_create(&m_dialog_reference, update_context, controller_index, dialog_name);
        }
    }
}

void c_save_game_variant_component::save(c_cui_update_context * update_context, c_cui_input_event const & input_event)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\save_game_variant_component.cpp"
    assert_tag_debug_untracked_jul_11_2011(253, m_game_settings_pipe_component);
    assert_tag_debug_untracked_jul_11_2011(254, m_owned_content_item.is_valid());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

    c_game_settings_pipe * pipe = m_game_settings_pipe_component->get_pipe();
    if (m_async_task.is_valid())
    {
        generate_event(_event_error, "cui:save_game_variant_component: task already in progress");
    }
    else
    {
        e_controller_index controller_index = input_event.get_controller_index();
        c_controller_interface const * controller = controller_get(controller_index);
        c_game_variant * edited_game_variant = pipe->get_edited_game_variant();
        s_content_item_metadata metadata = *edited_game_variant->get_active_variant()->get_metadata();

        if (controller->is_unsigned_in_user() || controller->is_guest())
        {
            user_interface_error_manager_get()->post_error(
                k_save_game_variant_need_profile_error,
                controller_index,
                false);
            generate_event(_event_error, "cui:save_game_variant_component: temp or guest profiles can't save content");
        }
        else if (content_get_controller_state(controller_index) != _content_controller_state_ready)
        {
            user_interface_offer_opportunity_to_select_storage_device(controller_index, -1, -1);
        }
        else if (!content_item_metadata_valid(&metadata))
        {
            generate_event(_event_error, "cui:save_game_variant_component: metadata invalid; cannot save");
        }
        else
        {
            content_item_metadata_create_or_modify(
                &metadata,
                edited_game_variant->get_active_variant()->get_built_in(),
                controller_index);
            edited_game_variant->get_active_variant_writeable()->set_metadata(&metadata);
            global_preferences_set_game_variant(edited_game_variant, m_owned_content_item);
            m_blffile_game_variant.content_header.metadata = metadata;
            m_blffile_game_variant.end_of_file.authentication_data_size =
                reinterpret_cast<unsigned char *>(&m_blffile_game_variant.end_of_file) -
                reinterpret_cast<unsigned char *>(&m_blffile_game_variant);
            m_blffile_game_variant.variant.encode_from(edited_game_variant);

            c_saved_game_file_save_buffer_to_content_item_async save_task(
                &m_blffile_game_variant,
                sizeof(m_blffile_game_variant),
                8192);
            m_platform_handle = m_owned_content_item.platform_handle;
            m_open_close_task_data.construct(
                controller_index,
                &m_platform_handle,
                c_flags<e_content_open_close_async_configuration_flag, unsigned char, k_content_open_close_async_configuration_flag_count>(),
                &save_task);

            if (t_open_close_task::submit(m_open_close_task_data.get(), &m_cancel, &m_async_task))
            {
                cui_in_progress_reference_create(
                    &m_in_progress_reference,
                    update_context,
                    controller_index,
                    k_save_game_variant_in_progress_title,
                    k_save_game_variant_in_progress_message);
            }
            else
            {
                m_open_close_task_data.destruct();
                generate_event(_event_error, "cui:save_game_variant: failed to submit save to content item task");
            }
        }
    }
}

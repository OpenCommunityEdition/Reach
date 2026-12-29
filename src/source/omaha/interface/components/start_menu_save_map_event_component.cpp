/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\start_menu_save_map_event_component.cpp"
#line 1 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\start_menu_save_map_event_component.cpp"

#include <xtl.h>

#include "omaha\interface\components\start_menu_save_map_event_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\main\game_preferences.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario_map_variant.h"

/* ---------- constants */

enum
{
    k_start_menu_save_map_event_component_type_name = 0x0010014D,
    k_start_menu_save_map_event_component_category = 13,

    k_property_result_event_component = 0x000E0545,

    k_string_id_confirm_dialog = 0x0006001A,
    k_string_id_in_progress_title = 0x000200FC,
    k_string_id_in_progress_message = 0x000200FD,
    k_string_id_error_success = 0x000400C3,
    k_string_id_error_failure = 0x0004006F,
    k_string_id_error_temp_or_guest = 0x000400A5,
    k_string_id_result_success = 0x0008009F,
    k_string_id_result_failure = 0x000800A0,

    k_save_buffer_block_size = 0x2000,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool global_preferences_get_mapeditor_map_variant_owned_content_item(
    s_owned_content_item * out_owned_content_item);
extern bool pregame_setup_manager_owned_content_item_matches_controller(
    s_owned_content_item const & owned_content_item,
    e_controller_index controller_index);

/* ---------- globals */

static s_cui_object_property_table_entry g_start_menu_save_map_event_component_properties[] =
{
    {
        { k_property_result_event_component, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_start_menu_save_map_event_component, c_input_event_component *, &c_start_menu_save_map_event_component::get_result_event_component>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_start_menu_save_map_event_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_start_menu_save_map_event_component_type_name,
    k_start_menu_save_map_event_component_category,
    cui_component_create<c_start_menu_save_map_event_component>,
    cui_component_clone<c_start_menu_save_map_event_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_start_menu_save_map_event_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_start_menu_save_map_event_component_properties,
    NUMBEROF(g_start_menu_save_map_event_component_properties));

/* ---------- public code */

c_start_menu_save_map_event_component::c_start_menu_save_map_event_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_start_menu_save_map_event_component>::get(),
        c_cui_class_property_table<c_start_menu_save_map_event_component>::get_instance()),
    m_confirm_dialog_reference(),
    m_owned_content_item(),
    m_platform_handle(),
    m_blf_file(),
    m_cancel(),
    m_task(),
    m_async_task(),
    m_in_progress_reference(),
    m_result_event_component()
{
}

c_start_menu_save_map_event_component::c_start_menu_save_map_event_component(
    c_start_menu_save_map_event_component const & other) :
    c_event_handler_component(other),
    m_confirm_dialog_reference(),
    m_owned_content_item(),
    m_platform_handle(),
    m_blf_file(),
    m_cancel(),
    m_task(),
    m_async_task(),
    m_in_progress_reference(),
    m_result_event_component()
{
}

c_start_menu_save_map_event_component::~c_start_menu_save_map_event_component(void)
{
    if (m_async_task.is_busy())
    {
        m_cancel.set(1);
        m_async_task.yield_until_done();
    }
}

/* ---------- protected code */

void c_start_menu_save_map_event_component::do_update(c_cui_update_context * update_context)
{
    m_result_event_component.set_event_name(k_string_id_invalid);
    c_event_handler_component::do_update(update_context);

    s_cui_dialog_result dialog_result;
    if (m_confirm_dialog_reference.get_result(&dialog_result) && dialog_result.selection_index == 0)
    {
        save(update_context, dialog_result.selection_event);
    }

    if (m_async_task.is_complete())
    {
        long error_name = k_string_id_error_success;
        long result_event_name = k_string_id_result_success;
        if (m_async_task.get_result() == _async_pending_bool_false)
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
}

void c_start_menu_save_map_event_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event_component)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(get_event());
    if (input_event == NULL)
    {
        generate_event(_event_error, "cui:save_game_variant_component: invalid event");
    }
    else
    {
        e_controller_index controller_index = input_event->get_controller_index();
        c_controller_interface * controller = controller_get(controller_index);
        global_preferences_get_mapeditor_map_variant_owned_content_item(&m_owned_content_item);
        if (controller->is_unsigned_in_user() || controller->is_guest())
        {
            user_interface_error_manager_get()->post_error(k_string_id_error_temp_or_guest, controller_index, false);
            generate_event(_event_error, "cui:start_menu_save_map_event_component: temp or guest profiles can't save content");
        }
        else if (!pregame_setup_manager_owned_content_item_matches_controller(m_owned_content_item, controller_index))
        {
            generate_event(_event_error, "cui:start_menu_save_map_event_component: no owned content item; can't save");
        }
        else
        {
            cui_dialog_reference_create(
                &m_confirm_dialog_reference,
                update_context,
                controller_index,
                k_string_id_confirm_dialog);
        }
    }
}

/* ---------- private code */

void c_start_menu_save_map_event_component::save(
    c_cui_update_context * update_context,
    c_cui_input_event const & input_event)
{
    assert_decomp(m_owned_content_item.is_valid(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\start_menu_save_map_event_component.cpp", 153);
    c_map_variant * map_variant = game_engine_get_runtime_map_variant();
    if (map_variant == NULL)
    {
        generate_event(_event_error, "cui:start_menu_save_map_event_component: map variant unavailable");
    }
    else if (m_async_task.is_valid())
    {
        generate_event(_event_error, "cui:start_menu_save_map_event_component: task already in progress");
    }
    else
    {
        e_controller_index controller_index = input_event.get_controller_index();
        s_content_item_metadata metadata = *map_variant->get_metadata();
        if (content_get_controller_state(controller_index) != _content_controller_state_ready)
        {
            user_interface_offer_opportunity_to_select_storage_device(controller_index, NONE, NONE);
        }
        else if (!content_item_metadata_valid(&metadata))
        {
            generate_event(_event_error, "cui:start_menu_save_map_event_component: metadata invalid; cannot save");
        }
        else
        {
            content_item_metadata_create_or_modify(&metadata, map_variant->get_built_in(), controller_index);
            map_variant->set_metadata(&metadata);
            global_preferences_set_mapeditor_map_variant(map_variant, m_owned_content_item);
            global_preferences_set_multiplayer_map_variant(map_variant, m_owned_content_item);

            m_blf_file.content_header.metadata = metadata;
            m_blf_file.variant.encode_from(map_variant);
            m_blf_file.end_of_file.authentication_data_size =
                reinterpret_cast<unsigned char *>(&m_blf_file.end_of_file) - reinterpret_cast<unsigned char *>(&m_blf_file);

            c_saved_game_file_save_buffer_to_content_item_async save_task(
                &m_blf_file,
                sizeof(m_blf_file),
                k_save_buffer_block_size);
            m_platform_handle = m_owned_content_item.platform_handle;
            m_task.construct(
                controller_index,
                &m_platform_handle,
                c_flags<e_content_open_close_async_configuration_flag, unsigned char, k_content_open_close_async_configuration_flag_count>(),
                &save_task);

            if (c_content_open_close_item_async<c_saved_game_file_save_buffer_to_content_item_async>::submit(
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
                m_result_event_component.set_input_event(&input_event);
            }
            else
            {
                m_task.destruct();
                generate_event(_event_error, "cui:start_menu_save_map_event_component: failed to submit save to content item teask");
            }
        }
    }
}

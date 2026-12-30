/* ---------- headers */

#include <new>
#include "omaha\interface\components\save_content_item_as_component.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\content_item_full_data_component.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\saved_game_files.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\save_content_item_as_component.cpp"

/* ---------- globals */

static s_cui_object_property_table_entry g_save_content_item_as_properties[] =
{
    {
        { 0x000E0128, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_save_content_item_as_component, c_content_item_full_data_component *, &c_save_content_item_as_component::get_content_item_full_data>,
        cui_set_scalar_property_by_value<c_save_content_item_as_component, c_content_item_full_data_component *, &c_save_content_item_as_component::set_content_item_full_data>
    },
    {
        { 0x000E034B, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_save_content_item_as_component, long, &c_save_content_item_as_component::get_item_index>,
        cui_set_scalar_property_by_value<c_save_content_item_as_component, long, &c_save_content_item_as_component::set_item_index>
    },
    {
        { 0x000E01EC, _cui_property_type_const_wchar_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_save_content_item_as_component, wchar_t const *, &c_save_content_item_as_component::get_display_name>,
        cui_set_scalar_property_by_value<c_save_content_item_as_component, wchar_t const *, &c_save_content_item_as_component::set_display_name>
    },
    {
        { 0x000E0545, _cui_property_type_component_ptr, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_save_content_item_as_component, c_input_event_component *, &c_save_content_item_as_component::get_result_event_component>,
        NULL
    },
};

s_cui_component_description const c_cui_class_component_description<c_save_content_item_as_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    0x0010011B,
    9,
    &cui_component_create<c_save_content_item_as_component>,
    &cui_component_clone<c_save_content_item_as_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_save_content_item_as_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_save_content_item_as_properties,
    sizeof(g_save_content_item_as_properties) / sizeof(g_save_content_item_as_properties[0]));

/* ---------- public code */

c_save_content_item_as_component::c_save_as_async::c_save_as_async(
    unsigned char * buffer, unsigned int size, s_content_item_metadata const * metadata) :
    m_state(_state_copy), m_copy(buffer, size), m_metadata(metadata)
{
    assert_tag_debug_untracked_jul_11_2011(105, m_metadata);
}

c_save_content_item_as_component::c_save_as_async * c_save_content_item_as_component::c_save_as_async::initialize(
    s_content_item_mini_metadata const & first_mini_metadata, s_opened_content_item const & first_item,
    s_content_item_mini_metadata const & second_mini_metadata, s_opened_content_item const & second_item)
{
    assert_tag_debug_untracked_jul_11_2011(115, VALID_INDEX(first_mini_metadata.type, k_content_item_type_count));
    assert_tag_debug_untracked_jul_11_2011(116, VALID_INDEX(second_mini_metadata.type, k_content_item_type_count));
    s_static_string<256> first_filename;
    s_static_string<256> second_filename;
    first_filename.set(saved_game_files_get_filename_for_type(first_mini_metadata.type));
    second_filename.set(saved_game_files_get_filename_for_type(second_mini_metadata.type));
    content_build_file_reference(&first_item, &first_filename, &m_source);
    content_build_file_reference(&second_item, &second_filename, &m_target);
    return this;
}

e_async_pending_bool c_save_content_item_as_component::c_save_as_async::update(c_synchronized_int32 * cancel)
{
    e_async_pending_bool result = _async_pending_bool_pending;
    switch (m_state)
    {
    case _state_copy:
        result = update_copy(cancel);
        break;
    case _state_update_metadata:
        result = update_update_metadata(cancel);
        break;
    }
    return result;
}

e_async_pending_bool c_save_content_item_as_component::c_save_as_async::update_copy(c_synchronized_int32 * cancel)
{
    e_async_pending_bool result = m_copy(&m_source, &m_target, cancel);
    if (result == _async_pending_bool_true)
    {
        switch_state(_state_update_metadata);
        result = _async_pending_bool_pending;
    }
    return result;
}

e_async_pending_bool c_save_content_item_as_component::c_save_as_async::update_update_metadata(c_synchronized_int32 * cancel)
{
    return m_update_metadata(&m_target, m_metadata, cancel);
}

c_save_content_item_as_component::c_save_content_item_as_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_save_content_item_as_component>::get(),
        c_cui_class_property_table<c_save_content_item_as_component>::get_instance()),
    m_content_item_full_data(NULL),
    m_item_index(-1)
{
}

c_save_content_item_as_component::c_save_content_item_as_component(c_save_content_item_as_component const & other) :
    c_event_handler_component(other),
    m_content_item_full_data(other.m_content_item_full_data),
    m_item_index(other.m_item_index)
{
}

c_save_content_item_as_component::~c_save_content_item_as_component(void)
{
    if (m_async_task.is_busy())
    {
        m_cancel.set(1);
        m_async_task.yield_until_done();
    }
}

void c_save_content_item_as_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);
    if (m_async_task.is_valid() && m_async_task.is_complete())
    {
        bool result = m_async_task.get_result() ? true : false;
        long error = -1;
        long result_event_name = -1;
        if (result)
        {
            s_content_enumeration_result item;
            item.mini_metadata = m_item.mini_metadata;
            item.platform_handle = m_save_task->get_second_platform_handle();
            user_interface_content_broadcast_addition_change(m_result_event_component.get_controller_index(), item);
            switch (m_metadata.general.type)
            {
            case _content_item_type_screenshot:
                error = 0x400C4;
                break;
            case _content_item_type_game_variant:
                error = 0x400C2;
                break;
            case _content_item_type_map_variant:
                error = 0x400C3;
                break;
            case _content_item_type_film:
            case _content_item_type_film_clip:
                error = 0x400C1;
                break;
            }
            result_event_name = 0x8009F;
        }
        else
        {
            switch (m_metadata.general.type)
            {
            case _content_item_type_screenshot:
                error = 0x40071;
                break;
            case _content_item_type_game_variant:
                error = 0x4006E;
                break;
            case _content_item_type_map_variant:
                error = 0x4006F;
                break;
            case _content_item_type_film:
            case _content_item_type_film_clip:
                error = 0x4006D;
                break;
            }
            result_event_name = 0x800A0;
            generate_event(_event_error, "cui:save_content_item_as_component: failed to save as");
        }
        if (error != -1)
        {
            user_interface_error_manager_get()->post_error(error, m_result_event_component.get_controller_index(), false);
        }
        m_result_event_component.set_event_name(result_event_name);
        m_in_progress_reference.destroy();
        m_async_task.reset();
        m_save_task.reset();
    }
    else
    {
        m_result_event_component.set_event_name(-1);
    }
}

void c_save_content_item_as_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (m_async_task.is_valid())
    {
        generate_event(_event_error, "cui:save_content_item_as_component: task already in progress; aborting");
    }
    else if (!input_event)
    {
        generate_event(_event_error, "cui:save_content_item_as_component: invalid event");
    }
    else if (!m_content_item_full_data)
    {
        generate_event(_event_error, "cui:save_content_item_as_component: missing content item full data");
    }
    else if (!VALID_INDEX(m_item_index, m_content_item_full_data->get_item_count()))
    {
        generate_event(_event_error, "cui:save_content_item_as_component: invalid item index %d", m_item_index);
    }
    else
    {
        e_controller_index controller_index = input_event->get_controller_index();
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->is_unsigned_in_user() || controller->is_guest())
        {
            user_interface_error_manager_get()->post_error(0x400A5, controller_index, false);
            generate_event(_event_error, "cui:save_content_item_as_component: Temp or guest profiles can't save content.");
        }
        else if (content_get_controller_state(controller_index) != _content_controller_state_ready)
        {
            user_interface_offer_opportunity_to_select_storage_device(controller_index, -1, -1);
        }
        else
        {
            c_content_item_full_data_component::s_item const * item = m_content_item_full_data->get_item(m_item_index);
            if (item && item->metadata_valid)
            {
                e_controller_index save_controller_index = input_event->get_controller_index();
                m_metadata = item->metadata;
                if (!m_display_name.is_equal(m_metadata.display.name))
                {
                    content_item_metadata_set_display_name(&m_metadata, m_display_name.get_string());
                    content_item_metadata_create_or_modify(&m_metadata, false, save_controller_index);
                }
                content_item_build_mini_metadata_from_metadata(&m_item.mini_metadata, &m_metadata);
                m_item.platform_handle = item->platform_handle;
                c_cui_unique_ptr<t_save_task>(new (__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 344, _ui_allocation_marker)
                    t_save_task(save_controller_index, &m_item.platform_handle, &m_item.mini_metadata, &m_display_name,
                        m_metadata.general.file_size, true, c_save_as_async(m_copy_buffer, k_copy_buffer_size, &m_metadata))).swap(m_save_task);
                if (m_save_task && t_save_task::submit(m_save_task.get(), &m_cancel, &m_async_task))
                {
                    long title = -1;
                    long message = -1;
                    switch (m_metadata.general.type)
                    {
                    case _content_item_type_screenshot:
                        title = 0x20106;
                        message = 0x20107;
                        break;
                    case _content_item_type_game_variant:
                        title = 0x200FA;
                        message = 0x200FB;
                        break;
                    case _content_item_type_map_variant:
                        title = 0x200FC;
                        message = 0x200FD;
                        break;
                    case _content_item_type_film:
                    case _content_item_type_film_clip:
                        title = 0x200FE;
                        message = 0x200FF;
                        break;
                    }
                    cui_in_progress_reference_create(&m_in_progress_reference, update_context, save_controller_index, title, message);
                    m_result_event_component.set_input_event(input_event->get_input_event());
                }
                else
                {
                    m_save_task.reset();
                    generate_event(_event_error, "cui:save_content_item_as_component: failed to submit save as task");
                }
            }
            else
            {
                generate_event(_event_error, "cui:save_content_item_as_component: failed to fetch metadata");
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

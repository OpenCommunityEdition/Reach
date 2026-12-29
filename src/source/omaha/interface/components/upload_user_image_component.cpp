/* ---------- headers */

#include "omaha\interface\components\upload_user_image_component.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\jpeg\jpeg_argb_image.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\networking\online\files\online_file_transfer_manager.h"
#include "omaha\networking\online\files\online_file_transfer_tracker.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\shell\shell_xenon.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"

/* ---------- constants */

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\upload_user_image_component.cpp"

enum
{
    k_property_user_image_widget = 0x000E066F,
    k_property_result_event = 0x000E0545,

    k_string_id_true = 0x0008009F,
    k_string_id_false = 0x000800A0,

    k_string_id_in_progress_title = 0x00020102,
    k_string_id_in_progress_message = 0x00020103,
};

/* ---------- prototypes */

extern bool player_rewards_reward_state_is_online(e_controller_index controller_index);
unsigned long abgr_to_argb(unsigned long abgr);
unsigned long argb_to_rgba(unsigned long argb);

/* ---------- globals */

static s_cui_object_property_table_entry g_upload_user_image_component_properties[] =
{
    {
        { k_property_user_image_widget, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_upload_user_image_component, c_user_image_widget *, &c_upload_user_image_component::get_user_image_widget>,
        cui_set_scalar_property_by_value<c_upload_user_image_component, c_user_image_widget *, &c_upload_user_image_component::set_user_image_widget>,
    },
    {
        { k_property_result_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_upload_user_image_component, c_input_event_component *, &c_upload_user_image_component::get_result_event_component>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_upload_user_image_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_upload_user_image_component_properties,
    NUMBEROF(g_upload_user_image_component_properties));

s_cui_component_description const c_cui_class_component_description<c_upload_user_image_component>::g_instance =
{
    reinterpret_cast<void *>(0x00025000),
    6,
    5,
    reinterpret_cast<c_cui_component * (*)(void)>(cui_component_create<c_upload_user_image_component>),
    reinterpret_cast<c_cui_component * (*)(c_cui_component const *)>(cui_component_clone<c_upload_user_image_component>),
    cui_component_destroy,
};

/* ---------- public code */

bool c_upload_user_image_component::c_write_file_async::submit(
    c_write_file_async * self,
    s_file_reference * file_reference,
    c_custom_bitmap_ptr const * image,
    c_synchronized_int32 * cancel_flag,
    c_async_task<e_async_pending_bool> * out_task)
{
    if (cancel_flag != NULL)
    {
        cancel_flag->set(0);
    }

    return async_function_submit(
        async_function_make(
            &c_write_file_async::update,
            self,
            file_reference,
            image,
            cancel_flag),
        k_async_priority,
        k_async_category,
        out_task);
}

e_async_pending_bool c_upload_user_image_component::c_write_file_async::update(
    s_file_reference * file_reference,
    c_custom_bitmap_ptr const * image,
    c_synchronized_int32 * cancel_flag)
{
    assert_tag_debug_untracked_jul_11_2011(162, file_reference);
    assert_tag_debug_untracked_jul_11_2011(163, image);
    assert_tag_debug_untracked_jul_11_2011(164, *image);

    e_async_pending_bool result = _async_pending_bool_pending;
    if (cancel_flag != NULL && cancel_flag->peek() != 0)
    {
        switch (m_state)
        {
        case _state_create_or_open:
            result = _async_pending_bool_false;
            break;
        case _state_write_start:
        case _state_write_block:
        case _state_write_end:
            switch_state(_state_close_and_delete);
            break;
        }
    }

    if (result == _async_pending_bool_pending)
    {
        switch (m_state)
        {
        case _state_create_or_open:
            result = create_or_open(file_reference);
            break;
        case _state_write_start:
            write_start(image);
            break;
        case _state_write_block:
            write_block(image);
            break;
        case _state_write_end:
            write_end();
            break;
        case _state_close_and_delete:
            close_and_delete(file_reference);
            result = _async_pending_bool_false;
            break;
        case _state_flush_and_close:
            flush_and_close(file_reference);
            result = _async_pending_bool_true;
            break;
        }
    }

    return result;
}

void c_upload_user_image_component::c_write_file_async::switch_state(e_state state)
{
    m_state = state;
}

e_async_pending_bool c_upload_user_image_component::c_write_file_async::create_or_open(s_file_reference * file_reference)
{
    unsigned long error_code = 0;
    e_async_pending_bool result = _async_pending_bool_false;

    if (file_create_parent_directories_if_not_present(file_reference)
        && (!file_exists(file_reference) || file_delete(file_reference))
        && file_create(file_reference)
        && file_open(file_reference, _permission_read_bit | _permission_write_bit, &error_code))
    {
        m_file_writer.initialize(file_reference);
        switch_state(_state_write_start);
        result = _async_pending_bool_pending;
    }

    return result;
}

void c_upload_user_image_component::c_write_file_async::write_start(c_custom_bitmap_ptr const * image)
{
    s_jpeg_argb_image target_image;
    s_blf_chunk_start_of_file prologue;
    (*image)->get_jpeg_argb_image(&target_image);

    s_user_image_chunk out_chunk(
        static_cast<unsigned short>(target_image.width),
        static_cast<unsigned short>(target_image.height),
        static_cast<unsigned short>(target_image.pitch));
    if (!m_file_writer.write(reinterpret_cast<char const *>(&prologue), sizeof(prologue)))
    {
        switch_state(_state_close_and_delete);
    }
    else if (!m_file_writer.write(reinterpret_cast<char const *>(&out_chunk), sizeof(out_chunk)))
    {
        switch_state(_state_close_and_delete);
    }
    else
    {
        m_remaining_bytes = out_chunk.data_size;
        switch_state(_state_write_block);
    }
}

s_user_image_chunk::s_user_image_chunk(
    unsigned short format_value,
    unsigned short width_value,
    unsigned short height_value)
{
    format = format_value;
    width = width_value;
    height = height_value;
    unused = 0;
    data_size = height_value * width_value * 4;
    header.setup(k_chunk_type, sizeof(s_user_image_chunk) + data_size, k_version_major, k_version_minor);
}

void c_upload_user_image_component::c_write_file_async::write_block(c_custom_bitmap_ptr const * image)
{
    s_jpeg_argb_image raw_image;
    (*image)->get_jpeg_argb_image(&raw_image);

    unsigned long write_size = MIN(k_max_image_data_size, m_remaining_bytes);
    assert_tag_debug_untracked_jul_11_2011(272, write_size % 4 == 0);

    unsigned char staging_buffer[k_max_image_data_size];
    unsigned long * read_ptr = reinterpret_cast<unsigned long *>(
        reinterpret_cast<unsigned char *>(raw_image.pixels) + raw_image.get_size_in_bytes() - m_remaining_bytes);
    unsigned long * limit = reinterpret_cast<unsigned long *>(reinterpret_cast<unsigned char *>(read_ptr) + write_size);
    unsigned long * destination = reinterpret_cast<unsigned long *>(staging_buffer);

    while (read_ptr < limit)
    {
        unsigned long * current_source = read_ptr;
        unsigned long * current_destination = destination;
        *current_destination = argb_to_rgba(abgr_to_argb(*current_source));
        ++read_ptr;
        ++destination;
    }

    if (!m_file_writer.write(reinterpret_cast<char const *>(staging_buffer), write_size))
    {
        switch_state(_state_close_and_delete);
        return;
    }

    m_remaining_bytes -= write_size;
    if (m_remaining_bytes == 0)
    {
        switch_state(_state_write_end);
    }
}

long s_jpeg_argb_image::get_size_in_bytes(void)
{
    long bytes_per_pixel = 4;
    return pitch * height * bytes_per_pixel;
}

unsigned long abgr_to_argb(unsigned long abgr)
{
    return (abgr & 0xFF00FF00) | ((abgr << 16) & 0x00FF0000) | ((abgr >> 16) & 0x000000FF);
}

unsigned long argb_to_rgba(unsigned long argb)
{
    return ((argb << 8) & 0xFFFFFF00) | ((argb >> 24) & 0x000000FF);
}

void c_upload_user_image_component::c_write_file_async::write_end(void)
{
    s_blf_chunk_end_of_file end_of_file;
    end_of_file.authentication_data_size = m_file_writer.get_position();
    if (m_file_writer.write(reinterpret_cast<char const *>(&end_of_file), sizeof(end_of_file)))
    {
        switch_state(_state_flush_and_close);
    }
    else
    {
        switch_state(_state_close_and_delete);
    }
}

void c_upload_user_image_component::c_write_file_async::close_and_delete(s_file_reference * file_reference)
{
    file_close(file_reference);
    file_delete(file_reference);
}

void c_upload_user_image_component::c_write_file_async::flush_and_close(s_file_reference * file_reference)
{
    m_file_writer.flush();
    shell_flush_utility_drive();
    file_close(file_reference);
}

c_upload_user_image_component::c_upload_user_image_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_upload_user_image_component>::get(),
        c_cui_class_property_table<c_upload_user_image_component>::get_instance()),
    m_user_image_widget(NULL),
    m_image(),
    m_controller_index(k_no_controller),
    m_player_xuid(0),
    m_file_path(),
    m_cancel_flag(),
    m_write_file_async(),
    m_write_file_task(),
    m_in_progress_reference(),
    m_result_event_component()
{
}

c_upload_user_image_component::c_write_file_async::c_write_file_async(void) :
    m_state(_state_create_or_open),
    m_file_writer(),
    m_remaining_bytes(0)
{
}

c_upload_user_image_component::c_upload_user_image_component(c_upload_user_image_component const & other) :
    c_event_handler_component(other),
    m_user_image_widget(other.m_user_image_widget),
    m_image(),
    m_controller_index(other.m_controller_index),
    m_player_xuid(0),
    m_file_path(),
    m_cancel_flag(),
    m_write_file_async(),
    m_write_file_task(),
    m_in_progress_reference(),
    m_result_event_component()
{
}

c_upload_user_image_component::~c_upload_user_image_component(void)
{
    if (m_write_file_task.is_busy())
    {
        m_cancel_flag.set(1);
        m_write_file_task.yield_until_done();
    }
}

void c_upload_user_image_component::do_update(c_cui_update_context * update_context)
{
    m_result_event_component.set_event_name(k_string_id_invalid);
    c_event_handler_component::do_update(update_context);

    if (!m_write_file_task.is_valid())
    {
        if (m_image && m_image->is_ready())
        {
            if (!c_write_file_async::submit(
                &m_write_file_async,
                &m_file_reference,
                &m_image,
                &m_cancel_flag,
                &m_write_file_task))
            {
                m_in_progress_reference.destroy();
                if (m_user_image_widget != NULL)
                {
                    m_user_image_widget->release_image();
                }
                m_image.reset();
                generate_event(_event_error, "cui:upload_user_image: failed to submit task to write temp file");
            }
        }
    }
    else if (m_write_file_task.is_complete())
    {
        long result_event_name = k_string_id_false;
        m_in_progress_reference.destroy();
        if (m_user_image_widget != NULL)
        {
            m_user_image_widget->release_image();
        }
        m_image.reset();

        if (m_write_file_task.get_result() != _async_pending_bool_false)
        {
            generate_event(_event_message, "cui:upload_user_image: write temp file task succeeded");
            c_controller_interface * controller = controller_get(m_controller_index);
            c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
            c_online_file_transfer_tracker * tracker = online_file_transfer_tracker_get();
            if (profile != NULL)
            {
                profile->set_appearance_changed_recently(false);
            }
            if (tracker != NULL)
            {
                c_online_file_transfer transfer(m_player_xuid, m_file_path.get_string());
                transfer.set_delete_upload_source_file(true);
                tracker->enqueue_insert(transfer);
                result_event_name = k_string_id_true;
            }
            else
            {
                generate_event(_event_error, "cui:upload_user_image: tracker unavailable");
            }
        }
        else
        {
            generate_event(_event_error, "cui:upload_user_image: write temp file task failed");
        }

        m_result_event_component.set_event_name(result_event_name);
        m_write_file_task.reset();
    }
}

void c_custom_bitmap_ptr::reset(void)
{
    c_custom_bitmap_ptr().swap(*this);
}

void c_user_image_widget::release_image(void)
{
    m_image.reset();
}

void c_online_file_transfer::set_delete_upload_source_file(bool delete_source_file)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_transfer.h"
    assert_tag_debug_untracked_jul_11_2011(492, is_upload());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    m_flags.set(_flag_delete_upload_source_file, delete_source_file);
}

void c_upload_user_image_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (get_mode() == _cui_component_mode_running && input_event != NULL && !m_image && !m_write_file_task.is_valid())
    {
        e_controller_index controller_index = input_event->get_controller_index();
        if (!shell_has_utility_drive())
        {
            generate_event(_event_warning, "cui:upload_user_image: no utility drive; not uploading");
        }
        else if (controller_index < 0 || controller_index >= k_number_of_controllers)
        {
            generate_event(_event_error, "cui:upload_user_image: invalid controller index");
        }
        else if (m_user_image_widget == NULL)
        {
            generate_event(_event_error, "cui:upload_user_image: no user image widget provided!");
        }
        else if (get_network_configuration().sub_1AF4.m_u8_1AFE)
        {
            c_controller_interface * controller = controller_get(controller_index);
            c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
            if (controller->is_signed_in_to_live()
                && !controller->is_guest()
                && player_rewards_reward_state_is_online(controller_index)
                && profile != NULL
                && profile->has_appearance_changed_recently()
                && !network_life_cycle_in_matchmaking_prepare_map())
            {
                if (m_user_image_widget->allocate_image())
                {
                    m_image = m_user_image_widget->get_image();
                    assert_tag_debug_untracked_jul_11_2011(476, m_image);
                    m_controller_index = controller_index;
                    m_player_xuid = controller->get_player_xuid();
                    m_file_path.print("cache0:\\user_image\\%016I64x.bin", m_player_xuid);
                    file_reference_create_from_path(&m_file_reference, m_file_path.get_string(), false);
                    c_online_file_transfer transfer(m_player_xuid, m_file_path.get_string());
                    online_file_transfer_manager_delete_transfer(&transfer);
                    cui_in_progress_reference_create(
                        &m_in_progress_reference,
                        update_context,
                        m_controller_index,
                        k_string_id_in_progress_title,
                        k_string_id_in_progress_message);
                }
                else
                {
                    generate_event(_event_error, "cui:upload_user_image: user image widget failed to allocate image");
                }
            }
        }
    }

    if (!m_image && !m_write_file_task.is_valid())
    {
        m_result_event_component.set_event_name(k_string_id_false);
    }
}

c_custom_bitmap_ptr const & c_user_image_widget::get_image(void) const
{
    return m_image;
}

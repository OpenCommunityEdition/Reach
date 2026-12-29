/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include <new>
#include <xtl.h>
#include <xgraphics.h>
#include <string.h>

#include "omaha\interface\components\film_screenshot_storage_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\players.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_jpeg.h"
#include "omaha\interface\user_interface_string_verification.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\networking\online\online_files.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collisions.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\saved_games\content\content_item_metadata_internal.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_film_screenshot_storage_component_type_name = 0x0010007A,
    k_film_screenshot_storage_component_category = 13,

    k_property_state = 0x000E05DD,
    k_property_is_busy = 0x000E02FE,
    k_property_result_event_component = 0x000E0545,

    k_string_id_in_progress_screen = 0x000200C8,
    k_string_id_in_progress_title = 0x00020106,
    k_string_id_in_progress_message = 0x00020107,
    k_string_id_error_compress_or_save_failed = 0x00040071,
    k_string_id_error_save_succeeded = 0x000400C4,
    k_string_id_error_name_invalid = 0x000400D1,
    k_string_id_error_description_invalid = 0x000400D2,
    k_string_id_result_success = 0x0008009F,
    k_string_id_result_failure = 0x000800A0,

    k_screenshot_blf_buffer_size = 614400,
    k_save_buffer_block_size = 8192,
};

static char const * k_exif_comment_format = "%s (Halo: Reach)\nMake:  Dynamo\nModel: 507 3D\nLens:  4Res QDT";
static float const k_line_of_sight_epsilon = 0.0001f;
static float const k_line_of_sight_backoff = 0.1f;

/* ---------- definitions */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\film_screenshot_storage_component.cpp"

template<long k_maximum_count>
c_static_string<k_maximum_count>::c_static_string(wchar_t const * string)
{
    set_wchar(string);
}

template<typename t_type>
void swap(t_type & a, t_type & b)
{
    t_type temp = a;
    a = b;
    b = temp;
}

/* ---------- prototypes */

void store_player_info(s_saved_camera const * camera, s_screenshot_player_info * out_player_info);
bool has_line_of_sight(s_saved_camera const * camera, real_point3d const * target_point, long ignore_object_index);

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_take_screenshot_state_enum_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
};

static c_cui_long_property_enum_table g_take_screenshot_state_enum_table(
    g_take_screenshot_state_enum_entries,
    NUMBEROF(g_take_screenshot_state_enum_entries));

static s_cui_object_property_table_entry g_film_screenshot_storage_component_properties[] =
{
    {
        { k_property_state, _cui_property_type_long, 2, &g_take_screenshot_state_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_screenshot_storage_component, c_film_screenshot_storage_component::t_state_enum, &c_film_screenshot_storage_component::get_state>,
        NULL,
    },
    {
        { k_property_is_busy, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_screenshot_storage_component, bool, &c_film_screenshot_storage_component::is_busy>,
        NULL,
    },
    {
        { k_property_result_event_component, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_film_screenshot_storage_component, c_input_event_component *, &c_film_screenshot_storage_component::get_result_event_component>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_film_screenshot_storage_component>::g_instance =
{
    NULL,
    k_film_screenshot_storage_component_type_name,
    k_film_screenshot_storage_component_category,
    cui_component_create<c_film_screenshot_storage_component>,
    NULL,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_film_screenshot_storage_component>::g_instance(
    g_film_screenshot_storage_component_properties,
    NUMBEROF(g_film_screenshot_storage_component_properties));

/* ---------- public code */

bool c_screenshot_memory::acquire(
    unsigned int width,
    unsigned int height,
    c_screenshot_memory * out_screenshot_memory)
{
    assert_tag_debug_untracked_jul_11_2011(136, out_screenshot_memory);
    assert_tag_debug_untracked_jul_11_2011(137, !saved_film_manager_has_pending_global_state_change());

    bool succeeded = false;
    c_saved_film_scratch_memory::s_system_data * scratch =
        c_saved_film_scratch_memory::get()->try_and_acquire(c_saved_film_scratch_memory::_system_screenshot);
    if (scratch != NULL)
    {
        if (scratch->system == c_saved_film_scratch_memory::_system_screenshot)
        {
            unsigned char * texture_buffer = NULL;
            unsigned int texture_buffer_size = 0;
            D3DTexture texture_header;
            {
                unsigned char * blf_buffer = NULL;
                unsigned int blf_buffer_size = 0;
                texture_buffer = reinterpret_cast<unsigned char *>((reinterpret_cast<unsigned int>(scratch->buffer) + 4095) & 0xFFFFF000);
                texture_buffer_size = XGSetTextureHeader(
                    width,
                    height,
                    1,
                    0,
                    D3DFMT_LIN_X8R8G8B8,
                    0,
                    0,
                    0xFFFFFFFF,
                    0,
                    &texture_header,
                    NULL,
                    NULL);
                XGTEXTURE_DESC texture_desc;
                XGGetTextureDesc(&texture_header, 0, &texture_desc);
                blf_buffer = texture_buffer + texture_buffer_size;
                blf_buffer_size = k_screenshot_blf_buffer_size;
                if (blf_buffer + blf_buffer_size <= scratch->buffer + scratch->size)
                {
                    c_screenshot_memory acquired(
                        scratch,
                        texture_buffer,
                        texture_buffer_size,
                        texture_desc.RowPitch,
                        blf_buffer,
                        blf_buffer_size);
                    out_screenshot_memory->swap(acquired);
                    succeeded = true;
                }
                else
                {
                    generate_event(_event_error, "cui:screenshot_memory: insufficient scratch memory");
                }
            }
        }
        else
        {
            generate_event(_event_error, "cui:screenshot_memory: scratch memory already acquired");
        }
        if (!succeeded)
        {
            c_saved_film_scratch_memory::get()->release(c_saved_film_scratch_memory::_system_screenshot);
        }
    }
    else
    {
        generate_event(_event_error, "cui:screenshot_memory: failed to acquire scratch memory");
    }
    return succeeded;
}

c_screenshot_memory::c_screenshot_memory(void) :
    m_scratch_memory(NULL),
    m_texture_buffer(NULL),
    m_texture_buffer_size(0),
    m_texture_buffer_pitch(0),
    m_blf_buffer(NULL),
    m_blf_buffer_size(0)
{
}

c_screenshot_memory::c_screenshot_memory(
    c_saved_film_scratch_memory::s_system_data * scratch_memory,
    unsigned char * texture_buffer,
    unsigned int texture_buffer_size,
    unsigned int texture_buffer_pitch,
    unsigned char * blf_buffer,
    unsigned int blf_buffer_size) :
    m_scratch_memory(scratch_memory),
    m_texture_buffer(texture_buffer),
    m_texture_buffer_size(texture_buffer_size),
    m_texture_buffer_pitch(texture_buffer_pitch),
    m_blf_buffer(blf_buffer),
    m_blf_buffer_size(blf_buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(226, m_scratch_memory);
    assert_tag_debug_untracked_jul_11_2011(227, m_texture_buffer);
    assert_tag_debug_untracked_jul_11_2011(228, m_texture_buffer_size);
    assert_tag_debug_untracked_jul_11_2011(229, m_texture_buffer_pitch);
    assert_tag_debug_untracked_jul_11_2011(230, m_blf_buffer);
    assert_tag_debug_untracked_jul_11_2011(231, m_blf_buffer_size);
}

void c_screenshot_memory::swap(c_screenshot_memory & other)
{
    ::swap(m_scratch_memory, other.m_scratch_memory);
    ::swap(m_texture_buffer, other.m_texture_buffer);
    ::swap(m_texture_buffer_size, other.m_texture_buffer_size);
    ::swap(m_texture_buffer_pitch, other.m_texture_buffer_pitch);
    ::swap(m_blf_buffer, other.m_blf_buffer);
    ::swap(m_blf_buffer_size, other.m_blf_buffer_size);
}

c_screenshot_memory::~c_screenshot_memory(void)
{
    if (m_scratch_memory != NULL)
    {
        c_saved_film_scratch_memory::get()->release(c_saved_film_scratch_memory::_system_screenshot);
    }
}

c_screenshot_memory::operator unsigned int c_screenshot_memory::*(void) const
{
    return is_valid() ? &c_screenshot_memory::m_texture_buffer_size : NULL;
}

bool c_screenshot_memory::is_valid(void) const
{
    return m_scratch_memory != NULL;
}

unsigned char * c_screenshot_memory::get_texture_buffer(void) const
{
    return m_texture_buffer;
}

unsigned int c_screenshot_memory::get_texture_buffer_size(void) const
{
    return m_texture_buffer_size;
}

unsigned int c_screenshot_memory::get_texture_buffer_pitch(void) const
{
    return m_texture_buffer_pitch;
}

unsigned char * c_screenshot_memory::get_blf_buffer(void) const
{
    return m_blf_buffer;
}

unsigned char * c_screenshot_memory::get_compressed_jpeg_buffer(void) const
{
    return get_blf_buffer() + sizeof(s_blf_saved_screenshot);
}

unsigned int c_screenshot_memory::get_compressed_jpeg_buffer_maximum_size(void) const
{
    return get_blf_buffer_size() - sizeof(s_blf_saved_screenshot) - sizeof(s_blf_chunk_end_of_file);
}

unsigned int c_screenshot_memory::get_blf_buffer_size(void) const
{
    return m_blf_buffer_size;
}

c_film_screenshot_storage_component::c_film_screenshot_storage_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_film_screenshot_storage_component>::get(),
        c_cui_class_property_table<c_film_screenshot_storage_component>::get_instance()),
    m_display_name(),
    m_display_description(),
    m_state(static_cast<e_state>(0)),
    m_screenshot_memory(),
    m_player_info(),
    m_screenshot_fence(),
    m_in_progress_reference(),
    m_jpeg_image(),
    m_signable(),
    m_comment(),
    m_compressed_jpeg_size(0),
    m_compress_task(),
    m_mini_metadata(),
    m_save_cancel(),
    m_save_task(),
    m_save_async_task(),
    m_platform_handle(),
    m_verify_strings_task(),
    m_result_event_component()
{
}

c_film_screenshot_storage_component::~c_film_screenshot_storage_component(void)
{
    if (m_state == static_cast<e_state>(1))
    {
        generate_event(_event_critical, "cui:film_screenshot_storage: the world will soon end; attempting to abort screenshot mid-render");
        halt_tag_debug_untracked_jul_11_2011(271, "false && \"the world will soon end; attempting to abort screenshot mid-render\"");
    }
    if (m_signable.get_result() == _sign_result_succeeded)
    {
        m_signable.cancel();
    }
    if (m_screenshot_memory.alive() && *m_screenshot_memory.get_const())
    {
        generate_event(_event_error, "cui:film_screenshot_storage: screenshot memory has survived until destruction time; could cause bad things");
    }
    if (m_compress_task.is_busy())
    {
        m_compress_task.yield_until_done();
    }
    if (m_save_async_task.is_busy())
    {
        m_save_cancel.set(1);
        m_save_async_task.yield_until_done();
    }
    if (m_verify_strings_task.busy())
    {
        overlapped_task_block_until_finished(&m_verify_strings_task);
    }
}

void c_film_screenshot_storage_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    m_result_event_component.set_event_name(k_string_id_invalid);
    if (get_mode() == _cui_component_mode_running)
    {
        switch (m_state)
        {
        case 2:
            break;
        case 0:
            update_create();
            break;
        case 1:
            update_create_wait();
            break;
        case 3:
            update_compress();
            break;
        case 4:
            update_sign();
            break;
        case 5:
            update_save();
            break;
        case 6:
            update_verify();
            break;
        }
    }
}

bool c_film_screenshot_storage_component::save(
    e_controller_index controller_index,
    wchar_t const * display_name,
    wchar_t const * display_description)
{
    assert_tag_debug_untracked_jul_11_2011(343, VALID_CONTROLLER(controller_index));
    assert_tag_debug_untracked_jul_11_2011(344, display_name);
    assert_tag_debug_untracked_jul_11_2011(345, display_description);

    bool succeeded = false;
    if (m_state == _state_idle && m_screenshot_memory.alive() && *m_screenshot_memory.get_const())
    {
        m_display_name.set(display_name);
        m_display_description.set(display_description);
        m_result_event_component.set_controller_index(controller_index);
        m_state = _state_creating;
        succeeded = true;
    }
    else
    {
        generate_event(_event_error, "cui:film_screenshot_storage: state not idle or no valid screenshot");
    }
    return succeeded;
}

bool c_film_screenshot_storage_component::discard(void)
{
    bool succeeded = false;
    if (m_state == _state_idle)
    {
        if (m_screenshot_memory.alive())
        {
            m_screenshot_memory.destruct();
            generate_event(_event_message, "cui:film_screenshot_storage: releasing screenshot memory");
        }
        else
        {
            generate_event(_event_message, "cui:film_screenshot_storage: screenshot memory already released");
        }
        succeeded = true;
    }
    else
    {
        generate_event(_event_error, "cui:film_screenshot_storage: attempting to discard screenshot while busy");
    }
    return succeeded;
}

/* ---------- private code */

bool c_film_screenshot_storage_component::start(void)
{
    bool succeeded = false;
    if (!saved_film_manager_has_pending_global_state_change())
    {
        unsigned int width = 0;
        unsigned int height = 0;
        c_screenshot_memory memory;
        if (c_rasterizer::get_is_widescreen())
        {
            width = 1920;
            height = 1080;
        }
        else
        {
            width = 1536;
            height = 1152;
        }
        if (c_screenshot_memory::acquire(width, height, &memory))
        {
            m_screenshot_fence.set(0);
            if (screenshot_to_memory(
                width * 2,
                height * 2,
                width,
                height,
                memory.get_texture_buffer(),
                memory.get_texture_buffer_size(),
                &m_saved_camera,
                &m_screenshot_fence))
            {
                m_game_time = game_time_get();
                m_film_tick = saved_film_manager_get_current_tick();
                m_jpeg_image = c_jpeg_const_argb_image(
                    memory.get_texture_buffer(),
                    width,
                    height,
                    memory.get_texture_buffer_pitch() / sizeof(unsigned long));
                if (!m_screenshot_memory.alive())
                {
                    m_screenshot_memory.construct();
                }
                m_screenshot_memory.get()->swap(memory);
                succeeded = true;
            }
            else
            {
                generate_event(_event_error, "cui:film_screenshot_storage: screenshot_to_memory failed");
            }
        }
        else
        {
            generate_event(_event_error, "cui:film_screenshot_storage: failed to acquire screenshot memory");
        }
    }
    else
    {
        generate_event(_event_warning, "cui:film_screenshot_storage: film manager has pending global state change");
    }
    return succeeded;
}

void c_film_screenshot_storage_component::finalize_blf(void)
{
    s_blf_chunk_server_signature * signature_chunk;
    {
        unsigned int jpeg_chunk_size;
        {
            s_blf_saved_screenshot * blf;
            c_screenshot_memory * memory = m_screenshot_memory.get();
            blf = reinterpret_cast<s_blf_saved_screenshot *>(memory->get_blf_buffer());
            jpeg_chunk_size = m_compressed_jpeg_size + sizeof(s_blf_saved_screenshot) + sizeof(s_blf_chunk_server_signature);
            signature_chunk =
                reinterpret_cast<s_blf_chunk_server_signature *>(memory->get_blf_buffer() + sizeof(s_blf_saved_screenshot) + m_compressed_jpeg_size);
            {
                s_blf_chunk_end_of_file * eof_chunk =
                    reinterpret_cast<s_blf_chunk_end_of_file *>(memory->get_blf_buffer() + jpeg_chunk_size);
                new (blf) s_blf_saved_screenshot();
                csstrnzcpy(blf->start_of_file.file_type, "reach saved screenshot", sizeof(blf->start_of_file.file_type));
                s_content_item_metadata const * film_metadata = saved_film_manager_get_current_metadata();
                if (film_metadata != NULL)
                {
                    blf->metadata = *film_metadata;
                    content_item_metadata_modify(&blf->metadata, m_result_event_component.get_controller_index());
                    memcpy(&blf->metadata.creation_history, &blf->metadata.modification_history, sizeof(blf->metadata.creation_history));
                }
                else
                {
                    content_item_metadata_set_from_current_game_options(&blf->metadata);
                }
                blf->metadata.general.type = _content_item_type_screenshot;
                blf->metadata.general.file_size = jpeg_chunk_size + sizeof(s_blf_chunk_end_of_file);
                content_item_metadata_set_display_name(&blf->metadata, m_display_name.get_string());
                content_item_metadata_set_display_description(&blf->metadata, m_display_description.get_string());
                blf->saved_camera = m_saved_camera;
                blf->game_time = m_game_time;
                blf->film_tick = m_film_tick;
                blf->player_info = m_player_info;
                blf->data_chunk_size = m_compressed_jpeg_size + 16;
                blf->jpeg_size = m_compressed_jpeg_size;
                new (signature_chunk) s_blf_chunk_server_signature();
                if (m_signable.get_signature() != NULL)
                {
                    signature_chunk->signature = *m_signable.get_signature();
                    signature_chunk->input_data_bytes = m_signable.get_input_data_bytes();
                    blf->metadata.creation_history.author_flags.set(_content_item_author_signed_in_to_live_bit, true);
                    blf->metadata.modification_history.author_flags.set(_content_item_author_signed_in_to_live_bit, true);
                }
                else
                {
                    blf->metadata.creation_history.author_flags.set(_content_item_author_signed_in_to_live_bit, false);
                    blf->metadata.modification_history.author_flags.set(_content_item_author_signed_in_to_live_bit, false);
                }
                new (eof_chunk) s_blf_chunk_end_of_file();
                eof_chunk->authentication_data_size = jpeg_chunk_size;
            }
        }
    }
}

void c_film_screenshot_storage_component::update_create(void)
{
    if (start())
    {
        if (game_is_authoritative_playback())
        {
            saved_film_manager_set_playback_game_speed(0.0f);
        }
        m_state = static_cast<e_state>(1);
    }
}

void c_film_screenshot_storage_component::update_create_wait(void)
{
    if (m_screenshot_fence.peek() != 0)
    {
        long fence = m_screenshot_fence.peek();
        if (fence != 0 && !c_rasterizer::is_fence_pending(fence))
        {
            store_player_info(&m_saved_camera, &m_player_info);
            m_state = _state_idle;
        }
    }
}

void c_film_screenshot_storage_component::update_compress(void)
{
    if (!m_compress_task.is_valid())
    {
        c_controller_interface * controller = controller_get(m_result_event_component.get_controller_index());
        c_static_string<16> gamertag(controller->get_display_name());
        c_screenshot_memory * memory = m_screenshot_memory.get();
        m_comment.print(k_exif_comment_format, gamertag.get_string());
        m_compressed_jpeg_size = memory->get_compressed_jpeg_buffer_maximum_size();
        if (async_function_submit(
            async_function_make(
                &user_interface_jpeg_compress_to_buffer<128>,
                &m_jpeg_image,
                &m_comment,
                memory->get_compressed_jpeg_buffer(),
                &m_compressed_jpeg_size),
            6,
            4,
            &m_compress_task))
        {
            c_cui_in_progress_parameters parameters(k_string_id_in_progress_title, k_string_id_in_progress_message);
            if (!cui_in_progress_reference_create(
                &m_in_progress_reference,
                cui_screen_manager_get(),
                static_cast<e_window_index>(4),
                m_result_event_component.get_controller_index(),
                k_string_id_in_progress_screen,
                &parameters))
            {
                generate_event(_event_error, "cui:film_screenshot_storage: failed to create in progress reference");
            }
        }
        else
        {
            m_state = _state_idle;
            m_result_event_component.set_event_name(k_string_id_result_failure);
            generate_event(_event_error, "cui:film_screenshot_storage: failed to submit compress task");
        }
    }
    else if (m_compress_task.is_complete())
    {
        if (m_compress_task.get_result())
        {
            m_state = _state_compressing;
            generate_event(_event_message, "cui:film_screenshot_storage: compressed screenshot JPEG (%d bytes)", m_compressed_jpeg_size);
        }
        else
        {
            m_in_progress_reference.destroy();
            user_interface_error_manager_get()->post_error(
                k_string_id_error_compress_or_save_failed,
                m_result_event_component.get_controller_index(),
                false);
            m_state = _state_idle;
            m_result_event_component.set_event_name(k_string_id_result_failure);
            generate_event(_event_error, "cui:film_screenshot_storage: failed to compress screenshot to JPEG");
        }
        m_compress_task.reset();
    }
}

void c_film_screenshot_storage_component::update_sign(void)
{
    c_controller_interface * controller = controller_get(m_result_event_component.get_controller_index());
    bool done = false;
    if (controller != NULL && controller->is_signed_in_to_live())
    {
        if (m_signable.get_result() == _sign_result_none)
        {
            c_screenshot_memory * memory = m_screenshot_memory.get();
            network_server_sign_build_signable_http_request_hash(
                memory->get_compressed_jpeg_buffer(),
                m_compressed_jpeg_size,
                &m_signable);
            m_signable.submit(m_result_event_component.get_controller_index());
            if (m_signable.get_result() == _sign_result_succeeded || m_signable.get_result() == _sign_result_failed)
            {
            }
            else
            {
                generate_event(_event_warning, "cui:film_screenshot_storage: failed to submit signable hash.");
                done = true;
            }
        }
        else if (m_signable.get_result() != _sign_result_succeeded)
        {
            if (m_signable.get_result() == _sign_result_failed)
            {
                done = true;
            }
            else
            {
                generate_event(_event_warning, "cui:film_screenshot_storage: failed to sign screenshot, saving as unsigned.");
                done = true;
            }
        }
    }
    else
    {
        done = true;
    }
    if (done)
    {
        finalize_blf();
        m_state = _state_signing;
    }
}

void c_film_screenshot_storage_component::update_save(void)
{
    c_screenshot_memory * memory = m_screenshot_memory.get();
    s_blf_saved_screenshot * blf = reinterpret_cast<s_blf_saved_screenshot *>(memory->get_blf_buffer());
    if (!m_save_async_task.is_valid())
    {
        unsigned int total_blf_size = m_compressed_jpeg_size + sizeof(s_blf_saved_screenshot) + sizeof(s_blf_chunk_server_signature) + sizeof(s_blf_chunk_end_of_file);
        content_item_build_mini_metadata_from_metadata(&m_mini_metadata, &blf->metadata);
        m_save_task.construct(
            m_result_event_component.get_controller_index(),
            &m_mini_metadata,
            &m_display_name,
            total_blf_size,
            true,
            c_saved_game_file_save_buffer_to_content_item_async(
                memory->get_blf_buffer(),
                total_blf_size,
                k_save_buffer_block_size));
        if (!c_content_create_close_item_async<c_saved_game_file_save_buffer_to_content_item_async>::submit(
            m_save_task.get(),
            &m_save_cancel,
            &m_save_async_task))
        {
            m_save_task.destruct();
            m_in_progress_reference.destroy();
            user_interface_error_manager_get()->post_error(
                k_string_id_error_compress_or_save_failed,
                m_result_event_component.get_controller_index(),
                false);
            m_state = _state_idle;
            m_result_event_component.set_event_name(k_string_id_result_failure);
            generate_event(_event_error, "cui:film_screenshot_storage: failed to submit save task");
        }
    }
    else if (m_save_async_task.is_complete())
    {
        if (m_save_async_task.get_result() != _async_pending_bool_false)
        {
            c_controller_interface * controller = controller_get(m_result_event_component.get_controller_index());
            c_player_marketplace * marketplace = c_player_marketplace::get(m_result_event_component.get_controller_index());
            c_player_marketplace::e_subscription_status subscription_status = marketplace->get_subscription_status();
            bool has_bnet_pro =
                subscription_status == c_player_marketplace::_subscription_status_subscribed ||
                subscription_status == c_player_marketplace::_subscription_status_subscribed_renew;
            generate_event(_event_message, "cui:film_screenshot_storage: succeeded in saving screenshot");
            user_interface_error_manager_get()->post_error(
                k_string_id_error_save_succeeded,
                m_result_event_component.get_controller_index(),
                false);
            if (controller != NULL &&
                controller->is_signed_in_to_live() &&
                (controller->is_gold_live() || (controller->is_silver_or_gold_live() && has_bnet_pro)))
            {
                wchar_t const * strings[2];
                {
                    s_content_item_display_metadata const * display = &blf->metadata.display;
                    strings[0] = display->name;
                    strings[1] = display->description;
                }
                m_verify_strings_task.reset();
                m_verify_strings_task.initialize(get_current_language(), strings, NUMBEROF(strings));
                if (overlapped_task_start_internal(
                    &m_verify_strings_task,
                    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                    795))
                {
                    m_platform_handle = *m_save_task.get_const()->get_platform_handle();
                    m_state = _state_saving;
                    generate_event(_event_message, "cui:film_screenshot_storage: verifying strings");
                }
                else
                {
                    generate_event(_event_error, "cui:film_screenshot_storage: failed to submit string verification task");
                }
            }
            if (m_state != _state_saving)
            {
                m_in_progress_reference.destroy();
                m_state = _state_idle;
                m_result_event_component.set_event_name(k_string_id_result_success);
                m_screenshot_memory.destruct();
            }
        }
        else
        {
            m_in_progress_reference.destroy();
            user_interface_error_manager_get()->post_error(
                k_string_id_error_compress_or_save_failed,
                m_result_event_component.get_controller_index(),
                false);
            m_state = _state_idle;
            m_result_event_component.set_event_name(k_string_id_result_failure);
            m_screenshot_memory.destruct();
            generate_event(_event_error, "cui:film_screenshot_storage: failed to save screenshot");
        }
        m_save_async_task.reset();
        m_save_task.destruct();
    }
}

void c_film_screenshot_storage_component::update_verify(void)
{
    if (!m_verify_strings_task.busy())
    {
        m_in_progress_reference.destroy();
        if (m_verify_strings_task.get_task_state() == 4)
        {
            bool passed[2];
            {
                e_controller_index controller_index = m_result_event_component.get_controller_index();
                passed[1] = m_verify_strings_task.string_passed_verification(0);
                passed[0] = m_verify_strings_task.string_passed_verification(1);
                c_screenshot_memory * memory = m_screenshot_memory.get();
                s_blf_saved_screenshot * blf = reinterpret_cast<s_blf_saved_screenshot *>(memory->get_blf_buffer());
                if (!passed[1] && !user_interface_verify_string(blf->metadata.display.name))
                {
                    user_interface_error_manager_get()->post_error(k_string_id_error_name_invalid, controller_index, false);
                    generate_event(_event_error, "ui:film_screenshot_storage: name failed string verification");
                }
                else if (!passed[0] && !user_interface_verify_string(blf->metadata.display.description))
                {
                    user_interface_error_manager_get()->post_error(k_string_id_error_description_invalid, controller_index, false);
                    generate_event(_event_error, "ui:film_screenshot_storage: description failed string verification");
                }
                else
                {
                    c_controller_interface * controller = controller_get(controller_index);
                    c_online_file_transfer transfer(
                        controller->get_player_xuid(),
                        &m_platform_handle,
                        &blf->metadata);
                    online_files_create_transfer(&transfer);
                    generate_event(_event_message, "ui:film_screenshot_storage: queueing screenshot for upload");
                }
            }
        }
        m_state = _state_idle;
        m_result_event_component.set_event_name(k_string_id_result_success);
        m_screenshot_memory.destruct();
    }
}

void store_player_info(s_saved_camera const * camera, s_screenshot_player_info * out_player_info)
{
    assert_tag_debug_untracked_jul_11_2011(901, out_player_info);
    memset(out_player_info, 0, sizeof(*out_player_info));
    c_player_with_unit_iterator iterator;
    {
        long player_count = 0;
        iterator.begin();
        while (iterator.next())
        {
            assert_tag_debug_untracked_jul_11_2011(912, player_count < NUMBEROF(out_player_info->players));
            s_screenshot_player_entry * entry = &out_player_info->players[player_count];
            entry->valid = true;
            entry->configuration = iterator.get_datum()->current_configuration;
            long unit_index = player_get_unit_index_even_if_dead(iterator.get_index());
            if (unit_index != NONE && object_try_and_get_and_verify_type(unit_index, 0xFFFFFFFF) != NULL)
            {
                object_get_origin(unit_index, &entry->origin);
                render_camera_world_to_screen(&camera->camera, &camera->projection, &entry->origin, &entry->origin_screen_position);
                entry->origin_has_line_of_sight = has_line_of_sight(camera, &entry->origin, unit_index);
                unit_get_head_position(unit_index, &entry->head_position);
                render_camera_world_to_screen(&camera->camera, &camera->projection, &entry->head_position, &entry->head_screen_position);
                entry->head_has_line_of_sight = has_line_of_sight(camera, &entry->head_position, unit_index);
                player_count++;
            }
        }
    }
}

bool has_line_of_sight(s_saved_camera const * camera, real_point3d const * target_point, long ignore_object_index)
{
    vector3d vector_to_target;
    {
        bool clear = false;
        vector_from_points3d(&camera->camera.position, target_point, &vector_to_target);
        float distance = magnitude3d(&vector_to_target);
        if (distance > k_line_of_sight_epsilon)
        {
            vector3d test_vector;
            {
                s_collision_test_flags handle = collision_test_flags_build(9, 1);
                collision_result result;
                scale_vector3d(&vector_to_target, (distance - k_line_of_sight_backoff) / distance, &test_vector);
                clear = !collision_test_vector(handle, &camera->camera.position, &test_vector, ignore_object_index, NONE, &result);
            }
        }
        else
        {
            clear = true;
        }
        return clear;
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include "omaha\interface\widgets\online_file_screenshot_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\components\file_manager_listing_component.h"
#include "omaha\interface\components\online_file_details_pipe_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\online\online_user_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\online_file_screenshot_widget.cpp"

/* ---------- constants */

enum
{
    k_online_file_screenshot_widget_type_name = 1048796,
    k_online_file_screenshot_widget_category = 10,
    k_screenshot_decompress_zlib_buffer_size = 0x10000,
    k_screenshot_blf_chunk_type = 0x73636E64,
    k_screenshot_download_error_id = 0x00040015,
};

long const c_online_file_screenshot_widget::c_fetch_async::k_async_priority = 6;
long const c_online_file_screenshot_widget::c_fetch_async::k_async_category = 5;
unsigned int const c_online_file_screenshot_widget::c_fetch_async::k_input_buffer_size = 4096;
unsigned int const c_online_file_screenshot_widget::c_fetch_async::k_output_buffer_size = 4096;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_online_file_screenshot_widget_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_screenshot_widget,
            c_online_file_screenshot_widget::t_controller_index_enum,
            &c_online_file_screenshot_widget::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_online_file_screenshot_widget,
            c_online_file_screenshot_widget::t_controller_index_enum,
            &c_online_file_screenshot_widget::set_controller_index>
    },
    {
        { 0x000E0216, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_screenshot_widget,
            c_file_manager_listing_component *,
            &c_online_file_screenshot_widget::get_file_manager_listing>,
        cui_set_scalar_property_by_value<
            c_online_file_screenshot_widget,
            c_file_manager_listing_component *,
            &c_online_file_screenshot_widget::set_file_manager_listing>
    },
    {
        { 0x000E0217, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_screenshot_widget,
            long,
            &c_online_file_screenshot_widget::get_file_manager_listing_item_index>,
        cui_set_scalar_property_by_value<
            c_online_file_screenshot_widget,
            long,
            &c_online_file_screenshot_widget::set_file_manager_listing_item_index>
    },
    {
        { 0x000E046D, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_screenshot_widget,
            c_online_file_details_pipe_component *,
            &c_online_file_screenshot_widget::get_file_details_pipe>,
        cui_set_scalar_property_by_value<
            c_online_file_screenshot_widget,
            c_online_file_details_pipe_component *,
            &c_online_file_screenshot_widget::set_file_details_pipe>
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_screenshot_widget,
            bool,
            &c_online_file_screenshot_widget::is_busy>,
        0
    },
    {
        { 0x000E064D, _cui_property_type_long, 2, &g_online_file_transfer_status_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_screenshot_widget,
            c_online_file_screenshot_widget::t_transfer_status_enum,
            &c_online_file_screenshot_widget::get_transfer_status>,
        0
    },
    {
        { 0x000E064C, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_screenshot_widget,
            long,
            &c_online_file_screenshot_widget::get_transfer_progress>,
        0
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_online_file_screenshot_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_custom_bitmap_widget>::get()),
    k_online_file_screenshot_widget_type_name,
    k_online_file_screenshot_widget_category,
    cui_component_create<c_online_file_screenshot_widget>,
    cui_component_clone<c_online_file_screenshot_widget>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_online_file_screenshot_widget>::g_instance(
    c_cui_class_property_table<c_custom_bitmap_widget>::get_instance(),
    g_online_file_screenshot_widget_properties,
    NUMBEROF(g_online_file_screenshot_widget_properties));

/* ---------- public code */

c_custom_bitmap_ptr & c_custom_bitmap_ptr::operator=(c_custom_bitmap_ptr const & other)
{
    c_custom_bitmap_ptr(other).swap(*this);
    return *this;
}

c_online_file_screenshot_widget::c_fetch_async::c_decompress_state::c_decompress_state(
    unsigned char * input_buffer,
    unsigned int input_buffer_size,
    unsigned char * output_buffer,
    unsigned int output_buffer_size) :
    m_parameters(),
    m_decompress(&m_parameters, input_buffer, input_buffer_size, output_buffer, output_buffer_size)
{
    m_parameters.buffer = static_cast<unsigned char *>(
        user_interface_malloc_tracked(
            k_screenshot_decompress_zlib_buffer_size,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            159));
    if (m_parameters.buffer != NULL)
    {
        m_parameters.buffer_size = k_screenshot_decompress_zlib_buffer_size;
    }
}

c_online_file_screenshot_widget::c_fetch_async::c_decompress_state::~c_decompress_state(void)
{
    if (m_parameters.buffer != NULL)
    {
        user_interface_free(m_parameters.buffer);
    }
}

e_async_pending_bool c_online_file_screenshot_widget::c_fetch_async::c_decompress_state::update(
    s_file_reference * compressed_file,
    s_file_reference * decompressed_file,
    c_synchronized_int32 * cancel)
{
    e_async_pending_bool result = _async_pending_bool_false;
    if (network_blf_zlib_parameters_valid(m_parameters))
    {
        result = m_decompress(compressed_file, decompressed_file, cancel);
    }
    return result;
}

float c_online_file_screenshot_widget::c_fetch_async::c_decompress_state::get_progress(void) const
{
    return m_decompress.get_progress();
}

bool c_online_file_screenshot_widget::c_fetch_async::submit(
    c_fetch_async * other,
    c_synchronized_int32 * cancel,
    c_async_task<e_async_pending_bool> * out_task)
{
    assert_tag_debug_untracked_jul_11_2011(188, other);
    assert_tag_debug_untracked_jul_11_2011(189, out_task);
    if (cancel != NULL)
    {
        cancel->set(0);
    }
    return async_function_submit(
        async_function_make(other, cancel),
        k_async_priority,
        k_async_category,
        out_task);
}

c_online_file_screenshot_widget::c_fetch_async::c_fetch_async(
    s_online_file_transfer_download_parameters const & parameters,
    c_custom_bitmap_key const & key) :
    m_parameters(parameters),
    m_key(key),
    m_active_state(-1),
    m_next_state(_state_downloading),
    m_progress(0),
    m_url(),
    m_bitmap()
{
    s_static_string<256> decompressed_path;
    s_static_string<256> compressed_path;
    compressed_path.print("cache1:\\screenshots\\%016I64x.temp", parameters.file_id);
    file_reference_create_from_path(&m_compressed_file, compressed_path.get_string(), false);

    decompressed_path.print("cache1:\\screenshots\\%016I64x.blf", parameters.file_id);
    file_reference_create_from_path(&m_decompressed_file, decompressed_path.get_string(), false);
}

c_online_file_screenshot_widget::c_fetch_async::~c_fetch_async(void)
{
}

e_async_pending_bool c_online_file_screenshot_widget::c_fetch_async::operator()(c_synchronized_int32 * cancel)
{
    e_async_pending_bool result = _async_pending_bool_pending;
    if (cancel != NULL && cancel->peek() != 0 && static_cast<long>(m_active_state) == -1)
    {
        result = _async_pending_bool_false;
    }

    if (result == _async_pending_bool_pending)
    {
        if (m_next_state != static_cast<long>(m_active_state))
        {
            switch (static_cast<long>(m_active_state))
            {
            case _state_downloading:
                {
                    c_online_file_transfer_download_with_queue_async * task = m_download.get();
                    m_url = task->get_url();
                }
                break;
            case _state_decompressing:
                m_decompress.get()->~c_decompress_state();
                break;
            case _state_loading:
                m_load.get()->~c_load_jpeg_from_blf_chunk_async();
                break;
            }

            switch (m_next_state)
            {
            case _state_downloading:
                m_progress.set(0);
                new (m_download.get()) c_online_file_transfer_download_with_queue_async(m_input_buffer, k_input_buffer_size);
                break;
            case _state_decompressing:
                m_progress.set(0);
                new (m_decompress.get()) c_decompress_state(m_input_buffer, k_input_buffer_size, m_output_buffer, k_output_buffer_size);
                break;
            case _state_loading:
                new (m_load.get()) c_load_jpeg_from_blf_chunk_async(
                    c_saved_game_file_seek_blf_chunk_async::s_parameters(
                        k_screenshot_blf_chunk_type,
                        1,
                        2,
                        c_saved_game_file_seek_blf_chunk_async::s_parameters::_target_first),
                    16,
                    m_key);
                break;
            }

            m_active_state.set(m_next_state);
        }

        switch (static_cast<long>(m_active_state))
        {
        case _state_downloading:
            download(cancel);
            break;
        case _state_decompressing:
            decompress(cancel);
            break;
        case _state_loading:
            load(cancel);
            break;
        case _state_failed:
        case _state_complete:
            result = delete_files();
            break;
        }
    }

    return result;
}

c_online_file_screenshot_widget::t_transfer_status_enum c_online_file_screenshot_widget::c_fetch_async::get_transfer_status(void) const
{
    t_transfer_status_enum status(s_online_file_transfer_types::_status_pending);
    switch (static_cast<long>(m_active_state))
    {
    case _state_downloading:
        status = s_online_file_transfer_types::_status_downloading;
        break;
    case _state_decompressing:
    case _state_loading:
        status = s_online_file_transfer_types::_status_decompressing;
        break;
    case _state_complete:
        status = s_online_file_transfer_types::_status_complete;
        break;
    case _state_failed:
        status = s_online_file_transfer_types::_status_failed;
        break;
    }
    return status;
}

float c_online_file_screenshot_widget::c_fetch_async::get_progress(void) const
{
    return static_cast<float>(static_cast<long>(m_progress));
}

c_custom_bitmap_ptr const & c_online_file_screenshot_widget::c_fetch_async::get_bitmap(void) const
{
    return m_bitmap;
}

c_url_string const & c_online_file_screenshot_widget::c_fetch_async::get_url(void) const
{
    return m_url;
}

void c_online_file_screenshot_widget::c_fetch_async::download(c_synchronized_int32 * cancel)
{
    c_online_file_transfer_download_with_queue_async * task = m_download.get();
    e_async_pending_bool result = (*task)(m_parameters, &m_compressed_file, cancel, NULL);
    m_progress = static_cast<long>((task->get_progress() * 100.0f) + real_sgn(task->get_progress() * 100.0f) * 0.5f);
    if (result == _async_pending_bool_true)
    {
        m_progress.set(100);
        switch_state(_state_decompressing);
    }
    else if (result == _async_pending_bool_false)
    {
        switch_state(_state_failed);
    }
}

void c_online_file_screenshot_widget::c_fetch_async::decompress(c_synchronized_int32 * cancel)
{
    c_decompress_state * task = m_decompress.get();
    e_async_pending_bool result = task->update(&m_compressed_file, &m_decompressed_file, cancel);
    m_progress = static_cast<long>((task->get_progress() * 100.0f) + real_sgn(task->get_progress() * 100.0f) * 0.5f);
    if (result == _async_pending_bool_true)
    {
        m_progress.set(100);
        switch_state(_state_loading);
    }
    else if (result == _async_pending_bool_false)
    {
        switch_state(_state_failed);
    }
}

void c_online_file_screenshot_widget::c_fetch_async::load(c_synchronized_int32 * cancel)
{
    e_async_pending_bool result = (*m_load.get())(&m_decompressed_file, cancel);
    if (result == _async_pending_bool_true)
    {
        m_bitmap = m_load.get()->get_bitmap();
        switch_state(_state_complete);
    }
    else if (result == _async_pending_bool_false)
    {
        switch_state(_state_failed);
    }
}

e_async_pending_bool c_online_file_screenshot_widget::c_fetch_async::delete_files(void)
{
    file_delete(&m_decompressed_file);
    file_delete(&m_compressed_file);
    return (static_cast<long>(m_active_state) == _state_complete) ? _async_pending_bool_true : _async_pending_bool_false;
}

void c_online_file_screenshot_widget::c_fetch_async::switch_state(e_state state)
{
    m_next_state = state;
}

c_online_file_screenshot_widget::c_online_file_screenshot_widget(void) :
    c_custom_bitmap_widget(
        c_cui_class_component_description<c_online_file_screenshot_widget>::get(),
        c_cui_class_property_table<c_online_file_screenshot_widget>::get_instance(),
        0),
    m_controller_index(k_no_controller),
    m_file_manager_listing(NULL),
    m_file_manager_listing_item_index(NONE),
    m_file_details_pipe(NULL),
    m_id(0),
    m_needs_load(false),
    m_fetch_async(),
    m_cancel(),
    m_task()
{
}

c_online_file_screenshot_widget::c_online_file_screenshot_widget(c_online_file_screenshot_widget const & other) :
    c_custom_bitmap_widget(other),
    m_controller_index(other.m_controller_index),
    m_file_manager_listing(other.m_file_manager_listing),
    m_file_manager_listing_item_index(other.m_file_manager_listing_item_index),
    m_file_details_pipe(other.m_file_details_pipe),
    m_id(other.m_id),
    m_needs_load(other.m_needs_load),
    m_fetch_async(),
    m_cancel(),
    m_task()
{
}

c_online_file_screenshot_widget::~c_online_file_screenshot_widget(void)
{
    if (m_task.is_busy())
    {
        m_cancel.set(1);
        m_task.yield_until_done();
    }
}

c_online_file_screenshot_widget::t_controller_index_enum c_online_file_screenshot_widget::get_controller_index(void) const
{
    return t_controller_index_enum(m_controller_index);
}

void c_online_file_screenshot_widget::set_controller_index(t_controller_index_enum controller_index)
{
    m_controller_index = controller_index;
}

c_file_manager_listing_component * c_online_file_screenshot_widget::get_file_manager_listing(void) const
{
    return m_file_manager_listing;
}

void c_online_file_screenshot_widget::set_file_manager_listing(c_file_manager_listing_component * file_manager_listing)
{
    m_file_manager_listing = file_manager_listing;
}

long c_online_file_screenshot_widget::get_file_manager_listing_item_index(void) const
{
    return m_file_manager_listing_item_index;
}

void c_online_file_screenshot_widget::set_file_manager_listing_item_index(long file_manager_listing_item_index)
{
    m_file_manager_listing_item_index = file_manager_listing_item_index;
}

c_online_file_details_pipe_component * c_online_file_screenshot_widget::get_file_details_pipe(void) const
{
    return m_file_details_pipe;
}

void c_online_file_screenshot_widget::set_file_details_pipe(c_online_file_details_pipe_component * file_details_pipe)
{
    m_file_details_pipe = file_details_pipe;
}

bool c_online_file_screenshot_widget::is_busy(void) const
{
    return m_task.is_busy();
}

c_online_file_screenshot_widget::t_transfer_status_enum c_online_file_screenshot_widget::get_transfer_status(void) const
{
    t_transfer_status_enum status(s_online_file_transfer_types::_status_none);
    if (m_id != 0)
    {
        if (m_task.is_valid())
        {
            status = m_fetch_async.get_const()->get_transfer_status();
        }
        else if (m_needs_load)
        {
            status = s_online_file_transfer_types::_status_pending;
        }
        else
        {
            status = get_bitmap() ? s_online_file_transfer_types::_status_complete : s_online_file_transfer_types::_status_failed;
        }
    }
    return status;
}

long c_online_file_screenshot_widget::get_transfer_progress(void) const
{
    long progress = 0;
    if (m_task.is_valid())
    {
        progress = static_cast<long>(m_fetch_async.get_const()->get_progress());
    }
    return progress;
}

/* ---------- private code */

void c_online_file_screenshot_widget::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running)
    {
        s_online_file_metadata const * listing_metadata = NULL;
        c_online_file_details_pipe * details = NULL;
        unsigned __int64 xuid = 0;
        unsigned __int64 modification_author_xuid = 0;
        unsigned __int64 share_id = 0;
        unsigned __int64 id = 0;

        long item_index = (m_file_manager_listing != NULL)
            ? m_file_manager_listing->relative_index_to_absolute_index(m_file_manager_listing_item_index)
            : NONE;

        if (m_file_manager_listing != NULL
            && m_file_manager_listing->is_valid_absolute_index(item_index)
            && (listing_metadata = m_file_manager_listing->get_item_metadata(item_index)) != NULL)
        {
            file_manager_listing_get_xuid_and_share_id(m_file_manager_listing, &xuid, &share_id);
            modification_author_xuid = listing_metadata->modification_history.author_xuid;
            id = listing_metadata->general.unique_id;
        }
        else if (m_file_details_pipe != NULL)
        {
            details = m_file_details_pipe->get_pipe();
            if (details != NULL)
            {
                xuid = details->get_xuid();
                modification_author_xuid = details->get_modification_author_xuid();
                share_id = details->get_share_id();
                id = details->get_file_id();
            }
        }

        if (id != m_id)
        {
            set_bitmap(c_custom_bitmap_ptr());
            m_id = id;
            m_needs_load = (m_id != 0) && (m_controller_index >= 0 && m_controller_index < k_number_of_controllers);
            if (m_needs_load && !online_user_get_content_created_by_xuid_allowed(m_controller_index, modification_author_xuid))
            {
                user_interface_error_manager_get()->post_error(k_screenshot_download_error_id, m_controller_index, false);
                m_needs_load = false;
            }
            if (m_task.is_busy())
            {
                m_cancel.set(1);
            }
        }

        if (!m_task.is_valid())
        {
            if (m_needs_load)
            {
                assert_tag_debug_untracked_jul_11_2011(514, m_id);
                c_custom_bitmap_key key = get_key(id);
                c_custom_bitmap_ptr bitmap(custom_bitmap_acquire(key));
                if (bitmap)
                {
                    if (bitmap->is_ready())
                    {
                        set_bitmap(bitmap);
                        m_needs_load = false;
                    }
                }
                else
                {
                    s_online_file_transfer_download_parameters parameters(xuid, share_id, id, false);
                    m_fetch_async.construct(parameters, key);
                    if (c_fetch_async::submit(m_fetch_async.get(), &m_cancel, &m_task))
                    {
                        generate_event(
                            _event_message,
                            "cui:online_file_screenshot_widget: fetching screenshot(xuid: %016I64x, share: %016I64x, id: %016I64x)",
                            xuid,
                            share_id,
                            id);
                    }
                    else
                    {
                        m_fetch_async.destruct();
                        generate_event(
                            _event_error,
                            "cui:online_file_screenshot_widget: failed to submit fetch task(xuid: %016I64x, share: %016I64x, id: %016I64x)",
                            xuid,
                            share_id,
                            id);
                    }
                }
            }
        }
        else if (m_task.is_complete())
        {
            c_fetch_async const * fetch_async = m_fetch_async.get_const();
            if (m_cancel.peek() == 0)
            {
                if (m_task.get_result() != _async_pending_bool_false)
                {
                    set_bitmap(fetch_async->get_bitmap());
                    generate_event(
                        _event_message,
                        "cui:online_file_screenshot_widget: fetch successful from %s",
                        fetch_async->get_url().get_string());
                }
                else
                {
                    generate_event(
                        _event_error,
                        "cui:online_file_screenshot_widget: fetch failed from %s",
                        fetch_async->get_url().get_string());
                }
                m_needs_load = false;
            }
            else
            {
                generate_event(
                    _event_error,
                    "cui:online_file_screenshot_widget: canceled fetch from %s",
                    fetch_async->get_url().get_string());
            }
            m_task.reset();
            m_fetch_async.destruct();
        }
    }

    c_custom_bitmap_widget::do_update(update_context);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include <new>
#include "libjpeg\jpeglib.h"
#include "omaha\interface\user_interface_jpeg.h"
#include "omaha\interface\jpeg\jpeg_argb_image.h"
#include "omaha\interface\jpeg\jpeg_decompressor.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_manager.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\saved_games\saved_game_files.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\custom_bitmaps\\custom_bitmap_tasks.cpp"

/* ---------- constants */

enum
{
    k_maximum_custom_bitmap_allocation_attempts = 5,
    k_maximum_jpeg_scale = 8,
    k_load_jpeg_task_priority = 6,
    k_load_jpeg_task_category = 4,
};

/* ---------- definitions */

c_custom_bitmap_key fit_bitmap_key(c_jpeg_decompressor & decompressor, c_custom_bitmap_key const & requested_key);

class __declspec(align(16)) c_load_jpeg_from_buffer_async
{
public:
    typedef e_async_pending_bool t_async_result;

    static bool submit(
        c_load_jpeg_from_buffer_async * other,
        c_synchronized_int32 * cancel_flag,
        c_async_task<e_async_pending_bool> * out_task);

    c_load_jpeg_from_buffer_async(
        void const * buffer,
        unsigned int buffer_size,
        c_custom_bitmap_key const & key);
    ~c_load_jpeg_from_buffer_async(void);

    e_async_pending_bool operator()(c_synchronized_int32 * cancel_flag);
    c_custom_bitmap_ptr const & get_bitmap(void) const;

private:
    enum e_state
    {
        _state_start = 0,
        _state_acquire_allocate = 1,
        _state_run = 2,
        k_state_count = 3,
    };

    e_async_pending_bool start(void);
    void switch_state(e_state state);
    e_async_pending_bool update_acquire_allocate(void);
    e_async_pending_bool run(void);

    c_jpeg_buffer_decompression_source m_source;
    c_user_interface_jpeg_allocator m_allocator;
    c_jpeg_source_decompressor m_decompressor;
    c_custom_bitmap_key m_requested_key;
    c_custom_bitmap_key m_actual_key;
    e_state m_state;
    c_jpeg_argb_image m_image;
    c_custom_bitmap_ptr m_bitmap;
    long m_allocation_attempts;
};

class c_load_jpeg_from_blf_chunk_async
{
public:
    class c_decompress_state
    {
    public:
        c_decompress_state(s_file_reference * file_reference);
        ~c_decompress_state(void);

        e_async_pending_bool update(
            c_custom_bitmap_key const & requested_key,
            c_custom_bitmap_ptr * out_bitmap,
            c_synchronized_int32 * cancel_flag);

    private:
        enum e_substate
        {
            _substate_start = 0,
            _substate_acquire_allocate = 1,
            _substate_run = 2,
            k_substate_count = 3,
        };

        e_async_pending_bool start(c_custom_bitmap_key const & requested_key);
        void switch_substate(e_substate substate);
        e_async_pending_bool update_acquire_allocate(
            c_custom_bitmap_key const & requested_key,
            c_custom_bitmap_ptr * out_bitmap);
        e_async_pending_bool run(c_custom_bitmap_ptr * out_bitmap);

        c_user_interface_jpeg_allocator m_allocator;
        c_jpeg_file_reference_decompression_source m_source;
        c_jpeg_source_decompressor m_decompressor;
        c_custom_bitmap_key m_actual_key;
        e_substate m_substate;
        c_jpeg_argb_image m_image;
        long m_allocation_attempts;
    };

    static bool submit(
        c_load_jpeg_from_blf_chunk_async * other,
        s_file_reference * file_reference,
        c_synchronized_int32 * cancel_flag,
        c_async_task<e_async_pending_bool> * out_task);

    e_async_pending_bool operator()(
        s_file_reference * file_reference,
        c_synchronized_int32 * cancel_flag);

private:
    enum e_state
    {
        _state_invalid = -1,
        _state_open = 0,
        _state_seek = 1,
        _state_decompress = 2,
        _state_close_failure = 3,
        _state_close_success = 4,
        k_state_count = 5,
    };

    e_async_pending_bool open(s_file_reference * file_reference);
    void switch_state(e_state state);
    void seek(s_file_reference * file_reference, c_synchronized_int32 * cancel_flag);
    void decompress(c_synchronized_int32 * cancel_flag);
    e_async_pending_bool close(s_file_reference * file_reference);

    c_saved_game_file_seek_blf_chunk_async::s_parameters m_seek_parameters;
    unsigned int m_skip_bytes;
    c_custom_bitmap_key m_requested_key;
    e_state m_state;
    e_state m_target_state;
    c_custom_bitmap_ptr m_bitmap;
    __declspec(align(16)) union
    {
        c_opaque_data<c_saved_game_file_seek_blf_chunk_async, 4, 4> m_seek_state;
        c_opaque_data<c_decompress_state, 6464, 16> m_decompress_state;
    };
};

class c_load_jpeg_from_content_item_blf_chunk_async
    : public c_load_jpeg_from_blf_chunk_async
{
public:
    c_load_jpeg_from_content_item_blf_chunk_async * initialize(
        s_content_item_mini_metadata const * mini_metadata,
        s_opened_content_item * opened_content_item);

private:
    s_file_reference m_file_reference;
};

/* ---------- public code */

bool c_load_jpeg_from_buffer_async::submit(
    c_load_jpeg_from_buffer_async * other,
    c_synchronized_int32 * cancel_flag,
    c_async_task<e_async_pending_bool> * out_task)
{
    assert_tag_debug_untracked_jul_11_2011(23, other);
    assert_tag_debug_untracked_jul_11_2011(24, out_task);

    if (cancel_flag)
    {
        cancel_flag->set(0);
    }

    return async_function_submit(
        async_function_make(other, cancel_flag),
        k_load_jpeg_task_priority,
        k_load_jpeg_task_category,
        out_task);
}

c_load_jpeg_from_buffer_async::c_load_jpeg_from_buffer_async(
    void const * buffer,
    unsigned int buffer_size,
    c_custom_bitmap_key const & key) :
    m_source(static_cast<unsigned char const *>(buffer), buffer_size),
    m_allocator(),
    m_decompressor(&m_allocator, &m_source),
    m_requested_key(key),
    m_actual_key(),
    m_state(_state_start),
    m_image(),
    m_bitmap(),
    m_allocation_attempts(0)
{
}

e_async_pending_bool c_load_jpeg_from_buffer_async::operator()(c_synchronized_int32 * cancel_flag)
{
    e_async_pending_bool result = _async_pending_bool_pending;
    if (cancel_flag && cancel_flag->peek())
    {
        result = _async_pending_bool_false;
    }

    if (result == _async_pending_bool_pending)
    {
        switch (m_state)
        {
        case _state_start:
            result = start();
            break;
        case _state_acquire_allocate:
            result = update_acquire_allocate();
            break;
        case _state_run:
            result = run();
            break;
        }
    }

    return result;
}

e_async_pending_bool c_load_jpeg_from_buffer_async::start(void)
{
    e_async_pending_bool result = _async_pending_bool_false;
    if (m_decompressor.initialize())
    {
        s_jpeg_image_details image_details;
        if (m_decompressor.read_header(&image_details))
        {
            m_actual_key = fit_bitmap_key(m_decompressor, m_requested_key);
            switch_state(_state_acquire_allocate);
            result = _async_pending_bool_pending;
        }
        else
        {
            generate_event(_event_error, "ui:load_jpeg_from_buffer_async: failed to read JPEG header");
        }
    }
    else
    {
        generate_event(_event_error, "ui:load_jpeg_from_buffer_async: failed to initialize decompressor");
    }

    return result;
}

void c_load_jpeg_from_buffer_async::switch_state(e_state state)
{
    m_state = state;
}

e_async_pending_bool c_load_jpeg_from_buffer_async::update_acquire_allocate(void)
{
    e_async_pending_bool result = _async_pending_bool_false;
    c_custom_bitmap_ptr existing_bitmap(custom_bitmap_acquire(m_actual_key, m_requested_key.get_size()));
    if (existing_bitmap)
    {
        m_allocation_attempts = 0;
        result = _async_pending_bool_pending;
        if (existing_bitmap->is_ready())
        {
            m_bitmap.swap(existing_bitmap);
            result = _async_pending_bool_true;
            generate_event(_event_message, "ui:load_jpeg_from_buffer_async: acquired existing custom bitmap");
        }
    }
    else if (m_allocation_attempts < k_maximum_custom_bitmap_allocation_attempts)
    {
        c_custom_bitmap_ptr(custom_bitmap_allocate(m_actual_key, m_requested_key.get_size())).swap(m_bitmap);
        ++m_allocation_attempts;
        result = _async_pending_bool_pending;
        if (m_bitmap)
        {
            generate_event(
                _event_message,
                "ui:load_jpeg_from_buffer_async: allocated new custom bitmap [%dx%d]",
                m_actual_key.get_width(),
                m_actual_key.get_height());
            if (m_decompressor.start())
            {
                m_bitmap->get_jpeg_argb_image(&m_image);
                switch_state(_state_run);
            }
            else
            {
                result = _async_pending_bool_false;
                generate_event(_event_error, "ui:load_jpeg_from_buffer_async: failed to start decompressor");
            }
        }
    }
    else
    {
        generate_event(
            _event_error,
            "ui:load_jpeg_from_buffer_async: failed to allocate custom bitmap [%dx%d]",
            m_actual_key.get_width(),
            m_actual_key.get_height());
    }

    return result;
}

e_async_pending_bool c_load_jpeg_from_buffer_async::run(void)
{
    e_async_pending_bool result = _async_pending_bool_pending;
    if (m_decompressor.is_complete())
    {
        m_decompressor.finish();
        m_bitmap->set_ready(true);
        result = _async_pending_bool_true;
    }
    else if (!m_decompressor.decompress_partial(&m_image))
    {
        m_decompressor.finish();
        result = _async_pending_bool_false;
        generate_event(_event_error, "ui:load_jpeg_from_buffer_async: failed to decompress partial");
    }

    return result;
}

c_load_jpeg_from_blf_chunk_async::c_decompress_state::c_decompress_state(s_file_reference * file_reference) :
    m_allocator(),
    m_source(file_reference),
    m_decompressor(&m_allocator, &m_source),
    m_actual_key(),
    m_substate(_substate_start),
    m_image(),
    m_allocation_attempts(0)
{
}

c_load_jpeg_from_blf_chunk_async::c_decompress_state::~c_decompress_state(void)
{
}

e_async_pending_bool c_load_jpeg_from_blf_chunk_async::c_decompress_state::update(
    c_custom_bitmap_key const & requested_key,
    c_custom_bitmap_ptr * out_bitmap,
    c_synchronized_int32 * cancel_flag)
{
    e_async_pending_bool result = _async_pending_bool_pending;
    if (cancel_flag && cancel_flag->peek())
    {
        result = _async_pending_bool_false;
    }

    if (result == _async_pending_bool_pending)
    {
        switch (m_substate)
        {
        case _substate_start:
            result = start(requested_key);
            break;
        case _substate_acquire_allocate:
            result = update_acquire_allocate(requested_key, out_bitmap);
            break;
        case _substate_run:
            result = run(out_bitmap);
            break;
        }
    }

    return result;
}

e_async_pending_bool c_load_jpeg_from_blf_chunk_async::c_decompress_state::start(
    c_custom_bitmap_key const & requested_key)
{
    e_async_pending_bool result = _async_pending_bool_false;
    if (m_decompressor.initialize())
    {
        s_jpeg_image_details image_details;
        if (m_decompressor.read_header(&image_details))
        {
            m_actual_key = fit_bitmap_key(m_decompressor, requested_key);
            switch_substate(_substate_acquire_allocate);
            result = _async_pending_bool_pending;
        }
        else
        {
            generate_event(_event_error, "ui:load_jpeg_from_blf_chunk_async: failed to read JPEG header");
        }
    }
    else
    {
        generate_event(_event_error, "ui:load_jpeg_from_blf_chunk_async: failed to initialize decompressor");
    }

    return result;
}

void c_load_jpeg_from_blf_chunk_async::c_decompress_state::switch_substate(e_substate substate)
{
    m_substate = substate;
}

e_async_pending_bool c_load_jpeg_from_blf_chunk_async::c_decompress_state::update_acquire_allocate(
    c_custom_bitmap_key const & requested_key,
    c_custom_bitmap_ptr * out_bitmap)
{
    e_async_pending_bool result = _async_pending_bool_false;
    c_custom_bitmap_ptr existing_bitmap(custom_bitmap_acquire(m_actual_key, requested_key.get_size()));
    if (existing_bitmap)
    {
        m_allocation_attempts = 0;
        result = _async_pending_bool_pending;
        if (existing_bitmap->is_ready())
        {
            out_bitmap->swap(existing_bitmap);
            result = _async_pending_bool_true;
            generate_event(_event_message, "ui:load_jpeg_from_blf_chunk_async: acquired existing custom bitmap");
        }
    }
    else if (m_allocation_attempts < k_maximum_custom_bitmap_allocation_attempts)
    {
        c_custom_bitmap_ptr(custom_bitmap_allocate(m_actual_key, requested_key.get_size())).swap(*out_bitmap);
        ++m_allocation_attempts;
        result = _async_pending_bool_pending;
        if (*out_bitmap)
        {
            generate_event(
                _event_message,
                "ui:load_jpeg_from_blf_chunk_async: allocated new custom bitmap [%dx%d]",
                m_actual_key.get_width(),
                m_actual_key.get_height());
            if (m_decompressor.start())
            {
                (*out_bitmap)->get_jpeg_argb_image(&m_image);
                switch_substate(_substate_run);
            }
            else
            {
                result = _async_pending_bool_false;
                generate_event(_event_error, "ui:load_jpeg_from_blf_chunk_async: failed to start decompressor");
            }
        }
    }
    else
    {
        generate_event(
            _event_error,
            "ui:load_jpeg_from_blf_chunk_async: failed to allocate custom bitmap [%dx%d]",
            m_actual_key.get_width(),
            m_actual_key.get_height());
    }

    return result;
}

e_async_pending_bool c_load_jpeg_from_blf_chunk_async::c_decompress_state::run(
    c_custom_bitmap_ptr * out_bitmap)
{
    e_async_pending_bool result = _async_pending_bool_pending;
    if (m_decompressor.is_complete())
    {
        m_decompressor.finish();
        (*out_bitmap)->set_ready(true);
        result = _async_pending_bool_true;
    }
    else if (!m_decompressor.decompress_partial(&m_image))
    {
        m_decompressor.finish();
        result = _async_pending_bool_false;
        generate_event(_event_error, "ui:load_jpeg_from_blf_chunk_async: failed to decompress partial");
    }

    return result;
}

bool c_load_jpeg_from_blf_chunk_async::submit(
    c_load_jpeg_from_blf_chunk_async * other,
    s_file_reference * file_reference,
    c_synchronized_int32 * cancel_flag,
    c_async_task<e_async_pending_bool> * out_task)
{
    assert_tag_debug_untracked_jul_11_2011(328, other);
    assert_tag_debug_untracked_jul_11_2011(329, out_task);

    if (cancel_flag)
    {
        cancel_flag->set(0);
    }

    return async_function_submit(
        async_function_make(other, file_reference, cancel_flag),
        k_load_jpeg_task_priority,
        k_load_jpeg_task_category,
        out_task);
}

e_async_pending_bool c_load_jpeg_from_blf_chunk_async::operator()(
    s_file_reference * file_reference,
    c_synchronized_int32 * cancel_flag)
{
    assert_tag_debug_untracked_jul_11_2011(342, file_reference);

    e_async_pending_bool result = _async_pending_bool_pending;
    if (cancel_flag && cancel_flag->peek())
    {
        switch (m_state)
        {
        case _state_invalid:
        case _state_open:
            result = _async_pending_bool_false;
            break;
        }
    }

    if (result == _async_pending_bool_pending)
    {
        if (m_state != m_target_state)
        {
            switch (m_state)
            {
            case _state_seek:
                m_seek_state.get();
                break;
            case _state_decompress:
                m_decompress_state.get()->~c_decompress_state();
                break;
            }

            switch (m_target_state)
            {
            case _state_seek:
                new (m_seek_state.get()) c_saved_game_file_seek_blf_chunk_async(true);
                break;
            case _state_decompress:
                new (m_decompress_state.get()) c_decompress_state(file_reference);
                break;
            }

            m_state = m_target_state;
        }

        switch (m_state)
        {
        case _state_open:
            result = open(file_reference);
            break;
        case _state_seek:
            seek(file_reference, cancel_flag);
            break;
        case _state_decompress:
            decompress(cancel_flag);
            break;
        case _state_close_failure:
        case _state_close_success:
            result = close(file_reference);
            break;
        }
    }

    return result;
}

e_async_pending_bool c_load_jpeg_from_blf_chunk_async::open(s_file_reference * file_reference)
{
    unsigned long error_code = 0;
    e_async_pending_bool result = _async_pending_bool_false;
    if (file_open(file_reference, 1, &error_code))
    {
        switch_state(_state_seek);
        result = _async_pending_bool_pending;
    }
    else
    {
        s_static_string<256> path;
        file_reference_get_path(file_reference, path.get_buffer(), 256);
        generate_event(_event_error, "ui:load_jpeg_from_blf_chunk_async: failed to open file \"%s\"", path.get_string());
    }

    return result;
}

void c_load_jpeg_from_blf_chunk_async::switch_state(e_state state)
{
    m_target_state = state;
}

void c_load_jpeg_from_blf_chunk_async::seek(
    s_file_reference * file_reference,
    c_synchronized_int32 * cancel_flag)
{
    e_async_pending_bool result = (*m_seek_state.get())(file_reference, m_seek_parameters, cancel_flag);
    if (result == _async_pending_bool_true)
    {
        unsigned long current_position = file_get_position(file_reference);
        if (file_set_position(file_reference, current_position + m_skip_bytes, false))
        {
            generate_event(_event_error, "ui:load_jpeg_from_blf_chunk_async: skipped %d bytes after seek", m_skip_bytes);
            switch_state(_state_decompress);
        }
        else
        {
            generate_event(_event_error, "ui:load_jpeg_from_blf_chunk_async: failed to skip %d bytes after seek", m_skip_bytes);
            switch_state(_state_close_failure);
        }
    }
    else if (result == _async_pending_bool_false)
    {
        switch_state(_state_close_failure);
    }
}

void c_load_jpeg_from_blf_chunk_async::decompress(c_synchronized_int32 * cancel_flag)
{
    e_async_pending_bool result = m_decompress_state.get()->update(m_requested_key, &m_bitmap, cancel_flag);
    if (result != _async_pending_bool_pending)
    {
        switch_state(result == _async_pending_bool_true ? _state_close_success : _state_close_failure);
    }
}

e_async_pending_bool c_load_jpeg_from_blf_chunk_async::close(s_file_reference * file_reference)
{
    file_close(file_reference);
    return m_state == _state_close_success ? _async_pending_bool_true : _async_pending_bool_false;
}

c_load_jpeg_from_content_item_blf_chunk_async * c_load_jpeg_from_content_item_blf_chunk_async::initialize(
    s_content_item_mini_metadata const * mini_metadata,
    s_opened_content_item * opened_content_item)
{
    assert_tag_debug_untracked_jul_11_2011(481, mini_metadata);
    assert_tag_debug_untracked_jul_11_2011(482, opened_content_item);

    s_static_string<256> filename;
    if (mini_metadata->type != _content_item_type_dlc)
    {
        filename.set(saved_game_files_get_filename_for_type(mini_metadata->type));
        content_build_file_reference(opened_content_item, &filename, &m_file_reference);
    }

    return this;
}

c_custom_bitmap_key fit_bitmap_key(c_jpeg_decompressor & decompressor, c_custom_bitmap_key const & requested_key)
{
    unsigned int scale = k_maximum_jpeg_scale;
    bool fits = false;
    s_jpeg_image_details image_details;
    do
    {
        decompressor.set_scale(scale);
        decompressor.get_image_details(&image_details);
        fits = image_details.width <= requested_key.get_width() &&
            image_details.height <= requested_key.get_height();
    }
    while (!fits && --scale != 0);

    fits = image_details.width == requested_key.get_width() &&
        image_details.height == requested_key.get_height();
    scale = PIN(fits ? scale : scale + 1, 1U, static_cast<unsigned int>(k_maximum_jpeg_scale));
    decompressor.set_scale(scale);
    decompressor.get_image_details(&image_details);
    return c_custom_bitmap_key(
        requested_key.get_source(),
        c_custom_bitmap_size(image_details.width, image_details.height));
}

/* ---------- headers */

#include "omaha\interface\components\map_bitmap_widget.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\main\levels.h"
#include "omaha\networking\logic\network_lsp_dlc.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\shell\shell_xenon.h"

/* ---------- prototypes */

extern bool levels_dlc_get_content_item_for_scenario_path(char const *, e_controller_index *, s_content_item_platform_handle *);
bool get_level_data_and_image_file_reference(c_map_bitmap_widget::e_type type, e_map_id map_id, s_level_datum * level, s_file_reference * file_reference);
c_static_string<256> get_file_reference_filename(s_file_reference const & file_reference);

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_map_bitmap_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_custom_bitmap_widget>::get()),
    0x001000B3,
    10,
    cui_component_create<c_map_bitmap_widget>,
    cui_component_clone<c_map_bitmap_widget>,
    cui_component_destroy,
};

static c_cui_long_property_enum_table::s_entry g_type_enum_entries[] =
{
    { c_map_bitmap_widget::_type_large, -1 },
    { c_map_bitmap_widget::_type_small, -1 },
};

static c_cui_long_property_enum_table g_type_enum_table(g_type_enum_entries, NUMBEROF(g_type_enum_entries));

static s_cui_object_property_table_entry g_properties[] =
{
    {
        { 0x000E03CC, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_map_bitmap_widget, long, &c_map_bitmap_widget::get_map_id>,
        cui_set_scalar_property_by_value<c_map_bitmap_widget, long, &c_map_bitmap_widget::set_map_id>,
    },
    {
        { 0x000E02DC, _cui_property_type_long, 3, &g_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_map_bitmap_widget, c_map_bitmap_widget::t_image_type, &c_map_bitmap_widget::get_image_type>,
        cui_set_scalar_property_by_value<c_map_bitmap_widget, c_map_bitmap_widget::t_image_type, &c_map_bitmap_widget::set_image_type>,
    }
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_map_bitmap_widget>::g_instance(
    c_cui_class_property_table<c_custom_bitmap_widget>::get_instance(),
    g_properties, NUMBEROF(g_properties));

/* ---------- public code */

c_map_bitmap_widget::c_map_bitmap_widget(void) :
    c_custom_bitmap_widget(c_cui_class_component_description<c_map_bitmap_widget>::get(),
        c_cui_class_property_table<c_map_bitmap_widget>::get_instance(), 0),
    m_map_id(-1),
    m_image_type(_type_large),
    m_needs_load(false),
    m_state(_state_idle)
{
}

c_map_bitmap_widget::c_map_bitmap_widget(c_map_bitmap_widget const & other) :
    c_custom_bitmap_widget(other),
    m_map_id(other.m_map_id),
    m_image_type(other.m_image_type),
    m_needs_load(other.m_needs_load),
    m_state(_state_idle)
{
}

c_map_bitmap_widget::~c_map_bitmap_widget(void)
{
    exit_current_state();
}

void c_map_bitmap_widget::set_map_id(long map_id)
{
    if (map_id != m_map_id)
    {
        set_bitmap(c_custom_bitmap_ptr());
        m_map_id = map_id;
        m_needs_load = true;
        cancel();
    }
}

void c_map_bitmap_widget::set_image_type(t_image_type image_type)
{
    if (m_image_type != image_type)
    {
        set_bitmap(c_custom_bitmap_ptr());
        m_image_type = image_type;
        m_needs_load = true;
        cancel();
    }
}

/* ---------- private code */

void c_map_bitmap_widget::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running)
    {
        switch (m_state)
        {
        case _state_idle:
            update_idle();
            break;
        case _state_load_file:
            update_load_file();
            break;
        case _state_load_content_item:
            update_load_content_item();
            break;
        case _state_download:
            update_download();
            break;
        }
    }
    c_custom_bitmap_widget::do_update(update_context);
}

c_map_bitmap_widget::s_load_file_state::s_load_file_state(void)
{
}

c_map_bitmap_widget::s_load_file_state::~s_load_file_state(void)
{
    if (task.is_busy())
    {
        cancel_flag.set(1);
        task.yield_until_done();
    }
}

void c_map_bitmap_widget::s_load_file_state::cancel(void)
{
    cancel_flag.set(1);
}

c_map_bitmap_widget::s_load_content_item_state::s_load_content_item_state(void)
{
}

c_map_bitmap_widget::s_load_content_item_state::~s_load_content_item_state(void)
{
    if (task.is_busy())
    {
        cancel_flag.set(1);
        task.yield_until_done();
    }
}

void c_map_bitmap_widget::s_load_content_item_state::cancel(void)
{
    cancel_flag.set(1);
}

c_map_bitmap_widget::s_download_state::s_download_state(void)
{
}

c_map_bitmap_widget::s_download_state::~s_download_state(void)
{
    if (task.is_busy())
    {
        cancel_flag.set(1);
        task.yield_until_done();
    }
}

void c_map_bitmap_widget::s_download_state::cancel(void)
{
    cancel_flag.set(1);
}

void c_map_bitmap_widget::exit_current_state(void)
{
    switch (m_state)
    {
    case _state_load_file:
        m_load_file.get()->~s_load_file_state();
        break;
    case _state_load_content_item:
        m_load_content_item.get()->~s_load_content_item_state();
        break;
    case _state_download:
        m_download.get()->~s_download_state();
        break;
    }
}

void c_map_bitmap_widget::enter_state(e_state state)
{
    switch (state)
    {
    case _state_load_file:
        new (m_load_file.get()) s_load_file_state;
        break;
    case _state_load_content_item:
        new (m_load_content_item.get()) s_load_content_item_state;
        break;
    case _state_download:
        new (m_download.get()) s_download_state;
        break;
    }
}

void c_map_bitmap_widget::cancel(void)
{
    switch (m_state)
    {
    case _state_load_file:
        m_load_file.get()->cancel();
        break;
    case _state_load_content_item:
        m_load_content_item.get()->cancel();
        break;
    case _state_download:
        m_download.get()->cancel();
        break;
    }
}

void c_map_bitmap_widget::switch_state(e_state state)
{
    exit_current_state();
    enter_state(state);
    m_state = state;
}

void c_map_bitmap_widget::update_idle(void)
{
    if (m_needs_load)
    {
        s_level_datum level;
        s_network_lsp_dlc_map dlc_map;
        e_state state = _state_idle;
        if (m_map_id == -1)
        {
            m_needs_load = false;
        }
        else if (get_level_data_and_image_file_reference(m_image_type, static_cast<e_map_id>(m_map_id), &level, &m_file_reference))
        {
            if (level.flags.test(_level_from_dlc_bit))
            {
                if (levels_dlc_get_content_item_for_scenario_path(level.scenario_file, &m_controller, &m_handle))
                {
                    state = _state_load_content_item;
                }
                else
                {
                    generate_event(_event_error, "cui:map_bitmap_widget: failed to get DLC content item information for \"%s\"", level.scenario_file);
                }
            }
            else
            {
                state = _state_load_file;
            }
        }
        else if (network_lsp_dlc_get_map_data(static_cast<e_map_id>(m_map_id), &dlc_map))
        {
            if (shell_has_utility_drive())
            {
                char const * filename = m_image_type == _type_large ? dlc_map.m_string_f28.get_string() : dlc_map.m_string_f08.get_string();
                online_url_make_dlc_map_bitmap_file(&m_url, filename);
                state = _state_download;
            }
            else
            {
                generate_event(_event_warning, "cui:map_bitmap_widget: not downloading due to lack of utility drive");
                m_needs_load = false;
            }
        }
        switch_state(state);
    }
}

void c_map_bitmap_widget::update_load_file(void)
{
    s_load_file_state * state = m_load_file.get();
    if (!state->task.is_valid())
    {
        if (state->cancel_flag.peek())
        {
            switch_state(_state_idle);
        }
        else
        {
            c_custom_bitmap_key key = get_key(m_file_reference);
            c_custom_bitmap_ptr bitmap(custom_bitmap_acquire(key));
            if (bitmap)
            {
                if (bitmap->is_ready())
                {
                    set_bitmap(bitmap);
                    m_needs_load = false;
                    switch_state(_state_idle);
                }
            }
            else
            {
                state->loader.construct(c_saved_game_file_seek_blf_chunk_async::s_parameters(
                    'mapi', 1, 1, c_saved_game_file_seek_blf_chunk_async::s_parameters::_target_first), 20U, key);
                if (c_load_jpeg_from_blf_chunk_async::submit(state->loader.get(), &m_file_reference, &state->cancel_flag, &state->task))
                {
                    generate_event(_event_message, "cui:map_bitmap_widget: loading from \"%s\"", get_file_reference_filename(m_file_reference).get_string());
                }
                else
                {
                    state->loader.destruct();
                    m_needs_load = false;
                    switch_state(_state_idle);
                    generate_event(_event_error, "cui:map_bitmap_widget: failed to submit load task for \"%s\"", get_file_reference_filename(m_file_reference).get_string());
                }
            }
        }
    }
    else if (state->task.is_complete())
    {
        if (!state->cancel_flag.peek())
        {
            if (state->task.get_result())
            {
                set_bitmap(state->loader.get_const()->get_bitmap());
                generate_event(_event_message, "cui:map_bitmap_widget: successfully loaded from \"%s\"", get_file_reference_filename(m_file_reference).get_string());
            }
            else
            {
                generate_event(_event_error, "cui:map_bitmap_widget: failed to load from \"%s\"", get_file_reference_filename(m_file_reference).get_string());
            }
            m_needs_load = false;
        }
        else
        {
            generate_event(_event_message, "cui:map_bitmap_widget: canceled loading from \"%s\"", get_file_reference_filename(m_file_reference).get_string());
        }
        state->task.reset();
        state->loader.destruct();
        switch_state(_state_idle);
    }
}

void c_map_bitmap_widget::update_load_content_item(void)
{
    s_load_content_item_state * state = m_load_content_item.get();
    if (!state->task.is_valid())
    {
        if (state->cancel_flag.peek())
        {
            switch_state(_state_idle);
        }
        else
        {
            c_custom_bitmap_key key = get_key(m_file_reference);
            c_custom_bitmap_ptr bitmap(custom_bitmap_acquire(key));
            if (bitmap)
            {
                if (bitmap->is_ready())
                {
                    set_bitmap(bitmap);
                    m_needs_load = false;
                    switch_state(_state_idle);
                }
            }
            else
            {
                c_load_jpeg_from_content_item_blf_chunk_async load_task(
                    c_saved_game_file_seek_blf_chunk_async::s_parameters(
                        'mapi', 1, 1, c_saved_game_file_seek_blf_chunk_async::s_parameters::_target_first), 20U, key);
                load_task.set_file_reference(m_file_reference);
                c_flags<e_content_open_close_async_configuration_flag, unsigned char, k_content_open_close_async_configuration_flag_count> flags;
                flags.set(_content_open_close_async_configuration_flag_dlc, true);
                state->loader.construct(m_controller, &m_handle, flags, &load_task);
                if (t_content_loader::submit(state->loader.get(), &state->cancel_flag, &state->task))
                {
                    generate_event(_event_message, "cui:map_bitmap_widget: loading from \"%s\"", get_file_reference_filename(m_file_reference).get_string());
                }
                else
                {
                    state->loader.destruct();
                    m_needs_load = false;
                    switch_state(_state_idle);
                    generate_event(_event_error, "cui:map_bitmap_widget: failed to submit load task for \"%s\"", get_file_reference_filename(m_file_reference).get_string());
                }
            }
        }
    }
    else if (state->task.is_complete())
    {
        if (!state->cancel_flag.peek())
        {
            if (state->task.get_result())
            {
                set_bitmap(state->loader.get_const()->get_inner_function().get_bitmap());
                generate_event(_event_message, "cui:map_bitmap_widget: successfully loaded from \"%s\"", get_file_reference_filename(m_file_reference).get_string());
            }
            else
            {
                generate_event(_event_error, "cui:map_bitmap_widget: failed to load from \"%s\"", get_file_reference_filename(m_file_reference).get_string());
            }
            m_needs_load = false;
        }
        else
        {
            generate_event(_event_message, "cui:map_bitmap_widget: canceled loading from \"%s\"", get_file_reference_filename(m_file_reference).get_string());
        }
        state->task.reset();
        state->loader.destruct();
        switch_state(_state_idle);
    }
}

void c_map_bitmap_widget::update_download(void)
{
    s_download_state * state = m_download.get();
    if (!state->task.is_valid())
    {
        if (state->cancel_flag.peek())
        {
            switch_state(_state_idle);
        }
        else
        {
            c_custom_bitmap_key key = get_key(*m_url.get_url());
            c_custom_bitmap_ptr bitmap(custom_bitmap_acquire(key));
            if (bitmap)
            {
                if (bitmap->is_ready())
                {
                    set_bitmap(bitmap);
                    m_needs_load = false;
                    switch_state(_state_idle);
                }
            }
            else
            {
                if (!state->buffer)
                {
                    state->buffer.reset(static_cast<unsigned char *>(user_interface_malloc_tracked(
                        s_download_state::k_buffer_size,
                        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\map_bitmap_widget.cpp", 578)));
                }
                if (!state->buffer)
                {
                    m_needs_load = false;
                    switch_state(_state_idle);
                    generate_event(_event_error, "cui:map_bitmap_widget: failed to allocate download buffer");
                }
                else
                {
                    c_http_buffer_downloader * downloader = &state->downloader;
                    downloader->set_download_buffer(reinterpret_cast<char *>(state->buffer.get()), s_download_state::k_buffer_size);
                    downloader->set_url(&m_url);
                    char const * data = NULL;
                    e_download_status download_status;
                    long byte_count = 0;
                    download_status = downloader->get_data(&data, &byte_count);
                    if (download_status == _http_download_status_succeeded)
                    {
                        if (data && byte_count)
                        {
                            state->loader.construct(data, byte_count, key);
                            if (c_load_jpeg_from_buffer_async::submit(state->loader.get(), &state->cancel_flag, &state->task))
                            {
                                generate_event(_event_message, "cui:map_bitmap_widget: loading from \"%s\"", m_url.get_url()->get_string());
                            }
                            else
                            {
                                state->loader.destruct();
                                m_needs_load = false;
                                switch_state(_state_idle);
                                generate_event(_event_error, "cui:map_bitmap_widget: failed to submit load task for \"%s\"", m_url.get_url()->get_string());
                            }
                        }
                        else
                        {
                            m_needs_load = false;
                            switch_state(_state_idle);
                            generate_event(_event_error, "cui:map_bitmap_widget: downloaded with no data from \"%s\"", m_url.get_url()->get_string());
                        }
                    }
                    else if (download_status == _http_download_status_failed || download_status == _http_download_status_failed_file_not_found)
                    {
                        m_needs_load = false;
                        switch_state(_state_idle);
                        generate_event(_event_error, "cui:map_bitmap_widget: failed to download from \"%s\"", m_url.get_url()->get_string());
                    }
                }
            }
        }
    }
    else if (state->task.is_complete())
    {
        if (!state->cancel_flag.peek())
        {
            if (state->task.get_result())
            {
                set_bitmap(state->loader.get_const()->get_bitmap());
                generate_event(_event_message, "cui:map_bitmap_widget: successfully loaded from \"%s\"", m_url.get_url()->get_string());
            }
            else
            {
                generate_event(_event_error, "cui:map_bitmap_widget: failed to load from \"%s\"", m_url.get_url()->get_string());
            }
            m_needs_load = false;
        }
        else
        {
            generate_event(_event_message, "cui:map_bitmap_widget: canceled loading from \"%s\"", m_url.get_url()->get_string());
        }
        state->task.reset();
        state->loader.destruct();
        switch_state(_state_idle);
    }
}

bool get_level_data_and_image_file_reference(
    c_map_bitmap_widget::e_type type,
    e_map_id map_id,
    s_level_datum * out_level,
    s_file_reference * file_reference)
{
    s_level_datum level;
    bool result = false;
    if (levels_try_and_get_campaign_map(map_id, &level)
        || levels_try_and_get_multiplayer_map(map_id, &level)
        || levels_try_and_get_firefight_map(map_id, &level))
    {
        if (csstrnlen(level.image_file_base, sizeof(level.image_file_base)))
        {
            char const * format = type == c_map_bitmap_widget::_type_large ? "%s.blf" : "%s_sm.blf";
            *out_level = level;
            s_static_string<256> path;
            path.print(format, level.image_file_base);
            file_reference_create_from_path(file_reference, path.get_string(), false);
            result = true;
        }
    }
    return result;
}

c_static_string<256> get_file_reference_filename(s_file_reference const & file_reference)
{
    c_static_string<256> filename;
    file_reference_get_path(&file_reference, filename.get_buffer(), 256);
    return filename;
}

void c_load_jpeg_from_content_item_blf_chunk_async::set_file_reference(s_file_reference const & file_reference)
{
    m_file_reference = file_reference;
}

c_custom_bitmap_ptr const & c_load_jpeg_from_buffer_async::get_bitmap(void) const
{
    return m_bitmap;
}

c_load_jpeg_from_buffer_async::~c_load_jpeg_from_buffer_async(void)
{
}

c_jpeg_allocator::~c_jpeg_allocator(void)
{
}

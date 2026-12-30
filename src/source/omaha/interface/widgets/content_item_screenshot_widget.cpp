#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\content_item_screenshot_widget.cpp"

/* ---------- headers */

#include "omaha\interface\widgets\content_item_screenshot_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\components\content_item_file_details_pipe_component.h"
#include "omaha\interface\components\content_item_full_data_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_content_item_screenshot_widget_type_name = 0x00100030,
    k_content_item_screenshot_widget_type_id = 10,
};

unsigned int const c_content_item_screenshot_widget::k_max_task_count = 1;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

unsigned int c_content_item_screenshot_widget::g_task_count = 0;

s_cui_component_description const c_cui_class_component_description<c_content_item_screenshot_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_custom_bitmap_widget>::get()),
    k_content_item_screenshot_widget_type_name,
    k_content_item_screenshot_widget_type_id,
    cui_component_create<c_content_item_screenshot_widget>,
    cui_component_clone<c_content_item_screenshot_widget>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_content_item_screenshot_widget_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 0x3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_screenshot_widget,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_content_item_screenshot_widget::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_content_item_screenshot_widget,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_content_item_screenshot_widget::set_controller_index>,
    },
    {
        { 0x000E0128, _cui_property_type_component_ptr, 0x3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_screenshot_widget,
            c_content_item_full_data_component *,
            &c_content_item_screenshot_widget::get_full_data>,
        cui_set_scalar_property_by_value<
            c_content_item_screenshot_widget,
            c_content_item_full_data_component *,
            &c_content_item_screenshot_widget::set_full_data>,
    },
    {
        { 0x000E0129, _cui_property_type_long, 0x3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_screenshot_widget,
            long,
            &c_content_item_screenshot_widget::get_full_data_item_index>,
        cui_set_scalar_property_by_value<
            c_content_item_screenshot_widget,
            long,
            &c_content_item_screenshot_widget::set_full_data_item_index>,
    },
    {
        { 0x000E0127, _cui_property_type_component_ptr, 0x3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_screenshot_widget,
            c_content_item_file_details_pipe_component *,
            &c_content_item_screenshot_widget::get_file_details_pipe>,
        cui_set_scalar_property_by_value<
            c_content_item_screenshot_widget,
            c_content_item_file_details_pipe_component *,
            &c_content_item_screenshot_widget::set_file_details_pipe>,
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 0x2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_screenshot_widget,
            bool,
            &c_content_item_screenshot_widget::is_busy>,
        0,
    },
    {
        { 0x000E018C, _cui_property_type_bool, 0x2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_item_screenshot_widget,
            bool,
            &c_content_item_screenshot_widget::is_corrupt>,
        0,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_content_item_screenshot_widget>::g_instance(
    c_cui_class_property_table<c_custom_bitmap_widget>::get_instance(),
    g_content_item_screenshot_widget_properties,
    sizeof(g_content_item_screenshot_widget_properties) / sizeof(g_content_item_screenshot_widget_properties[0]));

/* ---------- public code */

inline c_custom_bitmap_widget::c_custom_bitmap_widget(c_custom_bitmap_widget const & other) :
    c_bitmap_widget_base(other),
    m_old_bitmap(other.m_old_bitmap),
    m_current_bitmap(other.m_current_bitmap),
    m_old_crossfade_opacity(other.m_old_crossfade_opacity),
    m_current_crossfade_opacity(other.m_current_crossfade_opacity),
    m_width_override(other.m_width_override),
    m_height_override(other.m_height_override)
{
}

c_custom_bitmap_ptr const & c_custom_bitmap_widget::get_bitmap(void) const
{
    return m_current_bitmap;
}

c_content_item_screenshot_widget::c_content_item_screenshot_widget(void) :
    c_custom_bitmap_widget(
        c_cui_class_component_description<c_content_item_screenshot_widget>::get(),
        c_cui_class_property_table<c_content_item_screenshot_widget>::get_instance(),
        0),
    m_controller_index(k_no_controller),
    m_full_data(0),
    m_full_data_item_index(-1),
    m_file_details_pipe(0),
    m_platform_handle(),
    m_corrupt(false),
    m_load_needed(false),
    m_task_platform_handle(),
    m_loader(),
    m_cancel(),
    m_task()
{
}

c_content_item_screenshot_widget::c_content_item_screenshot_widget(c_content_item_screenshot_widget const & other) :
    c_custom_bitmap_widget(other),
    m_controller_index(other.m_controller_index),
    m_full_data(other.m_full_data),
    m_full_data_item_index(other.m_full_data_item_index),
    m_file_details_pipe(other.m_file_details_pipe),
    m_platform_handle(other.m_platform_handle),
    m_corrupt(other.m_corrupt),
    m_load_needed(other.m_load_needed),
    m_task_platform_handle(),
    m_loader(),
    m_cancel(),
    m_task()
{
}

c_content_item_screenshot_widget::~c_content_item_screenshot_widget(void)
{
    if (m_task.is_busy())
    {
        m_cancel.set(1);
        m_task.yield_until_done();
        assert_decomp(g_task_count > 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\content_item_screenshot_widget.cpp", 162);
        --g_task_count;
    }
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_content_item_screenshot_widget::get_controller_index(void) const
{
    return m_controller_index;
}

void c_content_item_screenshot_widget::set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
{
    m_controller_index = controller_index;
}

c_content_item_full_data_component * c_content_item_screenshot_widget::get_full_data(void) const
{
    return m_full_data;
}

void c_content_item_screenshot_widget::set_full_data(c_content_item_full_data_component * full_data)
{
    m_full_data = full_data;
}

long c_content_item_screenshot_widget::get_full_data_item_index(void) const
{
    return m_full_data_item_index;
}

void c_content_item_screenshot_widget::set_full_data_item_index(long full_data_item_index)
{
    m_full_data_item_index = full_data_item_index;
}

c_content_item_file_details_pipe_component * c_content_item_screenshot_widget::get_file_details_pipe(void) const
{
    return m_file_details_pipe;
}

void c_content_item_screenshot_widget::set_file_details_pipe(c_content_item_file_details_pipe_component * file_details_pipe)
{
    m_file_details_pipe = file_details_pipe;
}

bool c_content_item_screenshot_widget::is_busy(void) const
{
    return m_platform_handle.is_valid() && m_load_needed;
}

bool c_content_item_screenshot_widget::is_corrupt(void) const
{
    return m_platform_handle.is_valid() && !m_load_needed && !get_bitmap();
}

/* ---------- private code */

void c_content_item_screenshot_widget::set_platform_handle(s_content_item_platform_handle const & platform_handle, bool corrupt)
{
    if (platform_handle != m_platform_handle || corrupt != m_corrupt)
    {
        set_bitmap(c_custom_bitmap_ptr());
        m_platform_handle = platform_handle;
        m_corrupt = corrupt;
        m_load_needed = m_platform_handle.is_valid() && !m_corrupt;
        if (m_task.is_busy())
        {
            m_cancel.set(1);
        }
    }
}

void c_content_item_screenshot_widget::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running)
    {
        if (m_full_data != 0 && m_full_data_item_index >= 0 && m_full_data_item_index < m_full_data->get_item_count())
        {
            c_content_item_full_data_component::s_item const * item = m_full_data->get_item(m_full_data_item_index);
            s_content_item_platform_handle platform_handle;
            bool corrupt = false;
            if (item != 0 && (item->metadata_valid || item->corrupt))
            {
                platform_handle = item->platform_handle;
                corrupt = item->corrupt;
            }
            set_platform_handle(platform_handle, corrupt);
        }
        else if (m_file_details_pipe != 0)
        {
            c_content_item_file_details_pipe * pipe = m_file_details_pipe->get_pipe();
            s_content_item_platform_handle platform_handle;
            bool corrupt = false;
            if (pipe != 0)
            {
                platform_handle = pipe->get_platform_handle();
                corrupt = pipe->is_corrupt();
            }
            set_platform_handle(platform_handle, corrupt);
        }
        else
        {
            set_platform_handle(s_content_item_platform_handle(), false);
        }

        if (!m_task.is_valid())
        {
            if (m_load_needed)
            {
                assert_decomp(m_platform_handle.is_valid(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\content_item_screenshot_widget.cpp", 230);
                c_custom_bitmap_key key = get_key(m_platform_handle);
                c_custom_bitmap_ptr bitmap(custom_bitmap_acquire(key));
                if (bitmap)
                {
                    if (bitmap->is_ready())
                    {
                        set_bitmap(bitmap);
                        m_load_needed = false;
                    }
                }
                else if (g_task_count < k_max_task_count &&
                    VALID_CONTROLLER(m_controller_index) &&
                    !content_item_is_open(&m_platform_handle))
                {
                    c_load_jpeg_from_content_item_blf_chunk_async inner_function(
                        c_saved_game_file_seek_blf_chunk_async::s_parameters(
                            'scnd',
                            1,
                            2,
                            c_saved_game_file_seek_blf_chunk_async::s_parameters::_target_first),
                        16,
                        key);
                    m_task_platform_handle = m_platform_handle;
                    m_loader.construct(
                        m_controller_index,
                        &m_task_platform_handle,
                        c_flags<e_content_open_close_async_configuration_flag, unsigned char, 1>(),
                        &inner_function);
                    if (c_content_open_close_item_async<c_load_jpeg_from_content_item_blf_chunk_async>::submit(m_loader.get(), &m_cancel, &m_task))
                    {
                        ++g_task_count;
                        generate_event(
                            _event_message,
                            "cui:content_item_screenshot_widget: loading screenshot from %s",
                            content_item_platform_handle_to_string(m_task_platform_handle).get_string());
                    }
                    else
                    {
                        m_loader.destruct();
                        generate_event(
                            _event_message,
                            "cui:content_item_screenshot_widget: failed to submit load task for %s",
                            content_item_platform_handle_to_string(m_task_platform_handle).get_string());
                    }
                }
            }
        }
        else if (m_task.is_complete())
        {
            if (m_cancel.peek() == 0)
            {
                if (m_task.get_result())
                {
                    set_bitmap(m_loader.get_const()->get_inner_function().get_bitmap());
                    generate_event(
                        _event_message,
                        "cui:content_item_screenshot_widget: successfully loaded screenshot from %s",
                        content_item_platform_handle_to_string(m_task_platform_handle).get_string());
                }
                else
                {
                    generate_event(
                        _event_message,
                        "cui:content_item_screenshot_widget: failed to load screenshot from %s",
                        content_item_platform_handle_to_string(m_task_platform_handle).get_string());
                }
                m_load_needed = false;
            }
            else
            {
                generate_event(
                    _event_message,
                    "cui:content_item_screenshot_widget: canceled loading from screenshot %s",
                    content_item_platform_handle_to_string(m_task_platform_handle).get_string());
            }
            m_task.reset();
            m_loader.destruct();
            assert_decomp(g_task_count > 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\content_item_screenshot_widget.cpp", 308);
            --g_task_count;
        }
    }

    c_custom_bitmap_widget::do_update(update_context);
}

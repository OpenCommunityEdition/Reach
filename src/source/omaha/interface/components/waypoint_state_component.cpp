/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include "omaha\interface\components\waypoint_state_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\files_windows.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_waypoint_state_component_type_name = 0x0010016C,
    k_waypoint_state_component_type_category = 9,

    k_waypoint_state_component_property_controller_index = 0x000E017E,
    k_waypoint_state_component_property_is_busy = 0x000E02FE,

    k_waypoint_title_id = 0x4D5308CE,
    k_waypoint_version_string_length = 50,
};

static char const * const k_minimum_waypoint_version = "2.0";
static char const * const k_version_filename = "version.txt";

/* ---------- definitions */

typedef c_enum<e_controller_index, short, -1, 255> t_controller_index_enum;

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_waypoint_state_component_properties[] =
{
    {
        {
            k_waypoint_state_component_property_controller_index,
            _cui_property_type_long,
            3,
            &g_controller_index_enum_table,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_waypoint_state_component,
            t_controller_index_enum,
            &c_waypoint_state_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_waypoint_state_component,
            t_controller_index_enum,
            &c_waypoint_state_component::set_controller_index>,
    },
    {
        {
            k_waypoint_state_component_property_is_busy,
            _cui_property_type_bool,
            2,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_waypoint_state_component,
            bool,
            &c_waypoint_state_component::is_busy>,
        0,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_waypoint_state_component>::g_instance =
{
    0,
    k_waypoint_state_component_type_name,
    k_waypoint_state_component_type_category,
    &cui_component_create<c_waypoint_state_component>,
    0,
    &cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_waypoint_state_component>::g_instance(
    g_waypoint_state_component_properties,
    sizeof(g_waypoint_state_component_properties) / sizeof(g_waypoint_state_component_properties[0]));

/* ---------- public code */

c_waypoint_state_component::c_load_version_from_content_item_async * c_waypoint_state_component::c_load_version_from_content_item_async::initialize(
    s_content_item_mini_metadata const * mini_metadata,
    s_opened_content_item * opened_content_item)
{
    assert_decomp(opened_content_item, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\waypoint_state_component.cpp", 73);
    s_static_string<256> filename;
    filename.set(k_version_filename);
    content_build_file_reference(opened_content_item, &filename, &m_file_reference);
    return this;
}

e_async_pending_bool c_waypoint_state_component::c_load_version_from_content_item_async::operator()(
    c_synchronized_int32 * cancel)
{
    unsigned long error_code = 0;
    {
        bool succeeded = false;
        if (file_open(&m_file_reference, 1, &error_code))
        {
            unsigned long file_size = file_get_eof(&m_file_reference);
            if (file_size < k_waypoint_version_string_length)
            {
                char version_buffer[k_waypoint_version_string_length];
                memset(version_buffer, 0, sizeof(version_buffer));
                if (file_read(&m_file_reference, file_size, true, version_buffer))
                {
                    m_version_string->set(version_buffer);
                    succeeded = true;
                }
            }
            else
            {
                generate_event(_event_error, "cui:waypoint: version file size is too large (was %u; should be < %u)", file_size, k_waypoint_version_string_length);
            }
            file_close(&m_file_reference);
        }
        else
        {
            generate_event(_event_error, "cui:waypoint: failed to open version file");
        }
        return succeeded ? _async_pending_bool_true : _async_pending_bool_false;
    }
}

c_waypoint_state_component::c_waypoint_state_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_waypoint_state_component>::get(),
        c_cui_class_property_table<c_waypoint_state_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_active_controller_index(k_no_controller),
    m_controller_state(_content_controller_state_invalid),
    m_state(_waypoint_state_idle),
    m_desired_state(_state_idle)
{
}

c_ui_content_cross_title_enumerator::c_ui_content_cross_title_enumerator(void) :
    m_task_ptr(),
    m_complete(false)
{
}

c_waypoint_state_component::~c_waypoint_state_component(void)
{
    exit_current_state();
}

c_ui_content_cross_title_enumerator::~c_ui_content_cross_title_enumerator(void)
{
}

void c_ui_content_cross_title_enumerator::reset(void)
{
    m_task_ptr.reset();
    m_complete = false;
}

bool c_ui_content_cross_title_enumerator::is_busy(void) const
{
    return static_cast<bool>(m_task_ptr);
}

bool c_ui_content_cross_title_enumerator::is_complete(void) const
{
    return m_complete;
}

/* ---------- private code */

void c_waypoint_state_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    e_content_controller_state controller_state = VALID_CONTROLLER(m_controller_index)
        ? content_get_controller_state(m_controller_index)
        : _content_controller_state_invalid;
    if (m_controller_index != m_active_controller_index || controller_state != m_controller_state)
    {
        m_active_controller_index = m_controller_index;
        m_controller_state = controller_state;
        switch_state(_state_idle);
    }

    if (m_desired_state != static_cast<e_state>(m_state) && can_exit_current_state())
    {
        exit_current_state();
        enter_desired_state();
        m_state = static_cast<e_waypoint_state>(m_desired_state);
    }

    switch (m_state)
    {
    case _waypoint_state_idle:
        update_idle();
        break;
    case _waypoint_state_1:
        update_enumerate();
        break;
    case _waypoint_state_2:
        update_check_version();
        break;
    default:
        break;
    }
}

void c_waypoint_state_component::switch_state(e_state new_state)
{
    switch (m_state)
    {
    case _waypoint_state_2:
        if (m_async_task.is_busy())
        {
            m_cancel.set(1);
        }
        break;
    default:
        break;
    }
    m_desired_state = new_state;
}

bool c_waypoint_state_component::can_exit_current_state(void) const
{
    bool result = true;
    switch (m_state)
    {
    case _waypoint_state_2:
        result = !m_async_task.is_valid();
        break;
    default:
        break;
    }
    return result;
}

void c_waypoint_state_component::exit_current_state(void)
{
    switch (m_state)
    {
    case _waypoint_state_2:
        if (m_async_task.is_busy())
        {
            m_cancel.set(1);
            m_async_task.yield_until_done();
            m_async_task.reset();
        }
        break;
    default:
        break;
    }
}

void c_waypoint_state_component::enter_desired_state(void)
{
    switch (m_desired_state)
    {
    case _state_idle:
        m_enumeration_result = s_content_cross_title_enumeration_result();
        m_enumerator.reset();
        break;
    case _state_enumerate:
        m_enumeration_result = s_content_cross_title_enumeration_result();
        break;
    case _state_ready:
        m_enumerator.reset();
        break;
    default:
        break;
    }
}

void c_waypoint_state_component::update_idle(void)
{
    if (VALID_CONTROLLER(m_controller_index) && m_controller_state == _content_controller_state_ready)
    {
        assert_decomp(!m_enumerator.is_busy(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\waypoint_state_component.cpp", 239);
        assert_decomp(!m_enumerator.is_complete(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\waypoint_state_component.cpp", 240);
        c_flags<e_content_origin, unsigned char, k_content_origin_count> origins;
        origins.set(_content_origin_downloaded, true);
        m_enumerator.start(m_controller_index, origins);
        switch_state(_state_enumerate);
    }
    else
    {
        assert_decomp(!m_enumeration_result.platform_handle.is_valid(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\waypoint_state_component.cpp", 250);
        switch_state(_state_ready);
    }
}

void c_waypoint_state_component::update_enumerate(void)
{
    m_enumerator.update(s_on_enumerate_content(this));
    if (m_enumerator.is_complete() && m_desired_state == _state_enumerate)
    {
        assert_decomp(!m_enumeration_result.platform_handle.is_valid(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\waypoint_state_component.cpp", 265);
        switch_state(_state_ready);
    }
}

void c_waypoint_state_component::update_check_version(void)
{
    assert_decomp(VALID_CONTROLLER(m_controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\waypoint_state_component.cpp", 272);
    assert_decomp(m_enumeration_result.platform_handle.is_valid(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\waypoint_state_component.cpp", 273);
    if (!m_async_task.is_valid())
    {
        m_open_close_task.construct(
            m_controller_index,
            &m_enumeration_result,
            c_load_version_from_content_item_async(&m_version_string));
        if (!c_content_open_close_cross_title_item_async<c_load_version_from_content_item_async>::submit(m_open_close_task.get(), &m_cancel, &m_async_task))
        {
            m_open_close_task.destruct();
            generate_event(_event_error, "cui:waypoint: failed to submit load version task");
        }
    }
    else if (m_async_task.is_complete())
    {
        s_content_cross_title_enumeration_result previous_result = m_enumeration_result;
        m_enumeration_result = s_content_cross_title_enumeration_result();
        switch_state(_state_enumerate);
        if (m_async_task.get_result() != _async_pending_bool_false && m_cancel.peek() == 0)
        {
            if (strncmp(k_minimum_waypoint_version, m_version_string.get_string(), k_waypoint_version_string_length) <= 0)
            {
                m_enumeration_result = previous_result;
                switch_state(_state_ready);
            }
            else
            {
                generate_event(
                    _event_warning,
                    "cui:waypoint: package %s has bad version \"%s\"",
                    content_item_platform_handle_to_string(previous_result.platform_handle).get_string(),
                    m_version_string.get_string());
            }
        }
        else
        {
            generate_event(_event_error, "cui:waypoint: load version task failed");
        }
        m_async_task.reset();
        m_open_close_task.destruct();
    }
}

void c_waypoint_state_component::on_enumerate_content(s_content_cross_title_enumeration_result const & enumeration_result)
{
    if (enumeration_result.title_id == k_waypoint_title_id)
    {
        generate_event(
            _event_status,
            "cui:waypoint: enumerated cross-title Waypoint package %s",
            content_item_platform_handle_to_string(enumeration_result.platform_handle).get_string());
        m_enumeration_result = enumeration_result;
        switch_state(_state_check_version);
    }
}

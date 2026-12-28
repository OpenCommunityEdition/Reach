/* ---------- headers */

#include "interfacelib\file_manager_submit_recommendation_event_handler_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\components\file_browser_file_details_data.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\file_browser_recommendation_data.h"
#include "omaha\interface\components\file_manager_listing_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\online\files\online_file_metadata.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_cui_component_type_file_manager_submit_recommendation_event_handler = 0x00100062,
    k_cui_component_category_event_handler = 13,
    k_string_id_pipe_component = 0x000E0568,
    k_string_id_file_manager_component = 0x000E0215,
    k_string_id_file_index = 0x000E0214,
    k_string_id_is_busy = 0x000E02FE,
    k_cui_property_flags_read = 2,
    k_cui_property_flags_write = 1,
    k_cui_property_flags_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool cui_property_value_get(s_cui_property_value const * property_value, c_cui_component ** out_value);
extern void cui_property_value_set(s_cui_property_value * property_value, c_cui_component * value);

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_file_manager_submit_recommendation_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_file_manager_submit_recommendation_event_handler,
    k_cui_component_category_event_handler,
    &cui_component_create<c_file_manager_submit_recommendation_event_handler_component>,
    &cui_component_clone<c_file_manager_submit_recommendation_event_handler_component>,
    &cui_component_destroy,
};

static s_cui_object_property_table_entry g_file_manager_submit_recommendation_event_handler_property_entries[] =
{
    {
        {
            k_string_id_pipe_component,
            _cui_property_type_component_ptr,
            k_cui_property_flags_read_write,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_file_manager_submit_recommendation_event_handler_component,
            c_screen_pipe_component *,
            &c_file_manager_submit_recommendation_event_handler_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_file_manager_submit_recommendation_event_handler_component,
            c_screen_pipe_component *,
            &c_file_manager_submit_recommendation_event_handler_component::set_pipe_component>,
    },
    {
        {
            k_string_id_file_manager_component,
            _cui_property_type_component_ptr,
            k_cui_property_flags_write,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_file_manager_submit_recommendation_event_handler_component,
            c_cui_component *,
            &c_file_manager_submit_recommendation_event_handler_component::get_file_manager_component>,
        cui_set_scalar_property_by_value<
            c_file_manager_submit_recommendation_event_handler_component,
            c_cui_component *,
            &c_file_manager_submit_recommendation_event_handler_component::set_file_manager_component>,
    },
    {
        {
            k_string_id_file_index,
            _cui_property_type_long,
            k_cui_property_flags_write,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_file_manager_submit_recommendation_event_handler_component,
            long,
            &c_file_manager_submit_recommendation_event_handler_component::get_file_index>,
        cui_set_scalar_property_by_value<
            c_file_manager_submit_recommendation_event_handler_component,
            long,
            &c_file_manager_submit_recommendation_event_handler_component::set_file_index>,
    },
    {
        {
            k_string_id_is_busy,
            _cui_property_type_bool,
            k_cui_property_flags_read,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_file_manager_submit_recommendation_event_handler_component,
            bool,
            &c_file_manager_submit_recommendation_event_handler_component::is_busy>,
        0,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_file_manager_submit_recommendation_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_file_manager_submit_recommendation_event_handler_property_entries,
    sizeof(g_file_manager_submit_recommendation_event_handler_property_entries) / sizeof(g_file_manager_submit_recommendation_event_handler_property_entries[0]));

/* ---------- public code */

c_file_manager_submit_recommendation_event_handler_component::c_file_manager_submit_recommendation_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_file_manager_submit_recommendation_event_handler_component>::get(),
        c_cui_class_property_table<c_file_manager_submit_recommendation_event_handler_component>::get_instance()),
    m_pipe_component(0),
    m_file_manager_component(0),
    m_file_index(-1),
    m_pending_file_index(-1)
{
}

c_file_manager_submit_recommendation_event_handler_component::c_file_manager_submit_recommendation_event_handler_component(
    c_file_manager_submit_recommendation_event_handler_component const & other) :
    c_event_handler_component(other),
    m_pipe_component(other.m_pipe_component),
    m_file_manager_component(other.m_file_manager_component),
    m_pending_owner_low(other.m_pending_owner_low),
    m_pending_owner_high(other.m_pending_owner_high),
    m_pending_share_low(other.m_pending_share_low),
    m_pending_share_high(other.m_pending_share_high),
    m_file_index(other.m_file_index),
    m_pending_file_index(other.m_pending_file_index)
{
}

c_screen_pipe_component * c_file_manager_submit_recommendation_event_handler_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_file_manager_submit_recommendation_event_handler_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(pipe_component);
}

c_cui_component * c_file_manager_submit_recommendation_event_handler_component::get_file_manager_component(void) const
{
    return m_file_manager_component;
}

void c_file_manager_submit_recommendation_event_handler_component::set_file_manager_component(c_cui_component * file_manager_component)
{
    if (get_mode() == _cui_component_mode_running)
    {
        m_file_manager_component = cui_dynamic_cast<c_file_manager_listing_component *>(file_manager_component);
    }
}

long c_file_manager_submit_recommendation_event_handler_component::get_file_index(void) const
{
    return m_file_index;
}

void c_file_manager_submit_recommendation_event_handler_component::set_file_index(long file_index)
{
    m_file_index = file_index;
}

bool c_file_manager_submit_recommendation_event_handler_component::is_busy(void) const
{
    bool busy = false;
    if (get_mode() == _cui_component_mode_running)
    {
        c_file_browser_pipe const * pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
        c_file_browser_file_details_data const * file_details_data = pipe != 0 ? pipe->get_file_details_data() : 0;
        if (file_details_data != 0)
        {
            busy = file_details_data->is_file_details_tag_uploader_busy();
        }
    }
    return busy;
}

/* ---------- private code */

void c_file_manager_submit_recommendation_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (m_pipe_component == 0)
    {
        generate_event(_event_warning, "UI:submit_tag_event_handler: missing or wrong component for file browser pipe component");
    }
    if (m_file_manager_component == 0)
    {
        generate_event(_event_warning, "UI:submit_tag_event_handler: missing or wrong component for listing component");
    }
    if (input_event != 0 && m_file_manager_component != 0)
    {
        long absolute_index = m_file_manager_component->relative_index_to_absolute_index(m_file_index);
        c_file_browser_pipe * pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
        c_file_browser_recommendation_data * recommendation_data = pipe != 0 ? pipe->get_recommendation_data() : 0;
        if (recommendation_data != 0)
        {
            unsigned __int64 user_xuid = 0;
            unsigned __int64 share_id = 0;
            unsigned __int64 server_file_id = 0;
            if (m_file_manager_component != 0)
            {
                s_online_file_metadata const * metadata = m_file_manager_component->is_valid_absolute_index(absolute_index) ?
                    m_file_manager_component->get_item_metadata(absolute_index) : 0;
                if (metadata != 0)
                {
                    user_xuid = m_file_manager_component->get_owner_id();
                    share_id = m_file_manager_component->get_share_id();
                    server_file_id = metadata->general.unique_id;
                }
            }
            if (server_file_id != 0)
            {
                recommendation_data->submit_recommendation(user_xuid, share_id, server_file_id);
            }
            else
            {
                generate_event(_event_warning, "UI:submit_tag_event_handler: server file id is invalid?");
            }
        }
        else
        {
            generate_event(_event_warning, "cui:file_manager_submit_recommendation_event_handler_component: can't get file browser pipe component");
        }
    }
}

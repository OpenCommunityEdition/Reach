/* ---------- headers */

#include "omaha\interface\widgets\online_file_thumbnail_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\file_browser_details_cache.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\file_manager_listing_component.h"
#include "omaha\interface\components\online_file_details_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\online\files\online_file_metadata.h"
#include "omaha\networking\online\online_user_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\online_file_thumbnail_widget.cpp"

/* ---------- constants */

enum
{
    k_online_file_thumbnail_widget_type_name = 1048797,
    k_online_file_thumbnail_widget_category = 10,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_online_file_thumbnail_widget_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_thumbnail_widget,
            c_online_file_thumbnail_widget::t_controller_index_enum,
            &c_online_file_thumbnail_widget::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_online_file_thumbnail_widget,
            c_online_file_thumbnail_widget::t_controller_index_enum,
            &c_online_file_thumbnail_widget::set_controller_index>
    },
    {
        { 0x000E0216, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_thumbnail_widget,
            c_file_manager_listing_component *,
            &c_online_file_thumbnail_widget::get_file_manager_listing>,
        cui_set_scalar_property_by_value<
            c_online_file_thumbnail_widget,
            c_file_manager_listing_component *,
            &c_online_file_thumbnail_widget::set_file_manager_listing>
    },
    {
        { 0x000E0217, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_thumbnail_widget,
            long,
            &c_online_file_thumbnail_widget::get_file_manager_listing_item_index>,
        cui_set_scalar_property_by_value<
            c_online_file_thumbnail_widget,
            long,
            &c_online_file_thumbnail_widget::set_file_manager_listing_item_index>
    },
    {
        { 0x000E0211, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_thumbnail_widget,
            c_file_browser_pipe_component *,
            &c_online_file_thumbnail_widget::get_file_browser_pipe>,
        cui_set_scalar_property_by_value<
            c_online_file_thumbnail_widget,
            c_file_browser_pipe_component *,
            &c_online_file_thumbnail_widget::set_file_browser_pipe>
    },
    {
        { 0x000E046D, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_online_file_thumbnail_widget,
            c_online_file_details_pipe_component *,
            &c_online_file_thumbnail_widget::get_file_details_pipe>,
        cui_set_scalar_property_by_value<
            c_online_file_thumbnail_widget,
            c_online_file_details_pipe_component *,
            &c_online_file_thumbnail_widget::set_file_details_pipe>
    },
};

s_cui_component_description const c_cui_class_component_description<c_online_file_thumbnail_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_custom_bitmap_widget>::get()),
    k_online_file_thumbnail_widget_type_name,
    k_online_file_thumbnail_widget_category,
    &cui_component_create<c_online_file_thumbnail_widget>,
    &cui_component_clone<c_online_file_thumbnail_widget>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_online_file_thumbnail_widget>::g_instance(
    c_cui_class_property_table<c_custom_bitmap_widget>::get_instance(),
    g_online_file_thumbnail_widget_properties,
    sizeof(g_online_file_thumbnail_widget_properties) / sizeof(g_online_file_thumbnail_widget_properties[0]));

/* ---------- public code */

c_online_file_thumbnail_widget::c_online_file_thumbnail_widget(void) :
    c_buffered_custom_bitmap_widget(
        c_cui_class_component_description<c_online_file_thumbnail_widget>::get(),
        c_cui_class_property_table<c_online_file_thumbnail_widget>::get_instance(),
        0),
    m_controller_index(k_no_controller),
    m_file_manager_listing(NULL),
    m_file_manager_listing_item_index(NONE),
    m_file_details_pipe(NULL),
    m_file_browser_pipe(NULL),
    m_id(0),
    m_needs_load(false)
{
}

c_online_file_thumbnail_widget::c_online_file_thumbnail_widget(c_online_file_thumbnail_widget const & other) :
    c_buffered_custom_bitmap_widget(other),
    m_controller_index(other.m_controller_index),
    m_file_manager_listing(other.m_file_manager_listing),
    m_file_manager_listing_item_index(other.m_file_manager_listing_item_index),
    m_file_details_pipe(other.m_file_details_pipe),
    m_file_browser_pipe(other.m_file_browser_pipe),
    m_id(other.m_id),
    m_needs_load(other.m_needs_load)
{
    memcpy(m_buffer, other.m_buffer, sizeof(m_buffer));
}

c_online_file_thumbnail_widget::t_controller_index_enum c_online_file_thumbnail_widget::get_controller_index(void) const
{
    return t_controller_index_enum(m_controller_index);
}

void c_online_file_thumbnail_widget::set_controller_index(t_controller_index_enum controller_index)
{
    m_controller_index = controller_index;
}

c_file_manager_listing_component * c_online_file_thumbnail_widget::get_file_manager_listing(void) const
{
    return m_file_manager_listing;
}

void c_online_file_thumbnail_widget::set_file_manager_listing(c_file_manager_listing_component * file_manager_listing)
{
    m_file_manager_listing = file_manager_listing;
}

long c_online_file_thumbnail_widget::get_file_manager_listing_item_index(void) const
{
    return m_file_manager_listing_item_index;
}

void c_online_file_thumbnail_widget::set_file_manager_listing_item_index(long file_manager_listing_item_index)
{
    m_file_manager_listing_item_index = file_manager_listing_item_index;
}

c_file_browser_pipe_component * c_online_file_thumbnail_widget::get_file_browser_pipe(void) const
{
    return m_file_browser_pipe;
}

void c_online_file_thumbnail_widget::set_file_browser_pipe(c_file_browser_pipe_component * file_browser_pipe)
{
    m_file_browser_pipe = file_browser_pipe;
}

c_online_file_details_pipe_component * c_online_file_thumbnail_widget::get_file_details_pipe(void) const
{
    return m_file_details_pipe;
}

void c_online_file_thumbnail_widget::set_file_details_pipe(c_online_file_details_pipe_component * file_details_pipe)
{
    m_file_details_pipe = file_details_pipe;
}

void c_online_file_thumbnail_widget::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running)
    {
        s_online_file_metadata const * file_metadata = NULL;
        c_online_file_details_pipe * file_pipe = NULL;
        unsigned __int64 user_xuid = 0;
        unsigned __int64 last_author_xuid = 0;
        unsigned __int64 share_id = 0;
        unsigned __int64 id = 0;

        long item_index = (m_file_manager_listing != NULL)
            ? m_file_manager_listing->relative_index_to_absolute_index(m_file_manager_listing_item_index)
            : NONE;

        if (m_file_manager_listing != NULL &&
            m_file_manager_listing->is_valid_absolute_index(item_index) &&
            (file_metadata = m_file_manager_listing->get_item_metadata(item_index)) != NULL)
        {
            file_manager_listing_get_xuid_and_share_id(m_file_manager_listing, &user_xuid, &share_id);
            last_author_xuid = file_metadata->modification_history.author_xuid;
            id = file_metadata->general.unique_id;
        }
        else if (m_file_details_pipe != NULL)
        {
            file_pipe = m_file_details_pipe->get_pipe();
            if (file_pipe != NULL)
            {
                user_xuid = file_pipe->get_xuid();
                last_author_xuid = file_pipe->get_modification_author_xuid();
                share_id = file_pipe->get_share_id();
                id = file_pipe->get_file_id();
            }
        }

        if (id != m_id)
        {
            set_bitmap(c_custom_bitmap_ptr());
            m_id = id;
            m_needs_load = (m_id != 0) &&
                (m_controller_index >= 0 && m_controller_index < k_number_of_controllers) &&
                online_user_get_content_created_by_xuid_allowed(m_controller_index, last_author_xuid);
        }

        if (m_needs_load)
        {
#line 180 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\online_file_thumbnail_widget.cpp"
            assert_tag_debug_untracked_jul_11_2011(180, m_id);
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
                c_file_browser_pipe * browser_pipe = (m_file_browser_pipe != NULL) ? m_file_browser_pipe->get_pipe() : NULL;
                if (browser_pipe != NULL)
                {
                    c_file_browser_details_cache * online_cache = browser_pipe->get_details_cache();
                    long data_size = 0;
                    unsigned char * screenshot_data = NULL;
                    e_file_browser_result fetch_result = online_cache->get_screenshot(
                        user_xuid,
                        share_id,
                        id,
                        &data_size,
                        &screenshot_data);
                    if (fetch_result == _file_browser_result_success || fetch_result == _file_browser_result_success_cached)
                    {
                        memcpy(m_buffer, screenshot_data, data_size);
                        if (load(m_buffer, data_size, key))
                        {
                            generate_event(
                                _event_message,
                                "cui:online_file_thumbnail_widget: fetched screenshot data (xuid: %016I64x, share: %016I64x, id: %016I64x)",
                                user_xuid,
                                share_id,
                                id);
                        }
                        else
                        {
                            generate_event(
                                _event_error,
                                "cui:online_file_thumbnail_widget: failed to fetch screenshot data (xuid: %016I64x, share: %016I64x, id: %016I64x)",
                                user_xuid,
                                share_id,
                                id);
                        }
                        m_needs_load = false;
                    }
                    else if (fetch_result == _file_browser_result_unavailable || fetch_result == _file_browser_result_service_unavailable)
                    {
                        m_needs_load = false;
                        generate_event(
                            _event_error,
                            "cui:online_file_thumbnail_widget: failed to fetch screenshot data (xuid: %016I64x, share: %016I64x, id: %016I64x)",
                            user_xuid,
                            share_id,
                            id);
                    }
                }
            }
        }
    }
    c_buffered_custom_bitmap_widget::do_update(update_context);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

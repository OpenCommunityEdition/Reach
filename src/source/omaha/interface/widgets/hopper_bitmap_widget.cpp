/* ---------- headers */

#include "omaha\interface\widgets\hopper_bitmap_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\shell\shell_xenon.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\hopper_bitmap_widget.cpp"

/* ---------- constants */

enum
{
    k_hopper_bitmap_widget_type_name = 0x00100093,
    k_hopper_bitmap_widget_type_category = 10,
    k_hopper_id_property_name = 0x000E02CD,
    k_hopper_id_property_flags = 3,
    k_invalid_hopper_id = 0xFFFF,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_hopper_bitmap_widget_properties[] =
{
    {
        { k_hopper_id_property_name, _cui_property_type_long, k_hopper_id_property_flags, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_bitmap_widget, unsigned short, &c_hopper_bitmap_widget::get_id>,
        cui_set_scalar_property_by_value<c_hopper_bitmap_widget, unsigned short, &c_hopper_bitmap_widget::set_id>
    }
};

s_cui_component_description const c_cui_class_component_description<c_hopper_bitmap_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_custom_bitmap_widget>::get()),
    k_hopper_bitmap_widget_type_name,
    k_hopper_bitmap_widget_type_category,
    &cui_component_create<c_hopper_bitmap_widget>,
    &cui_component_clone<c_hopper_bitmap_widget>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_hopper_bitmap_widget>::g_instance(
    c_cui_class_property_table<c_custom_bitmap_widget>::get_instance(),
    g_hopper_bitmap_widget_properties,
    sizeof(g_hopper_bitmap_widget_properties) / sizeof(g_hopper_bitmap_widget_properties[0]));

/* ---------- public code */

c_hopper_bitmap_widget::c_hopper_bitmap_widget(void) :
    c_buffered_custom_bitmap_widget(
        c_cui_class_component_description<c_hopper_bitmap_widget>::get(),
        c_cui_class_property_table<c_hopper_bitmap_widget>::get_instance(),
        0),
    m_id(k_invalid_hopper_id),
    m_url(),
    m_needs_load(false),
    m_downloader()
{
}

c_hopper_bitmap_widget::c_hopper_bitmap_widget(c_hopper_bitmap_widget const & other) :
    c_buffered_custom_bitmap_widget(other),
    m_id(other.m_id),
    m_url(),
    m_needs_load(!other.get_bitmap()),
    m_downloader()
{
}

unsigned short c_hopper_bitmap_widget::get_id(void) const
{
    return m_id;
}

void c_hopper_bitmap_widget::set_id(unsigned short id)
{
    if (id != m_id)
    {
        set_bitmap(c_custom_bitmap_ptr());
        m_id = id;
        m_url.get_url()->clear();
        if (m_id != k_invalid_hopper_id)
        {
            online_url_make_matchmaking_hopper_bitmap_file(&m_url, m_id);
            m_needs_load = true;
        }
        else
        {
            m_needs_load = false;
        }
    }
}

/* ---------- private code */

void c_hopper_bitmap_widget::do_update(c_cui_update_context * update_context)
{
    c_custom_bitmap_key key = get_key(*m_url.get_url());
    if (m_needs_load)
    {
        c_custom_bitmap_ptr bitmap(custom_bitmap_acquire(key));
        if (bitmap && bitmap->is_ready())
        {
            set_bitmap(bitmap);
            m_needs_load = false;
        }
    }

    e_download_status download_status = m_downloader.get_download_status();
    if (download_status != _http_download_status_none)
    {
        char const * buffer = 0;
        long buffer_size = 0;
        download_status = m_downloader.get_data(&buffer, &buffer_size);
        if (download_status == _http_download_status_succeeded)
        {
            if (m_downloader.get_url()->is_equal(&m_url) && m_needs_load)
            {
                if (buffer && buffer_size)
                {
                    m_needs_load = !load(buffer, buffer_size, key);
                }
                else
                {
                    m_needs_load = false;
                    generate_event(
                        _event_error,
                        "cui:hopper_bitmap_widget: download successful, but no data ('%s')",
                        m_url.get_url()->get_string());
                }

                if (!m_needs_load)
                {
                    m_downloader.reset();
                }
            }
            else
            {
                m_downloader.reset();
                generate_event(
                    _event_message,
                    "cui:hopper_bitmap_widget: out-of-date download completed (was: '%s', now: '%s')",
                    m_downloader.get_url()->get_string(),
                    m_url.get_string());
            }
        }
        else if (download_status == _http_download_status_failed || download_status == _http_download_status_failed_file_not_found)
        {
            if (m_downloader.get_url()->is_equal(&m_url) && m_needs_load)
            {
                m_needs_load = false;
                generate_event(
                    _event_error,
                    "cui:hopper_bitmap_widget: current download failed ('%s')",
                    m_url.get_string());
            }
            else
            {
                generate_event(
                    _event_error,
                    "cui:hopper_bitmap_widget: out-of-date download failed (was: '%s', now: '%s')",
                    m_downloader.get_url()->get_string(),
                    m_url.get_string());
            }
            m_downloader.reset();
        }
    }
    else if (get_mode() == _cui_component_mode_running && shell_has_utility_drive() && m_needs_load)
    {
        assert_tag_debug_untracked_jul_11_2011(175, !m_url.get_url()->is_empty());
        m_downloader.set_url(&m_url);
        m_downloader.update();
    }

    c_buffered_custom_bitmap_widget::do_update(update_context);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

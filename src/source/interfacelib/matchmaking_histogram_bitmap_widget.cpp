/* ---------- headers */

#include "interfacelib\matchmaking_histogram_bitmap_widget.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\shell\shell_xenon.h"

/* ---------- constants */

enum
{
    k_matchmaking_histogram_bitmap_widget_type_name = 0x001000B8,
    k_matchmaking_histogram_bitmap_widget_type_category = 10,
    k_hopper_id_property_name = 0x000E02CD,
    k_hopper_id_property_flags = 3,
    k_invalid_hopper_id = 0xFFFF,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_matchmaking_histogram_bitmap_widget_properties[] =
{
    {
        { k_hopper_id_property_name, _cui_property_type_long, k_hopper_id_property_flags, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_histogram_bitmap_widget, unsigned short, &c_matchmaking_histogram_bitmap_widget::get_id>,
        cui_set_scalar_property_by_value<c_matchmaking_histogram_bitmap_widget, unsigned short, &c_matchmaking_histogram_bitmap_widget::set_id>
    }
};

s_cui_component_description const c_cui_class_component_description<c_matchmaking_histogram_bitmap_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_custom_bitmap_widget>::get()),
    k_matchmaking_histogram_bitmap_widget_type_name,
    k_matchmaking_histogram_bitmap_widget_type_category,
    &cui_component_create<c_matchmaking_histogram_bitmap_widget>,
    &cui_component_clone<c_matchmaking_histogram_bitmap_widget>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_matchmaking_histogram_bitmap_widget>::g_instance(
    c_cui_class_property_table<c_custom_bitmap_widget>::get_instance(),
    g_matchmaking_histogram_bitmap_widget_properties,
    sizeof(g_matchmaking_histogram_bitmap_widget_properties) / sizeof(g_matchmaking_histogram_bitmap_widget_properties[0]));

/* ---------- public code */

void c_custom_bitmap_ptr::swap(c_custom_bitmap_ptr & other)
{
    c_custom_bitmap * temp = m_custom_bitmap;
    m_custom_bitmap = other.m_custom_bitmap;
    other.m_custom_bitmap = temp;
}

c_matchmaking_histogram_bitmap_widget::c_matchmaking_histogram_bitmap_widget(void) :
    c_buffered_custom_bitmap_widget(
        c_cui_class_component_description<c_matchmaking_histogram_bitmap_widget>::get(),
        c_cui_class_property_table<c_matchmaking_histogram_bitmap_widget>::get_instance(),
        0),
    m_id(k_invalid_hopper_id),
    m_needs_load(false),
    m_downloader()
{
}

c_matchmaking_histogram_bitmap_widget::c_matchmaking_histogram_bitmap_widget(c_matchmaking_histogram_bitmap_widget const & other) :
    c_buffered_custom_bitmap_widget(other),
    m_id(other.m_id),
    m_needs_load(!other.get_bitmap()),
    m_downloader()
{
}

unsigned short c_matchmaking_histogram_bitmap_widget::get_id(void) const
{
    return m_id;
}

void c_matchmaking_histogram_bitmap_widget::set_id(unsigned short id)
{
    if (id != m_id)
    {
        c_custom_bitmap_ptr bitmap;
        m_id = id;
        m_downloader.reset();
        if (m_id != k_invalid_hopper_id)
        {
            c_downloader_url url;
            online_url_make_matchmaking_histogram(&url, m_id);
            c_custom_bitmap_ptr(custom_bitmap_acquire(get_key(*url.get_url()))).swap(bitmap);
            if (!bitmap)
            {
                m_needs_load = true;
            }
        }
        set_bitmap(bitmap);
    }
}

/* ---------- private code */

void c_matchmaking_histogram_bitmap_widget::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running &&
        shell_has_utility_drive() &&
        !get_bitmap() &&
        m_id != k_invalid_hopper_id &&
        m_needs_load)
    {
        c_downloader_url url;
        char const * buffer = 0;
        long buffer_size = 0;
        online_url_make_matchmaking_histogram(&url, m_id);
        m_downloader.set_url(&url);
        if (m_downloader.get_data(&buffer, &buffer_size) == _http_download_status_succeeded &&
            buffer != 0 &&
            buffer_size != 0)
        {
            m_needs_load = !load(buffer, buffer_size, get_key(*url.get_url()));
        }
    }

    c_buffered_custom_bitmap_widget::do_update(update_context);
}

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\nightmap_bitmap_widget.cpp"

/* ---------- headers */

#include "interfacelib\nightmap_bitmap_widget.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\shell\shell_xenon.h"

/* ---------- constants */

enum
{
    k_nightmap_bitmap_widget_type_name = 0x001000D3,
    k_nightmap_bitmap_widget_type_id = 10,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_nightmap_bitmap_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_custom_bitmap_widget>::get()),
    k_nightmap_bitmap_widget_type_name,
    k_nightmap_bitmap_widget_type_id,
    cui_component_create<c_nightmap_bitmap_widget>,
    cui_component_clone<c_nightmap_bitmap_widget>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_nightmap_bitmap_widget>::g_instance(
    c_cui_class_property_table<c_custom_bitmap_widget>::get_instance(),
    0,
    0);

/* ---------- public code */

c_nightmap_bitmap_widget::c_nightmap_bitmap_widget(void) :
    c_buffered_custom_bitmap_widget(
        c_cui_class_component_description<c_nightmap_bitmap_widget>::get(),
        c_cui_class_property_table<c_nightmap_bitmap_widget>::get_instance(),
        0),
    m_downloader(),
    m_load_needed(true)
{
}

c_nightmap_bitmap_widget::c_nightmap_bitmap_widget(c_nightmap_bitmap_widget const & other) :
    c_buffered_custom_bitmap_widget(other),
    m_downloader(),
    m_load_needed(!other.get_bitmap())
{
}

/* ---------- private code */

void c_nightmap_bitmap_widget::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running &&
        m_load_needed &&
        shell_has_utility_drive())
    {
        c_downloader_url url;
        char const * buffer = 0;
        long buffer_length = 0;

        online_url_make_matchmaking_nightmap(&url);
        m_downloader.set_url(&url);
        if (m_downloader.get_data(&buffer, &buffer_length) == _http_download_status_succeeded &&
            buffer != 0 &&
            buffer_length != 0)
        {
            m_load_needed = !load(buffer, buffer_length, get_key(*url.get_url()));
        }
    }

    c_buffered_custom_bitmap_widget::do_update(update_context);
}

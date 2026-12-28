/* ---------- headers */

#include "interfacelib\downloaded_bitmap_widget.h"

#include "omaha\interface\components\image_downloader_component_base.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_downloaded_bitmap_widget_type_name = 0x0010003F,
    k_downloaded_bitmap_widget_type_category = 10,

    k_downloaded_bitmap_widget_property_image_downloader_component = 0x000E02DA,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_downloaded_bitmap_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_custom_bitmap_widget>::get()),
    k_downloaded_bitmap_widget_type_name,
    k_downloaded_bitmap_widget_type_category,
    cui_component_create<c_downloaded_bitmap_widget>,
    cui_component_clone<c_downloaded_bitmap_widget>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_downloaded_bitmap_widget_properties[] =
{
    {
        {
            k_downloaded_bitmap_widget_property_image_downloader_component,
            _cui_property_type_component_ptr,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_downloaded_bitmap_widget,
            c_image_downloader_component_base *,
            &c_downloaded_bitmap_widget::get_image_downloader_component>,
        cui_set_scalar_property_by_value<
            c_downloaded_bitmap_widget,
            c_image_downloader_component_base *,
            &c_downloaded_bitmap_widget::set_image_downloader_component>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_downloaded_bitmap_widget>::g_instance(
    c_cui_class_property_table<c_custom_bitmap_widget>::get_instance(),
    g_downloaded_bitmap_widget_properties,
    1);

/* ---------- public code */

c_downloaded_bitmap_widget::c_downloaded_bitmap_widget(void) :
    c_buffered_custom_bitmap_widget(
        c_cui_class_component_description<c_downloaded_bitmap_widget>::get(),
        c_cui_class_property_table<c_downloaded_bitmap_widget>::get_instance(),
        0),
    m_image_downloader_component(0),
    m_image_loaded(false)
{
}

c_downloaded_bitmap_widget::c_downloaded_bitmap_widget(c_downloaded_bitmap_widget const & other) :
    c_buffered_custom_bitmap_widget(other),
    m_image_downloader_component(other.m_image_downloader_component),
    m_image_loaded(other.m_image_loaded)
{
}

c_image_downloader_component_base * c_downloaded_bitmap_widget::get_image_downloader_component(void) const
{
    return m_image_downloader_component;
}

void c_downloaded_bitmap_widget::set_image_downloader_component(c_image_downloader_component_base * image_downloader_component)
{
    m_image_downloader_component = image_downloader_component;
}

/* ---------- private code */

void c_downloaded_bitmap_widget::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running && !m_image_loaded && m_image_downloader_component != 0)
    {
        char const * image_data = 0;
        long image_size = 0;
        if (m_image_downloader_component->get_image_data(&image_data, &image_size) && image_data != 0 && image_size != 0)
        {
            m_image_loaded = load(image_data, static_cast<unsigned int>(image_size), get_key(c_url_string()));
        }
    }

    c_buffered_custom_bitmap_widget::do_update(update_context);
}

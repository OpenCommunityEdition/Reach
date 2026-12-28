/* ---------- headers */

#include "interfacelib\nag_message_image_downloader_component.h"

#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_nag_message_image_downloader_component_type_name = 0x001000C7,
    k_nag_message_image_downloader_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_nag_message_image_downloader_component_properties[] =
{
    {
        { 0x000E0454, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_nag_message_image_downloader_component,
            long,
            &c_nag_message_image_downloader_component::get_nag_message_id>,
        cui_set_scalar_property_by_value<
            c_nag_message_image_downloader_component,
            long,
            &c_nag_message_image_downloader_component::set_nag_message_id>
    },
    {
        { 0x000E0455, _cui_property_type_bool, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_nag_message_image_downloader_component,
            bool,
            &c_nag_message_image_downloader_component::get_is_global_nag_message>,
        cui_set_scalar_property_by_value<
            c_nag_message_image_downloader_component,
            bool,
            &c_nag_message_image_downloader_component::set_is_global_nag_message>
    },
};

s_cui_component_description const c_cui_class_component_description<c_nag_message_image_downloader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_image_downloader_component_base>::get()),
    k_nag_message_image_downloader_component_type_name,
    k_nag_message_image_downloader_component_category,
    &cui_component_create<c_nag_message_image_downloader_component>,
    &cui_component_clone<c_nag_message_image_downloader_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_nag_message_image_downloader_component>::g_instance(
    g_nag_message_image_downloader_component_properties,
    sizeof(g_nag_message_image_downloader_component_properties) / sizeof(g_nag_message_image_downloader_component_properties[0]));

/* ---------- public code */

c_nag_message_image_downloader_component::c_nag_message_image_downloader_component(void) :
    c_image_downloader_component_base(
        c_cui_class_component_description<c_nag_message_image_downloader_component>::get(),
        c_cui_class_property_table<c_nag_message_image_downloader_component>::get_instance()),
    m_downloader(),
    m_is_global_nag_message(true),
    m_nag_message_id(NONE),
    m_download_started(false),
    m_download_complete(false),
    m_download_succeeded(false)
{
}

c_nag_message_image_downloader_component::c_nag_message_image_downloader_component(c_nag_message_image_downloader_component const & other) :
    c_image_downloader_component_base(other),
    m_downloader(other.m_downloader),
    m_is_global_nag_message(other.m_is_global_nag_message),
    m_nag_message_id(other.m_nag_message_id),
    m_download_started(other.m_download_started),
    m_download_complete(other.m_download_complete),
    m_download_succeeded(other.m_download_succeeded)
{
}

bool c_nag_message_image_downloader_component::get_image_data(char const ** out_image_data, long * out_image_size)
{
    bool result = false;
    if (get_mode() == _cui_component_mode_running && m_download_complete && m_download_succeeded)
    {
        if (m_downloader.get_data(out_image_data, out_image_size) == _http_download_status_succeeded && *out_image_data != 0)
        {
            result = true;
        }
        else
        {
            m_download_succeeded = false;
        }
    }
    return result;
}

/* ---------- private code */

void c_nag_message_image_downloader_component::do_initialize(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_downloader_url url;
        if (m_is_global_nag_message)
        {
            online_url_make_global_nag_message_image(&url);
            m_downloader.set_url(&url);
            m_download_started = true;
        }
        else if (m_nag_message_id != NONE)
        {
            online_url_make_user_nag_message_image(&url, m_nag_message_id);
            m_downloader.set_url(&url);
            m_download_started = true;
        }
    }
}

void c_nag_message_image_downloader_component::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running && m_download_started && !m_download_complete)
    {
        switch (m_downloader.get_download_status())
        {
        case _http_download_status_none:
        case _http_download_status_pending:
            m_downloader.update();
            m_download_complete = false;
            break;
        case _http_download_status_failed:
        case _http_download_status_failed_file_not_found:
            m_download_complete = true;
            m_download_succeeded = false;
            break;
        case _http_download_status_succeeded:
            m_download_complete = true;
            m_download_succeeded = true;
            break;
        }
    }
}

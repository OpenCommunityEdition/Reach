#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_service_record.cpp"

/* ---------- headers */

#include "omaha\interface\cui\cui_service_record.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

s_cui_service_record_parameters::s_cui_service_record_parameters(void) :
    xuid(0)
{
}

c_cui_service_record_pipe::c_cui_service_record_pipe(void) :
    m_parameters(),
    m_service_record_chunk(),
    m_downloader(reinterpret_cast<char *>(&m_service_record_chunk), sizeof(m_service_record_chunk))
{
}

c_cui_service_record_pipe::c_cui_service_record_pipe(s_cui_service_record_parameters const & parameters) :
    m_parameters(parameters),
    m_service_record_chunk(),
    m_downloader(reinterpret_cast<char *>(&m_service_record_chunk), sizeof(m_service_record_chunk))
{
    update_downloader();
}

void c_cui_service_record_pipe::set_xuid(unsigned __int64 xuid)
{
    if (xuid != m_parameters.xuid)
    {
        m_parameters.xuid = xuid;
        update_downloader();
    }
}

bool c_cui_service_record_reference::create_by_tag_index(
    c_cui_screen_manager * screen_manager,
    long tag_index,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_service_record_parameters const * service_record_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(59, service_record_parameters);
    return c_cui_screen_reference::create_by_tag_index(
        screen_manager,
        tag_index,
        screen_parameters,
        k_cui_service_record_pipe_component_id,
        k_cui_service_record_pipe_component_id,
        service_record_parameters);
}

bool c_cui_service_record_reference::create_by_name(
    c_cui_screen_manager * screen_manager,
    long name,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_service_record_parameters const * service_record_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(73, service_record_parameters);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        name,
        screen_parameters,
        k_cui_service_record_pipe_component_id,
        k_cui_service_record_pipe_component_id,
        service_record_parameters);
}

/* ---------- private code */

void c_cui_service_record_pipe::update_downloader(void)
{
    if (m_parameters.xuid != 0)
    {
        c_downloader_url url;
        online_url_make_user_service_record(&url, m_parameters.xuid);
        m_downloader.set_url(&url);
    }
    else
    {
        m_downloader.reset();
    }
}

c_cui_service_record_pipe * c_cui_service_record_reference::get_pipe(void) const
{
    return static_cast<c_cui_service_record_pipe *>(c_cui_screen_reference::get_pipe());
}

c_cui_screen_pipe * c_cui_service_record_reference::do_create_pipe(void const * data)
{
    s_cui_service_record_parameters const * parameters = static_cast<s_cui_service_record_parameters const *>(data);
    return new (__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 92, _ui_allocation_marker) c_cui_service_record_pipe(*parameters);
}

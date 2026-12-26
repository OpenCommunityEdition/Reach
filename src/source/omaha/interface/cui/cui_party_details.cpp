/* ---------- headers */

#include "omaha\interface\cui\cui_party_details.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\user_interface_memory.h"

#include <string.h>

#line 1 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_party_details.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_cui_party_details_parameters::c_cui_party_details_parameters(void) :
    m_xuid(0),
    m_session_status_data(),
    m_has_session_status_data(false)
{
    memset(&m_player_identifier, 0, sizeof(m_player_identifier));
}

c_cui_party_details_parameters::c_cui_party_details_parameters(
    unsigned __int64 xuid,
    s_player_identifier const & player_identifier) :
    m_xuid(xuid),
    m_player_identifier(player_identifier),
    m_session_status_data(),
    m_has_session_status_data(false)
{
}

c_cui_party_details_parameters::c_cui_party_details_parameters(
    unsigned __int64 xuid,
    s_network_session_status_data const & session_status_data) :
    m_xuid(xuid),
    m_session_status_data(session_status_data),
    m_has_session_status_data(true)
{
    memset(&m_player_identifier, 0, sizeof(m_player_identifier));
}

bool c_cui_party_details_reference::create_by_tag_index(
    c_cui_screen_manager * screen_manager,
    long tag_index,
    s_cui_screen_parameters const * screen_parameters,
    c_cui_party_details_parameters const * party_details_parameters)
{
#line 48
    assert(party_details_parameters);
    return c_cui_screen_reference::create_by_tag_index(
        screen_manager,
        tag_index,
        screen_parameters,
        k_cui_party_details_pipe_type,
        k_cui_party_details_pipe_id,
        party_details_parameters);
}

bool c_cui_party_details_reference::create_by_name(
    c_cui_screen_manager * screen_manager,
    long name,
    s_cui_screen_parameters const * screen_parameters,
    c_cui_party_details_parameters const * party_details_parameters)
{
#line 60
    assert(party_details_parameters);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        name,
        screen_parameters,
        k_cui_party_details_pipe_type,
        k_cui_party_details_pipe_id,
        party_details_parameters);
}

bool c_cui_party_details_reference::create(
    c_cui_screen_manager * screen_manager,
    s_cui_screen_parameters const * screen_parameters,
    c_cui_party_details_parameters const * party_details_parameters)
{
#line 71
    assert(party_details_parameters);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        k_cui_party_details_screen_name,
        screen_parameters,
        k_cui_party_details_pipe_type,
        k_cui_party_details_pipe_id,
        party_details_parameters);
}

c_cui_screen_pipe * c_cui_party_details_reference::do_create_pipe(void const * data)
{
    c_cui_party_details_parameters const * parameters = static_cast<c_cui_party_details_parameters const *>(data);
#line 81
    return new(__FILE__, __LINE__, _ui_allocation_marker) c_cui_party_details_pipe(*parameters);
}

c_cui_party_details_pipe::c_cui_party_details_pipe(c_cui_party_details_parameters const & party_details_parameters) :
    c_cui_screen_pipe(),
    m_parameters(party_details_parameters)
{
}

bool cui_party_details_reference_create(
    c_cui_party_details_reference * reference,
    c_cui_screen_manager * screen_manager,
    e_window_index window_index,
    e_controller_index controller_index,
    long screen_name,
    c_cui_party_details_parameters const * party_details_parameters)
{
#line 94
    assert(reference);
    c_cui_screen_parameters screen_parameters(window_index, controller_index);
    return reference->create_by_name(
        screen_manager,
        screen_name,
        &screen_parameters,
        party_details_parameters);
}

bool cui_party_details_reference_create(
    c_cui_party_details_reference * reference,
    c_cui_screen_manager * screen_manager,
    e_window_index window_index,
    e_controller_index controller_index,
    c_cui_party_details_parameters const * party_details_parameters)
{
#line 108
    assert(reference);
    c_cui_screen_parameters screen_parameters(window_index, controller_index);
    return reference->create(
        screen_manager,
        &screen_parameters,
        party_details_parameters);
}

/* ---------- private code */

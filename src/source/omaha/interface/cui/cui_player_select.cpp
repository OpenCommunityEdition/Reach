/* ---------- headers */

#include "omaha\interface\cui\cui_player_select.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\player_select_pipe_component.h"
#include "omaha\interface\user_interface_memory.h"

#include <string.h>

/* ---------- constants */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_player_select.cpp"

static long const k_player_select_tag_pipe_id = 0x10003C;
static long const k_player_select_name_pipe_id = 0x100104;

/* ---------- public code */

c_cui_player_select_parameters::c_cui_player_select_parameters(void)
{
    memset(&m_player_identifier, 0, sizeof(m_player_identifier));
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

c_cui_player_select_parameters::c_cui_player_select_parameters(
    s_player_identifier player_identifier,
    s_player_configuration const * player_configuration)
{
    memcpy(&m_player_identifier, &player_identifier, sizeof(m_player_identifier));
    memcpy(&m_player_configuration, player_configuration, sizeof(m_player_configuration));
}

bool c_cui_player_select_reference::create_by_tag_index(
    c_cui_screen_manager * manager,
    long screen_tag_index,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_player_select_parameters const * player_select_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(37, player_select_parameters);

    return c_cui_screen_reference::create_by_tag_index(
        manager, screen_tag_index, screen_parameters, k_player_select_tag_pipe_id, k_player_select_tag_pipe_id, player_select_parameters);
}

bool c_cui_player_select_reference::create_by_name(
    c_cui_screen_manager * manager,
    long name,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_player_select_parameters const * player_select_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(49, player_select_parameters);

    return c_cui_screen_reference::create_by_name(
        manager, name, screen_parameters, k_player_select_name_pipe_id, k_player_select_name_pipe_id, player_select_parameters);
}

/* ---------- protected code */

c_player_select_pipe * c_cui_player_select_reference::get_pipe(void) const
{
    return static_cast<c_player_select_pipe *>(c_cui_screen_reference::get_pipe());
}

/* ---------- private code */

c_cui_screen_pipe * c_cui_player_select_reference::do_create_pipe(void const * data)
{
    s_cui_player_select_parameters const * player_select_parameters = static_cast<s_cui_player_select_parameters const *>(data);
    return new (__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 66, _ui_allocation_marker) c_player_select_pipe(
        player_select_parameters->m_player_identifier, &player_select_parameters->m_player_configuration);
}

/* ---------- headers */

#include "omaha\interface\components\player_select_pipe_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface_memory.h"

#include <string.h>

/* ---------- constants */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\player_select_pipe_component.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_player_select_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    0x00100104,
    0x0D,
    &cui_component_create<c_player_select_pipe_component>,
    &cui_component_clone<c_player_select_pipe_component>,
    &cui_component_destroy
};

/* ---------- public code */

c_player_select_pipe::c_player_select_pipe(void)
    : c_cui_screen_pipe()
    , m_player_index(-1)
    , m_player_count(0)
    , m_input_event()
    , m_system_link_available_squad_index(-1)
    , m_network_active_roster_absolute_player_index(-1)
{
    memset(&m_player_identifier, 0, sizeof(m_player_identifier));
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}



c_player_select_pipe::c_player_select_pipe(s_player_identifier player_identifier, s_player_configuration const * player_configuration)
    : c_cui_screen_pipe()
    , m_player_identifier(player_identifier)
    , m_player_index(-1)
    , m_player_count(0)
    , m_input_event()
    , m_system_link_available_squad_index(-1)
    , m_network_active_roster_absolute_player_index(-1)
{
    assert_tag_debug_untracked_jul_11_2011(49, player_configuration);
    memcpy(&m_player_configuration, player_configuration, sizeof(m_player_configuration));
}

c_player_select_pipe_component::c_player_select_pipe_component(void)
    : c_screen_pipe_component(
        c_cui_class_component_description<c_player_select_pipe_component>::get(),
        c_cui_class_property_table<c_screen_pipe_component>::get_instance())
{
}

/* ---------- private code */

c_cui_screen_pipe * c_player_select_pipe_component::do_create_pipe(void)
{
    return new (__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 67, _ui_allocation_marker) c_player_select_pipe();
}

c_player_select_pipe_component::c_player_select_pipe_component(c_player_select_pipe_component const & other)
    : c_screen_pipe_component(other)
{
}

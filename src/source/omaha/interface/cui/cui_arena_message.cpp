/* ---------- headers */

#include "omaha\interface\cui\cui_arena_message.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\user_interface_memory.h"

#include <string.h>

/* ---------- constants */

#define __CUI_ARENA_MESSAGE_CPP_FILE__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_arena_message.cpp"

enum
{
    k_string_id_arena_pipe = 0x0010000B,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_cui_arena_message_parameters::c_cui_arena_message_parameters(void)
{
    cui_arena_message_parameters_set_defaults(this);
}

c_cui_arena_message_parameters::c_cui_arena_message_parameters(s_cui_arena_message_parameters const & parameters) :
    s_cui_arena_message_parameters(parameters)
{
}

bool c_cui_arena_message_screen_reference::create_by_tag_index(
    c_cui_screen_manager * screen_manager,
    long tag_index,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_arena_message_parameters const * arena_message_parameters)
{
    assert_decomp(arena_message_parameters, __CUI_ARENA_MESSAGE_CPP_FILE__, 32);
    return c_cui_screen_reference::create_by_tag_index(
        screen_manager,
        tag_index,
        screen_parameters,
        k_string_id_arena_pipe,
        k_string_id_arena_pipe,
        arena_message_parameters);
}

bool c_cui_arena_message_screen_reference::create_by_name(
    c_cui_screen_manager * screen_manager,
    long name,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_arena_message_parameters const * arena_message_parameters)
{
    assert_decomp(arena_message_parameters, __CUI_ARENA_MESSAGE_CPP_FILE__, 44);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        name,
        screen_parameters,
        k_string_id_arena_pipe,
        k_string_id_arena_pipe,
        arena_message_parameters);
}

c_cui_screen_pipe * c_cui_arena_message_screen_reference::do_create_pipe(void const * data)
{
    s_cui_arena_message_parameters const * arena_message_parameters = static_cast<s_cui_arena_message_parameters const *>(data);
    return new(__CUI_ARENA_MESSAGE_CPP_FILE__, 55, _ui_allocation_marker) c_cui_arena_message_pipe(*arena_message_parameters);
}

c_cui_arena_message_pipe::c_cui_arena_message_pipe(s_cui_arena_message_parameters const & parameters) :
    m_parameters(parameters)
{
}

void cui_arena_message_parameters_set_defaults(s_cui_arena_message_parameters * parameters)
{
    assert_decomp(parameters, __CUI_ARENA_MESSAGE_CPP_FILE__, 63);
    parameters->m_controller_index = k_no_controller;
    memset(parameters->m_season_hopper_stats, 0, sizeof(parameters->m_season_hopper_stats));
}

/* ---------- private code */

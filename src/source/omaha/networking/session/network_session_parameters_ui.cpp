#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters_ui.cpp"

/* ---------- headers */

#include "omaha\networking\session\network_session_parameters_ui.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

e_gui_game_mode const * c_network_session_parameter_ui_game_mode::get(void) const
{
    e_gui_game_mode const * ui_game_mode = NULL;
    if (get_allowed())
    {
        ui_game_mode = &m_parameter_data;
    }
    else
    {
        generate_event(_event_error, "networking:session_parameters:ui_game_mode: [%s] failed to get, unavailable", get_session_description());
    }
    return ui_game_mode;
}

bool c_network_session_parameter_ui_game_mode::set(e_gui_game_mode mode)
{
    bool success = false;
    if (set_allowed())
    {
        if (m_parameter_data != mode || !get_allowed())
        {
            m_parameter_data = mode;
            set_update_required();
            clear_session_parameters_for_ui_mode_transition();
            validate();
        }
        success = true;
    }
    else
    {
        generate_event(_event_error, "networking:session_parameters:ui_game_mode: [%s] failed to set [%s]", get_session_description(), get_set_denied_reason());
    }
    return success;
}

bool c_network_session_parameter_ui_game_mode::request_change(e_gui_game_mode mode)
{
    bool success = false;
    if (set_allowed())
    {
        success = set(mode);
    }
    else if (change_request_allowed())
    {
        m_request_data = mode;
        validate_request();
        if (!get_allowed() || memcmp(&m_parameter_data, &m_request_data, sizeof(m_parameter_data)) != 0)
        {
            set_desires_change_request();
        }
        success = true;
    }
    else
    {
        generate_event(_event_error, "networking:session_parameters:ui_game_mode: [%s] failed to request change [%s]", get_session_description(), get_change_request_denied_reason());
    }
    return success;
}

void ui_game_mode_encode_function(
    c_bitstream * packet,
    void const * update_message,
    long update_message_size)
{
    e_gui_game_mode const * ui_game_mode = static_cast<e_gui_game_mode const *>(update_message);
    c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count> encoded_mode = *ui_game_mode;

    assert_tag_debug_untracked_jul_11_2011(133, update_message_size == sizeof(e_gui_game_mode));
    packet->push_structure("ui-game-mode", NONE, 0);
    packet->write_enum("ui-game-mode", encoded_mode);
    packet->pop_structure("ui-game-mode", NONE);
}

bool ui_game_mode_decode_function(
    c_bitstream * packet,
    void * update_message,
    long update_message_size)
{
    bool success = true;
    e_gui_game_mode * ui_game_mode = static_cast<e_gui_game_mode *>(update_message);
    c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count> mode;

    assert_tag_debug_untracked_jul_11_2011(153, update_message_size == sizeof(e_gui_game_mode));
    packet->push_structure("ui-game-mode", NONE, 0);
    packet->read_enum("ui-game-mode", &mode);
    *ui_game_mode = mode;
    packet->pop_structure("ui-game-mode", NONE);
    success = success && !packet->error_occurred();

    return success;
}

/* ---------- private code */

bool c_network_session_parameter_ui_game_mode::handle_change_request_payload(void const * payload)
{
    bool success = false;
    e_gui_game_mode const * ui_game_mode = static_cast<e_gui_game_mode const *>(payload);
    success = set(*ui_game_mode);
    return success;
}

void c_network_session_parameter_ui_game_mode::clear_session_parameters_for_ui_mode_transition(void)
{
    c_network_session_parameters * parameters = m_session->get_session_parameters();
    assert_tag_debug_untracked_jul_11_2011(117, (k_network_session_parameter_high_priority_mask & k_network_session_parameters_game_settings_mask).is_clear());
    parameters->clear_parameters_with_mask(k_network_session_parameters_game_settings_mask);
}

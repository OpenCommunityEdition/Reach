/* ---------- headers */

#include "interfacelib\boot_betrayer_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\game\game.h"
#include "omaha\game\game_grief.h"
#include "omaha\game\player_control.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_boot_betrayer_component_type_name = 0x000200C3,
    k_boot_betrayer_component_category = 9,
    k_boot_betrayer_property_player_identifier = 0x000E04B4,
    k_boot_betrayer_dialog_name = 0x00060008,
};

/* ---------- definitions */

/* ---------- prototypes */

void boot_player(e_controller_index controller_index, s_player_identifier player_identifier);

/* ---------- globals */

static s_cui_object_property_table_entry g_boot_betrayer_component_properties[] =
{
    {
        { k_boot_betrayer_property_player_identifier, _cui_property_type_player_identifier, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_boot_betrayer_component, s_player_identifier, &c_boot_betrayer_component::get_player_identifier>,
        cui_set_scalar_property_by_value<c_boot_betrayer_component, s_player_identifier, &c_boot_betrayer_component::set_player_identifier>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_boot_betrayer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_boot_betrayer_component_type_name,
    k_boot_betrayer_component_category,
    &cui_component_create<c_boot_betrayer_component>,
    &cui_component_clone<c_boot_betrayer_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_boot_betrayer_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_boot_betrayer_component_properties,
    sizeof(g_boot_betrayer_component_properties) / sizeof(g_boot_betrayer_component_properties[0]));

/* ---------- public code */

c_boot_betrayer_component::c_boot_betrayer_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_boot_betrayer_component>::get(),
        c_cui_class_property_table<c_boot_betrayer_component>::get_instance()),
    m_booting_controller_index(k_no_controller),
    m_dialog_reference(),
    m_boot_attempted(false)
{
    memset(&m_player_identifier, 0, sizeof(m_player_identifier));
}

c_boot_betrayer_component::c_boot_betrayer_component(c_boot_betrayer_component const & other) :
    c_event_handler_component(other),
    m_booting_controller_index(other.m_booting_controller_index),
    m_player_identifier(other.m_player_identifier),
    m_dialog_reference(other.m_dialog_reference),
    m_boot_attempted(other.m_boot_attempted)
{
}

c_boot_betrayer_component::~c_boot_betrayer_component(void)
{
    if (!m_boot_attempted)
    {
        game_grief_record_reprieve();
    }
}

s_player_identifier c_boot_betrayer_component::get_player_identifier(void) const
{
    return m_player_identifier;
}

void c_boot_betrayer_component::set_player_identifier(s_player_identifier player_identifier)
{
    m_player_identifier = player_identifier;
}

/* ---------- private code */

void c_boot_betrayer_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    s_cui_dialog_result dialog_result;
    if (m_dialog_reference.get_result(&dialog_result) && dialog_result.selection_index == 0)
    {
        boot_player(m_booting_controller_index, m_player_identifier);
        m_boot_attempted = true;
    }
}

void c_boot_betrayer_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (get_mode() == _cui_component_mode_running && input_event != NULL)
    {
        m_booting_controller_index = input_event->get_controller_index();
        cui_dialog_reference_create(&m_dialog_reference, update_context, m_booting_controller_index, k_boot_betrayer_dialog_name);
    }
}

void boot_player(e_controller_index controller_index, s_player_identifier player_identifier)
{
    s_user_interface_session_player_index caller_session_player;
    s_user_interface_session_player_index target_session_player;
    bool booted = false;

    if (user_interface_interactive_session_get_player_at_local_controller(controller_index, &caller_session_player) &&
        user_interface_interactive_session_get_player_index(&player_identifier, &target_session_player))
    {
        s_datum_header * booting_datum = static_cast<s_datum_header *>(player_try_and_get_absolute(caller_session_player.absolute_player_index));
        s_datum_header * booted_datum = static_cast<s_datum_header *>(player_try_and_get_absolute(target_session_player.absolute_player_index));
        long booting_player_index = booting_datum != NULL ? BUILD_DATUM_INDEX(booting_datum->identifier, caller_session_player.absolute_player_index) : NONE;
        long booted_player_index = booted_datum != NULL ? BUILD_DATUM_INDEX(booted_datum->identifier, target_session_player.absolute_player_index) : NONE;

        if (booting_player_index != NONE && booted_player_index != NONE &&
            game_grief_can_eject(booting_player_index))
        {
            game_grief_record_ejection(booting_player_index);
            if (game_is_predicted() || (game_is_synchronous_networking() && !game_is_server()))
            {
                simulation_request_player_boot(booted_player_index, booting_player_index);
            }
            else
            {
                game_engine_boot_player(booted_player_index, booting_player_index);
            }
            booted = true;
        }
    }

    game_grief_dismiss_ui_for_local_user(controller_index);

    if (!booted)
    {
        generate_event(_event_warning, "cui:boot_betrayer_component: unable to boot player!");
    }
}

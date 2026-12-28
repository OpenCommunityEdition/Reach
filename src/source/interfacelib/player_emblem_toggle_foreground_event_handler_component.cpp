/* ---------- headers */

#include "interfacelib\player_emblem_toggle_foreground_event_handler_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\emblems.h"

/* ---------- constants */

enum
{
    k_player_emblem_toggle_foreground_event_handler_component_type_name = 0x001000F4,
    k_player_emblem_toggle_foreground_event_handler_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

void player_emblem_toggle_alternate_emblem_foreground(e_controller_index controller_index);

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_player_emblem_toggle_foreground_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_player_emblem_toggle_foreground_event_handler_component_type_name,
    k_player_emblem_toggle_foreground_event_handler_component_category,
    &cui_component_create<c_player_emblem_toggle_foreground_event_handler_component>,
    &cui_component_clone<c_player_emblem_toggle_foreground_event_handler_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_player_emblem_toggle_foreground_event_handler_component::c_player_emblem_toggle_foreground_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_player_emblem_toggle_foreground_event_handler_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance())
{
}

c_player_emblem_toggle_foreground_event_handler_component::c_player_emblem_toggle_foreground_event_handler_component(
    c_player_emblem_toggle_foreground_event_handler_component const & other) :
    c_event_handler_component(other)
{
}

/* ---------- private code */

void c_player_emblem_toggle_foreground_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        c_controller_interface * controller = input_event != NULL ? controller_get(input_event->get_controller_index()) : NULL;
        if (controller != NULL)
        {
            player_emblem_toggle_alternate_emblem_foreground(controller->get_controller_index());
        }
    }
}

void player_emblem_toggle_alternate_emblem_foreground(e_controller_index controller_index)
{
    c_controller_interface * controller = controller_get(controller_index);
    c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
    if (player_profile != NULL && !player_profile->get_async_io_busy())
    {
        s_emblem_info emblem_info = player_profile->get_emblem_info();
        bool alternate_foreground_off = emblem_info.emblem_info_flags.test(_emblem_info_flag_alternate_foreground_channel_off);
        emblem_info.emblem_info_flags.set(_emblem_info_flag_alternate_foreground_channel_off, !alternate_foreground_off);
        player_profile->set_emblem_info(&emblem_info, true);
    }
    else
    {
        generate_event(_event_message, "player_profile: settings change request ignored because player profile is busy with i/o");
    }
}

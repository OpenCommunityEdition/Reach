/* ---------- headers */

#include "interfacelib\start_menu_pause_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\saved_film_manager.h"

/* ---------- constants */

enum
{
    k_start_menu_pause_component_type_name = 0x00100149,
    k_start_menu_pause_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_start_menu_pause_component>::g_instance =
{
    NULL,
    k_start_menu_pause_component_type_name,
    k_start_menu_pause_component_category,
    &cui_component_create<c_start_menu_pause_component>,
    &cui_component_clone<c_start_menu_pause_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_start_menu_pause_component>::g_instance(
    NULL,
    0);

/* ---------- public code */

c_start_menu_pause_component::c_start_menu_pause_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_start_menu_pause_component>::get(),
        c_cui_class_property_table<c_start_menu_pause_component>::get_instance()),
    m_needs_pause(false),
    m_saved_film_playback_speed(0.0f)
{
}

c_start_menu_pause_component::c_start_menu_pause_component(c_start_menu_pause_component const & other) :
    c_cui_object_component(other),
    m_needs_pause(other.m_needs_pause),
    m_saved_film_playback_speed(other.m_saved_film_playback_speed)
{
}

c_start_menu_pause_component::~c_start_menu_pause_component(void)
{
    if (get_mode() == _cui_component_mode_running)
    {
        if (game_is_playback())
        {
            saved_film_manager_set_playback_game_speed(m_saved_film_playback_speed);
        }
        if (game_time_get_paused_for_reason(_game_time_pause_ui))
        {
            game_time_set_paused(false, _game_time_pause_ui);
        }
    }
}

/* ---------- private code */

void c_start_menu_pause_component::do_initialize(c_cui_update_context * update_context)
{
    c_cui_component::do_initialize(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        m_needs_pause = wants_to_pause();
        if (game_is_playback())
        {
            m_saved_film_playback_speed = saved_film_manager_get_playback_game_speed();
            saved_film_manager_set_playback_game_speed(0.0f);
        }
    }
}

void c_start_menu_pause_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_pause(update_context);
    }
}

void c_start_menu_pause_component::update_pause(c_cui_update_context * update_context)
{
    if (m_needs_pause && !update_context->is_screen_opening())
    {
        if (!game_time_get_paused_for_reason(_game_time_pause_ui) && wants_to_pause())
        {
            generate_event(_event_message, "lifecycle: pausing from UI");
            game_time_set_paused(true, _game_time_pause_ui);
        }
        m_needs_pause = false;
    }
}

bool c_start_menu_pause_component::wants_to_pause(void)
{
    return true;
}

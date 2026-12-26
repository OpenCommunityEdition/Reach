/* ---------- headers */

#include "omaha\interface\user_interface_main_menu_music.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\interface\attract_mode.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\rasterizer\rasterizer_loading_screen.h"
#include "omaha\text\draw_string.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool bink_playback_in_progress(void);
bool find_music_override_index(c_cui_screen_widget const * screen, long * out_music_index, bool * always_play_music);

/* ---------- globals */

/* ---------- public code */

c_user_interface_main_menu_music::c_user_interface_main_menu_music(void)
{
    m_previous_location = _gui_location_none;
    m_current_location = _gui_location_none;
    m_current_state = _state_stopped;
    m_desired_state = _state_stopped;
    m_current_music_index = NONE;
    m_desired_music_index = NONE;
    m_looping_sound_index = NONE;
    m_last_state_change_time = 0;
    m_stop_time = 0;
    m_render_debug_enabled = false;
}

void c_user_interface_main_menu_music::update(void)
{
    e_gui_location current_location = user_interface_networking_get_current_location();
    if (current_location != m_current_location && current_location != _gui_location_none)
    {
        m_previous_location = m_current_location;
        m_current_location = current_location;
    }

    bool always_play_music = false;
    m_desired_music_index = get_desired_music_index(&always_play_music);
    m_desired_state = get_desired_state(always_play_music);
    update_state();
}

void c_user_interface_main_menu_music::render(void)
{
    if (m_render_debug_enabled)
    {
        c_simple_font_draw_string draw_string;
        static char const * music_state_strings[] =
        {
            "music state stopped",
            "music state playing"
        };
        draw_string.set_color(global_real_argb_yellow);
        draw_string.draw(NULL, music_state_strings[m_current_state]);
    }
}

void c_user_interface_main_menu_music::reset(void)
{
    m_previous_location = _gui_location_none;
    m_current_location = _gui_location_none;
    m_current_state = _state_stopped;
    m_desired_state = _state_stopped;
    m_current_music_index = NONE;
    m_desired_music_index = NONE;
    m_looping_sound_index = NONE;
    m_last_state_change_time = 0;
    m_stop_time = 0;
}

long c_user_interface_main_menu_music::get_fade_time(void)
{
    s_user_interface_shared_globals const * ui_shared_globals = user_interface_shared_tag_globals_try_and_get();
    long fade_time = ui_shared_globals != NULL ? ui_shared_globals->main_menu_music_fade_time : 0;
    if (c_rasterizer_loading_screen::fading_out())
    {
        fade_time = 3000;
    }
    return game_is_ui_shell() ? fade_time : 0;
}

/* ---------- private code */

long c_user_interface_main_menu_music::get_default_music_index(void)
{
    s_user_interface_shared_globals const * ui_shared_globals = user_interface_shared_tag_globals_try_and_get();
    long music_index;
    if (ui_shared_globals != NULL)
    {
        music_index = ui_shared_globals->main_menu_music.index;
    }
    else
    {
        music_index = NONE;
    }
    return music_index;
}

long c_user_interface_main_menu_music::get_desired_music_index(bool * always_play_music) const
{
    long music_index = get_default_music_index();
    if (cui_screen_manager_available())
    {
        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        bool found = find_music_override_index(screen_manager->get_topmost(_console_window), &music_index, always_play_music);
        if (!game_is_ui_shell() && !found)
        {
            e_window_index window_index = _player_window_first;
            while (window_index < _console_window && !found)
            {
                found = find_music_override_index(screen_manager->get_topmost(window_index), &music_index, always_play_music);
                ++window_index;
            }
        }
    }
    return music_index;
}

void c_user_interface_main_menu_music::start(long music_index)
{
    if (music_index != NONE)
    {
        assert_decomp(m_looping_sound_index == NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_main_menu_music.cpp", 96);
        m_looping_sound_index = unattached_looping_sound_start(music_index, NONE, 1.0f);
    }
}

void c_user_interface_main_menu_music::stop(void)
{
    if (m_looping_sound_index != NONE)
    {
        unattached_looping_sound_stop(m_looping_sound_index);
        m_looping_sound_index = NONE;
        m_stop_time = system_milliseconds();
    }
}

void c_user_interface_main_menu_music::update_state(void)
{
    if (m_desired_state != m_current_state || m_desired_music_index != m_current_music_index)
    {
        unsigned long current_time = user_interface_milliseconds();
        if (!m_last_state_change_time || current_time - m_last_state_change_time > static_cast<unsigned long>(get_fade_time()))
        {
            if (m_desired_state == _state_stopped || m_desired_music_index != m_current_music_index)
            {
                stop();
            }
            if (m_desired_state == _state_playing)
            {
                start(m_desired_music_index);
            }
            m_current_state = m_desired_state;
            m_current_music_index = m_desired_music_index;
            m_last_state_change_time = current_time;
        }
    }
}

c_user_interface_main_menu_music::e_state c_user_interface_main_menu_music::get_desired_state(bool always_play_music)
{
    scenario const * current_scenario = global_scenario_try_and_get();
    e_state desired_state = _state_stopped;
    if (current_scenario != NULL && current_scenario->type == _scenario_type_main_menu)
    {
        switch (m_current_location)
        {
        case _gui_location_main_menu:
            if (!user_interface_is_shutting_down())
            {
                desired_state = _state_playing;
            }
            break;

        case _gui_location_pregame_lobby:
            if (m_previous_location == _gui_location_main_menu &&
                user_interface_squad_get_player_count() == user_interface_squad_get_local_player_count() &&
                !user_interface_squad_in_or_after_countdown())
            {
                desired_state = _state_playing;
            }
            break;
        }
    }

    if (!attract_mode_should_music_be_playing() ||
        bink_playback_in_progress() ||
        user_interface_is_shutting_down() ||
        c_rasterizer_loading_screen::active() ||
        user_interface_networking_get_start_game_when_ready())
    {
        desired_state = _state_stopped;
    }

    if (always_play_music)
    {
        desired_state = _state_playing;
    }

    if (desired_state == _state_stopped)
    {
        m_previous_location = _gui_location_none;
    }

    return desired_state;
}

bool find_music_override_index(c_cui_screen_widget const * screen, long * out_music_index, bool * always_play_music)
{
    bool found = false;
    while (screen != NULL && !found)
    {
        s_tag_reference const & music_override = screen->get_music_override_reference();
        if (music_override.index != NONE)
        {
            *out_music_index = screen->get_music_override_reference().index;
            *always_play_music |= screen->get_always_play_music();
            found = true;
        }
        else
        {
            screen = static_cast<c_cui_screen_widget const *>(screen->get_prev_sibling());
        }
    }
    return found;
}

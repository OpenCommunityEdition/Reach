/* ---------- headers */

#include <string.h>

#include "omaha\interface\user_interface_window_manager.h"

#include "omaha\bink\bink_playback.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\cui_widget.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_manager.h"
#include "omaha\interface\gui_location_manager.h"
#include "omaha\interface\gui_screens\start_menu\gui_screen_start_menu.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\saved_games\storage_device_manager.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_window_manager.cpp"

/* ---------- constants */

#ifndef VALID_INDEX
#define VALID_INDEX(index, count) ((index) >= 0 && (index) < (count))
#endif

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

#ifndef PIN
#define PIN(v, min_v, max_v) MIN(MAX(v, min_v), max_v)
#endif

static float const k_fade_opacity_max = 1.0f;
static float const k_fade_opacity_min = 0.0f;
static float const k_fade_increase_time = 1900.0f;
static float const k_fade_decrease_time = 2000.0f;

/* ---------- definitions */

/* ---------- prototypes */

static bool should_silence_sound(void);
static bool window_manager_handle_dialog_result_message(c_dialog_result_message const * dialog_result_message);

/* ---------- globals */

static c_window_manager g_window_manager;

/* ---------- public code */

c_window_manager * window_manager_get(void)
{
    return &g_window_manager;
}

c_window_manager::c_window_manager(void) :
    m_last_milliseconds(user_interface_milliseconds()),
    m_hs_thread_handle(),
    m_fade_amount(k_fade_opacity_min),
    m_fade_in(false),
    m_fade_out_and_quit_campaign(false),
    m_previous_life_cycle_state(_life_cycle_state_none)
{
    for (long controller_index = _controller_0; controller_index < k_number_of_controllers; controller_index++)
    {
        m_had_ui_frames_ago[controller_index] = 0;
    }
}

c_window_manager::~c_window_manager(void)
{
}

c_hs_thread_handle::c_hs_thread_handle(void) :
    m_thread_index(NONE)
{
}

c_hs_thread_handle::c_hs_thread_handle(long thread_index) :
    m_thread_index(thread_index)
{
}

c_hs_thread_handle::operator t_safe_bool(void) const
{
    return (m_thread_index != NONE) ? &c_hs_thread_handle::m_thread_index : NULL;
}

void c_hs_thread_handle::release(void)
{
    m_thread_index = NONE;
}

void c_hs_thread_handle::swap(c_hs_thread_handle & other)
{
    long temp = m_thread_index;
    m_thread_index = other.m_thread_index;
    other.m_thread_index = temp;
}

void c_window_manager::initialize(void)
{
}

void c_window_manager::dispose(void)
{
}

void c_window_manager::initialize_for_new_map(void)
{
    set_fading_instant(false);
    m_fade_out_and_quit_campaign = false;
    custom_bitmap_manager_initialize_for_new_map();
    cui_screen_manager_initialize_for_new_map();
}

void c_window_manager::dispose_from_old_map(void)
{
    cui_screen_manager_dispose_from_old_map();
    custom_bitmap_manager_dispose_from_old_map();
    m_hs_thread_handle.release();
}

void c_window_manager::prepare_for_tag_reload(void)
{
    cui_screen_manager_get()->set_reload(true);
}

void c_cui_screen_manager::set_reload(bool reload)
{
    m_reload = reload;
}

void c_window_manager::update(unsigned long current_milliseconds)
{
    if (game_options_valid())
    {
        location_manager_get()->update();

        for (long controller_index = _controller_0; controller_index < k_number_of_controllers; controller_index++)
        {
            m_had_ui_frames_ago[controller_index]++;
        }

        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        screen_manager->set_milliseconds(current_milliseconds);
        process_unhandled_events(current_milliseconds);
        screen_manager->update_all();
        update_fade(current_milliseconds);

        if (!game_is_ui_shell() && !game_is_playback())
        {
            if (user_interface_interactive_session_get_campaign_quit() || game_is_finished())
            {
                if (screen_manager->category_active(_cui_screen_category_0))
                {
                    screen_manager->close_all_in_category(_cui_screen_category_0);
                }
            }
        }
    }

    if (m_fade_out_and_quit_campaign && get_fading_amount() == 1.0f && !user_interface_interactive_session_get_campaign_quit())
    {
        if (!user_interface_interactive_session_request_campaign_quit(_network_session_request_campaign_quit_reason_fade_out))
        {
            m_fade_out_and_quit_campaign = false;
        }
    }

    if (game_is_ui_shell())
    {
        e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
        if (life_cycle_state == 2 && m_previous_life_cycle_state != 2)
        {
            c_cui_screen_manager * screen_manager = cui_screen_manager_get();
            if (!screen_manager->category_active(_window_overlay, _cui_screen_category_17))
            {
                c_cui_screen_widget * screen = screen_manager->load_and_add_by_name(_window_overlay, 0x000200E0, k_cui_default_theme);
                if (screen != NULL)
                {
                    c_cui_update_context update_context(screen_manager->get_milliseconds(), screen_manager, screen);
                    screen->set_controller_index_input(static_cast<e_controller_index>(0xFF), true);
                    screen->pre_update(&update_context);
                    screen->update(&update_context);
                    screen->initialize(&update_context);
                    screen->transition_in();
                }
            }
        }
        else if (life_cycle_state != 2 && m_previous_life_cycle_state == 2)
        {
            c_cui_screen_manager * screen_manager = cui_screen_manager_get();
            if (screen_manager->category_active(_window_overlay, _cui_screen_category_17))
            {
                screen_manager->close_in_category(_window_overlay, _cui_screen_category_17);
            }
        }
        m_previous_life_cycle_state = life_cycle_state;
    }

    m_last_milliseconds = current_milliseconds;
}

void c_cui_screen_manager::set_milliseconds(unsigned long milliseconds)
{
    *reinterpret_cast<unsigned long *>(m_header) = milliseconds;
}

void c_window_manager::handle_global_controller_event(s_event_record const * event)
{
#line 249
    assert_tag_debug_untracked_jul_11_2011(249, VALID_CONTROLLER(event->controller));

    if (!user_interface_is_shutting_down() && !m_fade_out_and_quit_campaign)
    {
        e_window_index output_window = _window_console;
        c_cui_screen_manager * cui_screen_manager = cui_screen_manager_get();
        c_cui_screen_widget * active_widget = (cui_screen_manager != NULL) ? cui_screen_manager->get_active(output_window) : NULL;
        long screen_name = NONE;
        c_controller_interface * controller_interface = controller_get(event->controller);

        user_interface_non_idle_event_occured();

        if (game_in_progress() && game_is_ui_shell() && user_interface_networking_get_start_game_when_ready())
        {
            if (event->type == _event_type_button_press && event->component == _controller_component_button_b)
            {
                user_interface_networking_set_start_game_when_ready(false, event->controller);
            }
        }
        else
        {
            bool should_post = controller_interface->in_use() && !controller_interface->is_zombie();
            should_post |= (active_widget != NULL && active_widget->get_recognize_unsigned_in_input() && active_widget->is_controller_index_input(event->controller));
            should_post |= user_interface_network_get_is_processing_sign_in_error();
            should_post |= (active_widget != NULL && active_widget->get_gui_location() == _gui_location_main_menu && (event->type == _event_type_tab_up || event->type == _event_type_tab_down));

            if (should_post && !bink_playback_ui_rendering_inhibited())
            {
                c_controller_input_message * message = new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 297, _ui_allocation_marker) c_controller_input_message(
                    screen_name,
                    event->controller,
                    output_window,
                    event->type,
                    event->component,
                    event->event_value);
                if (message != NULL)
                {
                    user_interface_messaging_post(message);
                }
            }
            else if (event->type == _event_type_button_press && (event->component == _controller_component_button_a || event->component == _controller_component_button_start))
            {
                user_interface_play_input_event_sound(event, NONE);
                user_interface_networking_dialogs_request_join(controller_interface->get_or_create_output_user_index());
            }
        }
    }
}

void c_window_manager::process_unhandled_events(unsigned long current_milliseconds)
{
    if (!user_interface_message_queue_is_empty())
    {
        long current_game_time = game_time_initialized() ? game_time_get() : 0;
        c_message const * cur_message = NULL;
        bool has_message = user_interface_messaging_get_next_message(NONE, static_cast<e_controller_index>(0xFF), static_cast<e_window_index>(0xFF), &cur_message);
        while (has_message)
        {
            e_ui_message_type message_type = cur_message->get_type();
            long timestamp = cur_message->get_game_time_at_creation();
            bool consume = (current_game_time - timestamp > 1);
            c_message const * next_msg = cur_message;
            has_message = user_interface_messaging_get_next_message(NONE, static_cast<e_controller_index>(0xFF), static_cast<e_window_index>(0xFF), &next_msg);

            switch (message_type)
            {
            case _ui_message_type_load_screen:
            {
                c_cui_screen_manager * screen_manager = cui_screen_manager_get();
                c_load_screen_message const * load_message = static_cast<c_load_screen_message const *>(cur_message);
                c_cui_screen_widget * screen = NULL;
                if (load_message->get_try_load_cui_screen())
                {
                    screen = screen_manager->load_and_add_by_name(load_message->get_window(), load_message->get_screen_name(), k_cui_default_theme);
                }
                if (screen != NULL)
                {
                    c_cui_update_context update_context(screen_manager->get_milliseconds(), screen_manager, screen);
                    screen->set_controller_index_input(load_message->get_controller(), true);
                    screen->pre_update(&update_context);
                    screen->update(&update_context);
                    screen->initialize(&update_context);
                    screen->transition_in();
                }
                else
                {
                    generate_event(_event_warning, "ui: window manager failed to load screen '%s'", string_id_get_string_const(cur_message->get_screen_name()));
                }
                consume = true;
                break;
            }
            case _ui_message_type_controller_input:
            {
                c_controller_input_message const * controller_message = static_cast<c_controller_input_message const *>(cur_message);
                bool event_handled = false;
                c_cui_screen_manager * active_manager = cui_screen_manager_get();
                c_cui_screen_widget * focused_widget = NULL;
                c_cui_input_event controller_event(
                    controller_message->get_event_type(),
                    controller_message->get_controller(),
                    controller_message->get_component(),
                    static_cast<short>(controller_message->get_event_value()));
                e_window_index input_window_index = user_interface_get_window_for_controller(controller_message->get_controller());

                focused_widget = active_manager->get_active(_window_console);
                if (focused_widget != NULL)
                {
                    c_cui_update_context update_context(active_manager->get_milliseconds(), active_manager, focused_widget);
                    event_handled = focused_widget->dispatch_input_event(&update_context, &controller_event);
                }

                if (!event_handled && input_window_index != _window_console)
                {
                    focused_widget = active_manager->get_active(input_window_index);
                    if (focused_widget != NULL)
                    {
                        c_cui_update_context update_context(active_manager->get_milliseconds(), active_manager, focused_widget);
                        event_handled = focused_widget->dispatch_input_event(&update_context, &controller_event);
                    }
                }

                if (!event_handled)
                {
                    bool allow_global_buttons = true;
                    if (user_interface_should_show_console_scoreboard(NULL))
                    {
                        if (game_in_progress() && game_is_playback())
                        {
                        }
                        else
                        {
                            allow_global_buttons = false;
                        }
                    }
                    if (allow_global_buttons)
                    {
                        event_handled |= c_start_menu_screen_widget::handle_global_start_button_press(controller_message);
                        event_handled |= c_player_loadout_menu::handle_controller_input(controller_message);
                    }
                    if (event_handled)
                    {
                        user_interface_play_input_event_sound(controller_message->get_event_type(), controller_message->get_component(), NONE);
                    }
                }

                consume = true;
                break;
            }
            case _ui_message_type_dialog_result:
            {
                c_dialog_result_message const * dialog_result_message = static_cast<c_dialog_result_message const *>(cur_message);
                consume = window_manager_handle_dialog_result_message(dialog_result_message);
                break;
            }
            }

            if (consume)
            {
                user_interface_messaging_pop(cur_message);
                ui_track_delete<c_message const>(cur_message);
            }
            cur_message = next_msg;
        }
    }
}

void c_window_manager::render(e_surface surface, e_window_index window_index, e_output_user_index output_user_index, short_rectangle2d const * viewport_bounds, bool is_screenshot)
{
#line 489
    assert_tag_debug_untracked_jul_11_2011(489, VALID_INDEX(window_index, k_number_of_render_windows));

    if (!bink_playback_ui_rendering_inhibited())
    {
        if (game_in_progress())
        {
            cui_screen_manager_get()->render(surface, window_index, is_screenshot);
        }
        memcpy(&m_viewport_bounds[window_index], viewport_bounds, sizeof(short_rectangle2d));
    }
}

bool c_window_manager::controller_input_should_be_suppressed(e_controller_index controller_index)
{
    bool result = false;
    c_cui_screen_manager * cui_screen_manager = cui_screen_manager_get();
    e_window_index target_window_index = user_interface_get_window_for_controller(controller_index);
    c_cui_screen_widget * top_screen = cui_screen_manager->get_active(target_window_index);
    bool console_screen_active = cui_screen_manager->category_active(_window_console, _cui_screen_category_0) ||
        cui_screen_manager->category_closing(_window_console, _cui_screen_category_0);
    bool menu_active = cui_screen_manager->category_active(target_window_index, _cui_screen_category_10) ||
        cui_screen_manager->category_closing(target_window_index, _cui_screen_category_10);
    bool loadout_active = c_player_loadout_menu::is_showing_loadout_menu(controller_index);
    bool dialog_open = cui_screen_manager->category_active(_window_console, _cui_screen_category_3) ||
        cui_screen_manager->category_closing(_window_console, _cui_screen_category_3);
    bool is_alert_active = cui_screen_manager->category_active(_window_console, _cui_screen_category_2) ||
        cui_screen_manager->category_closing(_window_console, _cui_screen_category_2);

    result = result || m_fade_out_and_quit_campaign;

    if (top_screen != NULL && top_screen->get_category() == _cui_screen_category_1)
    {
        result = result || console_screen_active || menu_active || dialog_open || is_alert_active;
    }
    else
    {
        result = result || (top_screen != NULL);
        result = result || console_screen_active;
        result = result || menu_active;
        result = result || (m_had_ui_frames_ago[controller_index] <= 1);
        result = result || loadout_active;
        result = result || dialog_open;
        result = result || is_alert_active;
    }

    return result;
}

void c_window_manager::set_fade_out_and_quit_campaign(bool fade_out_and_quit)
{
    m_fade_in = true;
    m_fade_out_and_quit_campaign = fade_out_and_quit;
}

bool c_window_manager::get_fade_out_and_quit_campaign(void) const
{
    return m_fade_out_and_quit_campaign;
}

void c_window_manager::run_screen_hs_script_by_index(long script_index, bool force)
{
    if (!m_hs_thread_handle || force)
    {
        c_hs_thread_handle(user_interface_start_hs_script_by_index(script_index)).swap(m_hs_thread_handle);
    }
}

void c_window_manager::run_screen_hs_script_by_name(long script_name, bool force)
{
    if (!m_hs_thread_handle || m_hs_thread_handle.get_name() != script_name || force)
    {
        c_hs_thread_handle(user_interface_start_hs_script_by_name(script_name)).swap(m_hs_thread_handle);
    }
}

void c_window_manager::set_fading(bool fading)
{
    m_fade_in = fading;
}

void c_window_manager::set_fading_instant(bool fading)
{
    m_fade_in = fading;
    m_fade_amount = m_fade_in ? k_fade_opacity_max : k_fade_opacity_min;
}

bool c_window_manager::get_fading(void) const
{
    return m_fade_in || user_interface_is_shutting_down();
}

float c_window_manager::get_fading_amount(void) const
{
    return m_fade_amount;
}

bool c_window_manager::get_fading_min(void) const
{
    return get_fading_amount() == k_fade_opacity_min;
}

bool c_window_manager::get_fading_max(void) const
{
    return get_fading_amount() == k_fade_opacity_max;
}

void c_window_manager::update_fade(unsigned long current_milliseconds)
{
    if (current_milliseconds > 0)
    {
        float delta = static_cast<float>(current_milliseconds - m_last_milliseconds) / (get_fading() ? k_fade_increase_time : -k_fade_decrease_time);
        m_fade_amount = PIN(m_fade_amount + delta, k_fade_opacity_min, k_fade_opacity_max);
    }

    if (user_interface_networking_xbox_guide_was_active_recently() && game_time_get_paused())
    {
        m_fade_amount = 1.0f;
    }

    if (m_fade_in && user_interface_squad_exists() && !m_fade_out_and_quit_campaign && !user_interface_squad_in_or_after_countdown())
    {
        m_fade_in = false;
    }

    float gain_modifier = should_silence_sound() ? 0.0f : (1.0f - m_fade_amount);
    game_sound_class_set_gain_modifier_queue(gain_modifier, _sound_class_gain_modifier_ui_fade);
}

static bool should_silence_sound(void)
{
    return bink_playback_active() && game_is_ui_shell();
}

void window_manager_load_screen_hs(long tag_index)
{
}

void cui_load_screen_hs(long tag_index)
{
    if (tag_index != NONE)
    {
        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        c_cui_screen_widget * screen = screen_manager->load_and_add_by_tag_index(_window_console, tag_index, k_cui_default_theme);
        if (screen != NULL)
        {
            c_cui_update_context update_context(user_interface_milliseconds(), screen_manager, screen);
            screen->set_controller_index_input(static_cast<e_controller_index>(0xFF), true);
            screen->set_close_on_sign_out(false);
            screen->pre_update(&update_context);
            screen->update(&update_context);
            screen->initialize(&update_context);
            screen->transition_in();
        }
    }
}

void cui_load_themed_screen_hs(long tag_index, long theme)
{
    if (tag_index != NONE)
    {
        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        c_cui_screen_widget * screen = screen_manager->load_and_add_by_tag_index(_window_console, tag_index, (theme != 0) ? theme : k_cui_default_theme);
        if (screen != NULL)
        {
            c_cui_update_context update_context(user_interface_milliseconds(), screen_manager, screen);
            screen->set_controller_index_input(static_cast<e_controller_index>(0xFF), true);
            screen->set_close_on_sign_out(false);
            screen->pre_update(&update_context);
            screen->update(&update_context);
            screen->initialize(&update_context);
            screen->transition_in();
        }
    }
}

void cui_load_dialog_hs(long tag_index)
{
    c_cui_screen_parameters screen_parameters(_window_console, static_cast<e_controller_index>(0xFF));
    c_cui_dialog_parameters dialog_parameters;
    c_cui_dialog_reference dialog_reference;
    screen_parameters.m_unknown_10 = false;
    screen_parameters.m_unknown_14 = 0;
    cui_dialog_parameters_load(tag_index, &dialog_parameters);
    dialog_reference.create(cui_screen_manager_get(), &screen_parameters, &dialog_parameters);
}

void window_manager_reset_screens(void)
{
    cui_screen_manager_get()->destroy_all();
    user_interface_error_manager_get()->clear_all_errors();
}

void window_manager_storage_devices_changed(void)
{
}

static bool window_manager_handle_dialog_result_message(c_dialog_result_message const * dialog_result_message)
{
    bool handled = false;
    switch (dialog_result_message->get_screen_name())
    {
    case 0x000200E9:
        handled = user_interface_networking_handle_dialog_result(dialog_result_message);
        break;
    case 0x00020021:
        handled = user_interface_networking_dialogs_handle_results(dialog_result_message);
        break;
    case 0x000203CB:
        handled = storage_device_manager_handle_dialog_result_message(dialog_result_message);
        break;
    }

    if (!handled)
    {
        generate_event(_event_status, "ui:window_manager: dialog '%s' result is not handled by window manager", string_id_get_string_const(dialog_result_message->get_screen_name()));
    }

    return handled;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

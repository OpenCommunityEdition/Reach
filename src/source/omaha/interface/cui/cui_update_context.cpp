/* ---------- headers */

#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\user_interface_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_update_context.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

e_window_index c_cui_update_context::get_window_index(void) const
{
    return m_root_screen->get_window_index();
}

e_window_index c_cui_screen_widget::get_window_index(void) const
{
    return m_transition.window_index;
}

c_cui_widget * c_cui_update_context::get_focused_widget(void) const
{
    return m_root_screen->get_focused_widget();
}

bool c_cui_update_context::transfer_focus(c_cui_widget * widget) const
{
    return m_root_screen->transfer_focus(widget);
}

c_cui_screen_widget * c_cui_update_context::load_and_add_screen_by_name(e_window_index window_index, long screen_name, long theme_name) const
{
    return (m_screen_manager != NULL) ? m_screen_manager->load_and_add_by_name(window_index, screen_name, theme_name) : NULL;
}

c_cui_screen_widget * c_cui_update_context::load_and_add_screen_by_tag_index(e_window_index window_index, long tag_index, long theme_name) const
{
    return (m_screen_manager != NULL) ? m_screen_manager->load_and_add_by_tag_index(window_index, tag_index, theme_name) : NULL;
}

void c_cui_update_context::close_screen(void) const
{
    m_root_screen->close();
}

void c_cui_update_context::close_screen(long close_flags) const
{
    m_root_screen->close(close_flags);
}

void c_cui_update_context::close_root_screen(void) const
{
    c_cui_screen_widget * root_screen = cui_dynamic_cast<c_cui_screen_widget *>(cui_component_get_root(m_root_screen));
    if (root_screen != NULL)
    {
        root_screen->close();
    }
}

void c_cui_update_context::close_root_screen(long close_flags) const
{
    c_cui_screen_widget * root_screen = cui_dynamic_cast<c_cui_screen_widget *>(cui_component_get_root(m_root_screen));
    if (root_screen != NULL)
    {
        root_screen->close(close_flags);
    }
}

bool c_cui_update_context::is_screen_opening(void)
{
    return m_root_screen->is_opening();
}

bool c_cui_screen_widget::is_opening(void) const
{
    return m_transition.open_time_offset + get_milliseconds() < m_transition.open_time_limit;
}

bool c_cui_update_context::is_screen_closing(void)
{
    return m_root_screen->is_closing();
}

bool c_cui_update_context::evaluate_string(c_cui_component const * component, long string_id, wchar_t * buffer, unsigned int buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(101, component);
    // The retail assertion names the screen at offset 8 "m_screen".
    vassert_tag_debug_untracked_jul_11_2011(102, m_root_screen, "m_screen");

    return m_root_screen->evaluate_string(component, string_id, buffer, buffer_size);
}

void c_cui_update_context::play_sound(e_user_interface_sound sound)
{
    long sound_override_index = (m_root_screen != NULL) ? m_root_screen->get_sound_override_reference()->index : NONE;
    user_interface_play_sound(sound, sound_override_index);
}

void c_cui_update_context::play_input_event_sound(c_cui_input_event const * input_event)
{
    long sound_override_index = (m_root_screen != NULL) ? m_root_screen->get_sound_override_reference()->index : NONE;
    user_interface_play_input_event_sound(input_event, sound_override_index);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */

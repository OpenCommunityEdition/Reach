#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\debug_menu_item_megalo_user_defined_option.cpp"

/* ---------- headers */

#include "interfacelib\debug_menu_item_megalo_user_defined_option.h"

#include "blamlib\megalogamengine_user_defined_options.h"
#include "interfacelib\debug_menu_megalo_manager.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <stdio.h>

#include "core\corelib\cseries\cseries_string.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_debug_menu_item_megalo_user_defined_option::c_debug_menu_item_megalo_user_defined_option(c_debug_menu * menu, c_game_engine_custom_variant * variant, long user_defined_option_index) :
    c_debug_menu_item_type(menu, (char const *)variant->get_string(variant->get_user_defined_option(user_defined_option_index)->name_string_index), false, false)
{
    m_user_defined_option_index = user_defined_option_index;
    m_variant = variant;
}

void c_debug_menu_item_megalo_user_defined_option::notify_left(void)
{
    s_user_defined_option const * option = m_variant->get_user_defined_option(m_user_defined_option_index);
    if (option->is_ranged_option)
    {
        long value = m_variant->get_user_defined_option_value(m_user_defined_option_index) - 1;
        if (value < option->values[0].value)
        {
            value = option->values[1].value;
        }
        change_value(value);
    }
    else
    {
        long value_index = m_variant->get_user_defined_option_value_index(m_user_defined_option_index) - 1;
        if (value_index < 0)
        {
            value_index += option->values.count();
        }
        change_value_index(value_index);
    }
}

void c_debug_menu_item_megalo_user_defined_option::notify_right(void)
{
    s_user_defined_option const * option = m_variant->get_user_defined_option(m_user_defined_option_index);
    if (option->is_ranged_option)
    {
        long value = m_variant->get_user_defined_option_value(m_user_defined_option_index) + 1;
        if (value > option->values[1].value)
        {
            value = option->values[0].value;
        }
        change_value(value);
    }
    else
    {
        long value_index = m_variant->get_user_defined_option_value_index(m_user_defined_option_index) + 1;
        long value_count = option->values.count();
        if (value_index >= value_count)
        {
            value_index = 0;
        }
        change_value_index(value_index);
    }
}

void c_debug_menu_item_megalo_user_defined_option::change_value_index(long value_index)
{
    m_variant->set_user_defined_option_value_index(m_user_defined_option_index, value_index);
    debug_menu_megalo_manager_notify_changed_variant();
}

void c_debug_menu_item_megalo_user_defined_option::change_value(long value)
{
    m_variant->set_user_defined_option_value(m_user_defined_option_index, value);
    debug_menu_megalo_manager_notify_changed_variant();
}

void c_debug_menu_item_megalo_user_defined_option::to_string(char * buffer, long buffer_size)
{
    s_user_defined_option const * option = m_variant->get_user_defined_option(m_user_defined_option_index);
    if (option->is_ranged_option)
    {
        _snprintf(buffer, buffer_size, "%i", m_variant->get_user_defined_option_value(m_user_defined_option_index));
    }
    else
    {
        long value_index = m_variant->get_user_defined_option_value_index(m_user_defined_option_index);
        s_user_defined_option_value const & option_value = option->values[value_index];
        char const * name = (char const *)m_variant->get_string(option_value.name_string_index);
        if (csstrnlen(name, buffer_size) == 0)
        {
            _snprintf(buffer, buffer_size, "%i", option_value.value);
        }
        else
        {
            csstrnzcpy(buffer, name, buffer_size);
        }
    }
}

c_debug_menu_item_megalo_score_to_win::c_debug_menu_item_megalo_score_to_win(c_debug_menu * menu, c_game_engine_custom_variant * variant) :
    c_debug_menu_item_type(menu, "score to win", false, false)
{
    m_variant = variant;
}

void c_debug_menu_item_megalo_score_to_win::notify_left(void)
{
    long score_to_win = m_variant->get_score_to_win_round();
    m_variant->set_score_to_win_round(score_to_win - 1);
    debug_menu_megalo_manager_notify_changed_variant();
}

void c_debug_menu_item_megalo_score_to_win::notify_right(void)
{
    long score_to_win = m_variant->get_score_to_win_round();
    m_variant->set_score_to_win_round(score_to_win + 1);
    debug_menu_megalo_manager_notify_changed_variant();
}

void c_debug_menu_item_megalo_score_to_win::to_string(char * buffer, long buffer_size)
{
    _snprintf(buffer, buffer_size, "%i", m_variant->get_score_to_win_round());
}

c_debug_menu_item_megalo_fire_teams_enabled::c_debug_menu_item_megalo_fire_teams_enabled(c_debug_menu * menu, c_game_engine_custom_variant * variant) :
    c_debug_menu_item_type(menu, "fire teams", false, false)
{
    m_variant = variant;
}

void c_debug_menu_item_megalo_fire_teams_enabled::notify_left(void)
{
    bool fire_teams_enabled = m_variant->fire_teams_enabled();
    m_variant->set_fire_teams_enabled(!fire_teams_enabled);
    debug_menu_megalo_manager_notify_changed_variant();
}

void c_debug_menu_item_megalo_fire_teams_enabled::notify_right(void)
{
    notify_left();
}

void c_debug_menu_item_megalo_fire_teams_enabled::to_string(char * buffer, long buffer_size)
{
    _snprintf(buffer, buffer_size, m_variant->fire_teams_enabled() ? "true" : "false");
}

/* ---------- private code */

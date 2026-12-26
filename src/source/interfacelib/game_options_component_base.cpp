#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\game_options_component_base.cpp"

/* ---------- headers */

#include "interfacelib\game_options_component_base.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\interface\components\game_settings_pipe_component.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_game_options_component_base::do_update(c_cui_update_context *context)
{
    c_cui_object_component::do_update(context);

    if (get_mode() == _cui_component_mode_running)
    {
        update_items();
    }
}

void c_game_options_component_base::update_items(void)
{
    c_game_settings_pipe_component *pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
    c_game_settings_pipe *game_settings_pipe = pipe_component ? pipe_component->get_pipe() : NULL;
    c_game_variant *game_variant = game_settings_pipe ? game_settings_pipe->get_edited_game_variant() : NULL;
    c_game_engine_custom_variant const *custom_game_engine_variant = (game_variant && game_variant->get_game_engine_index() == _game_engine_type_custom) ? game_variant->get_custom_variant() : NULL;

    m_item_count = 0;
    if (custom_game_engine_variant)
    {
        long option_count = int_min(custom_game_engine_variant->user_defined_option_count(), m_options.get_count());
        for (long option_index = 0; option_index < option_count; option_index++)
        {
            bool visible = !custom_game_engine_variant->is_user_defined_option_hidden(option_index);
            if (visible)
            {
                bool enabled = !custom_game_engine_variant->is_user_defined_option_locked(option_index);
                m_options[m_item_count].option_id = option_index;
                m_options[m_item_count].enabled = enabled;
                m_item_count++;
            }
        }
    }
}

long c_game_options_component_base::get_item_count(void) const
{
    return m_item_count;
}

long c_game_options_component_base::get_item_option_id(long item_index) const
{
    return m_options[item_index].option_id;
}

bool c_game_options_component_base::get_item_enabled(long item_index) const
{
    return m_options[item_index].enabled;
}

bool c_game_options_component_base::are_teams_enabled(void) const
{
    bool teams_enabled = false;
    c_game_settings_pipe_component *pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
    c_game_settings_pipe *game_settings_pipe = pipe_component ? pipe_component->get_pipe() : NULL;
    c_game_variant *game_variant = game_settings_pipe ? game_settings_pipe->get_edited_game_variant() : NULL;

    if (game_variant && game_variant->get_game_engine_index() == _game_engine_type_custom)
    {
        teams_enabled = game_variant->get_custom_variant()->fire_teams_enabled();
    }

    return teams_enabled;
}

void c_game_options_component_base::set_teams_enabled(bool teams_enabled)
{
    c_game_settings_pipe_component *pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
    c_game_settings_pipe *game_settings_pipe = pipe_component ? pipe_component->get_pipe() : NULL;
    c_game_variant *game_variant = game_settings_pipe ? game_settings_pipe->get_edited_game_variant() : NULL;

    if (game_variant && game_variant->get_game_engine_index() == _game_engine_type_custom)
    {
        if (game_variant->get_custom_variant()->fire_teams_enabled() != teams_enabled)
        {
            c_game_variant edited_game_variant;
            edited_game_variant.copy_from_unsafe(game_settings_pipe->get_edited_game_variant());
            edited_game_variant.get_custom_variant_writeable()->set_fire_teams_enabled(teams_enabled);
            game_settings_pipe->set_edited_game_variant(&edited_game_variant);
        }
    }
}

long c_game_options_component_base::get_score_to_win(void) const
{
    long score_to_win = 0;
    c_game_settings_pipe_component *pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
    c_game_settings_pipe *game_settings_pipe = pipe_component ? pipe_component->get_pipe() : NULL;
    c_game_variant *game_variant = game_settings_pipe ? game_settings_pipe->get_edited_game_variant() : NULL;

    if (game_variant && game_variant->get_game_engine_index() == _game_engine_type_custom)
    {
        score_to_win = game_variant->get_custom_variant()->get_score_to_win_round();
    }

    return score_to_win;
}

void c_game_options_component_base::set_score_to_win(long score_to_win)
{
    c_game_settings_pipe_component *pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
    c_game_settings_pipe *game_settings_pipe = pipe_component ? pipe_component->get_pipe() : NULL;
    c_game_variant *game_variant = game_settings_pipe ? game_settings_pipe->get_edited_game_variant() : NULL;

    if (game_variant && game_variant->get_game_engine_index() == _game_engine_type_custom)
    {
        if (game_variant->get_custom_variant()->get_score_to_win_round() != score_to_win)
        {
            c_game_variant edited_game_variant;
            edited_game_variant.copy_from_unsafe(game_settings_pipe->get_edited_game_variant());
            edited_game_variant.get_custom_variant_writeable()->set_score_to_win_round(score_to_win);
            game_settings_pipe->set_edited_game_variant(&edited_game_variant);
        }
    }
}

/* ---------- private code */

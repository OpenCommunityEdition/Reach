#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_loadout_utilities.cpp"

/* ---------- headers */

#include "omaha\game\player_loadout_utilities.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_coop_spawning.h"
#include "omaha\game\game_engine_loadout_traits.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\loadout_definition.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_queue_global_events.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool game_engine_get_loadouts_enabled_for_player(long player_index)
{
    bool loadouts_enabled = true;
    player_datum const * player = player_get(player_index);

    loadouts_enabled = loadouts_enabled && player->loadout_palette_type != _loadout_palette_type_none;
    if (player->player_model_choice == _player_model_choice_spartan)
    {
        loadouts_enabled = loadouts_enabled && current_game_variant()->get_active_variant()->get_loadout_traits()->get_spartan_loadouts_enabled();
    }
    else if (player->player_model_choice == _player_model_choice_elite)
    {
        loadouts_enabled = loadouts_enabled && current_game_variant()->get_active_variant()->get_loadout_traits()->get_elite_loadouts_enabled();
    }

    if (loadouts_enabled)
    {
        bool any_loadouts_enabled = false;

        for (long loadout_index = 0; loadout_index < k_maximum_loadouts_per_palette; loadout_index++)
        {
            if (current_game_variant()->get_active_variant()->get_loadout_traits()->get_loadout_palette(player->loadout_palette_type)->get_loadout(loadout_index)->get_enabled())
            {
                any_loadouts_enabled = true;
            }
        }
        loadouts_enabled = loadouts_enabled && any_loadouts_enabled;
    }

    return loadouts_enabled;
}

bool game_engine_get_loadouts_enabled_for_player(long player_index, e_loadout_palette_type loadout_palette_type)
{
    bool loadouts_enabled = true;
    player_datum const * player = player_get(player_index);

    loadouts_enabled = loadouts_enabled && loadout_palette_type != _loadout_palette_type_none;
    if (player->player_model_choice == _player_model_choice_spartan)
    {
        loadouts_enabled = loadouts_enabled && current_game_variant()->get_active_variant()->get_loadout_traits()->get_spartan_loadouts_enabled();
    }
    else if (player->player_model_choice == _player_model_choice_elite)
    {
        loadouts_enabled = loadouts_enabled && current_game_variant()->get_active_variant()->get_loadout_traits()->get_elite_loadouts_enabled();
    }

    if (loadouts_enabled)
    {
        bool any_loadouts_enabled = false;

        for (long loadout_index = 0; loadout_index < k_maximum_loadouts_per_palette; loadout_index++)
        {
            if (current_game_variant()->get_active_variant()->get_loadout_traits()->get_loadout_palette(loadout_palette_type)->get_loadout(loadout_index)->get_enabled())
            {
                any_loadouts_enabled = true;
            }
        }
        loadouts_enabled = loadouts_enabled && any_loadouts_enabled;
    }

    return loadouts_enabled;
}

bool loadout_player_loadout_menu_is_available(long player_index)
{
    bool available = false;

    if (player_index != NONE)
    {
        player_datum const * player = player_get(player_index);

        if (player->unit_index == NONE &&
            (player->dead_timer < c_coop_spawning::get_loadout_menu_suppression_time_ticks() ||
                player->respawn_timer_seconds > 0 ||
                game_is_campaign() && player->single_player_respawn_timer > 0) &&
            game_in_progress() &&
            !game_is_playback() &&
            game_engine_in_round() &&
            game_engine_get_loadouts_enabled_for_player(player_index))
        {
            available = true;
        }
    }

    return available;
}

void player_sanitize_loadout_index(long player_index)
{
    e_loadout_palette_type loadout_palette = player_get_loadout_palette(player_index);

    if (!loadout_is_enabled(loadout_palette, player_get_loadout_index(player_index)))
    {
        bool valid_loadout_found = false;

        for (long loadout_index = 0; !valid_loadout_found && loadout_index < k_maximum_loadouts_per_palette; loadout_index++)
        {
            if (loadout_is_enabled(loadout_palette, loadout_index))
            {
                player_set_loadout_index(player_index, loadout_index);
                valid_loadout_found = true;
            }
        }
    }
}

long loadout_palette_remap_visible_loadout_index(e_loadout_palette_type loadout_palette_type, long visible_loadout_index)
{
    long remapped_loadout_index = NONE;
    long current_visible_loadout_index = NONE;

    for (long loadout_index = 0; loadout_index < k_maximum_loadouts_per_palette; loadout_index++)
    {
        if (loadout_is_enabled(loadout_palette_type, loadout_index))
        {
            current_visible_loadout_index++;
            if (current_visible_loadout_index == visible_loadout_index)
            {
                remapped_loadout_index = loadout_index;
            }
        }
    }

    return remapped_loadout_index;
}

void player_set_starting_loadout_index_networked(long player_index, long loadout_index)
{
    assert_tag_debug_untracked_jul_11_2011(184, player_get(player_index));

    if (game_is_distributed())
    {
        if (game_is_predicted())
        {
            simulation_request_player_loadout(player_index, loadout_index);
            player_set_loadout_index(player_index, loadout_index);
        }
        else
        {
            simulation_request_player_loadout(player_index, loadout_index);
        }
    }
    else
    {
        s_simulation_queue_player_loadout_event_data event_data;

        event_data.loadout_index = loadout_index;
        event_data.absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        simulation_queue_player_loadout_event_insert_or_send(&event_data);
    }
}

void loadout_reset_player_loadouts_for_new_round(void)
{
    c_data_iterator<player_datum> player_iterator;

    player_iterator.begin(player_data);
    while (player_iterator.next())
    {
        player_iterator.get_datum()->last_loadout_palette_type = _loadout_palette_type_none;
    }
}

void player_set_loadout_palette_to_default(long player_index)
{
    if (player_index != NONE)
    {
        player_datum * player = player_get(player_index);

        player->loadout_palette_type = _loadout_palette_type_spartan_tier_1;
        player_sanitize_loadout_index(player_index);
    }
}

void player_set_loadout_palette_to_elite_default(long player_index)
{
    if (player_index != NONE)
    {
        player_datum * player = player_get(player_index);

        player->loadout_palette_type = _loadout_palette_type_elite_tier_1;
        player_sanitize_loadout_index(player_index);
    }
}

void player_set_loadout_palette_type(long player_index, e_loadout_palette_type loadout_palette_type)
{
    if (player_index != NONE)
    {
        player_datum * player = player_get(player_index);

        player->loadout_palette_type = loadout_palette_type;
        player_sanitize_loadout_index(player_index);
        if (game_is_distributed())
        {
            simulation_action_game_engine_player_update((short)DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), c_flags<long, unsigned __int64, 64>::make_flag(15));
        }
    }
}

void team_designator_set_loadout_palette_type(e_multiplayer_team_designator team_designator, e_loadout_palette_type loadout_palette_type)
{
    c_data_iterator<player_datum> player_iterator;

    player_iterator.begin(player_data);
    while (player_iterator.next())
    {
        long player_index = player_iterator.get_index();

        if (game_engine_get_player_team_designator(player_index) == team_designator)
        {
            player_set_loadout_palette_type(player_index, loadout_palette_type);
            player_sanitize_loadout_index(player_index);
        }
    }
}

e_loadout_palette_type player_get_loadout_palette(long player_index)
{
    assert_tag_debug_untracked_jul_11_2011(315, player_index!=k_player_index_none);

    return player_get(player_index)->loadout_palette_type;
}

long player_get_loadout_index(long player_index)
{
    assert_tag_debug_untracked_jul_11_2011(323, player_index!=k_player_index_none);

    return player_get(player_index)->loadout_index;
}

void player_set_loadout_index(long player_index, long loadout_index)
{
    player_datum * player = player_get(player_index);

    player->loadout_index = loadout_index;
    player->last_loadout_index = loadout_index;
}

e_loadout_palette_type player_get_last_loadout_palette(long player_index)
{
    assert_tag_debug_untracked_jul_11_2011(343, player_index!=k_player_index_none);

    return player_get(player_index)->last_loadout_palette_type;
}

long player_get_last_loadout_index(long player_index)
{
    assert_tag_debug_untracked_jul_11_2011(351, player_index!=k_player_index_none);

    return player_get(player_index)->last_loadout_index;
}

/* ---------- private code */

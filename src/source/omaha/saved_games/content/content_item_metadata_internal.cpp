#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\content\\content_item_metadata_internal.cpp"

/* ---------- headers */

#include "omaha\saved_games\content\content_item_metadata_internal.h"

#include <string.h>
#include <time.h>
#include <xtl.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_controller.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

unsigned __int64 content_item_metadata_generate_uid(void)
{
    unsigned __int64 uid;
    XNetRandom(reinterpret_cast<BYTE *>(&uid), sizeof(uid));
    return uid;
}

void content_item_metadata_set_from_game_options(s_content_item_metadata * metadata, s_game_options const * options)
{
    assert_tag_debug_untracked_jul_11_2011(37, metadata);
    assert_tag_debug_untracked_jul_11_2011(38, options);

    s_content_item_general_metadata * general = &metadata->general;
    general->game_id = options->game_instance;

    switch (options->game_mode)
    {
    case _game_mode_competitive:
        if (options->game_variant.get_game_engine_index() == _game_engine_type_sandbox)
        {
            general->gui_game_mode = _gui_game_mode_map_editor_lobby;
        }
        else
        {
            general->gui_game_mode = _gui_game_mode_custom_games_lobby;
        }
        break;
    case _game_mode_campaign:
        general->gui_game_mode = _gui_game_mode_campaign_lobby;
        break;
    case _game_mode_survival:
        general->gui_game_mode = _gui_game_mode_survival_lobby;
        break;
    }

    if (options->matchmaking_enabled)
    {
        general->gui_game_mode = _gui_game_mode_matchmaking_lobby;
    }

    general->game_mode = options->game_mode;
    general->game_engine_type = options->game_variant.get_game_engine_index();
    general->map_id = options->map_id;
    general->megalo_category_index = static_cast<char>(general->game_engine_type == _game_engine_type_custom ?
        options->game_variant.get_custom_variant()->get_category_index() :
        NONE);

    if (options->matchmaking_enabled)
    {
        general->gui_game_mode = _gui_game_mode_matchmaking_lobby;
        metadata->matchmaking.hopper_identifier = options->matchmaking_options.hopper_identifier;
    }

    if (options->game_mode == _game_mode_campaign)
    {
        s_content_item_campaign_metadata * campaign = &metadata->campaign;
        campaign->campaign_id = static_cast<char>(options->campaign_id);
        campaign->difficulty = options->campaign_difficulty;
        campaign->metagame_scoring = options->metagame_scoring;
        campaign->insertion_point = static_cast<char>(options->campaign_insertion_point);
        campaign->active_skulls = options->active_skulls.get_unsafe();
    }
    else if (options->game_mode == _game_mode_survival)
    {
        s_content_item_firefight_metadata * firefight = &metadata->firefight;
        firefight->difficulty = options->campaign_difficulty;
        firefight->active_skulls = options->active_skulls.get_unsafe();
    }
}

void content_item_metadata_set_from_current_game_options(s_content_item_metadata * metadata)
{
    s_game_options const * options = game_options_get();
    content_item_metadata_set_from_game_options(metadata, options);
}

void content_item_metadata_initialize_history(s_content_item_history * history, e_controller_index controller_index)
{
    bool anonymous = true;

    history->timestamp = time(NULL);
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->in_use())
        {
            history->author_xuid = controller->get_player_xuid();
            wchar_string_to_ascii_string(controller->get_display_name(), history->author_name, sizeof(history->author_name), NULL);
            history->author_flags.set(_content_item_author_signed_in_to_live_bit, controller->is_signed_in_to_live());
            anonymous = false;
        }
    }

    if (anonymous)
    {
        history->author_xuid = 0;
        memset(history->author_name, 0, sizeof(history->author_name));
        history->author_flags.clear();
    }
}

/* ---------- private code */

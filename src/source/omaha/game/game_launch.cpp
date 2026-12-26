#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_launch.cpp"

/* ---------- headers */

#include <stdio.h>
#include <string.h>

#include "omaha\game\game_launch.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

#define k_launch_settings_file_path "d:\\launch_tags.txt"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool game_options_get_launch_settings(s_game_options * options, bool map_change_already_pending)
{
    assert_tag_debug_untracked_jul_11_2011(106, options);

    bool success = false;
    s_game_options_launch_settings settings;
    if (game_launch_get_settings(&settings))
    {
        game_options_new(options);
        csstrnzcpy(options->scenario_path, settings.scenario_path, sizeof(options->scenario_path));
        options->record_saved_film = saved_film_manager_should_record_film(options);
        options->campaign_difficulty = settings.campaign_difficulty;
        options->game_mode = settings.game_mode;

        switch (options->game_mode)
        {
        case _game_mode_campaign:
            build_default_game_variant(&options->game_variant, _game_engine_type_campaign);
            game_load_variant_and_reset_map("campaign");
            break;
        case _game_mode_survival:
            build_default_game_variant(&options->game_variant, _game_engine_type_survival);
            game_load_variant_and_reset_map("firefight");
            break;
        case _game_mode_multiplayer:
            build_default_game_variant(&options->game_variant, _game_engine_type_custom);
            break;
        }

        settings.insertion_zone_set_name.copy_to(options->campaign_insertion_zone_set_name, sizeof(options->campaign_insertion_zone_set_name));
        game_options_setup_default_players(1, options);
        success = true;

        if (TEST_BIT(settings.launch_flags, _game_launch_one_time_only_bit))
        {
            s_file_reference launch_file;
            file_reference_create_from_path(&launch_file, k_launch_settings_file_path, false);
            file_delete(&launch_file);
        }
    }

    return success;
}

s_game_options_launch_settings::s_game_options_launch_settings(void)
{
}

bool game_launch_get_settings(s_game_options_launch_settings * out_launch_settings)
{
    bool success = false;
    FILE * launch_file = fopen(k_launch_settings_file_path, "r");

    if (launch_file)
    {
        c_static_string<1024> contents;
        if (fread_s(contents.get_buffer(), sizeof(contents), sizeof(char), sizeof(contents), launch_file))
        {
            s_game_options_launch_settings launch_settings;
            bool valid = game_options_read_launch_settings_from_string(contents, &launch_settings);
            if (valid)
            {
                *out_launch_settings = launch_settings;
                success = true;
            }
        }

        fclose(launch_file);
    }

    return success;
}

bool game_options_read_launch_settings_from_string(char const * string, s_game_options_launch_settings * out_launch_settings)
{
    bool success = false;
    s_game_options_launch_settings launch_settings;

    if (sscanf_s(
        string,
        "%d\n%s\n%d\n%d\n%d\n%s\n%s\n",
        &launch_settings.field_000,
        launch_settings.scenario_path.get_buffer(), sizeof(launch_settings.scenario_path),
        &launch_settings.campaign_difficulty,
        &launch_settings.game_mode,
        &launch_settings.launch_flags,
        launch_settings.initial_script_name.get_buffer(), sizeof(launch_settings.initial_script_name),
        launch_settings.insertion_zone_set_name.get_buffer(), sizeof(launch_settings.insertion_zone_set_name)))
    {
        if (launch_settings.initial_script_name.is_equal("-"))
        {
            launch_settings.initial_script_name.clear();
        }

        if (launch_settings.insertion_zone_set_name.is_equal("-"))
        {
            launch_settings.insertion_zone_set_name.clear();
        }

        *out_launch_settings = launch_settings;
        success = true;
    }

    return success;
}

bool game_launch_get_initial_script_name(c_static_string<128> * out_initial_script_name)
{
    assert_tag_debug_untracked_jul_11_2011(164, out_initial_script_name);

    bool success = false;
    return success;
}

/* ---------- private code */


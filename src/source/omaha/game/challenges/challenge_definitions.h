#pragma once
#ifndef __CHALLENGE_DEFINITIONS_H__
#define __CHALLENGE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\game\game_mode_definitions.h"
#include "omaha\game\game_options.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_challenge_definition_flag
{
    _challenge_definition_flag_progress_resets_at_end_of_game = 0,
    k_challenge_definition_flag_count = 1
};

enum e_challenge_progress_flag
{
    _challenge_progress_flag_matchmaking_multiplayer_game_won = 0,
    _challenge_progress_flag_campaign_mission_beaten = 1,
    _challenge_progress_flag_matchmaking_multiplayer_game_completed = 2,
    _challenge_progress_flag_enter_matchmaking_with_open_nat = 3,
    _challenge_progress_flag_complete_single_daily_challenge = 4,
    _challenge_progress_flag_complete_single_weekly_challenge = 5,
    _challenge_progress_flag_complete_all_daily_challenges_in_a_day = 6,
    _challenge_progress_flag_upload_film_clip_that_you_authored = 7,
    _challenge_progress_flag_enter_matchmaking_with_linked_bungie_net_account = 8,
    _challenge_progress_flag_wear_a_piece_of_armor_in_armory = 9,
    _challenge_progress_flag_auto_progress = 10,
    k_challenge_progress_flag_count = 11
};

/* ---------- definitions */

struct s_challenge_category_definition;

struct s_challenge_definition
{
    long challenge_name; // 0x0
    long display_string; // 0x4
    long display_name; // 0x8
    long display_description; // 0xC
    long completion_toast_string; // 0x10
    long required_progress_count; // 0x14
    long cookie_reward; // 0x18
    long progress_tracking_interval; // 0x1C
    long chud_progress_string; // 0x20
    long chud_progress_bitmap_sequence_index; // 0x24
    c_flags<e_challenge_definition_flag, unsigned char, k_challenge_definition_flag_count> flags; // 0x28
    unsigned char m_pad_29[3]; // 0x29
    c_flags<e_challenge_progress_flag, unsigned long, k_challenge_progress_flag_count> auto_progress_flags; // 0x2C
    s_game_mode_flags permitted_game_types; // 0x30
    long level_name; // 0x34
    long map_id; // 0x38
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> skulls; // 0x3C
    long minimum_score; // 0x40
    long maximum_player_death_count; // 0x44
    long maximum_level_completion_seconds; // 0x48
    long minimum_sets_completed; // 0x4C
}; // 0x50

/* ---------- prototypes */

extern s_challenge_category_definition const * challenge_category_definition_try_and_get(long category_index);
extern s_challenge_definition const * challenge_definition_try_and_get(long category_index, long challenge_index);

/* ---------- globals */

/* ---------- public code */

#endif // __CHALLENGE_DEFINITIONS_H__

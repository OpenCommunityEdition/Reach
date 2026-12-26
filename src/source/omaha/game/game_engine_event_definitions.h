#pragma once
#ifndef __GAME_ENGINE_EVENT_DEFINITIONS_H__
#define __GAME_ENGINE_EVENT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\interface\chud\chud_messaging.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    GAME_ENGINE_GLOBALS_DEFINITION_TAG = 'gegl'
};

enum e_game_engine_event_audience
{
    _game_engine_event_audience_cause_player = 0,
    _game_engine_event_audience_cause_team = 1,
    _game_engine_event_audience_effect_player = 2,
    _game_engine_event_audience_effect_team = 3,
    _game_engine_event_audience_all = 4,
    k_game_engine_event_audience_count = 5
};

enum e_game_engine_event_input
{
    _game_engine_event_input_none = 0,
    _game_engine_event_input_cause_player = 1,
    _game_engine_event_input_cause_team = 2,
    _game_engine_event_input_effect_player = 3,
    _game_engine_event_input_effect_team = 4,
    k_game_engine_event_input_count = 5
};

enum e_game_engine_event_splitscreen_suppression
{
    _game_engine_event_splitscreen_suppression_none = 0,
    _game_engine_event_splitscreen_suppression_audio = 1,
    _game_engine_event_splitscreen_suppression_audio_if_overlapping = 2,
    _game_engine_event_splitscreen_suppression_text = 3,
    _game_engine_event_splitscreen_suppression_text_and_audio = 4,
    k_game_engine_event_splitscreen_suppression_count = 5
};

enum e_game_engine_event_flag
{
    _game_engine_event_flag_0 = 0,
    _game_engine_event_flag_1 = 1,
    k_game_engine_event_flag_count = 2
};

enum e_game_engine_sound_response_flag
{
    _game_engine_sound_response_announcer_bit = 0,
    k_game_engine_sound_response_flag_count = 1
};

/* ---------- definitions */

struct s_game_engine_event_sound_response_definition
{
    c_flags_no_init<e_game_engine_sound_response_flag, unsigned char, k_game_engine_sound_response_flag_count> flags; // 0x0
    unsigned char pad_01[0x3];
    s_tag_reference sound; // 0x4
    float probability; // 0x14
};

struct s_game_engine_event_response_definition
{
    long incident_name; // 0x0
    c_enum_no_init<e_game_engine_event_audience, char, 0, k_game_engine_event_audience_count> audience; // 0x4
    c_enum_no_init<e_chud_message_context, char, 0, k_chud_message_context_count> display_context; // 0x5
    unsigned char pad_06[0x2];
    long display_string; // 0x8
    c_enum_no_init<e_game_engine_event_input, char, 0, k_game_engine_event_input_count> required_input; // 0xC
    c_flags_no_init<e_game_engine_event_input, unsigned char, k_game_engine_event_input_count> excluded_inputs; // 0xD
    c_enum_no_init<e_game_engine_event_splitscreen_suppression, char, 0, k_game_engine_event_splitscreen_suppression_count> splitscreen_suppression; // 0xE
    c_flags_no_init<e_game_engine_event_flag, unsigned char, k_game_engine_event_flag_count> flags; // 0xF
    long primary_string; // 0x10
    long primary_string_duration_in_seconds; // 0x14
    float announcer_sound_delay_in_seconds; // 0x18
    s_game_engine_event_sound_response_definition default_sound; // 0x1C
    unsigned char pad_34[0x4C - 0x34];
    s_tag_block sound_permutations; // 0x4C
};

struct s_game_engine_globals_definition
{
    union
    {
    unsigned char pad_00[0x10];
        s_tag_reference game_engine_settings; // 0x00
    };
    s_tag_reference multiplayer_text; // 0x10
    s_tag_block event_responses; // 0x20
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_EVENT_DEFINITIONS_H__

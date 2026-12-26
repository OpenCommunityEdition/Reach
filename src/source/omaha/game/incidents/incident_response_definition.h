#pragma once
#ifndef __INCIDENT_RESPONSE_DEFINITION_H__
#define __INCIDENT_RESPONSE_DEFINITION_H__

/* ---------- headers */

#include "omaha\game\game_mode_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    MAXIMUM_CHALLENGES_TO_PROGRESS_PER_BLOCK = 64,
    MAXIMUM_GAME_INCIDENT_RESPONSES_PER_BLOCK = 32
};

/* ---------- definitions */

struct s_daily_challenge_to_increment
{
    long challenge_name; // 0x0
}; // 0x4

struct s_game_incident_response
{
    s_game_mode_flags allowed_game_modes; // 0x0
    long heat_award; // 0x4
    long game_engine_event; // 0x8
    long medal; // 0xC
    long commendation; // 0x10
    long achievement; // 0x14
    long avatar_award; // 0x18
    s_tag_block challenges; // 0x1C
    long hs_script; // 0x28
    short internal_hs_script_index; // 0x2C
    unsigned char pad_2E[0x30 - 0x2E];
}; // 0x30

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __INCIDENT_RESPONSE_DEFINITION_H__


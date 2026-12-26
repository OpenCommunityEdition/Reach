#pragma once
#ifndef __SURVIVAL_MODE_H__
#define __SURVIVAL_MODE_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    SURVIVAL_MODE_GLOBALS_DEFINITION_TAG = 'smdt',
};

/* ---------- definitions */

struct s_survival_spartan_voice
{
    long name;
    s_tag_reference male_dialogue;
    s_tag_reference female_dialogue;
    long default_dialogue_effect;
    s_tag_reference male_preview_sound;
    s_tag_reference female_preview_sound;
};

struct s_survival_mode_wave_template_definition
{
    long name;
    s_tag_reference wave_template;
};

struct s_survival_mode_globals_definition
{
    float respawn_time;
    s_tag_reference survival_mode_text;
    s_tag_reference countdown_sound;
    s_tag_reference respawn_sound;
    s_tag_reference coop_spawning_globals;
    s_tag_block wave_templates;
    s_tag_block state_responses;
    s_tag_block spartan_voices;
    s_tag_block team_colors;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SURVIVAL_MODE_H__


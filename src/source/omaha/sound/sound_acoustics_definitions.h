#pragma once
#ifndef __SOUND_ACOUSTICS_DEFINITIONS_H__
#define __SOUND_ACOUSTICS_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct scenario;

struct s_scenario_acoustics_environment
{
    s_tag_reference sound_environment; // 0x0
};

/* ---------- prototypes */

extern s_scenario_acoustics_environment * scenario_get_reverb_palette_entry(scenario * scenario, long palette_index);
extern bool scenario_acoustics_get_palette_disabled(long palette_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_ACOUSTICS_DEFINITIONS_H__


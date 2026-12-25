#pragma once
#ifndef __SOUND_DSOUND_PC_H__
#define __SOUND_DSOUND_PC_H__

/* ---------- headers */

#include "omaha\sound\sound_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool platform_sound_valid_sound_definition_pc(sound_definition const * definition);
extern bool platform_sound_should_reimport_sound_definition_pc(sound_definition const * definition);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_DSOUND_PC_H__


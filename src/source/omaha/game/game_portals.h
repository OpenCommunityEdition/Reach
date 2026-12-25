#pragma once
#ifndef __GAME_PORTALS_H__
#define __GAME_PORTALS_H__

/* ---------- headers */

#include "omaha\cseries\location.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long game_get_machine_door_portal_references_count(long zone_set_index, long structure_bsp_index);
extern s_portal_reference game_get_machine_door_portal_reference(long zone_set_index, long structure_bsp_index, long reference_index);
extern s_portal_reference game_get_occluding_portal_reference(long zone_set_index, long structure_bsp_index, long reference_index);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_PORTALS_H__


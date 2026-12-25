#pragma once
#ifndef __PLAYER_MAPPING_H__
#define __PLAYER_MAPPING_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long player_mapping_get_unit_by_output_user(e_output_user_index user_index);
extern e_input_user_index player_mapping_get_input_user(long player_index);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MAPPING_H__

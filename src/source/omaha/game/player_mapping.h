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
extern long player_mapping_get_player_by_output_user(e_output_user_index user_index);
extern bool player_mapping_output_user_is_active(e_output_user_index user_index);
extern e_output_user_index player_mapping_first_active_output_user(void);
extern e_output_user_index player_mapping_next_active_output_user(e_output_user_index user_index);

extern e_controller_index player_mapping_get_input_controller(long player_index);
extern long player_mapping_get_player_by_input_controller(e_controller_index controller_index);

extern long player_mapping_get_player_by_output_user(e_output_user_index user_index);
extern e_output_user_index player_mapping_get_first_output_user(long player_index);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MAPPING_H__

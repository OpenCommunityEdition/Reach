#pragma once
#ifndef __PLAYER_MAPPING_H__
#define __PLAYER_MAPPING_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_output_user_iterator
{
public:
    void begin_player(long player_index);
    void begin_unit(long unit_index);
    bool next(void);
    e_output_user_index get_output_user_index(void);

private:
    long m_player_index; // 0x0
    e_output_user_index m_user_index; // 0x4
};

/* ---------- prototypes */

extern e_controller_index controller_index_from_output_user_index(e_output_user_index output_user_index);
extern bool player_input_enabled(void);

extern e_input_user_index player_mapping_first_active_input_user(void);
extern long player_mapping_get_player_by_input_user(e_input_user_index user_index);
extern long player_mapping_get_unit_by_output_user(e_output_user_index user_index);
extern e_input_user_index player_mapping_get_input_user(long player_index);
extern long player_mapping_get_player_by_output_user(e_output_user_index user_index);
extern bool player_mapping_output_user_is_active(e_output_user_index user_index);
extern long player_mapping_output_user_active_count(void);
extern e_output_user_index player_mapping_first_active_output_user(void);
extern e_output_user_index player_mapping_next_active_output_user(e_output_user_index user_index);

extern e_controller_index player_mapping_get_input_controller(long player_index);
extern long player_mapping_get_player_by_input_controller(e_controller_index controller_index);

extern e_output_user_index player_mapping_get_first_output_user(long player_index);
extern e_output_user_index player_mapping_get_next_output_user(long player_index, e_output_user_index user_index);

extern void player_mapping_attach_output_user(e_output_user_index user_index, long player_index);

/* ---------- globals */

/* ---------- public code */

extern long player_mapping_get_unit_by_input_user(e_input_user_index user_index);

#endif // __PLAYER_MAPPING_H__

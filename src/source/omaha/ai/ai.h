#pragma once
#ifndef __AI_H__
#define __AI_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_ai_spawn_conditions
{
    unsigned char data[0x0C];
};

/* ---------- prototypes */

extern void ai_handle_noisemaker(long equipment_index);

extern bool ai_test_spawn_conditions(s_ai_spawn_conditions const * conditions);
extern void ai_initialize_for_saved_game(long game_state_proc_flags);
extern long ai_get_root_vehicle(long vehicle_index);

extern bool ai_enemies_can_see_player(long * out_object_index);

/* ---------- globals */

struct s_tag_struct_definition;
extern s_tag_struct_definition ai_spawn_conditions_struct;

/* ---------- public code */

#endif // __AI_H__


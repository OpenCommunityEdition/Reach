#pragma once
#ifndef __SIMULATION_GAME_INTERFACE_H__
#define __SIMULATION_GAME_INTERFACE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_player_action;
struct s_player_motion;
struct s_player_prediction;
struct s_simulation_view_telemetry_data;
struct unit_control_data;

struct s_aim_assist_targeting_result;
struct s_player_predicted_aim_assist;

/* ---------- prototypes */

extern void simulation_game_build_motion_data_from_action(s_player_action const * action, long unit_index, s_player_motion * motion);
extern void simulation_game_build_motion_data_from_control(unit_control_data const * control, long unit_index, s_player_motion * motion);
extern void simulation_game_reconstruct_simulated_control(s_player_motion const * motion, unit_control_data * control);
extern void simulation_game_reconstruct_simulated_action(s_player_motion const * motion, s_player_action * action);
extern bool simulation_game_build_player_prediction(long player_index, s_player_action const * action, s_player_prediction * prediction);

extern void simulation_game_calculate_control_relevance(long unit_index, s_simulation_view_telemetry_data const * telemetry_data, float * relevance, long * transmission_period);
extern void simulation_game_build_predicted_aim_assist(s_aim_assist_targeting_result const * aim_assist_targeting, s_player_predicted_aim_assist * predicted_aim_assist);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_INTERFACE_H__

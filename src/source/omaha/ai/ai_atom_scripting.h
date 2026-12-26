#pragma once
#ifndef __AI_ATOM_SCRIPTING_H__
#define __AI_ATOM_SCRIPTING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

union real_point3d;
class c_ai_direction;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern bool cs_moving(long actor_index, long cs_index);
extern bool cs_running_atom(long ai_index);
extern bool cs_running_atom_internal(long ai_index, short channel_mask);
extern bool cs_running_atom_movement(long ai_index);
extern bool cs_running_atom_action(long ai_index);
extern bool cs_running_atom_dialogue(long ai_index);
extern bool cs_running_atom_type(long actor_index, short atom_type);
extern void cs_fly_to(long actor_index, long cs_index, bool queued, long point_ref);
extern void cs_fly_to2(long actor_index, long cs_index, bool queued, long point_ref, float tolerance);
extern void cs_fly_to_and_face(long actor_index, long cs_index, bool queued, long point_ref, long face_ref);
extern void cs_fly_to_and_face2(long actor_index, long cs_index, bool queued, long point_ref, long face_ref, float tolerance);
extern void cs_fly_by(long actor_index, long cs_index, bool queued, long point_ref);
extern void cs_fly_by2(long actor_index, long cs_index, bool queued, long point_ref, float tolerance);
extern void cs_go_to(long actor_index, long cs_index, bool queued, long point_ref);
extern void cs_go_to2(long actor_index, long cs_index, bool queued, long point_ref, float tolerance);
extern void cs_go_to_position(long actor_index, long cs_index, bool queued, real_point3d const * position);
extern void cs_go_to_position2(long actor_index, long cs_index, bool queued, real_point3d const * position, float tolerance);
extern void cs_go_by(long actor_index, long cs_index, bool queued, long point_ref, long next_ref);
extern void cs_go_by2(long actor_index, long cs_index, bool queued, long point_ref, long next_ref, float tolerance);
extern void cs_go_by_position(long actor_index, long cs_index, bool queued, real_point3d const * position, real_point3d const * next_position);
extern void cs_go_by_position2(long actor_index, long cs_index, bool queued, real_point3d const * position, real_point3d const * next_position, float tolerance);
extern void cs_go_to_and_face(long actor_index, long cs_index, bool queued, long point_ref, long face_ref);
extern void cs_go_to_position_and_face_position(long actor_index, long cs_index, bool queued, real_point3d const * position, real_point3d const * face_position);
extern void cs_go_to_and_posture(long actor_index, long cs_index, bool queued, long point_ref, long posture);
extern void cs_go_to_nearest(long actor_index, long cs_index, bool queued, long point_ref);
extern void cs_approach(long actor_index, long cs_index, bool queued, long object_index, float distance, float tolerance, float repath_distance);
extern void cs_approach_player(long actor_index, long cs_index, bool queued, float distance, float tolerance, float repath_distance);
extern void cs_move_in_direction(long actor_index, long cs_index, bool queued, float angle, float distance, float facing);
extern void cs_move_towards(long actor_index, long cs_index, bool queued, long object_index);
extern void cs_move_towards2(long actor_index, long cs_index, bool queued, long object_index, bool stop_at_object);
extern void cs_move_towards_point(long actor_index, long cs_index, bool queued, long point_ref, float distance);
extern void cs_swarm_to(long actor_index, long cs_index, bool queued, long point_ref, float distance);
extern void cs_swarm_from(long actor_index, long cs_index, bool queued, long point_ref, float distance);
extern void cs_pause(long actor_index, long cs_index, bool queued, float seconds);
extern void cs_grenade(long actor_index, long cs_index, bool queued, long point_ref, short grenade_type);
extern void cs_use_equipment(long actor_index, long cs_index, bool queued, float seconds);
extern void cs_jump(long actor_index, long cs_index, bool queued, float velocity, float height);
extern void cs_jump_to_point(long actor_index, long cs_index, bool queued, float velocity, float height);
extern void cs_action(long actor_index, long cs_index, bool queued, long point_ref, short action_index);
extern void cs_action_internal(long actor_index, long cs_index, bool queued, c_ai_direction * direction, short action_index);
extern void cs_action_at_object(long actor_index, long cs_index, bool queued, long object_index, short action_index);
extern void cs_action_at_player(long actor_index, long cs_index, bool queued, short action_index);
extern void cs_vocalize(long actor_index, long cs_index, bool queued, short vocalization);
extern void cs_die(long actor_index, long cs_index, bool queued, short death_type);
extern void cs_deploy_turret(long actor_index, long cs_index, bool queued, long point_ref);
extern void cs_go_to_vehicle(long actor_index, long cs_index, bool queued, long vehicle_index);
extern void cs_go_to_vehicle2(long actor_index, long cs_index, bool queued, long vehicle_index, long seat);
extern float ai_scripting_play_sound_internal(long actor_index, long cs_index, bool queued, long sound_index, long effect_id, float duration_scale, float volume);
extern void cs_play_sound(long actor_index, long cs_index, bool queued, long sound_index);
extern void cs_play_sound2(long actor_index, long cs_index, bool queued, long sound_index, float duration_scale);
extern void cs_play_sound3(long actor_index, long cs_index, bool queued, long sound_index, float duration_scale, float volume);
extern void cs_flying_attach_to_spline(long actor_index, long cs_index, bool queued, long spline_name);
extern void cs_start_custom_animation(long actor_index, long cs_index, bool queued, long animation_graph_index, long animation_name, bool interpolate);
extern void cs_start_custom_animation_internal(long actor_index, long cs_index, bool queued, bool loop, long animation_graph_index, long animation_name, bool interpolate, long point_ref, bool death, float playback_rate, float blend_time);
extern void cs_start_custom_animation_death(long actor_index, long cs_index, bool queued, long animation_graph_index, long animation_name, bool interpolate);
extern void cs_start_custom_animation2(long actor_index, long cs_index, bool queued, long animation_graph_index, long animation_name, bool interpolate, long point_ref);
extern void cs_start_custom_animation_death2(long actor_index, long cs_index, bool queued, long animation_graph_index, long animation_name, bool interpolate, long point_ref);
extern void cs_start_looping_custom_animation(long actor_index, long cs_index, long animation_graph_index, long animation_name, bool interpolate);
extern void cs_start_looping_custom_animation2(long actor_index, long cs_index, long animation_graph_index, long animation_name, bool interpolate, long point_ref);
extern void cs_play_line(long actor_index, long cs_index, bool queued, long line);
extern void cs_set_style(long actor_index, long cs_index, long style_index);
extern void cs_force_combat_status(long actor_index, long cs_index, short status);
extern void cs_enable_targeting(long actor_index, long cs_index, bool enable);
extern void cs_enable_looking(long actor_index, long cs_index, bool enable);
extern void cs_enable_moving(long actor_index, long cs_index, bool enable);
extern void cs_enable_dialogue(long actor_index, long cs_index, bool enable);
extern void cs_suppress_activity_termination(long actor_index, long cs_index, bool enable);
extern void cs_suppress_dialogue_global(long actor_index, long cs_index, bool enable);
extern void cs_look(long actor_index, long cs_index, bool enable, long point_ref);
extern void cs_look_position(long actor_index, long cs_index, bool enable, real_point3d const * position);
extern void cs_look_player(long actor_index, long cs_index, bool enable);
extern long cs_find_player_unit(long actor_index);
extern void cs_look_object(long actor_index, long cs_index, bool enable, long object_index);
extern void cs_aim(long actor_index, long cs_index, bool enable, long point_ref);
extern void cs_aim_position(long actor_index, long cs_index, bool enable, real_point3d const * position);
extern void cs_aim_player(long actor_index, long cs_index, bool enable);
extern void cs_aim_object(long actor_index, long cs_index, bool enable, long object_index);
extern void cs_face(long actor_index, long cs_index, bool enable, long point_ref);
extern void cs_face_position(long actor_index, long cs_index, bool enable, real_point3d const * position);
extern void cs_face_object(long actor_index, long cs_index, bool enable, long object_index);
extern void cs_face_player(long actor_index, long cs_index, bool enable);
extern void cs_stationary_face(long actor_index, long cs_index, bool queued, bool enable, long point_ref);
extern void cs_stationary_face_position(long actor_index, long cs_index, bool queued, bool enable, real_point3d const * position);
extern void cs_stationary_face_object(long actor_index, long cs_index, bool queued, bool enable, long object_index);
extern void cs_stationary_face_player(long actor_index, long cs_index, bool queued, bool enable);
extern void cs_shoot_at_target(long actor_index, long cs_index, bool shoot);
extern void cs_shoot_at_target2(long actor_index, long cs_index, bool shoot, long object_index);
extern void cs_shoot_at_point(long actor_index, long cs_index, bool shoot, long point_ref);
extern void cs_shoot_at_position(long actor_index, long cs_index, bool shoot, real_point3d const * position);
extern void cs_shoot_secondary_trigger(long actor_index, long cs_index, bool enable);
extern void cs_lower_weapon(long actor_index, long cs_index, bool enable);
extern void cs_vehicle_speed(long actor_index, long cs_index, float speed);
extern void cs_vehicle_speed_instantaneous(long actor_index, long cs_index, float speed);
extern void cs_boost(long actor_index, long cs_index, bool enable);
extern void cs_turn_sharpness(long actor_index, long cs_index, bool enable, float sharpness);
extern void cs_enable_pathfinding_failsafe(long actor_index, long cs_index, bool enable);
extern void cs_set_pathfinding_radius(long actor_index, long cs_index, float radius);
extern void cs_ignore_obstacles(long actor_index, long cs_index, bool enable);
extern void cs_approach_stop(long actor_index, long cs_index);
extern void cs_push_stance(long actor_index, long cs_index, long stance);
extern void cs_crouch(long actor_index, long cs_index, bool crouch);
extern void cs_crouch2(long actor_index, long cs_index, bool crouch, float duration);
extern void cs_walk(long actor_index, long cs_index, bool enable);
extern void cs_posture_set(long actor_index, long cs_index, long posture, bool immediate);
extern void cs_posture_exit(long actor_index, long cs_index);
extern void cs_stow(long actor_index, long cs_index, bool stow);
extern void cs_teleport_position(long actor_index, long cs_index, real_point3d const * position, real_point3d const * face_position);
extern void cs_teleport(long actor_index, long cs_index, long point_ref, long face_ref);
extern void cs_stop_custom_animation(long actor_index, long cs_index);
extern void cs_stop_sound(long actor_index, long cs_index, long sound_index);
extern void cs_melee_direction(long actor_index, long cs_index, bool queued, long direction);
extern void cs_player_melee(long actor_index, long cs_index, bool queued, long melee_type);
extern void cs_smash_direction(long actor_index, long cs_index, bool queued, long direction);

#endif // __AI_ATOM_SCRIPTING_H__


#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\hs\\hs_globals_external.cpp"

/* ---------- headers */

#include "omaha\hs\hs_globals_external.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\camera\camera.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\hs\hs.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\main\console.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

#define HS_GLOBAL_EXTERNAL(name, type, pointer) static hs_global_external name##_definition = { #name, type, pointer }

/* ---------- definitions */

HS_GLOBAL_EXTERNAL(enable_melee_action, _hs_type_boolean, &enable_melee_action);
HS_GLOBAL_EXTERNAL(debug_no_drawing, _hs_type_boolean, &debug_no_drawing);
HS_GLOBAL_EXTERNAL(debug_force_all_player_views_to_default_player, _hs_type_boolean, &debug_force_all_player_views_to_default_player);
HS_GLOBAL_EXTERNAL(debug_force_player_view_count, _hs_type_long_integer, &debug_force_player_view_count);
HS_GLOBAL_EXTERNAL(debug_render_freeze, _hs_type_boolean, &debug_render_freeze);
HS_GLOBAL_EXTERNAL(debug_render_player_freeze, _hs_type_boolean, &debug_render_player_freeze);
HS_GLOBAL_EXTERNAL(debug_render_horizontal_splitscreen, _hs_type_boolean, &debug_render_horizontal_splitscreen);
HS_GLOBAL_EXTERNAL(debug_load_panic_to_main_menu, _hs_type_boolean, &debug_load_panic_to_main_menu);
HS_GLOBAL_EXTERNAL(display_framerate, _hs_type_boolean, &display_framerate);
HS_GLOBAL_EXTERNAL(display_pulse_rates, _hs_type_boolean, &display_pulse_rates);
HS_GLOBAL_EXTERNAL(display_throttle_rates, _hs_type_boolean, &display_throttle_rates);
HS_GLOBAL_EXTERNAL(display_lag_times, _hs_type_boolean, &display_lag_times);
HS_GLOBAL_EXTERNAL(display_frame_deltas, _hs_type_boolean, &display_frame_deltas);
HS_GLOBAL_EXTERNAL(console_status_string_render, _hs_type_boolean, console_status_render);
HS_GLOBAL_EXTERNAL(console_pauses_game, _hs_type_boolean, &debug_console_pauses_game);
HS_GLOBAL_EXTERNAL(framerate_infinite, _hs_type_boolean, &debug_disable_frame_rate_throttle);
HS_GLOBAL_EXTERNAL(framerate_debug, _hs_type_boolean, &debug_frame_rate);
HS_GLOBAL_EXTERNAL(framerate_use_system_time, _hs_type_boolean, &debug_frame_rate_based_on_system_time);
HS_GLOBAL_EXTERNAL(framerate_stabilization, _hs_type_boolean, &debug_frame_rate_stabilization);
HS_GLOBAL_EXTERNAL(g_animation_debug_rendering_on, _hs_type_boolean, &g_animation_debug_rendering_on);
HS_GLOBAL_EXTERNAL(g_animation_debug_view_type_selected, _hs_type_long_integer, &g_animation_debug_view_type_selected);
HS_GLOBAL_EXTERNAL(g_animation_debug_current_target, _hs_type_long_integer, &g_animation_debug_current_target);
HS_GLOBAL_EXTERNAL(debug_controller_latency, _hs_type_boolean, &debug_controller_latency);
HS_GLOBAL_EXTERNAL(debug_physical_memory, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(terminal_render, _hs_type_boolean, &g_terminal_render_enable);
HS_GLOBAL_EXTERNAL(events_debug_spam_render, _hs_type_boolean, &g_events_debug_render_enable);
HS_GLOBAL_EXTERNAL(console_dump_to_debug_display, _hs_type_boolean, &console_dump_to_debug_display);
HS_GLOBAL_EXTERNAL(camera_fov, _hs_type_real, NULL); // $todo g_camera_globals in omaha/camera/camera_globals.cpp
HS_GLOBAL_EXTERNAL(camera_yaw_scale, _hs_type_real, NULL); // $todo unnamed global in omaha/camera/camera_globals.cpp
HS_GLOBAL_EXTERNAL(camera_pitch_scale, _hs_type_real, NULL); // $todo unnamed global in omaha/camera/camera_globals.cpp
HS_GLOBAL_EXTERNAL(camera_forward_scale, _hs_type_real, NULL); // $todo unnamed global in omaha/camera/camera_globals.cpp
HS_GLOBAL_EXTERNAL(camera_side_scale, _hs_type_real, NULL); // $todo unnamed global in omaha/camera/camera_globals.cpp
HS_GLOBAL_EXTERNAL(camera_up_scale, _hs_type_real, NULL); // $todo unnamed global in omaha/camera/camera_globals.cpp
HS_GLOBAL_EXTERNAL(flying_camera_maximum_boost_speed, _hs_type_real, NULL); // $todo unnamed global in omaha/camera/camera_globals.cpp
HS_GLOBAL_EXTERNAL(flying_camera_movement_delay, _hs_type_real, NULL); // $todo unnamed global in omaha/camera/camera_globals.cpp
HS_GLOBAL_EXTERNAL(flying_camera_has_collision, _hs_type_boolean, &g_flying_camera_has_collision);
HS_GLOBAL_EXTERNAL(flying_camera_use_old_controls, _hs_type_boolean, &g_flying_camera_use_old_controls);
HS_GLOBAL_EXTERNAL(editor_director_mouse_wheel_speed_enabled, _hs_type_boolean, &g_editor_director_mouse_wheel_speed_enabled);
HS_GLOBAL_EXTERNAL(async_display_statistics, _hs_type_boolean, &g_async_display_statistics);
HS_GLOBAL_EXTERNAL(suppress_upload_debug, _hs_type_boolean, &g_suppress_upload_debug);
HS_GLOBAL_EXTERNAL(lightmap_pointsample, _hs_type_boolean, &lightmap_pointsample);
HS_GLOBAL_EXTERNAL(debug_no_frustum_clip, _hs_type_boolean, &debug_no_frustum_clip);
HS_GLOBAL_EXTERNAL(debug_camera_projection, _hs_type_boolean, &debug_camera_projection);
HS_GLOBAL_EXTERNAL(debug_bink, _hs_type_boolean, &debug_bink);
HS_GLOBAL_EXTERNAL(game_paused, _hs_type_boolean, &debug_pause_game);
HS_GLOBAL_EXTERNAL(game_speed, _hs_type_real, &debug_game_speed);
HS_GLOBAL_EXTERNAL(game_time_lock, _hs_type_boolean, &debug_game_time_lock);
HS_GLOBAL_EXTERNAL(game_time_statistics, _hs_type_boolean, &debug_game_time_statistics);
HS_GLOBAL_EXTERNAL(map_info_debug, _hs_type_boolean, &g_map_info_debug);
HS_GLOBAL_EXTERNAL(debug_game_save, _hs_type_boolean, &debug_game_save);
HS_GLOBAL_EXTERNAL(recover_saved_games_hack, _hs_type_boolean, &recover_saved_games_hack);
HS_GLOBAL_EXTERNAL(game_state_verify_on_write, _hs_type_boolean, &game_state_verify_on_write);
HS_GLOBAL_EXTERNAL(game_state_verify_on_read, _hs_type_boolean, &game_state_verify_on_read);
HS_GLOBAL_EXTERNAL(debug_verify_game_variant_settings, _hs_type_boolean, &debug_verify_game_variant_settings);
HS_GLOBAL_EXTERNAL(debug_globals_empty, _hs_type_boolean, &prune_global_use_empty);
HS_GLOBAL_EXTERNAL(dont_load_material_effects, _hs_type_boolean, &prune_global_material_effects);
HS_GLOBAL_EXTERNAL(editor_strip_dialogue_sounds, _hs_type_boolean, &prune_global_dialog_sounds);
HS_GLOBAL_EXTERNAL(scenario_load_fast, _hs_type_boolean, &g_enable_fast_scenario_load);
HS_GLOBAL_EXTERNAL(scenario_load_fast_and_playable, _hs_type_boolean, &g_playable_fast_scenario_load);
HS_GLOBAL_EXTERNAL(prune_global_use_empty, _hs_type_boolean, &prune_global_use_empty);
HS_GLOBAL_EXTERNAL(prune_global_material_effects, _hs_type_boolean, &prune_global_material_effects);
HS_GLOBAL_EXTERNAL(prune_scenario_lightmaps, _hs_type_boolean, &prune_scenario_lightmaps);
HS_GLOBAL_EXTERNAL(prune_scenario_add_single_bsp_zones, _hs_type_boolean, &prune_scenario_add_single_bsp_zones);
HS_GLOBAL_EXTERNAL(prune_scenario_force_single_bsp_zone_set, _hs_type_boolean, &prune_scenario_force_single_bsp_zone_set);
HS_GLOBAL_EXTERNAL(prune_scenario_for_environment_editing, _hs_type_boolean, &prune_scenario_for_environment_editing);
HS_GLOBAL_EXTERNAL(prune_scenario_for_environment_finishing, _hs_type_boolean, &prune_scenario_for_environment_finishing);
HS_GLOBAL_EXTERNAL(prune_scenario_for_environment_pathfinding, _hs_type_boolean, &prune_scenario_for_environment_pathfinding);
HS_GLOBAL_EXTERNAL(prune_scenario_for_environment_editing_keep_cinematics, _hs_type_boolean, &prune_scenario_for_environment_editing_keep_cinematics);
HS_GLOBAL_EXTERNAL(prune_scenario_for_environment_editing_keep_scenery, _hs_type_boolean, &prune_scenario_for_environment_editing_keep_scenery);
HS_GLOBAL_EXTERNAL(prune_scenario_use_gray_shader, _hs_type_boolean, &prune_scenario_use_gray_shader);
HS_GLOBAL_EXTERNAL(prune_global_dialog_sounds, _hs_type_boolean, &prune_global_dialog_sounds);
HS_GLOBAL_EXTERNAL(prune_facial_animation_data, _hs_type_boolean, &prune_facial_animation_data);
HS_GLOBAL_EXTERNAL(prune_error_geometry, _hs_type_boolean, &prune_error_geometry);
HS_GLOBAL_EXTERNAL(pruning_keep_scripts, _hs_type_boolean, &pruning_keep_scripts);
HS_GLOBAL_EXTERNAL(prune_global, _hs_type_boolean, &g_enable_fast_scenario_load);
HS_GLOBAL_EXTERNAL(prune_global_keep_playable, _hs_type_boolean, &g_playable_fast_scenario_load);
HS_GLOBAL_EXTERNAL(variant_culling_enabled, _hs_type_boolean, &variant_culling_enabled);
HS_GLOBAL_EXTERNAL(material_culling_enabled, _hs_type_boolean, &material_culling_enabled);
HS_GLOBAL_EXTERNAL(display_precache_progress, _hs_type_boolean, &display_precache_progress);
HS_GLOBAL_EXTERNAL(log_precache_progress, _hs_type_boolean, &g_log_precache_progress);
HS_GLOBAL_EXTERNAL(fake_precache_percentage, _hs_type_long_integer, &g_fake_precache_percentage);
HS_GLOBAL_EXTERNAL(force_aligned_utility_drive, _hs_type_boolean, &g_force_aligned_utility_drive);
HS_GLOBAL_EXTERNAL(debug_object_garbage_collection, _hs_type_boolean, &debug_object_garbage_collection);
HS_GLOBAL_EXTERNAL(debug_object_dump_log, _hs_type_boolean, &debug_object_dump_log);
HS_GLOBAL_EXTERNAL(allow_all_sounds_on_player, _hs_type_boolean, &allow_all_sounds_on_player);
HS_GLOBAL_EXTERNAL(disable_player_rotation, _hs_type_boolean, &disable_player_rotation);
HS_GLOBAL_EXTERNAL(player_rotation_scale, _hs_type_real, &player_rotation_scale);
HS_GLOBAL_EXTERNAL(debug_player_respawn, _hs_type_boolean, &debug_player_respawn);
HS_GLOBAL_EXTERNAL(debug_survival_mode, _hs_type_boolean, &g_debug_survival_mode);
HS_GLOBAL_EXTERNAL(survival_performance_mode, _hs_type_boolean, &g_survival_performance_mode);
HS_GLOBAL_EXTERNAL(debug_survival_mode_infinite_lives, _hs_type_boolean, &g_debug_survival_mode_infinite_lives);
HS_GLOBAL_EXTERNAL(debug_survival_mode_respawn_if_iron, _hs_type_boolean, &g_debug_survival_mode_respawn_if_iron);
HS_GLOBAL_EXTERNAL(g_synchronous_client_maximum_catchup_chunk_size, _hs_type_long_integer, &g_synchronous_client_maximum_catchup_chunk_size);
HS_GLOBAL_EXTERNAL(g_editor_maximum_edited_object_speed, _hs_type_real, &g_editor_maximum_edited_object_speed);
HS_GLOBAL_EXTERNAL(g_editor_edited_object_spring_constant, _hs_type_real, &g_editor_edited_object_spring_constant);
HS_GLOBAL_EXTERNAL(g_editor_maximum_rotation_speed, _hs_type_real, &g_editor_maximum_rotation_speed);
HS_GLOBAL_EXTERNAL(chud_enabled, _hs_type_boolean, &g_chud_enabled);
HS_GLOBAL_EXTERNAL(chud_debug_grid, _hs_type_boolean, &chud_debug_grid);
HS_GLOBAL_EXTERNAL(chud_debug_messages, _hs_type_boolean, &chud_debug_messages);
HS_GLOBAL_EXTERNAL(chud_debug_crosshair, _hs_type_boolean, &chud_debug_crosshair);
HS_GLOBAL_EXTERNAL(chud_debug_metagame, _hs_type_boolean, &chud_debug_metagame);
HS_GLOBAL_EXTERNAL(chud_debug_reticle_radius, _hs_type_real, &g_chud_debug_reticle_radius);
HS_GLOBAL_EXTERNAL(chud_debug_highlight_object, _hs_type_object, &g_chud_debug_highlight_object_index);
HS_GLOBAL_EXTERNAL(chud_debug_highlight_object_color_red, _hs_type_real, NULL); // $todo unnamed global in omaha/interface/chud/chud_draw.cpp
HS_GLOBAL_EXTERNAL(chud_debug_highlight_object_color_green, _hs_type_real, NULL); // $todo unnamed global in omaha/interface/chud/chud_draw.cpp
HS_GLOBAL_EXTERNAL(chud_debug_highlight_object_color_blue, _hs_type_real, NULL); // $todo unnamed global in omaha/interface/chud/chud_draw.cpp
HS_GLOBAL_EXTERNAL(chud_debug_highlight_object_color_alpha, _hs_type_real, NULL); // $todo g_chud_debug_highlight_object_color in omaha/interface/chud/chud_draw.cpp
HS_GLOBAL_EXTERNAL(chud_debug_animation_speed, _hs_type_real, &chud_debug_animation_speed);
HS_GLOBAL_EXTERNAL(debug_animation_override_blend_channel_input, _hs_type_string_id, &debug_animation_override_blend_channel_input);
HS_GLOBAL_EXTERNAL(debug_animation_blend_test_parent_relative, _hs_type_boolean, &debug_animation_blend_test_parent_relative);
HS_GLOBAL_EXTERNAL(debug_animation_blend_test_horizontal, _hs_type_real, &debug_animation_blend_test_horizontal);
HS_GLOBAL_EXTERNAL(debug_animation_blend_test_vertical, _hs_type_real, &debug_animation_blend_test_vertical);
HS_GLOBAL_EXTERNAL(debug_animation_snap_nearest_pose_blend, _hs_type_boolean, &debug_animation_snap_nearest_pose_blend);
HS_GLOBAL_EXTERNAL(debug_animation_object_space_offset_disable, _hs_type_boolean, &debug_animation_object_space_offset_disable);
HS_GLOBAL_EXTERNAL(debug_animation_fik_correction_enable, _hs_type_boolean, &debug_animation_fik_correction_enable);
HS_GLOBAL_EXTERNAL(debug_animation_fik_subframe_precision_enable, _hs_type_boolean, &debug_animation_fik_subframe_precision_enable);
HS_GLOBAL_EXTERNAL(debug_animation_object_space_offset_draw, _hs_type_boolean, &debug_animation_object_space_offset_draw);
HS_GLOBAL_EXTERNAL(debug_animation_ik_chains_disable, _hs_type_boolean, &debug_animation_ik_chains_disable);
HS_GLOBAL_EXTERNAL(debug_animation_footlock_disable, _hs_type_boolean, &debug_animation_footlock_disable);
HS_GLOBAL_EXTERNAL(debug_animation_footlock_locking_disable, _hs_type_boolean, &debug_animation_footlock_locking_disable);
HS_GLOBAL_EXTERNAL(debug_animation_precomputed_velocity_boundaries_disable, _hs_type_boolean, &debug_animation_precomputed_velocity_boundaries_disable);
HS_GLOBAL_EXTERNAL(debug_animation_ik_sets_disable, _hs_type_boolean, &debug_animation_ik_sets_disable);
HS_GLOBAL_EXTERNAL(debug_animation_gait_preserve_frame_ratio, _hs_type_boolean, &debug_animation_gait_preserve_frame_ratio);
HS_GLOBAL_EXTERNAL(debug_animation_move_preserve_frame_ratio, _hs_type_boolean, &debug_animation_move_preserve_frame_ratio);
HS_GLOBAL_EXTERNAL(debug_animation_root_offset_disable, _hs_type_boolean, &debug_animation_root_offset_disable);
HS_GLOBAL_EXTERNAL(debug_animation_camera_offset_disable, _hs_type_boolean, &debug_animation_camera_offset_disable);
HS_GLOBAL_EXTERNAL(debug_animation_unsafe_debug_enable, _hs_type_boolean, &debug_animation_unsafe_debug_enable);
HS_GLOBAL_EXTERNAL(debug_animation_maximum_channels_displayed, _hs_type_long_integer, &debug_animation_maximum_channels_displayed);
HS_GLOBAL_EXTERNAL(debug_animation_footlock_draw, _hs_type_boolean, &debug_animation_footlock_draw);
HS_GLOBAL_EXTERNAL(debug_animation_footlock_draw_raw, _hs_type_boolean, &debug_animation_footlock_draw_raw);
HS_GLOBAL_EXTERNAL(debug_animation_footlock_draw_turned, _hs_type_boolean, &debug_animation_footlock_draw_turned);
HS_GLOBAL_EXTERNAL(debug_animation_footlock_draw_fitted, _hs_type_boolean, &debug_animation_footlock_draw_fitted);
HS_GLOBAL_EXTERNAL(debug_animation_footlock_draw_turn_sampling, _hs_type_boolean, &debug_animation_footlock_draw_turn_sampling);
HS_GLOBAL_EXTERNAL(debug_animation_footlock_draw_grid_sampling, _hs_type_boolean, &debug_animation_footlock_draw_grid_sampling);
HS_GLOBAL_EXTERNAL(debug_animation_footlock_draw_raycast, _hs_type_boolean, &debug_animation_footlock_draw_raycast);
HS_GLOBAL_EXTERNAL(debug_animation_footlock_draw_contact, _hs_type_boolean, &debug_animation_footlock_draw_contact);
HS_GLOBAL_EXTERNAL(debug_animation_footlock_draw_displacement, _hs_type_boolean, &debug_animation_footlock_draw_displacement);
HS_GLOBAL_EXTERNAL(debug_animation_turn_radius_draw, _hs_type_boolean, &debug_animation_turn_radius_draw);
HS_GLOBAL_EXTERNAL(debug_animation_assassination_selection, _hs_type_boolean, &debug_animation_assassination_selection);
HS_GLOBAL_EXTERNAL(debug_animation_phonebooth_test_draw, _hs_type_boolean, &debug_animation_phonebooth_test_draw);
HS_GLOBAL_EXTERNAL(debug_animation_phonebooth_draw_time, _hs_type_real, &debug_animation_phonebooth_draw_time);
HS_GLOBAL_EXTERNAL(debug_pose_overlay_force_interpolation_across_sphere, _hs_type_boolean, &debug_pose_overlay_force_interpolation_across_sphere);
HS_GLOBAL_EXTERNAL(debug_enable_press_to_assassinate, _hs_type_boolean, &debug_enable_press_to_assassinate);
HS_GLOBAL_EXTERNAL(debug_enable_same_team_assassinate, _hs_type_boolean, &debug_enable_same_team_assassinate);
HS_GLOBAL_EXTERNAL(debug_enable_force_phonebooth_assassinate, _hs_type_boolean, &debug_enable_force_phonebooth_assassinate);
HS_GLOBAL_EXTERNAL(debug_unit_all_animations, _hs_type_boolean, &debug_unit_all_animations);
HS_GLOBAL_EXTERNAL(debug_unit_animations, _hs_type_boolean, &debug_unit_animations);
HS_GLOBAL_EXTERNAL(debug_unit_illumination, _hs_type_boolean, &debug_unit_illumination);
HS_GLOBAL_EXTERNAL(debug_unit_active_camo_frequency_modulator, _hs_type_real, &debug_unit_active_camo_frequency_modulator);
HS_GLOBAL_EXTERNAL(debug_unit_active_camo_frequency_modulator_bias, _hs_type_real, &debug_unit_active_camo_frequency_modulator_bias);
HS_GLOBAL_EXTERNAL(debug_player_melee_attack, _hs_type_boolean, &debug_player_melee_attack);
HS_GLOBAL_EXTERNAL(debug_boarding_force_enemy, _hs_type_boolean, &debug_boarding_force_enemy);
HS_GLOBAL_EXTERNAL(enable_animation_decompression_cache, _hs_type_boolean, &enable_animation_decompression_cache);
HS_GLOBAL_EXTERNAL(enable_animation_influenced_flight, _hs_type_boolean, &enable_animation_influenced_flight);
HS_GLOBAL_EXTERNAL(enable_flight_noise, _hs_type_boolean, &enable_flight_noise);
HS_GLOBAL_EXTERNAL(enable_player_transitions, _hs_type_boolean, &enable_player_transitions);
HS_GLOBAL_EXTERNAL(enable_pain_screen_aim_fixup, _hs_type_boolean, &enable_pain_screen_aim_fixup);
HS_GLOBAL_EXTERNAL(disable_node_interpolation, _hs_type_boolean, &disable_node_interpolation);
HS_GLOBAL_EXTERNAL(disable_analog_movement, _hs_type_boolean, &disable_analog_movement);
HS_GLOBAL_EXTERNAL(disable_transition_animations, _hs_type_boolean, &disable_transition_animations);
HS_GLOBAL_EXTERNAL(disable_animated_source_interpolation, _hs_type_boolean, &disable_animated_source_interpolation);
HS_GLOBAL_EXTERNAL(debug_enable_easy_weapon_down_claw, _hs_type_boolean, &debug_enable_easy_weapon_down_claw);
HS_GLOBAL_EXTERNAL(debug_vehicle_animated_trick_animation_name, _hs_type_string_id, &debug_vehicle_animated_trick_animation_name);
HS_GLOBAL_EXTERNAL(debug_vehicle_animated_trick_camera_name, _hs_type_string_id, &debug_vehicle_animated_trick_camera_name);
HS_GLOBAL_EXTERNAL(debug_orbiting_camera_maximum_distance_override, _hs_type_real, &debug_orbiting_camera_maximum_distance_override);
HS_GLOBAL_EXTERNAL(cheat_deathless_player, _hs_type_boolean, NULL); // $todo cheat in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_valhalla, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_jetpack, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_infinite_ammo, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_bottomless_clip, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_bump_possession, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_super_jump, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_reflexive_damage_effects, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_medusa, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_omnipotent, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_controller, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_chevy, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_porcupine, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(cheat_infinite_equipment_energy, _hs_type_boolean, NULL); // $todo unnamed global in omaha/game/cheats.cpp
HS_GLOBAL_EXTERNAL(effects_corpse_nonviolent, _hs_type_boolean, &effects_corpse_nonviolent);
HS_GLOBAL_EXTERNAL(debug_effects_nonviolent, _hs_type_boolean, &debug_effects_nonviolent);
HS_GLOBAL_EXTERNAL(debug_effects_locations, _hs_type_boolean, &debug_effects_locations);
HS_GLOBAL_EXTERNAL(effects_enable, _hs_type_boolean, &effects_enable);
HS_GLOBAL_EXTERNAL(debug_effects_allocation, _hs_type_boolean, &debug_effects_allocation);
HS_GLOBAL_EXTERNAL(debug_effects_play_distances, _hs_type_boolean, &debug_effects_play_distances);
HS_GLOBAL_EXTERNAL(debug_effects_lightprobe_sampling, _hs_type_boolean, &debug_effects_lightprobe_sampling);
HS_GLOBAL_EXTERNAL(player_effects_enabled, _hs_type_boolean, &player_effects_enabled);
HS_GLOBAL_EXTERNAL(g_animation_statistic_accumulator_enabled, _hs_type_boolean, &g_animation_statistic_accumulator_enabled);
HS_GLOBAL_EXTERNAL(sound_global_room_gain, _hs_type_real, &sound_global_room_gain);
HS_GLOBAL_EXTERNAL(sound_direct_path_gain, _hs_type_real, &sound_direct_path_gain);
HS_GLOBAL_EXTERNAL(enable_pc_sound, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(debug_sound, _hs_type_boolean, &debug_sound);
HS_GLOBAL_EXTERNAL(debug_looping_sound, _hs_type_boolean, &debug_looping_sound);
HS_GLOBAL_EXTERNAL(debug_sound_channels, _hs_type_boolean, &debug_sound_channels);
HS_GLOBAL_EXTERNAL(debug_sound_channels_fadeout, _hs_type_boolean, &debug_sound_channels_fadeout);
HS_GLOBAL_EXTERNAL(debug_sound_spatialized, _hs_type_boolean, &debug_sound_spatialized);
HS_GLOBAL_EXTERNAL(debug_sound_spatialized_fadeout, _hs_type_boolean, &debug_sound_spatialized_fadeout);
HS_GLOBAL_EXTERNAL(debug_platform_sound_channels, _hs_type_boolean, &debug_platform_sound_channels);
HS_GLOBAL_EXTERNAL(debug_sound_reverb, _hs_type_boolean, &debug_sound_reverb);
HS_GLOBAL_EXTERNAL(sound_cache_list, _hs_type_boolean, &sound_cache_list);
HS_GLOBAL_EXTERNAL(debug_speaker_output_peak, _hs_type_boolean, &debug_speaker_output_peak);
HS_GLOBAL_EXTERNAL(debug_speaker_output_rms, _hs_type_boolean, &debug_speaker_output_rms);
HS_GLOBAL_EXTERNAL(debug_duckers, _hs_type_boolean, &debug_duckers);
HS_GLOBAL_EXTERNAL(debug_sound_listeners, _hs_type_boolean, &debug_sound_listeners);
HS_GLOBAL_EXTERNAL(debug_sound_force_first_person_listener, _hs_type_boolean, &debug_sound_force_first_person_listener);
HS_GLOBAL_EXTERNAL(debug_sound_reference_counts, _hs_type_boolean, &debug_sound_reference_counts);
HS_GLOBAL_EXTERNAL(debug_sound_environment_parameters, _hs_type_boolean, &g_platform_sound_debug_sound_environment);
HS_GLOBAL_EXTERNAL(debug_sound_channel_overflow, _hs_type_boolean, &debug_sound_channel_overflow);
HS_GLOBAL_EXTERNAL(debug_sound_impulse_time, _hs_type_boolean, &debug_sound_impulse_time);
HS_GLOBAL_EXTERNAL(debug_sound_impulse_spam, _hs_type_boolean, &debug_sound_impulse_spam);
HS_GLOBAL_EXTERNAL(debug_sound_stabbed, _hs_type_boolean, &debug_sound_stabbed);
HS_GLOBAL_EXTERNAL(sound_enable_expensive_obstruction, _hs_type_boolean, &sound_enable_expensive_obstruction);
HS_GLOBAL_EXTERNAL(sound_enable_new_obstruction_collision, _hs_type_boolean, &sound_enable_new_obstruction_collision);
HS_GLOBAL_EXTERNAL(debug_sound_enable_multithreaded, _hs_type_boolean, &debug_sound_enable_multithreaded);
HS_GLOBAL_EXTERNAL(debug_acoustics, _hs_type_boolean, &debug_acoustics);
HS_GLOBAL_EXTERNAL(light_local_basis, _hs_type_boolean, &light_debug_local_light_basis);
HS_GLOBAL_EXTERNAL(collision_log_render, _hs_type_boolean, &collision_log_render_enable);
HS_GLOBAL_EXTERNAL(collision_log_detailed, _hs_type_boolean, &collision_log_detailed);
HS_GLOBAL_EXTERNAL(collision_log_extended, _hs_type_boolean, &collision_log_extended);
HS_GLOBAL_EXTERNAL(collision_log_totals_only, _hs_type_boolean, &collision_log_totals_only);
HS_GLOBAL_EXTERNAL(collision_log_time, _hs_type_boolean, &collision_log_time);
HS_GLOBAL_EXTERNAL(havok_collision_tolerance, _hs_type_real, NULL); // $todo g_havok_constants in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_debug_mode, _hs_type_long_integer, &g_desired_havok_debug_mode);
HS_GLOBAL_EXTERNAL(havok_thread_count, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_environment_type, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_shape_radius, _hs_type_real, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_jumping_beans, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_disable_deactivation, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_deactivation_reference_distance, _hs_type_real, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_weld_environment, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_batch_add_entities_disabled, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_shape_cache, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_shape_cache_debug, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_enable_back_stepping, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_enable_sweep_shapes, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_display_stats, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_initialize_profiling, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(impacts_debug, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(proxies_debug, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(collision_damage_debug, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_play_impact_effects, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_play_biped_impact_effects, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(physics_debug, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_cleanup_inactive_agents, _hs_type_boolean, NULL); // $todo unnamed global in omaha/physics/havok.cpp
HS_GLOBAL_EXTERNAL(havok_render_environment_queries, _hs_type_boolean, &havok_render_environment_queries);
HS_GLOBAL_EXTERNAL(havok_pause_time_on_find_initial_contact_points, _hs_type_boolean, &havok_pause_time_on_find_initial_contact_points);
HS_GLOBAL_EXTERNAL(disable_expensive_physics_rebuilding, _hs_type_boolean, &disable_expensive_physics_rebuilding);
HS_GLOBAL_EXTERNAL(minimum_havok_object_acceleration, _hs_type_real, &minimum_havok_object_acceleration);
HS_GLOBAL_EXTERNAL(minimum_havok_biped_object_acceleration, _hs_type_real, &minimum_havok_biped_object_acceleration);
HS_GLOBAL_EXTERNAL(debug_object_scheduler, _hs_type_boolean, &debug_object_scheduler);
HS_GLOBAL_EXTERNAL(render_debug_turn_on_cache_state, _hs_type_boolean, &g_debug_turn_on_cache_render_state);
HS_GLOBAL_EXTERNAL(debug_use_black_for_missing_instances, _hs_type_boolean, &debug_use_black_for_missing_instances);
HS_GLOBAL_EXTERNAL(render_environment, _hs_type_boolean, &render_environment_enabled);
HS_GLOBAL_EXTERNAL(render_structure, _hs_type_boolean, &render_structure_enabled);
HS_GLOBAL_EXTERNAL(render_per_vertex_lit_environment, _hs_type_boolean, &render_per_vertex_lit_enviroment);
HS_GLOBAL_EXTERNAL(render_per_pixel_lit_enviroment, _hs_type_boolean, &render_per_pixel_lit_enviroment);
HS_GLOBAL_EXTERNAL(render_single_probe_lit_environment, _hs_type_boolean, &render_single_probe_lit_enviroment);
HS_GLOBAL_EXTERNAL(render_cluster_enabled, _hs_type_boolean, &render_cluster_enabled);
HS_GLOBAL_EXTERNAL(render_objects, _hs_type_boolean, &render_objects_enabled);
HS_GLOBAL_EXTERNAL(render_lightmap_shadows, _hs_type_boolean, &render_lightmap_shadows_enabled);
HS_GLOBAL_EXTERNAL(render_rain, _hs_type_boolean, &render_rain_enabled);
HS_GLOBAL_EXTERNAL(render_rain_particles, _hs_type_boolean, &g_render_rain_particles);
HS_GLOBAL_EXTERNAL(render_light_volume_rain_particles, _hs_type_boolean, &g_render_light_volume_rain_particles);
HS_GLOBAL_EXTERNAL(render_light_volume_rain_sheets, _hs_type_boolean, &g_render_light_volume_rain_sheets);
HS_GLOBAL_EXTERNAL(render_rain_from_design_tag, _hs_type_boolean, &render_rain_occlusion_from_design_tag);
HS_GLOBAL_EXTERNAL(render_rain_occluder_as_normal_object, _hs_type_boolean, &render_rain_occluder_as_normal_object);
HS_GLOBAL_EXTERNAL(render_debug_enable_first_person_squish, _hs_type_boolean, &g_enable_first_person_squish);
HS_GLOBAL_EXTERNAL(render_tessellated_mesh, _hs_type_boolean, &render_tessellated_mesh_enabled);
HS_GLOBAL_EXTERNAL(render_lightmap_shadows_apply, _hs_type_boolean, &render_lightmap_shadows_apply_enabled);
HS_GLOBAL_EXTERNAL(render_lights, _hs_type_boolean, &render_dynamic_lights_enabled);
HS_GLOBAL_EXTERNAL(render_water_tessellated, _hs_type_boolean, &render_water_tessellation_enabled);
HS_GLOBAL_EXTERNAL(render_water_wireframe, _hs_type_boolean, &render_water_wireframe_enabled);
HS_GLOBAL_EXTERNAL(render_water_interaction, _hs_type_boolean, &render_water_interaction_enabled);
HS_GLOBAL_EXTERNAL(render_water, _hs_type_boolean, &render_water_enabled);
HS_GLOBAL_EXTERNAL(render_water_refraction, _hs_type_boolean, &render_water_refraction_enabled);
HS_GLOBAL_EXTERNAL(render_debug_occlusion_bsp_index, _hs_type_long_integer, &g_debug_occlusion_bsp_index);
HS_GLOBAL_EXTERNAL(render_debug_occlusion_instance_index, _hs_type_long_integer, &g_debug_occlusion_instance_index);
HS_GLOBAL_EXTERNAL(render_tessellated_wireframe, _hs_type_boolean, &render_tessellated_wireframe_enabled);
HS_GLOBAL_EXTERNAL(render_first_person, _hs_type_boolean, &render_first_person_enabled);
HS_GLOBAL_EXTERNAL(render_debug_mode, _hs_type_short_integer, &render_lightmap_debug_mode);
HS_GLOBAL_EXTERNAL(render_debug_safe_frame_bounds, _hs_type_boolean, &render_debug_safe_frame_bounds);
HS_GLOBAL_EXTERNAL(render_debug_aspect_ratio_scale, _hs_type_real, &render_debug_aspect_ratio_scale);
HS_GLOBAL_EXTERNAL(render_debug_force_4x3_aspect_ratio, _hs_type_boolean, &render_debug_force_4x3_aspect_ratio);
HS_GLOBAL_EXTERNAL(render_debug_transparents, _hs_type_boolean, &render_debug_transparents);
HS_GLOBAL_EXTERNAL(render_debug_slow_transparents, _hs_type_boolean, &render_debug_slow_transparents);
HS_GLOBAL_EXTERNAL(render_transparents, _hs_type_boolean, &render_transparents_enabled);
HS_GLOBAL_EXTERNAL(render_low_res_transparents, _hs_type_boolean, NULL); // $todo c_low_res_transparency::g_enabled in graphicslib/render_low_res_transparency.cpp
HS_GLOBAL_EXTERNAL(render_debug_transparent_cull, _hs_type_boolean, &render_debug_transparent_cull);
HS_GLOBAL_EXTERNAL(render_debug_transparent_cull_flip, _hs_type_boolean, &render_debug_transparent_cull_flip);
HS_GLOBAL_EXTERNAL(render_debug_transparent_sort_method, _hs_type_short_integer, &render_debug_transparent_sort_method);
HS_GLOBAL_EXTERNAL(render_debug_lens_flares, _hs_type_boolean, &render_debug_lens_flares);
HS_GLOBAL_EXTERNAL(render_debug_shield_instrumentation, _hs_type_boolean, &render_debug_shield_instrumentation);
HS_GLOBAL_EXTERNAL(render_instanced_geometry, _hs_type_boolean, &render_instanced_geometry_enabled);
HS_GLOBAL_EXTERNAL(render_sky, _hs_type_boolean, &render_sky_enabled);
HS_GLOBAL_EXTERNAL(render_lens_flares, _hs_type_boolean, &render_lens_flares_enabled);
HS_GLOBAL_EXTERNAL(render_decals, _hs_type_boolean, &render_decals_enabled);
HS_GLOBAL_EXTERNAL(neuticle_render, _hs_type_boolean, &g_cheap_particles_render_enabled);
HS_GLOBAL_EXTERNAL(neuticle_update, _hs_type_boolean, &g_cheap_particles_update_enabled);
HS_GLOBAL_EXTERNAL(neuticle_spawn, _hs_type_boolean, &g_cheap_particles_spawn_enabled);
HS_GLOBAL_EXTERNAL(render_decorators, _hs_type_boolean, &g_render_decorators);
HS_GLOBAL_EXTERNAL(render_infinite_decorators, _hs_type_boolean, &g_render_infinite_decorators);
HS_GLOBAL_EXTERNAL(render_decorators_lod_mask, _hs_type_long_integer, &g_render_decorators_lod_mask);
HS_GLOBAL_EXTERNAL(render_decorators_decimation_test, _hs_type_real, &g_render_decorators_decimation_test);
HS_GLOBAL_EXTERNAL(light_decorators, _hs_type_boolean, &g_light_decorators);
HS_GLOBAL_EXTERNAL(render_decorator_bounds, _hs_type_boolean, &g_render_decorator_bounds);
HS_GLOBAL_EXTERNAL(render_decorator_spheres, _hs_type_boolean, &g_render_decorator_spheres);
HS_GLOBAL_EXTERNAL(render_decorator_descriptions, _hs_type_boolean, &g_render_decorator_description);
HS_GLOBAL_EXTERNAL(render_debug_force_cinematic_lights, _hs_type_boolean, &g_force_cinematic_dynamic_lights);
HS_GLOBAL_EXTERNAL(render_debug_pix_events, _hs_type_boolean, &render_debug_pix_events);
HS_GLOBAL_EXTERNAL(render_atmosphere_cluster_blend_data, _hs_type_boolean, &g_render_atmosphere_cluster_blend_data);
HS_GLOBAL_EXTERNAL(render_debug_display_command_buffer_data, _hs_type_boolean, &render_debug_display_command_buffer_data);
HS_GLOBAL_EXTERNAL(render_cloud_texture, _hs_type_boolean, &g_render_cloud_texture);
HS_GLOBAL_EXTERNAL(render_debug_enable_z_prepass, _hs_type_boolean, &render_debug_enable_z_prepass);
HS_GLOBAL_EXTERNAL(render_debug_instance_occlusion, _hs_type_boolean, &render_debug_instance_occlusion);
HS_GLOBAL_EXTERNAL(render_debug_screen_shaders, _hs_type_boolean, &g_render_debug_screen_shaders);
HS_GLOBAL_EXTERNAL(render_debug_screen_effects, _hs_type_boolean, &g_render_debug_screen_effects);
HS_GLOBAL_EXTERNAL(render_screen_effects, _hs_type_boolean, &g_render_screen_effects);
HS_GLOBAL_EXTERNAL(render_debug_acoustic_sectors, _hs_type_boolean, &g_render_debug_acoustic_sectors);
HS_GLOBAL_EXTERNAL(render_debug_weather_dumplings, _hs_type_boolean, &g_render_debug_weather_dumplings);
HS_GLOBAL_EXTERNAL(render_debug_atmosphere_dumplings, _hs_type_boolean, &g_render_debug_atmosphere_dumplings);
HS_GLOBAL_EXTERNAL(render_debug_min_single_pass_rendering_distance, _hs_type_real, &g_min_single_pass_rendering_distance);
HS_GLOBAL_EXTERNAL(render_pc_specular, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(render_pc_albedo_lighting, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(render_debug_save_surface, _hs_type_long_integer, &g_render_debug_save_surface);
HS_GLOBAL_EXTERNAL(render_screen_flashes, _hs_type_boolean, &g_render_enable_screen_flashes);
HS_GLOBAL_EXTERNAL(texture_camera_near_plane, _hs_type_real, &g_texture_camera_near_plane);
HS_GLOBAL_EXTERNAL(texture_camera_exposure, _hs_type_real, &g_texture_cam_exposure);
HS_GLOBAL_EXTERNAL(texture_camera_illum_scale, _hs_type_real, &g_texture_cam_illum_scale);
HS_GLOBAL_EXTERNAL(render_near_clip_distance, _hs_type_real, &global_z_near);
HS_GLOBAL_EXTERNAL(render_far_clip_distance, _hs_type_real, &global_z_far);
HS_GLOBAL_EXTERNAL(render_exposure_stops, _hs_type_real, NULL); // $todo c_camera_fx_values::g_exposure_stops in omaha/render/camera_fx_settings.cpp
HS_GLOBAL_EXTERNAL(display_exposure, _hs_type_boolean, NULL); // $todo c_camera_fx_values::g_display_exposure in omaha/render/camera_fx_settings.cpp
HS_GLOBAL_EXTERNAL(render_HDR_target_stops, _hs_type_real, NULL); // $todo c_camera_fx_values::g_HDR_target_stops in omaha/render/camera_fx_settings.cpp
HS_GLOBAL_EXTERNAL(render_surface_LDR_mode, _hs_type_long_integer, NULL); // $todo c_surface::g_LDR_render_mode in omaha/rasterizer/rasterizer_surfaces.cpp
HS_GLOBAL_EXTERNAL(render_surface_HDR_mode, _hs_type_long_integer, NULL); // $todo c_surface::g_HDR_render_mode in omaha/rasterizer/rasterizer_surfaces.cpp
HS_GLOBAL_EXTERNAL(render_first_person_fov_scale, _hs_type_real, NULL); // $todo c_first_person_view::m_fov_scale in omaha/render/views/render_first_person_view.cpp
HS_GLOBAL_EXTERNAL(rasterizer_triliner_threshold, _hs_type_long_integer, NULL); // $todo c_rasterizer::g_triliner_threshold in omaha/rasterizer/rasterizer_main.cpp
HS_GLOBAL_EXTERNAL(rasterizer_present_immediate_threshold, _hs_type_long_integer, NULL); // $todo c_rasterizer::g_present_immediate_threshold in omaha/rasterizer/rasterizer_main.cpp
HS_GLOBAL_EXTERNAL(tiling, _hs_type_long_integer, NULL); // $todo c_surface_tiling::g_configuration_threadsafe in omaha/rasterizer/rasterizer_surfaces.cpp
HS_GLOBAL_EXTERNAL(render_screen_res, _hs_type_long_integer, NULL); // $todo c_surface::g_screen_resolution_debug in omaha/rasterizer/rasterizer_surfaces.cpp
HS_GLOBAL_EXTERNAL(render_tiling_resolve_fragment_index, _hs_type_long_integer, NULL); // $todo c_surface_tiling::g_tiling_resolve_fragment_index in omaha/rasterizer/rasterizer_surfaces.cpp
HS_GLOBAL_EXTERNAL(render_tiling_viewport_offset_x, _hs_type_real, NULL); // $todo c_surface_tiling::g_tiling_viewport_offset in omaha/rasterizer/rasterizer_surfaces.cpp
HS_GLOBAL_EXTERNAL(render_tiling_viewport_offset_y, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_surfaces.cpp
HS_GLOBAL_EXTERNAL(render_force_anisotropic_mode, _hs_type_long_integer, NULL); // $todo c_rasterizer_samplers::g_render_force_anisotropic_mode in omaha/rasterizer/rasterizer_samplers.cpp
HS_GLOBAL_EXTERNAL(render_force_anisotropic_level, _hs_type_long_integer, NULL); // $todo c_rasterizer_samplers::g_render_force_anisotropic_level in omaha/rasterizer/rasterizer_samplers.cpp
HS_GLOBAL_EXTERNAL(render_force_max_mipmap_level, _hs_type_long_integer, NULL); // $todo c_rasterizer_samplers::g_render_force_max_mipmap_level in omaha/rasterizer/rasterizer_samplers.cpp
HS_GLOBAL_EXTERNAL(render_force_min_mipmap_level, _hs_type_long_integer, NULL); // $todo c_rasterizer_samplers::g_render_force_min_mipmap_level in omaha/rasterizer/rasterizer_samplers.cpp
HS_GLOBAL_EXTERNAL(render_force_mipmap_lodbias, _hs_type_real, NULL); // $todo c_rasterizer_samplers::g_render_force_mipmap_lodbias in omaha/rasterizer/rasterizer_samplers.cpp
HS_GLOBAL_EXTERNAL(render_alpha_test_reference, _hs_type_long_integer, NULL); // $todo c_rasterizer_samplers::g_alpha_test_reference in omaha/rasterizer/rasterizer_samplers.cpp
HS_GLOBAL_EXTERNAL(render_true_gamma, _hs_type_boolean, &g_render_true_gamma);
HS_GLOBAL_EXTERNAL(render_shadow_bounds, _hs_type_boolean, NULL); // $todo c_lightmap_shadows_view::g_debug_shadow_bounds in omaha/render/render_lightmap_shadows.cpp
HS_GLOBAL_EXTERNAL(render_shadow_bounds_solid, _hs_type_boolean, NULL); // $todo c_lightmap_shadows_view::g_debug_shadow_bounds_solid in omaha/render/render_lightmap_shadows.cpp
HS_GLOBAL_EXTERNAL(render_shadow_opaque, _hs_type_boolean, NULL); // $todo c_lightmap_shadows_view::g_debug_shadow_opaque in omaha/render/render_lightmap_shadows.cpp
HS_GLOBAL_EXTERNAL(render_shadow_screenspace, _hs_type_boolean, NULL); // $todo c_lightmap_shadows_view::g_debug_shadow_screenspace in omaha/render/render_lightmap_shadows.cpp
HS_GLOBAL_EXTERNAL(render_shadow_histencil, _hs_type_boolean, NULL); // $todo c_lightmap_shadows_view::g_debug_shadow_histencil in omaha/render/render_lightmap_shadows.cpp
HS_GLOBAL_EXTERNAL(render_shadow_hires, _hs_type_boolean, NULL); // $todo c_lightmap_shadows_view::g_debug_shadow_force_hi_res in omaha/render/render_lightmap_shadows.cpp
HS_GLOBAL_EXTERNAL(render_shadow_objectspace_stencil_clip, _hs_type_boolean, NULL); // $todo c_lightmap_shadows_view::g_debug_objectspace_stencil_clip in omaha/render/render_lightmap_shadows.cpp
HS_GLOBAL_EXTERNAL(render_shadow_force_fancy, _hs_type_boolean, NULL); // $todo c_lightmap_shadows_view::g_debug_force_fancy_shadows in omaha/render/render_lightmap_shadows.cpp
HS_GLOBAL_EXTERNAL(render_shadow_force_old, _hs_type_boolean, NULL); // $todo c_lightmap_shadows_view::g_debug_force_old_shadows in omaha/render/render_lightmap_shadows.cpp
HS_GLOBAL_EXTERNAL(render_postprocess, _hs_type_boolean, NULL); // $todo c_screen_postprocess::x_editable_settings in omaha/render/screen_postprocess_xenon.cpp
HS_GLOBAL_EXTERNAL(render_accum, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/render/screen_postprocess_xenon.cpp
HS_GLOBAL_EXTERNAL(render_bloom_source, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/render/screen_postprocess_xenon.cpp
HS_GLOBAL_EXTERNAL(render_bloom, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/render/screen_postprocess_xenon.cpp
HS_GLOBAL_EXTERNAL(render_downsample, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/render/screen_postprocess_xenon.cpp
HS_GLOBAL_EXTERNAL(render_show_alpha, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/render/screen_postprocess_xenon.cpp
HS_GLOBAL_EXTERNAL(render_postprocess_exposure, _hs_type_real, NULL); // $todo unnamed global in omaha/render/screen_postprocess_xenon.cpp
HS_GLOBAL_EXTERNAL(render_accum_filter, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/render/screen_postprocess_xenon.cpp
HS_GLOBAL_EXTERNAL(render_tone_curve, _hs_type_boolean, NULL); // $todo unnamed global in omaha/render/screen_postprocess_xenon.cpp
HS_GLOBAL_EXTERNAL(render_tone_curve_white, _hs_type_real, NULL); // $todo unnamed global in omaha/render/screen_postprocess_xenon.cpp
HS_GLOBAL_EXTERNAL(render_exposure_lock, _hs_type_boolean, NULL); // $todo unnamed global in omaha/render/screen_postprocess_xenon.cpp
HS_GLOBAL_EXTERNAL(render_postprocess_hue, _hs_type_real, NULL); // $todo c_hue_saturation_control::x_exposed_to_hs in omaha/rasterizer/rasterizer_hue_saturation.cpp
HS_GLOBAL_EXTERNAL(render_postprocess_saturation, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_hue_saturation.cpp
HS_GLOBAL_EXTERNAL(render_postprocess_red_filter, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_hue_saturation.cpp
HS_GLOBAL_EXTERNAL(render_postprocess_green_filter, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_hue_saturation.cpp
HS_GLOBAL_EXTERNAL(render_postprocess_blue_filter, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_hue_saturation.cpp
HS_GLOBAL_EXTERNAL(render_screenspace_center, _hs_type_real, &g_screenspace_pixel_center);
HS_GLOBAL_EXTERNAL(render_bounce_light_intensity, _hs_type_real, NULL); // $todo c_geometry_sampler::g_bounce_light_scale in omaha/geometry/geometry_sampling.cpp
HS_GLOBAL_EXTERNAL(render_bounce_light_only, _hs_type_boolean, NULL); // $todo c_geometry_sampler::g_bounce_light_only in omaha/geometry/geometry_sampling.cpp
HS_GLOBAL_EXTERNAL(render_disable_prt, _hs_type_boolean, &g_disable_prt);
HS_GLOBAL_EXTERNAL(force_render_lightmap_mesh, _hs_type_boolean, &g_force_render_lightmap_mesh);
HS_GLOBAL_EXTERNAL(render_use_single_pass_rendering, _hs_type_boolean, &g_use_single_pass_rendering);
HS_GLOBAL_EXTERNAL(render_force_single_pass_rendering, _hs_type_boolean, &g_force_single_pass_rendering);
HS_GLOBAL_EXTERNAL(render_debug_foliage_enable, _hs_type_boolean, &g_render_debug_foliage_enable);
HS_GLOBAL_EXTERNAL(render_debug_enable_pc_transparents, _hs_type_boolean, &render_debug_enable_pc_transparents);
HS_GLOBAL_EXTERNAL(screenshot_anisotropic_level, _hs_type_long_integer, &g_screenshot_anisotropic_level);
HS_GLOBAL_EXTERNAL(screenshot_gamma, _hs_type_real, &g_screenshot_gamma);
HS_GLOBAL_EXTERNAL(render_light_intensity, _hs_type_real, NULL); // $todo c_lights_view::g_render_light_intensity in omaha/render/render_lights.cpp
HS_GLOBAL_EXTERNAL(render_light_clip_planes, _hs_type_long_integer, NULL); // $todo c_lights_view::g_debug_clip_planes in omaha/render/render_lights.cpp
HS_GLOBAL_EXTERNAL(render_light_opaque, _hs_type_boolean, NULL); // $todo c_lights_view::g_debug_lights_opaque in omaha/render/render_lights.cpp
HS_GLOBAL_EXTERNAL(cubemap_debug, _hs_type_boolean, NULL); // $todo c_cubemap_debug::g_render in omaha/cubemaps/cubemap_debug.cpp
HS_GLOBAL_EXTERNAL(render_debug_cloth, _hs_type_boolean, &render_debug_cloth);
HS_GLOBAL_EXTERNAL(render_debug_antennas, _hs_type_boolean, &render_debug_antennas);
HS_GLOBAL_EXTERNAL(render_debug_leaf_systems, _hs_type_boolean, &render_debug_leaf_systems);
HS_GLOBAL_EXTERNAL(render_debug_object_lighting, _hs_type_boolean, &render_debug_object_lighting);
HS_GLOBAL_EXTERNAL(render_debug_object_lighting_refresh, _hs_type_boolean, &render_debug_object_lighting_refresh);
HS_GLOBAL_EXTERNAL(render_debug_use_cholocate_mountain, _hs_type_boolean, &render_debug_use_cholocate_mountain);
HS_GLOBAL_EXTERNAL(render_debug_use_contrast_adjustment, _hs_type_boolean, &render_debug_use_contrast_adjustment);
HS_GLOBAL_EXTERNAL(render_debug_use_min_luminance, _hs_type_boolean, &render_debug_use_min_luminance);
HS_GLOBAL_EXTERNAL(render_debug_use_bounce_to_ambient, _hs_type_boolean, &render_debug_use_bounce_to_ambient);
HS_GLOBAL_EXTERNAL(render_debug_object_lighting_use_scenery_probe, _hs_type_boolean, &render_debug_object_lighting_use_scenery_probe);
HS_GLOBAL_EXTERNAL(render_debug_object_lighting_use_device_probe, _hs_type_boolean, &render_debug_object_lighting_use_device_probe);
HS_GLOBAL_EXTERNAL(render_debug_object_lighting_use_air_probe, _hs_type_boolean, &render_debug_object_lighting_use_air_probe);
HS_GLOBAL_EXTERNAL(render_debug_show_air_probes, _hs_type_boolean, &render_debug_show_air_probes);
HS_GLOBAL_EXTERNAL(render_debug_infinite_framerate, _hs_type_boolean, &render_debug_infinite_framerate);
HS_GLOBAL_EXTERNAL(render_debug_toggle_default_lightmaps_texaccum, _hs_type_long_integer, &render_debug_toggle_default_lightmaps_texaccum);
HS_GLOBAL_EXTERNAL(render_debug_object_lighting_interpolation_difference_factor, _hs_type_real, &render_debug_object_lighting_interpolation_difference_factor);
HS_GLOBAL_EXTERNAL(render_debug_depth_render, _hs_type_long_integer, &render_debug_depth_render);
HS_GLOBAL_EXTERNAL(render_debug_depth_render_scale_r, _hs_type_real, &render_debug_depth_render_scale_r);
HS_GLOBAL_EXTERNAL(render_debug_depth_render_scale_g, _hs_type_real, &render_debug_depth_render_scale_g);
HS_GLOBAL_EXTERNAL(render_debug_depth_render_scale_b, _hs_type_real, &render_debug_depth_render_scale_b);
HS_GLOBAL_EXTERNAL(render_debug_show_4x3_bounds, _hs_type_boolean, &render_debug_show_4x3_bounds);
HS_GLOBAL_EXTERNAL(render_weather_bounds, _hs_type_boolean, &render_weather_bounds);
HS_GLOBAL_EXTERNAL(render_debug_object_imposter, _hs_type_boolean, &render_debug_object_imposter);
HS_GLOBAL_EXTERNAL(render_debug_object_imposter_always, _hs_type_boolean, &render_debug_object_imposter_always);
HS_GLOBAL_EXTERNAL(render_debug_object_imposter_never, _hs_type_boolean, &render_debug_object_imposter_never);
HS_GLOBAL_EXTERNAL(render_debug_instance_imposters, _hs_type_boolean, &render_debug_instance_imposters);
HS_GLOBAL_EXTERNAL(render_debug_instance_imposter_always, _hs_type_boolean, &render_debug_instance_imposter_always);
HS_GLOBAL_EXTERNAL(render_debug_instance_imposter_never, _hs_type_boolean, &render_debug_instance_imposter_never);
HS_GLOBAL_EXTERNAL(render_debug_instance_imposter_hide_rainbows, _hs_type_boolean, &render_debug_instance_imposter_hide_rainbows);
HS_GLOBAL_EXTERNAL(render_debug_enable_imposter_alpha_blend, _hs_type_boolean, &render_debug_enable_imposter_alpha_blend);
HS_GLOBAL_EXTERNAL(build_instance_imposters, _hs_type_boolean, &g_generate_instance_imposters);
HS_GLOBAL_EXTERNAL(render_debug_cinematic_clip, _hs_type_boolean, &render_debug_cinematic_clip);
HS_GLOBAL_EXTERNAL(render_buffer_gamma, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_main.cpp
HS_GLOBAL_EXTERNAL(render_screen_gamma, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_main.cpp
HS_GLOBAL_EXTERNAL(render_buffer_gamma_curve, _hs_type_long_integer, NULL); // $todo g_LUT_control in omaha/rasterizer/rasterizer_main.cpp
HS_GLOBAL_EXTERNAL(render_color_balance_red, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_main.cpp
HS_GLOBAL_EXTERNAL(render_color_balance_green, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_main.cpp
HS_GLOBAL_EXTERNAL(render_color_balance_blue, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_main.cpp
HS_GLOBAL_EXTERNAL(render_black_level_red, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_main.cpp
HS_GLOBAL_EXTERNAL(render_black_level_green, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_main.cpp
HS_GLOBAL_EXTERNAL(render_black_level_blue, _hs_type_real, NULL); // $todo unnamed global in omaha/rasterizer/rasterizer_main.cpp
HS_GLOBAL_EXTERNAL(debug_volume_samples, _hs_type_boolean, NULL); // $todo c_geometry_sampler::debug_volume_sampling in omaha/geometry/geometry_sampling.cpp
HS_GLOBAL_EXTERNAL(decal_create, _hs_type_boolean, &g_decal_create);
HS_GLOBAL_EXTERNAL(decal_frame_advance, _hs_type_boolean, &g_decal_frame_advance);
HS_GLOBAL_EXTERNAL(decal_render, _hs_type_boolean, &g_decal_render);
HS_GLOBAL_EXTERNAL(decal_render_preplaced, _hs_type_boolean, &g_decal_render_preplaced);
HS_GLOBAL_EXTERNAL(decal_render_debug, _hs_type_boolean, &g_decal_render_debug);
HS_GLOBAL_EXTERNAL(decal_render_debug_info, _hs_type_boolean, &g_decal_render_debug_info);
HS_GLOBAL_EXTERNAL(decal_render_latest_debug, _hs_type_boolean, &g_decal_render_latest_debug);
HS_GLOBAL_EXTERNAL(decal_cull, _hs_type_boolean, &g_decal_cull);
HS_GLOBAL_EXTERNAL(decal_fade, _hs_type_boolean, &g_decal_fade);
HS_GLOBAL_EXTERNAL(decal_dump, _hs_type_boolean, &g_decal_dump);
HS_GLOBAL_EXTERNAL(particle_create, _hs_type_boolean, &g_particle_create);
HS_GLOBAL_EXTERNAL(particle_frame_advance, _hs_type_boolean, &g_particle_frame_advance);
HS_GLOBAL_EXTERNAL(particle_render, _hs_type_boolean, &g_particle_submit);
HS_GLOBAL_EXTERNAL(particle_render_debug, _hs_type_boolean, &g_particle_render_debug);
HS_GLOBAL_EXTERNAL(particle_collision_debug, _hs_type_boolean, &g_particle_collision_debug);
HS_GLOBAL_EXTERNAL(particle_collision_debug_priority, _hs_type_boolean, &g_particle_collision_debug_priority);
HS_GLOBAL_EXTERNAL(particle_render_debug_spheres, _hs_type_boolean, &g_particle_render_debug_spheres);
HS_GLOBAL_EXTERNAL(particle_cull, _hs_type_boolean, &g_particle_cull);
HS_GLOBAL_EXTERNAL(particle_dump, _hs_type_boolean, &g_particle_dump);
HS_GLOBAL_EXTERNAL(particle_force_cpu, _hs_type_boolean, &g_particle_force_cpu);
HS_GLOBAL_EXTERNAL(particle_force_gpu, _hs_type_boolean, &g_particle_force_gpu);
HS_GLOBAL_EXTERNAL(effect_priority_cutoff, _hs_type_long_integer, &g_effect_priority_cutoff);
HS_GLOBAL_EXTERNAL(render_debug_effect_text, _hs_type_boolean, &g_render_debug_effect_text);
HS_GLOBAL_EXTERNAL(render_debug_effect_distance_from_camera, _hs_type_boolean, &g_render_debug_effect_distance_from_camera);
HS_GLOBAL_EXTERNAL(render_debug_effect_name, _hs_type_boolean, &g_render_debug_effect_name);
HS_GLOBAL_EXTERNAL(render_debug_effect_active_emitter_counts, _hs_type_boolean, &g_render_debug_effect_emitter_counts);
HS_GLOBAL_EXTERNAL(render_debug_effect_particle_counts, _hs_type_boolean, &g_render_debug_effect_particle_counts);
HS_GLOBAL_EXTERNAL(render_debug_effect_light_volume_counts, _hs_type_boolean, &g_render_debug_effect_light_volume_counts);
HS_GLOBAL_EXTERNAL(render_debug_effect_contrail_counts, _hs_type_boolean, &g_render_debug_effect_contrail_counts);
HS_GLOBAL_EXTERNAL(render_debug_effect_beam_counts, _hs_type_boolean, &g_render_debug_effect_beam_counts);
HS_GLOBAL_EXTERNAL(render_debug_effect_bounding_speres, _hs_type_boolean, &g_render_debug_effect_bounding_spheres);
HS_GLOBAL_EXTERNAL(render_debug_effect_emitter_shape, _hs_type_boolean, &g_render_debug_effect_emitter_shape);
HS_GLOBAL_EXTERNAL(render_debug_effect_toggle_particle_mode, _hs_type_long_integer, &render_debug_effect_toggle_particle_mode);
HS_GLOBAL_EXTERNAL(render_debug_effect_toggle_light_mode, _hs_type_long_integer, &render_debug_effect_toggle_light_mode);
HS_GLOBAL_EXTERNAL(render_debug_effect_toggle_contrail_mode, _hs_type_long_integer, &render_debug_effect_toggle_contrail_mode);
HS_GLOBAL_EXTERNAL(render_debug_effect_toggle_beam_mode, _hs_type_long_integer, &render_debug_effect_toggle_beam_mode);
HS_GLOBAL_EXTERNAL(weather_occlusion_max_height, _hs_type_real, &g_max_weather_occlusion_height);
HS_GLOBAL_EXTERNAL(render_debug_viewport_scale, _hs_type_real, &render_debug_viewport_scale);
HS_GLOBAL_EXTERNAL(render_debug_light_probes, _hs_type_long_integer, NULL); // $todo c_lighting_interface::m_render_debug_lightprobes in omaha/render/lighting_interface.cpp
HS_GLOBAL_EXTERNAL(effect_property_culling, _hs_type_boolean, &g_effect_property_culling);
HS_GLOBAL_EXTERNAL(contrail_create, _hs_type_boolean, &g_contrail_create);
HS_GLOBAL_EXTERNAL(contrail_pulse, _hs_type_boolean, &g_contrail_pulse);
HS_GLOBAL_EXTERNAL(contrail_frame_advance, _hs_type_boolean, &g_contrail_frame_advance);
HS_GLOBAL_EXTERNAL(contrail_submit, _hs_type_boolean, &g_contrail_submit);
HS_GLOBAL_EXTERNAL(contrail_dump, _hs_type_boolean, &g_contrail_dump);
HS_GLOBAL_EXTERNAL(light_volume_create, _hs_type_boolean, &g_light_volume_create);
HS_GLOBAL_EXTERNAL(light_volume_frame_advance, _hs_type_boolean, &g_light_volume_frame_advance);
HS_GLOBAL_EXTERNAL(light_volume_submit, _hs_type_boolean, &g_light_volume_submit);
HS_GLOBAL_EXTERNAL(light_volume_dump, _hs_type_boolean, &g_light_volume_dump);
HS_GLOBAL_EXTERNAL(beam_create, _hs_type_boolean, &g_beam_create);
HS_GLOBAL_EXTERNAL(beam_frame_advance, _hs_type_boolean, &g_beam_frame_advance);
HS_GLOBAL_EXTERNAL(beam_submit, _hs_type_boolean, &g_beam_submit);
HS_GLOBAL_EXTERNAL(beam_dump, _hs_type_boolean, &g_beam_dump);
HS_GLOBAL_EXTERNAL(debug_pvs, _hs_type_boolean, &debug_pvs);
HS_GLOBAL_EXTERNAL(debug_pvs_render_all, _hs_type_boolean, &debug_pvs_render_all);
HS_GLOBAL_EXTERNAL(debug_pvs_activation, _hs_type_boolean, &debug_pvs_activation);
HS_GLOBAL_EXTERNAL(pvs_building_disabled, _hs_type_boolean, &g_pvs_building_disabled);
HS_GLOBAL_EXTERNAL(debug_pvs_editor_mode, _hs_type_boolean, &debug_pvs_editor_mode);
HS_GLOBAL_EXTERNAL(render_debug_full_bsp, _hs_type_boolean, &render_debug_full_bsp);
HS_GLOBAL_EXTERNAL(render_default_lighting, _hs_type_boolean, &render_default_lighting);
HS_GLOBAL_EXTERNAL(render_debug_analytical_lightmap_light_enabled, _hs_type_boolean, &render_debug_analytical_lightmap_light_enabled);
HS_GLOBAL_EXTERNAL(render_debug_vmf_lightmap_light_enabled, _hs_type_boolean, &render_debug_vmf_lightmap_light_enabled);
HS_GLOBAL_EXTERNAL(render_debug_bounce_light_enabled, _hs_type_boolean, &render_debug_bounce_light_enabled);
HS_GLOBAL_EXTERNAL(visibility_debug_portals_2d, _hs_type_boolean, &visibility_debug_portals_2d);
HS_GLOBAL_EXTERNAL(visibility_debug_portals_2d_verbose, _hs_type_boolean, &visibility_debug_portals_2d_verbose);
HS_GLOBAL_EXTERNAL(visibility_debug_portals_3d, _hs_type_boolean, &visibility_debug_portals_3d);
HS_GLOBAL_EXTERNAL(visibility_debug_visible_cluster_portals_3d, _hs_type_boolean, &visibility_debug_visible_cluster_portals_3d);
HS_GLOBAL_EXTERNAL(visibility_debug_all_portals_3d, _hs_type_boolean, &visibility_debug_all_portals_3d);
HS_GLOBAL_EXTERNAL(visibility_disable_conditional_portals, _hs_type_boolean, &visibility_disable_conditional_portals);
HS_GLOBAL_EXTERNAL(visibility_debug_visible_clusters, _hs_type_boolean, &visibility_debug_visible_clusters);
HS_GLOBAL_EXTERNAL(visibility_debug_portals_structure_bsp_index, _hs_type_long_integer, &visibility_debug_portals_structure_bsp_index);
HS_GLOBAL_EXTERNAL(visibility_debug_portals_cluster_index, _hs_type_long_integer, &visibility_debug_portals_cluster_index);
HS_GLOBAL_EXTERNAL(visibility_debug_select_bsp_instance_visible, _hs_type_boolean, &visibility_debug_select_bsp_instance_visible);
HS_GLOBAL_EXTERNAL(visibility_debug_select_bsp_instance_bsp_index, _hs_type_long_integer, &visibility_debug_select_bsp_instance_bsp_index);
HS_GLOBAL_EXTERNAL(visibility_debug_select_bsp_instance_index, _hs_type_long_integer, &visibility_debug_select_bsp_instance_index);
HS_GLOBAL_EXTERNAL(visibility_enable_occlusion, _hs_type_boolean, &visibility_enable_occlusion);
HS_GLOBAL_EXTERNAL(visibility_enable_multithreading, _hs_type_boolean, &visibility_enable_multithreading);
HS_GLOBAL_EXTERNAL(error_geometry_draw_names, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(error_geometry_tangent_space, _hs_type_long_integer, NULL);
HS_GLOBAL_EXTERNAL(error_geometry_lightmap_lights, _hs_type_long_integer, NULL);
HS_GLOBAL_EXTERNAL(debug_objects, _hs_type_boolean, &debug_objects);
HS_GLOBAL_EXTERNAL(debug_objects_position_velocity, _hs_type_boolean, &debug_objects_position_velocity);
HS_GLOBAL_EXTERNAL(debug_objects_origin, _hs_type_boolean, &debug_objects_origin);
HS_GLOBAL_EXTERNAL(debug_objects_root_node, _hs_type_boolean, &debug_objects_root_node);
HS_GLOBAL_EXTERNAL(debug_objects_bounding_spheres, _hs_type_boolean, &debug_objects_bounding_spheres);
HS_GLOBAL_EXTERNAL(debug_objects_attached_aabbs, _hs_type_boolean, &debug_objects_attached_aabbs);
HS_GLOBAL_EXTERNAL(debug_objects_light_overlaps, _hs_type_boolean, &debug_objects_light_overlaps);
HS_GLOBAL_EXTERNAL(debug_objects_attached_bounding_spheres, _hs_type_boolean, &debug_objects_attached_bounding_spheres);
HS_GLOBAL_EXTERNAL(debug_objects_dynamic_render_bounding_spheres, _hs_type_boolean, &debug_objects_dynamic_render_bounding_spheres);
HS_GLOBAL_EXTERNAL(debug_objects_render_models, _hs_type_boolean, &debug_objects_render_models);
HS_GLOBAL_EXTERNAL(debug_objects_collision_models, _hs_type_boolean, &debug_objects_collision_models);
HS_GLOBAL_EXTERNAL(debug_objects_cookie_cutters, _hs_type_boolean, &debug_objects_cookie_cutters);
HS_GLOBAL_EXTERNAL(debug_objects_early_movers, _hs_type_boolean, &debug_objects_early_movers);
HS_GLOBAL_EXTERNAL(debug_objects_contact_points, _hs_type_boolean, &debug_objects_contact_points);
HS_GLOBAL_EXTERNAL(debug_objects_constraints, _hs_type_boolean, &debug_objects_constraints);
HS_GLOBAL_EXTERNAL(debug_objects_vehicle_physics, _hs_type_boolean, &debug_objects_vehicle_physics);
HS_GLOBAL_EXTERNAL(debug_objects_vehicle_effects, _hs_type_boolean, &debug_objects_vehicle_effects);
HS_GLOBAL_EXTERNAL(debug_objects_vehicle_engines, _hs_type_boolean, &debug_objects_vehicle_engines);
HS_GLOBAL_EXTERNAL(debug_objects_jetwash, _hs_type_boolean, &debug_objects_jetwash);
HS_GLOBAL_EXTERNAL(debug_objects_mass, _hs_type_boolean, &debug_objects_mass);
HS_GLOBAL_EXTERNAL(debug_objects_size, _hs_type_boolean, &debug_objects_size);
HS_GLOBAL_EXTERNAL(debug_objects_speed, _hs_type_boolean, &debug_objects_speed);
HS_GLOBAL_EXTERNAL(debug_objects_havok_group, _hs_type_boolean, &debug_objects_havok_group);
HS_GLOBAL_EXTERNAL(debug_objects_physics_models, _hs_type_boolean, &debug_objects_physics_models);
HS_GLOBAL_EXTERNAL(debug_objects_expensive_physics, _hs_type_boolean, &debug_objects_expensive_physics);
HS_GLOBAL_EXTERNAL(debug_objects_water_physics, _hs_type_boolean, &debug_objects_water_physics);
HS_GLOBAL_EXTERNAL(water_physics_velocity_minimum, _hs_type_real, &water_physics_velocity_minimum);
HS_GLOBAL_EXTERNAL(water_physics_velocity_maximum, _hs_type_real, &water_physics_velocity_maximum);
HS_GLOBAL_EXTERNAL(debug_objects_names, _hs_type_boolean, &debug_objects_names);
HS_GLOBAL_EXTERNAL(debug_objects_collision_hierarchy, _hs_type_boolean, &debug_objects_collision_hierarchy);
HS_GLOBAL_EXTERNAL(debug_objects_names_full, _hs_type_boolean, &debug_objects_names_full);
HS_GLOBAL_EXTERNAL(debug_objects_indices, _hs_type_boolean, &debug_objects_indices);
HS_GLOBAL_EXTERNAL(debug_objects_indices_decimal, _hs_type_boolean, &debug_objects_indices_decimal);
HS_GLOBAL_EXTERNAL(debug_objects_functions, _hs_type_boolean, &debug_objects_functions);
HS_GLOBAL_EXTERNAL(debug_objects_functions_all, _hs_type_boolean, &debug_objects_functions_all);
HS_GLOBAL_EXTERNAL(debug_objects_model_targets, _hs_type_boolean, &debug_objects_model_targets);
HS_GLOBAL_EXTERNAL(debug_objects_pathfinding, _hs_type_boolean, &debug_objects_pathfinding);
HS_GLOBAL_EXTERNAL(debug_objects_node_bounds, _hs_type_boolean, &debug_objects_node_bounds);
HS_GLOBAL_EXTERNAL(debug_objects_unit_vectors, _hs_type_boolean, &debug_objects_unit_vectors);
HS_GLOBAL_EXTERNAL(debug_objects_unit_boost, _hs_type_boolean, &debug_objects_unit_boost);
HS_GLOBAL_EXTERNAL(debug_objects_unit_seats, _hs_type_boolean, &debug_objects_unit_seats);
HS_GLOBAL_EXTERNAL(debug_objects_unit_mouth_apeture, _hs_type_boolean, &debug_objects_unit_mouth_apeture);
HS_GLOBAL_EXTERNAL(debug_objects_unit_firing, _hs_type_boolean, &debug_objects_unit_firing);
HS_GLOBAL_EXTERNAL(debug_objects_unit_lipsync, _hs_type_boolean, &debug_objects_unit_lipsync);
HS_GLOBAL_EXTERNAL(debug_objects_unit_lipsync_verbose, _hs_type_boolean, &debug_objects_unit_lipsync_verbose);
HS_GLOBAL_EXTERNAL(debug_objects_unit_emotion, _hs_type_boolean, &debug_objects_unit_emotion);
HS_GLOBAL_EXTERNAL(debug_objects_unit_acceleration, _hs_type_boolean, &debug_objects_unit_acceleration);
HS_GLOBAL_EXTERNAL(debug_objects_unit_camera, _hs_type_boolean, &debug_objects_unit_camera);
HS_GLOBAL_EXTERNAL(debug_objects_biped_autoaim_pills, _hs_type_boolean, &debug_objects_biped_autoaim_pills);
HS_GLOBAL_EXTERNAL(debug_objects_physics_control_node, _hs_type_boolean, &debug_objects_physics_control_node);
HS_GLOBAL_EXTERNAL(debug_objects_ground_plane, _hs_type_boolean, &debug_objects_ground_plane);
HS_GLOBAL_EXTERNAL(debug_objects_movement_mode, _hs_type_boolean, &debug_objects_movement_mode);
HS_GLOBAL_EXTERNAL(debug_objects_unit_pathfinding_surface, _hs_type_boolean, &debug_objects_unit_pathfinding_surface);
HS_GLOBAL_EXTERNAL(debug_objects_devices, _hs_type_boolean, &debug_objects_devices);
HS_GLOBAL_EXTERNAL(debug_objects_machines, _hs_type_boolean, &debug_objects_machines);
HS_GLOBAL_EXTERNAL(debug_objects_garbage, _hs_type_boolean, &debug_objects_garbage);
HS_GLOBAL_EXTERNAL(debug_objects_type_mask, _hs_type_long_integer, &debug_objects_type_mask);
HS_GLOBAL_EXTERNAL(debug_objects_sound_spheres, _hs_type_boolean, &debug_objects_sound_spheres);
HS_GLOBAL_EXTERNAL(debug_objects_active_nodes, _hs_type_boolean, &debug_objects_active_nodes);
HS_GLOBAL_EXTERNAL(debug_objects_unit_soft_ping_damage_regions, _hs_type_boolean, &debug_objects_unit_soft_ping_damage_regions);
HS_GLOBAL_EXTERNAL(debug_objects_animation_times, _hs_type_boolean, &debug_objects_animation_times);
HS_GLOBAL_EXTERNAL(debug_objects_animation, _hs_type_boolean, &debug_objects_animation);
HS_GLOBAL_EXTERNAL(debug_objects_spawn_timers, _hs_type_boolean, &debug_objects_spawn_timers);
HS_GLOBAL_EXTERNAL(debug_objects_freeze_ragdolls, _hs_type_boolean, &debug_objects_freeze_ragdolls);
HS_GLOBAL_EXTERNAL(debug_objects_disable_relaxation, _hs_type_boolean, &debug_objects_disable_relaxation);
HS_GLOBAL_EXTERNAL(debug_objects_sentinel_physics_ignore_lag, _hs_type_boolean, &debug_objects_sentinel_physics_ignore_lag);
HS_GLOBAL_EXTERNAL(debug_objects_ignore_node_masks, _hs_type_boolean, &debug_objects_ignore_node_masks);
HS_GLOBAL_EXTERNAL(objects_move_multithreading_enabled, _hs_type_boolean, &objects_move_multithreading_enabled);
HS_GLOBAL_EXTERNAL(objects_compute_node_orientation_multithreading_enabled, _hs_type_boolean, &objects_compute_node_orientation_multithreading_enabled);
HS_GLOBAL_EXTERNAL(objects_assert_on_job_inconsistancy, _hs_type_boolean, &objects_assert_on_job_inconsistancy);
HS_GLOBAL_EXTERNAL(debug_objects_force_awake, _hs_type_boolean, &debug_objects_force_awake);
HS_GLOBAL_EXTERNAL(debug_objects_disable_node_animation, _hs_type_boolean, &debug_objects_disable_node_animation);
HS_GLOBAL_EXTERNAL(debug_objects_dump_memory_stats, _hs_type_boolean, &debug_objects_dump_memory_stats);
HS_GLOBAL_EXTERNAL(debug_objects_object, _hs_type_object, &debug_object_index);
HS_GLOBAL_EXTERNAL(debug_objects_by_index, _hs_type_long_integer, &debug_object_index);
HS_GLOBAL_EXTERNAL(debug_objects_player_only, _hs_type_boolean, &debug_objects_player_only);
HS_GLOBAL_EXTERNAL(debug_objects_vehicle_suspension, _hs_type_boolean, &g_debug_objects_vehicle_suspensions);
HS_GLOBAL_EXTERNAL(debug_objects_skeletons, _hs_type_boolean, &debug_objects_skeletons);
HS_GLOBAL_EXTERNAL(debug_objects_cluster_counts, _hs_type_boolean, &debug_objects_cluster_counts);
HS_GLOBAL_EXTERNAL(debug_objects_cluster_count_threshold, _hs_type_long_integer, &debug_objects_cluster_count_threshold);
HS_GLOBAL_EXTERNAL(debug_objects_networking, _hs_type_boolean, &debug_objects_networking);
HS_GLOBAL_EXTERNAL(debug_objects_animation_pose_channel, _hs_type_long_integer, &debug_objects_animation_pose_channel);
HS_GLOBAL_EXTERNAL(render_model_nodes, _hs_type_boolean, &debug_render_model_nodes);
HS_GLOBAL_EXTERNAL(render_model_point_counts, _hs_type_boolean, &debug_render_model_point_counts);
HS_GLOBAL_EXTERNAL(render_model_vertex_counts, _hs_type_boolean, &debug_render_model_vertex_counts);
HS_GLOBAL_EXTERNAL(render_model_names, _hs_type_boolean, &debug_render_model_names);
HS_GLOBAL_EXTERNAL(render_model_triangle_counts, _hs_type_boolean, &debug_render_model_triangle_counts);
HS_GLOBAL_EXTERNAL(render_model_collision_vertex_counts, _hs_type_boolean, &debug_render_model_collision_vertex_counts);
HS_GLOBAL_EXTERNAL(render_model_collision_surface_counts, _hs_type_boolean, &debug_render_model_collision_surface_counts);
HS_GLOBAL_EXTERNAL(render_model_texture_usage, _hs_type_boolean, &debug_render_model_texture_usage);
HS_GLOBAL_EXTERNAL(render_model_geometry_usage, _hs_type_boolean, &debug_render_model_geometry_usage);
HS_GLOBAL_EXTERNAL(render_model_cost, _hs_type_boolean, &debug_render_model_all_costs);
HS_GLOBAL_EXTERNAL(render_model_markers, _hs_type_boolean, &debug_render_model_markers);
HS_GLOBAL_EXTERNAL(render_model_no_geometry, _hs_type_boolean, &debug_render_model_no_geometry);
HS_GLOBAL_EXTERNAL(render_model_skinning_disable, _hs_type_boolean, &debug_render_model_skinning_disable);
HS_GLOBAL_EXTERNAL(debug_weapons, _hs_type_boolean, &debug_weapons);
HS_GLOBAL_EXTERNAL(debug_weapons_triggers, _hs_type_boolean, &debug_weapons_triggers);
HS_GLOBAL_EXTERNAL(debug_weapons_barrels, _hs_type_boolean, &debug_weapons_barrels);
HS_GLOBAL_EXTERNAL(debug_weapons_magazines, _hs_type_boolean, &debug_weapons_magazines);
HS_GLOBAL_EXTERNAL(debug_weapons_primary, _hs_type_boolean, &debug_weapons_primary);
HS_GLOBAL_EXTERNAL(debug_weapons_secondary, _hs_type_boolean, &debug_weapons_secondary);
HS_GLOBAL_EXTERNAL(debug_damage, _hs_type_boolean, &debug_damage);
HS_GLOBAL_EXTERNAL(debug_player_damage, _hs_type_boolean, &debug_player_damage);
HS_GLOBAL_EXTERNAL(debug_damage_verbose, _hs_type_boolean, &debug_damage_verbose);
HS_GLOBAL_EXTERNAL(debug_damage_radius, _hs_type_boolean, &debug_damage_radius);
HS_GLOBAL_EXTERNAL(debug_damage_transfer, _hs_type_boolean, &debug_damage_transfer);
HS_GLOBAL_EXTERNAL(debug_damage_acceleration, _hs_type_boolean, &debug_damage_acceleration);
HS_GLOBAL_EXTERNAL(debug_damage_response, _hs_type_boolean, &debug_damage_response);
HS_GLOBAL_EXTERNAL(debug_damage_aoe, _hs_type_boolean, &debug_damage_aoe);
HS_GLOBAL_EXTERNAL(debug_damage_armor, _hs_type_boolean, &debug_damage_armor);
HS_GLOBAL_EXTERNAL(debug_damage_material, _hs_type_boolean, &debug_damage_material);
HS_GLOBAL_EXTERNAL(debug_damage_networking, _hs_type_boolean, &debug_damage_networking);
HS_GLOBAL_EXTERNAL(debug_damage_filter_output, _hs_type_boolean, &debug_damage_filter_output);
HS_GLOBAL_EXTERNAL(debug_damage_large_font, _hs_type_boolean, &debug_damage_large_font);
HS_GLOBAL_EXTERNAL(debug_damage_player_inflicted_recent, _hs_type_boolean, &debug_damage_player_inflicted_recent);
HS_GLOBAL_EXTERNAL(debug_damage_player_inflicted_duration, _hs_type_real, &debug_damage_player_inflicted_duration);
HS_GLOBAL_EXTERNAL(hs_verbose, _hs_type_boolean, &hs_verbose);
HS_GLOBAL_EXTERNAL(breakpoints_enabled, _hs_type_boolean, &breakpoints_enabled);
HS_GLOBAL_EXTERNAL(debug_trigger_volumes, _hs_type_boolean, &debug_trigger_volumes);
HS_GLOBAL_EXTERNAL(debug_trigger_volume_triangulation, _hs_type_boolean, &debug_trigger_volume_triangulation);
HS_GLOBAL_EXTERNAL(debug_point_physics, _hs_type_boolean, &debug_point_physics);
HS_GLOBAL_EXTERNAL(water_physics_debug, _hs_type_boolean, &water_physics_debug);
HS_GLOBAL_EXTERNAL(collision_debug, _hs_type_boolean, &collision_debug);
HS_GLOBAL_EXTERNAL(collision_debug_attached, _hs_type_boolean, &collision_debug_attached);
HS_GLOBAL_EXTERNAL(collision_debug_water_proxy, _hs_type_boolean, &collision_debug_water_proxy);
HS_GLOBAL_EXTERNAL(collision_debug_spray, _hs_type_boolean, &collision_debug_spray);
HS_GLOBAL_EXTERNAL(collision_debug_objects_in_sphere, _hs_type_boolean, &collision_debug_objects_in_sphere);
HS_GLOBAL_EXTERNAL(collision_debug_objects_in_sphere_attached, _hs_type_boolean, &collision_debug_objects_in_sphere_attached);
HS_GLOBAL_EXTERNAL(collision_debug_features, _hs_type_boolean, &collision_debug_features);
HS_GLOBAL_EXTERNAL(collision_debug_phantom_bsp, _hs_type_boolean, &collision_debug_phantom_bsp);
HS_GLOBAL_EXTERNAL(collision_debug_lightmaps, _hs_type_boolean, &collision_debug_lightmaps);
HS_GLOBAL_EXTERNAL(collision_debug_geometry_sampling, _hs_type_boolean, &collision_debug_geometry_sampling);
HS_GLOBAL_EXTERNAL(collision_debug_print_position, _hs_type_boolean, &collision_debug_print_position);
HS_GLOBAL_EXTERNAL(collision_kd_tree_exhaustive_debugging_enabled, _hs_type_boolean, &collision_kd_tree_exhaustive_debugging_enabled);
HS_GLOBAL_EXTERNAL(collision_kd_tree_debug, _hs_type_boolean, &collision_kd_tree_debug);
HS_GLOBAL_EXTERNAL(collision_kd_tree_minimum_radius, _hs_type_real, &collision_kd_tree_minimum_radius);
HS_GLOBAL_EXTERNAL(collision_kd_tree_maximum_depth, _hs_type_long_integer, &collision_kd_tree_maximum_depth);
HS_GLOBAL_EXTERNAL(collision_debug_flags, _hs_type_long_integer, &collision_debug_flags);
HS_GLOBAL_EXTERNAL(collision_debug_flag_structure, _hs_type_boolean, &collision_debug_flag_structure);
HS_GLOBAL_EXTERNAL(collision_debug_flag_water, _hs_type_boolean, &collision_debug_flag_water);
HS_GLOBAL_EXTERNAL(collision_debug_flag_instanced_geometry, _hs_type_boolean, &collision_debug_flag_instanced_geometry);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects, _hs_type_boolean, &collision_debug_flag_objects);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_bipeds, _hs_type_boolean, &collision_debug_flag_objects_bipeds);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_giants, _hs_type_boolean, &collision_debug_flag_objects_giants);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_effect_scenery, _hs_type_boolean, &collision_debug_flag_objects_effect_scenery);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_vehicles, _hs_type_boolean, &collision_debug_flag_objects_vehicles);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_weapons, _hs_type_boolean, &collision_debug_flag_objects_weapons);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_equipment, _hs_type_boolean, &collision_debug_flag_objects_equipment);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_terminals, _hs_type_boolean, &collision_debug_flag_objects_terminals);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_projectiles, _hs_type_boolean, &collision_debug_flag_objects_projectiles);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_scenery, _hs_type_boolean, &collision_debug_flag_objects_scenery);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_machines, _hs_type_boolean, &collision_debug_flag_objects_machines);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_controls, _hs_type_boolean, &collision_debug_flag_objects_controls);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_sound_scenery, _hs_type_boolean, &collision_debug_flag_objects_sound_scenery);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_crates, _hs_type_boolean, &collision_debug_flag_objects_crates);
HS_GLOBAL_EXTERNAL(collision_debug_flag_objects_creatures, _hs_type_boolean, &collision_debug_flag_objects_creatures);
HS_GLOBAL_EXTERNAL(collision_debug_flag_ignore_child_objects, _hs_type_boolean, &collision_debug_flag_ignore_child_objects);
HS_GLOBAL_EXTERNAL(collision_debug_flag_ignore_nonpathfindable_objects, _hs_type_boolean, &collision_debug_flag_ignore_nonpathfindable_objects);
HS_GLOBAL_EXTERNAL(collision_debug_flag_ignore_cinematic_objects, _hs_type_boolean, &collision_debug_flag_ignore_cinematic_objects);
HS_GLOBAL_EXTERNAL(collision_debug_flag_ignore_dead_bipeds, _hs_type_boolean, &collision_debug_flag_ignore_dead_bipeds);
HS_GLOBAL_EXTERNAL(collision_debug_flag_ignore_passthrough_bipeds, _hs_type_boolean, &collision_debug_flag_ignore_passthrough_bipeds);
HS_GLOBAL_EXTERNAL(collision_debug_flag_front_facing_surfaces, _hs_type_boolean, &collision_debug_flag_front_facing_surfaces);
HS_GLOBAL_EXTERNAL(collision_debug_flag_back_facing_surfaces, _hs_type_boolean, &collision_debug_flag_back_facing_surfaces);
HS_GLOBAL_EXTERNAL(collision_debug_flag_ignore_two_sided_surfaces, _hs_type_boolean, &collision_debug_flag_ignore_two_sided_surfaces);
HS_GLOBAL_EXTERNAL(collision_debug_flag_ignore_invisible_surfaces, _hs_type_boolean, &collision_debug_flag_ignore_invisible_surfaces);
HS_GLOBAL_EXTERNAL(collision_debug_flag_ignore_breakable_surfaces, _hs_type_boolean, &collision_debug_flag_ignore_breakable_surfaces);
HS_GLOBAL_EXTERNAL(collision_debug_flag_allow_early_out, _hs_type_boolean, &collision_debug_flag_allow_early_out);
HS_GLOBAL_EXTERNAL(collision_debug_flag_try_to_keep_location_valid, _hs_type_boolean, &collision_debug_flag_try_to_keep_location_valid);
HS_GLOBAL_EXTERNAL(collision_debug_repeat, _hs_type_boolean, &collision_debug_repeat);
HS_GLOBAL_EXTERNAL(collision_debug_point_x, _hs_type_real, NULL); // $todo collision_debug_point in omaha/physics/collision_debug.cpp
HS_GLOBAL_EXTERNAL(collision_debug_point_y, _hs_type_real, NULL); // $todo unnamed global in omaha/physics/collision_debug.cpp
HS_GLOBAL_EXTERNAL(collision_debug_point_z, _hs_type_real, NULL); // $todo unnamed global in omaha/physics/collision_debug.cpp
HS_GLOBAL_EXTERNAL(collision_debug_vector_i, _hs_type_real, NULL); // $todo collision_debug_vector in omaha/physics/collision_debug.cpp
HS_GLOBAL_EXTERNAL(collision_debug_vector_j, _hs_type_real, NULL); // $todo unnamed global in omaha/physics/collision_debug.cpp
HS_GLOBAL_EXTERNAL(collision_debug_vector_k, _hs_type_real, NULL); // $todo unnamed global in omaha/physics/collision_debug.cpp
HS_GLOBAL_EXTERNAL(collision_debug_length, _hs_type_real, &collision_debug_length);
HS_GLOBAL_EXTERNAL(collision_debug_width, _hs_type_real, &collision_debug_width);
HS_GLOBAL_EXTERNAL(collision_debug_height, _hs_type_real, &collision_debug_height);
HS_GLOBAL_EXTERNAL(collision_debug_ignore_object_index, _hs_type_long_integer, &collision_debug_ignore_object_index);
HS_GLOBAL_EXTERNAL(collision_debug_fill_face, _hs_type_boolean, &collision_debug_fill_face);
HS_GLOBAL_EXTERNAL(debug_obstacle_path, _hs_type_boolean, &debug_obstacle_path);
HS_GLOBAL_EXTERNAL(debug_obstacle_path_on_failure, _hs_type_boolean, &debug_obstacle_path_on_failure);
HS_GLOBAL_EXTERNAL(debug_obstacle_path_start_point_x, _hs_type_real, NULL); // $todo debug_obstacle_path_start_point in omaha/ai/path_obstacle_avoidance.cpp
HS_GLOBAL_EXTERNAL(debug_obstacle_path_start_point_y, _hs_type_real, NULL); // $todo unnamed global in omaha/ai/path_obstacle_avoidance.cpp
HS_GLOBAL_EXTERNAL(debug_obstacle_path_goal_point_x, _hs_type_real, NULL); // $todo debug_obstacle_path_goal_point in omaha/ai/path_obstacle_avoidance.cpp
HS_GLOBAL_EXTERNAL(debug_obstacle_path_goal_point_y, _hs_type_real, NULL); // $todo unnamed global in omaha/ai/path_obstacle_avoidance.cpp
HS_GLOBAL_EXTERNAL(suppress_pathfinding_generation, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(enable_pathfinding_generation_xbox, _hs_type_boolean, &g_xbox_enable_pathfinding_generation);
HS_GLOBAL_EXTERNAL(ai_generate_flood_sector_wrl, _hs_type_boolean, &g_generate_flood_sector_wrl);
HS_GLOBAL_EXTERNAL(ai_pathfinding_generate_stats, _hs_type_boolean, &g_pathfinding_generation_stats);
HS_GLOBAL_EXTERNAL(ai_pathfinding_use_exclusion, _hs_type_boolean, &g_use_sector_exclusion);
HS_GLOBAL_EXTERNAL(ai_pathfinding_no_outlines_on_poopie_cutters, _hs_type_boolean, &g_pathfinding_generation_no_outlines_on_poopie_cutters);
HS_GLOBAL_EXTERNAL(debug_zone_set_critical_portals, _hs_type_boolean, &debug_zone_set_critical_portals);
HS_GLOBAL_EXTERNAL(debug_camera, _hs_type_boolean, &debug_camera);
HS_GLOBAL_EXTERNAL(debug_tangent_space, _hs_type_boolean, &debug_tangent_space);
HS_GLOBAL_EXTERNAL(debug_player, _hs_type_boolean, &debug_player);
HS_GLOBAL_EXTERNAL(debug_player_control_autoaim_always_active, _hs_type_boolean, &debug_player_control_autoaim_always_active);
HS_GLOBAL_EXTERNAL(debug_structure, _hs_type_boolean, &debug_structure);
HS_GLOBAL_EXTERNAL(debug_structure_occlude, _hs_type_boolean, &debug_structure_occlude);
HS_GLOBAL_EXTERNAL(debug_structure_complexity, _hs_type_boolean, &debug_structure_complexity);
HS_GLOBAL_EXTERNAL(debug_structure_water, _hs_type_boolean, &debug_structure_water);
HS_GLOBAL_EXTERNAL(debug_structure_invisible, _hs_type_boolean, &debug_structure_invisible);
HS_GLOBAL_EXTERNAL(debug_structure_cluster_skies, _hs_type_boolean, &debug_structure_cluster_skies);
HS_GLOBAL_EXTERNAL(debug_structure_slip_surfaces, _hs_type_boolean, &debug_structure_slip_surfaces);
HS_GLOBAL_EXTERNAL(debug_structure_soft_ceilings, _hs_type_boolean, &debug_structure_soft_ceilings);
HS_GLOBAL_EXTERNAL(debug_structure_soft_ceilings_biped, _hs_type_boolean, &debug_structure_soft_ceilings_biped);
HS_GLOBAL_EXTERNAL(debug_structure_soft_ceilings_vehicle, _hs_type_boolean, &debug_structure_soft_ceilings_vehicle);
HS_GLOBAL_EXTERNAL(debug_structure_soft_ceilings_huge_vehicle, _hs_type_boolean, &debug_structure_soft_ceilings_huge_vehicle);
HS_GLOBAL_EXTERNAL(debug_structure_soft_ceilings_camera, _hs_type_boolean, &debug_structure_soft_ceilings_camera);
HS_GLOBAL_EXTERNAL(debug_structure_soft_ceilings_test_observer, _hs_type_boolean, &debug_structure_soft_ceilings_test_observer);
HS_GLOBAL_EXTERNAL(soft_ceilings_disable, _hs_type_boolean, &soft_ceilings_disable);
HS_GLOBAL_EXTERNAL(debug_structure_soft_kill, _hs_type_boolean, &debug_structure_soft_kill);
HS_GLOBAL_EXTERNAL(debug_structure_cookie_cutters, _hs_type_boolean, &debug_structure_cookie_cutters);
HS_GLOBAL_EXTERNAL(debug_structure_seam_edges, _hs_type_boolean, &debug_structure_seam_edges);
HS_GLOBAL_EXTERNAL(debug_structure_seams, _hs_type_boolean, &debug_structure_seams);
HS_GLOBAL_EXTERNAL(debug_structure_seam_triangles, _hs_type_boolean, &debug_structure_seam_triangles);
HS_GLOBAL_EXTERNAL(debug_structure_seam_index, _hs_type_long_integer, &debug_structure_seam_index);
HS_GLOBAL_EXTERNAL(debug_structure_seam_triangles_status, _hs_type_boolean, &debug_structure_seam_triangles_status);
HS_GLOBAL_EXTERNAL(debug_structure_seam_identical_instances, _hs_type_boolean, &debug_structure_seam_identical_instances);
HS_GLOBAL_EXTERNAL(debug_structure_automatic, _hs_type_boolean, &debug_structure_automatic);
HS_GLOBAL_EXTERNAL(debug_structure_unique_colors, _hs_type_boolean, &debug_structure_unique_colors);
HS_GLOBAL_EXTERNAL(debug_instanced_geometry, _hs_type_boolean, &debug_instanced_geometry);
HS_GLOBAL_EXTERNAL(debug_instanced_geometry_bounding_spheres, _hs_type_boolean, &debug_instanced_geometry_bounding_spheres);
HS_GLOBAL_EXTERNAL(debug_instanced_geometry_names, _hs_type_boolean, &debug_instanced_geometry_names);
HS_GLOBAL_EXTERNAL(debug_instanced_geometry_vertex_counts, _hs_type_boolean, &debug_instanced_geometry_vertex_counts);
HS_GLOBAL_EXTERNAL(debug_instanced_geometry_collision_geometry, _hs_type_boolean, &debug_instanced_geometry_collision_geometry);
HS_GLOBAL_EXTERNAL(debug_instanced_geometry_cookie_cutters, _hs_type_boolean, &debug_instanced_geometry_cookie_cutters);
HS_GLOBAL_EXTERNAL(debug_instanced_geometry_physics, _hs_type_boolean, &debug_instanced_geometry_physics);
HS_GLOBAL_EXTERNAL(debug_instanced_geometry_physics_memory, _hs_type_boolean, &debug_instanced_geometry_physics_memory);
HS_GLOBAL_EXTERNAL(debug_instanced_geometry_physics_memory_threshold, _hs_type_long_integer, &debug_instanced_geometry_physics_memory_threshold);
HS_GLOBAL_EXTERNAL(debug_structure_surface_references, _hs_type_boolean, &debug_structure_surface_references);
HS_GLOBAL_EXTERNAL(debug_structure_markers, _hs_type_boolean, &debug_structure_markers);
HS_GLOBAL_EXTERNAL(debug_bsp, _hs_type_boolean, &debug_bsp);
HS_GLOBAL_EXTERNAL(debug_kd, _hs_type_boolean, &debug_kd);
HS_GLOBAL_EXTERNAL(debug_plane_index, _hs_type_long_integer, &debug_plane_index);
HS_GLOBAL_EXTERNAL(debug_surface_index, _hs_type_long_integer, &debug_surface_index);
HS_GLOBAL_EXTERNAL(debug_input, _hs_type_boolean, &debug_input);
HS_GLOBAL_EXTERNAL(debug_leaf0_index, _hs_type_long_integer, &debug_leaf0_index);
HS_GLOBAL_EXTERNAL(debug_leaf1_index, _hs_type_long_integer, &debug_leaf1_index);
HS_GLOBAL_EXTERNAL(debug_leaf_connection_index, _hs_type_long_integer, &debug_leaf_connection_index);
HS_GLOBAL_EXTERNAL(debug_cluster_index, _hs_type_long_integer, &debug_cluster_index);
HS_GLOBAL_EXTERNAL(debug_first_person_weapons, _hs_type_boolean, &debug_first_person_weapons);
HS_GLOBAL_EXTERNAL(debug_first_person_models, _hs_type_boolean, &debug_first_person_models);
HS_GLOBAL_EXTERNAL(breakable_surfaces, _hs_type_boolean, &breakable_surface_effect_enabled);
HS_GLOBAL_EXTERNAL(lightmap_light_preview_mode, _hs_type_boolean, &lightmap_light_preview_mode);
HS_GLOBAL_EXTERNAL(debug_lights, _hs_type_boolean, &debug_lights);
HS_GLOBAL_EXTERNAL(debug_preplaced_lights, _hs_type_boolean, &debug_preplaced_lights);
HS_GLOBAL_EXTERNAL(debug_cheap_lights, _hs_type_boolean, &debug_cheap_lights);
HS_GLOBAL_EXTERNAL(debug_light_passes, _hs_type_boolean, &debug_light_passes);
HS_GLOBAL_EXTERNAL(debug_biped_landing, _hs_type_boolean, &debug_biped_landing);
HS_GLOBAL_EXTERNAL(debug_biped_throttle, _hs_type_boolean, &debug_biped_throttle);
HS_GLOBAL_EXTERNAL(debug_biped_physics_nodes, _hs_type_boolean, &debug_biped_physics_nodes);
HS_GLOBAL_EXTERNAL(debug_biped_death_program_selector, _hs_type_boolean, &debug_biped_death_program_selector);
HS_GLOBAL_EXTERNAL(debug_biped_node_velocities, _hs_type_boolean, &debug_biped_node_velocities);
HS_GLOBAL_EXTERNAL(debug_biped_proximity_feelers, _hs_type_boolean, &debug_biped_proximity_feelers);
HS_GLOBAL_EXTERNAL(debug_collision_skip_instanced_geometry, _hs_type_boolean, &debug_collision_skip_instanced_geometry);
HS_GLOBAL_EXTERNAL(debug_collision_skip_objects, _hs_type_boolean, &debug_collision_skip_objects);
HS_GLOBAL_EXTERNAL(debug_collision_skip_vectors, _hs_type_boolean, &debug_collision_skip_vectors);
HS_GLOBAL_EXTERNAL(debug_collision_object_payload_collision, _hs_type_boolean, &debug_collision_object_payload_collision);
HS_GLOBAL_EXTERNAL(debug_collision_test_line_attached_disabled, _hs_type_boolean, &debug_collision_test_line_attached_disabled);
HS_GLOBAL_EXTERNAL(debug_objects_in_sphere_attached_disabled, _hs_type_boolean, &debug_objects_in_sphere_attached_disabled);
HS_GLOBAL_EXTERNAL(debug_material_effects, _hs_type_boolean, &debug_material_effects);
HS_GLOBAL_EXTERNAL(debug_material_default_effects, _hs_type_boolean, &debug_material_default_effects);
HS_GLOBAL_EXTERNAL(player_training_debug, _hs_type_boolean, &player_training_debug);
HS_GLOBAL_EXTERNAL(player_training_disable, _hs_type_boolean, &player_training_disable);
HS_GLOBAL_EXTERNAL(game_engine_debug_statborg, _hs_type_boolean, &game_engine_debug_statborg);
HS_GLOBAL_EXTERNAL(jaime_control_hack, _hs_type_boolean, &jaime_control_hack);
HS_GLOBAL_EXTERNAL(bertone_control_hack, _hs_type_boolean, &bertone_control_hack);
HS_GLOBAL_EXTERNAL(motor_system_debug, _hs_type_boolean, &g_debug_motor_system);
HS_GLOBAL_EXTERNAL(ai_profile_disable, _hs_type_boolean, NULL); // $todo ai_profile in omaha/ai/ai_profile.cpp
HS_GLOBAL_EXTERNAL(ai_profile_random, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_profile.cpp
HS_GLOBAL_EXTERNAL(ai_show, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_profile.cpp
HS_GLOBAL_EXTERNAL(ai_show_stats, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_profile.cpp
HS_GLOBAL_EXTERNAL(ai_show_actors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_profile.cpp
HS_GLOBAL_EXTERNAL(ai_show_swarms, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_profile.cpp
HS_GLOBAL_EXTERNAL(ai_show_paths, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_profile.cpp
HS_GLOBAL_EXTERNAL(ai_show_line_of_sight, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_profile.cpp
HS_GLOBAL_EXTERNAL(ai_show_prop_types, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_profile.cpp
HS_GLOBAL_EXTERNAL(ai_show_sound_distance, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_profile.cpp
HS_GLOBAL_EXTERNAL(ai_render, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_all_actors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_inactive_actors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_lineoffire_crouching, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_lineoffire, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_lineofsight, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_ballistic_lineoffire, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_vision_cones, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_current_state, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_detailed_state, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_props, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_props_web, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_props_no_friends, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_props_unreachable, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_props_unopposable, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_props_stimulus, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_props_dialogue, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_props_salience, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_props_update, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_props_search, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_idle_look, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_support_surfaces, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_recent_damage, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_current_damage, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_threats, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_emotions, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_audibility, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_aiming_vectors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_secondary_looking, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_targets, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_targets_all, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_targets_last_visible, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_target_groups, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_states, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_vitality, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_vehicle_anchor, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_flying_vehicle_movement_vectors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_flying_target_tail_cone, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_evaluations, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_evaluations_detailed, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_evaluations_text, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_evaluations_shading_type, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_pursuit, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_shooting, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_trigger, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_projectile_aiming, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_aiming_validity, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_speech, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_leadership, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_status_flags, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_goal_state, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_behavior_debug, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_active_camo, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_vehicle_attachment, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_vehicle_reservations, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_actor_blinddeaf, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_morphing, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_look_orders, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_character_names, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_character_definition, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_behavior_failure, _hs_type_ai_behavior, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_bunkering, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_pathfinding_influence_map, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_dialogue, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_dialogue_queue, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_dialogue_records, _hs_type_boolean, &g_dialogue_debug_enabled);
HS_GLOBAL_EXTERNAL(ai_render_dialogue_player_weights, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_dialogue_test_mode, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_dialogue_verbose_pattern_errors, _hs_type_boolean, &g_dialogue_verbose_pattern_errors);
HS_GLOBAL_EXTERNAL(ai_dialogue_datamine_enable, _hs_type_boolean, &g_dialogue_datamine_enabled);
HS_GLOBAL_EXTERNAL(ai_dialogue_datamine_failed_patterns_enable, _hs_type_boolean, &g_dialogue_datamine_failed_patterns_enabled);
HS_GLOBAL_EXTERNAL(ai_dialogue_log_failed_pattern_errors, _hs_type_boolean, &g_dialogue_log_failed_patterns_enabled);
HS_GLOBAL_EXTERNAL(ai_dialogue_debug_specific_vocalization, _hs_type_string_id, &g_dialogue_debug_specific_vocalization_name);
HS_GLOBAL_EXTERNAL(ai_render_teams, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_actor_types, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_player_ratings, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_spatial_effects, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_firing_positions, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_firing_position_statistics, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_firing_position_obstacles, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_firing_position_bunkering, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_mission_critical, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_gun_positions, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_aiming_positions, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_burst_geometry, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_vehicle_avoidance, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_vehicles_enterable, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_melee_check, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_dialogue_variants, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_grenades, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_danger_zones, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_control, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_activation, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_text, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_selected_only, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_destination, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_raw, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_current, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_failed, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_smoothed, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_avoided, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_error_thresholds, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_avoidance_segment, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_avoidance_obstacles, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_avoidance_search, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_nodes, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_nodes_all, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_nodes_polygons, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_nodes_costs, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_nodes_closest, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_paths_distance, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_player_aiming_blocked, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_squad_patrol_state, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_deceleration_obstacles, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_recent_obstacles, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_inertia, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_throttle_control, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_stopping_distance, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_destination_tolerance, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_max_path_traverse_iterations, _hs_type_short_integer, &g_path_state_traverse_max_iteration_count);
HS_GLOBAL_EXTERNAL(ai_use_path_attractor_bounds, _hs_type_boolean, &g_pathfinding_use_attractor_bounds);
HS_GLOBAL_EXTERNAL(ai_render_pathfinding_performance, _hs_type_boolean, &g_ai_pathfinding_performance_debug_enabled);
HS_GLOBAL_EXTERNAL(ai_render_pathfinding_performance_threshold, _hs_type_short_integer, &g_ai_pathfinding_performance_render_threshold);
HS_GLOBAL_EXTERNAL(ai_render_pathfinding_performance_cell_size, _hs_type_real, &g_ai_pathfinding_performance_cell_size);
HS_GLOBAL_EXTERNAL(ai_render_combat_range, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_dynamic_firing_positions, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_clumps, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_clump_props, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_clump_props_all, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_clump_dialogue, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_sectors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_sector_bsps, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_giant_sector_bsps, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_sector_link_errors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_intersection_links, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_non_walkable_sectors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_threshold_links, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_sector_geometry_errors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_pathfinding_generation_verbose, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_timeslices, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_sectors_range_max, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_sectors_range_min, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_link_specific, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_links, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_link_detailed, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_user_hints, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_area_flight_hints, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_hints, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_hints_detailed, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_object_hints, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_object_hints_all, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_object_properties, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_hints_movement, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_movement_mapping, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_persistent_movement_override, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_orders_print_entries, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_orders_print_entries_verbose, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_orders, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_suppress_combat, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_squad_patrol, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_formations, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_objectives, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_strength, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_squad_fronts, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_squad_fronts_detailed, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_ai_iterator, _hs_type_ai, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_child_stack, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_behavior_movement_type, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_behavior_stack, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_behavior_stack_all, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_stimuli, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_stimuli_all, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_combat_status, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_decisions, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_decisions_all, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_command_scripts, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_script_data, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_hide_actor_errors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_tracking_data, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_perception_data, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_combat_status, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_tracked_props, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_tracked_props_all, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_vignettes, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_joint_behaviors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_swarm, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_flocks, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_flock_boid_destination, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_flock_danger, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_flock_boid_properties, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_vehicle_interest, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_player_battle_vector, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_player_needs_vehicle, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_prop_refresh, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_all_disposable, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_disable_high_priority_timeslices, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_current_squad, _hs_type_ai, NULL); // $todo unnamed global in omaha/ai/ai_script.cpp
HS_GLOBAL_EXTERNAL(ai_current_actor, _hs_type_ai, NULL); // $todo global_script_context in omaha/ai/ai_script.cpp
HS_GLOBAL_EXTERNAL(ai_current_performance, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/ai/ai_script.cpp
HS_GLOBAL_EXTERNAL(ai_render_vehicle_turns, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_discarded_firing_positions, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_firing_positions_all, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_firing_position_info, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_firing_position_index, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_inspect_avoidance_failure, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_action_selection_failure, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_debug_pathfinding, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_debug_pathfinding_wall_height, _hs_type_real, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_debug_pathfinding_wall_opacity, _hs_type_real, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_volume_avoidance_render, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_volume_avoidance_render_cuts, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_volume_avoidance_render_volumes, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_volume_avoidance_render_step_choices, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_volume_avoidance_render_step, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_volume_avoidance_render_tolerance, _hs_type_real, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_volume_avoidance_render_start_object_name, _hs_type_string_id, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_volume_avoidance_render_end_object_name, _hs_type_string_id, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_flying_cover, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_flying_area, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(render_melee_sync_scoring, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_combat_status_asleep, _hs_type_short_integer, NULL); // $todo g_ai_number_values in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_combat_status_idle, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_combat_status_alert, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_combat_status_active, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_combat_status_uninspected, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_combat_status_definite, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_combat_status_certain, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_combat_status_visible, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_combat_status_clear_los, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_combat_status_dangerous, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_task_status_never, _hs_type_short_integer, NULL); // $todo g_ai_number_values in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_task_status_occupied, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_task_status_empty, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_task_status_inactive, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_task_status_exhausted, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_evaluator_preference, _hs_type_short_integer, NULL); // $todo g_ai_number_values in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_evaluator_avoidance, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_evaluator_sum, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_berserk, _hs_type_short_integer, NULL); // $todo g_ai_number_values in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_surprise_front, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_surprise_back, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_evade_left, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_evade_right, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_dive_forward, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_dive_back, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_dive_left, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_dive_right, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_advance, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_cheer, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_fallback, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_hold, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_point, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_posing, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_shakefist, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_signal_attack, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_signal_move, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_taunt, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_warn, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_action_wave, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_none, _hs_type_short_integer, NULL); // $todo g_ai_number_values in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_patrol, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_stand, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_crouch, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_stand_drawn, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_crouch_drawn, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_combat, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_backup, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_guard, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_guard_crouch, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_guard_wall, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_typing, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_kneel, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_gaze, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_poke, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_sniff, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_track, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_watch, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_examine, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_sleep, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_at_ease, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_cower, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_tai_chi, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_pee, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_doze, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_eat, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_medic, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_work, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_cheering, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_injured, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_activity_captured, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_movement_patrol, _hs_type_short_integer, NULL); // $todo g_movement_mode_numbers in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_movement_asleep, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_movement_combat, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_movement_flee, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_movement_flaming, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_movement_stunned, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_movement_berserk, _hs_type_short_integer, NULL); // $todo unnamed global in omaha/ai/actors.cpp
HS_GLOBAL_EXTERNAL(ai_print_major_upgrade, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_evaluation_statistics, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_communication, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_communication_player, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_vocalizations, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_placement, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_speech, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_allegiance, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_lost_speech, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_migration, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_scripting, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_disposal, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_print_killing_sprees, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_naimad_spew, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_maxd_spew, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_fast_los, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_evaluate_all_positions, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_start_freeze, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_end_freeze, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_flood, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_maximum_radius, _hs_type_real, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_attractor, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_attractor_radius, _hs_type_real, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_attractor_weight, _hs_type_real, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_accept_radius, _hs_type_real, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_radius, _hs_type_real, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_destructible, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_giant, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_ballistic_lineoffire_freeze, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_naive_estimate, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_blind, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_deaf, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_invisible_player, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_ignore_player, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_force_all_active, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_disable_smoothing, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_debug_path_disable_obstacle_avoidance, _hs_type_boolean, NULL); // $todo unnamed global in omaha/ai/ai_debug.cpp
HS_GLOBAL_EXTERNAL(ai_render_level_of_detail, _hs_type_boolean, &g_ai_lod_debug_enabled);
HS_GLOBAL_EXTERNAL(ai_flocks_disable_timeslicing, _hs_type_boolean, &g_flocks_disable_timeslicing);
HS_GLOBAL_EXTERNAL(net_bitstream_debug, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_bitstream_display_errors, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_bitstream_capture_structure, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_never_timeout, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_replication_requests_print, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_packet_print_mask, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_experimental, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_rate_unlimited, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_rate_server, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_rate_client, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_bandwidth_unlimited, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_bandwidth_per_channel, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_skip_countdown, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_host_delegation_disable, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_speculative_host_migration_disable, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_streams_disable, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_ignore_version, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_maximum_machine_count, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_maximum_player_count, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_allow_out_of_sync, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_distributed_always, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_distributed_never, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_matchmaking_force_gather, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_matchmaking_force_search, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_matchmaking_fail_arbitration, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_nat_override, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_matchmaking_nat_check_enabled, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_matchmaking_hopper_id_adjustment, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_matchmaking_jackpot_override, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_channel_manager_tear_down_secure_connection_early, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_matchmaking_allow_early_start, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_matchmaking_skip_host_migration, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_matchmaking_force_disband, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_enable_host_migration_loop, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_enable_matchmaking_latency, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_matchmaking_fake_progress, _hs_type_long_integer, &g_network_matchmaking_fake_progress_stage);
HS_GLOBAL_EXTERNAL(net_matchmaking_force_no_joining, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_matchmaking_allow_idle_controllers, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_force_matchmaking_sync_halt_config, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_set_channel_disconnect_interval, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_disable_detatched_controller_check, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_always_upload_matchmade_films, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_never_block_for_film_uploading, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_disable_active_roster_presence_hack, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_disable_synchronous_halt_boots, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_disable_lsp_leaderboards, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(net_status_memory, _hs_type_boolean, &g_network_status_memory);
HS_GLOBAL_EXTERNAL(net_status_link, _hs_type_boolean, &g_network_status_link);
HS_GLOBAL_EXTERNAL(net_status_channels, _hs_type_boolean, &g_network_status_channels);
HS_GLOBAL_EXTERNAL(net_status_connections, _hs_type_boolean, &g_network_status_connections);
HS_GLOBAL_EXTERNAL(net_status_message_queues, _hs_type_boolean, &g_network_status_message_queues);
HS_GLOBAL_EXTERNAL(net_status_observer, _hs_type_boolean, &g_network_status_channel_manager);
HS_GLOBAL_EXTERNAL(net_status_sessions, _hs_type_boolean, &g_network_status_sessions);
HS_GLOBAL_EXTERNAL(net_status_leaderboard, _hs_type_boolean, &g_network_status_leaderboard);
HS_GLOBAL_EXTERNAL(net_status_leaderboard_mask, _hs_type_long_integer, &g_network_status_leaderboard_mask);
HS_GLOBAL_EXTERNAL(net_status_idle_detection, _hs_type_boolean, &g_network_status_idle_detection);
HS_GLOBAL_EXTERNAL(net_test, _hs_type_boolean, &g_network_test);
HS_GLOBAL_EXTERNAL(net_test_rate, _hs_type_long_integer, &g_network_test_rate);
HS_GLOBAL_EXTERNAL(net_test_debug_spheres, _hs_type_boolean, &g_network_test_debug_spheres);
HS_GLOBAL_EXTERNAL(net_test_matchmaking_playlist_index, _hs_type_long_integer, &g_network_test_matchmaking_playlist_index);
HS_GLOBAL_EXTERNAL(net_voice_diagnostics, _hs_type_boolean, &g_network_voice_diagnostics);
HS_GLOBAL_EXTERNAL(net_http_failure_ratio, _hs_type_real, &g_http_client_test_failure_ratio);
HS_GLOBAL_EXTERNAL(net_show_latency_and_framerate_metrics_on_chud, _hs_type_boolean, &g_network_interface_show_latency_and_framerate_metrics_on_chud);
HS_GLOBAL_EXTERNAL(net_fake_latency_and_framerate_metrics_on_chud, _hs_type_boolean, &g_network_interface_fake_latency_and_framerate_metrics_on_chud);
HS_GLOBAL_EXTERNAL(net_drop_fraction_incoming, _hs_type_real, &g_network_drop_fraction_incoming);
HS_GLOBAL_EXTERNAL(net_disable_out_of_order_packet_handling, _hs_type_boolean, &g_network_disable_out_of_order_packet_handling);
HS_GLOBAL_EXTERNAL(sim_status_world, _hs_type_boolean, &g_simulation_status_world);
HS_GLOBAL_EXTERNAL(sim_status_views, _hs_type_boolean, &g_simulation_status_views);
HS_GLOBAL_EXTERNAL(sim_entity_validate, _hs_type_boolean, &g_simulation_entity_validate);
HS_GLOBAL_EXTERNAL(sim_disable_aim_assist, _hs_type_boolean, &g_simulation_disable_replicated_aim_assist);
HS_GLOBAL_EXTERNAL(debug_player_teleport, _hs_type_boolean, &debug_render_player_teleport);
HS_GLOBAL_EXTERNAL(debug_players, _hs_type_boolean, &debug_render_players);
HS_GLOBAL_EXTERNAL(debug_player_input, _hs_type_boolean, &debug_player_input);
HS_GLOBAL_EXTERNAL(debug_player_input_stick_throws, _hs_type_boolean, &debug_player_input_stick_throws);
HS_GLOBAL_EXTERNAL(display_rumble_status_lines, _hs_type_boolean, &g_display_rumble_status_lines);
HS_GLOBAL_EXTERNAL(enable_pc_joystick, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(rumble_enable_in_playback, _hs_type_boolean, &g_rumble_enable_in_playback);
HS_GLOBAL_EXTERNAL(texture_cache_show_mipmap_bias, _hs_type_boolean, NULL); // $todo texture_cache_debug_options in omaha/cache/xenon_texture_cache.cpp
HS_GLOBAL_EXTERNAL(texture_cache_graph, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_texture_cache.cpp
HS_GLOBAL_EXTERNAL(texture_cache_list, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_texture_cache.cpp
HS_GLOBAL_EXTERNAL(texture_cache_force_low_detail, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_texture_cache.cpp
HS_GLOBAL_EXTERNAL(texture_cache_force_medium_detail, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_texture_cache.cpp
HS_GLOBAL_EXTERNAL(texture_cache_force_high_detail, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_texture_cache.cpp
HS_GLOBAL_EXTERNAL(texture_cache_status, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_texture_cache.cpp
HS_GLOBAL_EXTERNAL(texture_cache_usage, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_texture_cache.cpp
HS_GLOBAL_EXTERNAL(texture_cache_block_warning, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_texture_cache.cpp
HS_GLOBAL_EXTERNAL(texture_cache_lod_bias, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_texture_cache.cpp
HS_GLOBAL_EXTERNAL(texture_cache_dynamic_low_detail_texture, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_texture_cache.cpp
HS_GLOBAL_EXTERNAL(render_debug_low_res_textures, _hs_type_boolean, &g_debug_show_missing_hi_res_textures);
HS_GLOBAL_EXTERNAL(geometry_cache_graph, _hs_type_boolean, NULL); // $todo geometry_cache_debug_options in omaha/cache/xenon_geometry_cache.cpp
HS_GLOBAL_EXTERNAL(geometry_cache_list, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_geometry_cache.cpp
HS_GLOBAL_EXTERNAL(geometry_cache_status, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_geometry_cache.cpp
HS_GLOBAL_EXTERNAL(geometry_cache_block_warning, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_geometry_cache.cpp
HS_GLOBAL_EXTERNAL(geometry_cache_never_block, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_geometry_cache.cpp
HS_GLOBAL_EXTERNAL(geometry_cache_debug_display, _hs_type_boolean, NULL); // $todo unnamed global in omaha/cache/xenon_geometry_cache.cpp
HS_GLOBAL_EXTERNAL(director_camera_switch_fast, _hs_type_boolean, &g_debug_director_camera_switch_fast);
HS_GLOBAL_EXTERNAL(director_camera_switch_disable, _hs_type_boolean, &g_debug_director_camera_switch_disable);
HS_GLOBAL_EXTERNAL(debug_animation_camera_enable, _hs_type_boolean, &g_debug_enable_animation_debug_camera);
HS_GLOBAL_EXTERNAL(director_camera_speed_scale, _hs_type_real, &g_director_camera_speed_scale);
HS_GLOBAL_EXTERNAL(director_disable_first_person, _hs_type_boolean, &g_director_camera_speed_scale);
HS_GLOBAL_EXTERNAL(director_use_dt, _hs_type_boolean, &g_director_use_dt);
HS_GLOBAL_EXTERNAL(observer_collision_enabled, _hs_type_boolean, &observer_collision_enabled);
HS_GLOBAL_EXTERNAL(observer_collision_anticipation_enabled, _hs_type_boolean, &observer_collision_anticipation_enabled);
HS_GLOBAL_EXTERNAL(observer_collision_water_flags, _hs_type_long_integer, &observer_collision_water_flags);
HS_GLOBAL_EXTERNAL(observer_collision_debug, _hs_type_boolean, &observer_collision_debug);
HS_GLOBAL_EXTERNAL(g_observer_wave_height, _hs_type_real, &g_observer_wave_height);
HS_GLOBAL_EXTERNAL(debug_recording, _hs_type_boolean, &debug_recording);
HS_GLOBAL_EXTERNAL(debug_recording_newlines, _hs_type_short_integer, &debug_recording_newlines);
HS_GLOBAL_EXTERNAL(cinematic_letterbox_style, _hs_type_long_integer, &g_letter_box_style);
HS_GLOBAL_EXTERNAL(run_game_scripts, _hs_type_boolean, &g_run_game_scripts);
HS_GLOBAL_EXTERNAL(vehicle_status_display, _hs_type_boolean, &vehicle_status_display);
HS_GLOBAL_EXTERNAL(biped_meter_display, _hs_type_boolean, &biped_meter_display);
HS_GLOBAL_EXTERNAL(display_verbose_disk_usage, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(display_disk_usage, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(default_scenario_ai_type, _hs_type_long_integer, NULL);
HS_GLOBAL_EXTERNAL(debug_menu_enabled, _hs_type_boolean, &debug_menu_enabled);
HS_GLOBAL_EXTERNAL(catch_exceptions, _hs_type_boolean, &g_catch_exceptions);
HS_GLOBAL_EXTERNAL(debug_first_person_hide_base, _hs_type_boolean, &debug_first_person_hide_base);
HS_GLOBAL_EXTERNAL(debug_first_person_hide_movement, _hs_type_boolean, &debug_first_person_hide_movement);
HS_GLOBAL_EXTERNAL(debug_first_person_hide_jitter, _hs_type_boolean, &debug_first_person_hide_jitter);
HS_GLOBAL_EXTERNAL(debug_first_person_hide_overlay, _hs_type_boolean, &debug_first_person_hide_overlay);
HS_GLOBAL_EXTERNAL(debug_first_person_hide_pitch_turn, _hs_type_boolean, &debug_first_person_hide_pitch_turn);
HS_GLOBAL_EXTERNAL(debug_first_person_hide_ammo, _hs_type_boolean, &debug_first_person_hide_ammo);
HS_GLOBAL_EXTERNAL(debug_first_person_hide_ik, _hs_type_boolean, &debug_first_person_hide_ik);
HS_GLOBAL_EXTERNAL(global_playtest_mode, _hs_type_boolean, &global_playtest_mode);
HS_GLOBAL_EXTERNAL(g_override_logon_task, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(g_logon_task_override_result_code, _hs_type_long_integer, NULL);
HS_GLOBAL_EXTERNAL(ui_time_scale, _hs_type_real, &g_ui_time_scale);
HS_GLOBAL_EXTERNAL(ui_display_memory, _hs_type_boolean, &g_display_ui_memory);
HS_GLOBAL_EXTERNAL(ui_memory_verify, _hs_type_boolean, &g_ui_memory_pool_verify);
HS_GLOBAL_EXTERNAL(xov_display_memory, _hs_type_boolean, &g_display_overlapped_memory);
HS_GLOBAL_EXTERNAL(gui_debug_text_bounds_global, _hs_type_boolean, &g_gui_debug_text_bounds);
HS_GLOBAL_EXTERNAL(gui_debug_bitmap_bounds_global, _hs_type_boolean, &g_gui_debug_bitmap_bounds);
HS_GLOBAL_EXTERNAL(gui_debug_model_bounds_global, _hs_type_boolean, &g_gui_debug_model_bounds);
HS_GLOBAL_EXTERNAL(gui_debug_list_item_bounds_global, _hs_type_boolean, &g_gui_debug_list_item_bounds);
HS_GLOBAL_EXTERNAL(gui_debug_list_bounds_global, _hs_type_boolean, &g_gui_debug_list_bounds);
HS_GLOBAL_EXTERNAL(gui_debug_group_bounds_global, _hs_type_boolean, &g_gui_debug_group_bounds);
HS_GLOBAL_EXTERNAL(gui_debug_screen_bounds_global, _hs_type_boolean, &g_gui_debug_screen_bounds);
HS_GLOBAL_EXTERNAL(gui_network_force_warning_index, _hs_type_long_integer, &g_gui_network_force_warning_index);
HS_GLOBAL_EXTERNAL(gui_network_force_error_index, _hs_type_long_integer, &g_gui_network_force_error_index);
HS_GLOBAL_EXTERNAL(render_comment_flags, _hs_type_boolean, &render_comment_flags);
HS_GLOBAL_EXTERNAL(render_comment_flags_text, _hs_type_boolean, &render_comment_flags_text);
HS_GLOBAL_EXTERNAL(render_comment_flags_look_at, _hs_type_boolean, &render_comment_flags_look_at);
HS_GLOBAL_EXTERNAL(enable_controller_flag_drop, _hs_type_boolean, &enable_controller_flag_drop);
HS_GLOBAL_EXTERNAL(sapien_keyboard_toggle_for_camera_movement, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(override_player_character_type, _hs_type_long_integer, &override_player_character_type);
HS_GLOBAL_EXTERNAL(e3, _hs_type_boolean, &e3);
HS_GLOBAL_EXTERNAL(debug_tag_dependencies, _hs_type_boolean, &debug_tag_dependencies);
HS_GLOBAL_EXTERNAL(check_system_heap, _hs_type_boolean, &check_system_heap);
HS_GLOBAL_EXTERNAL(data_mine_player_update_interval, _hs_type_long_integer, &g_sp_player_update_interval);
HS_GLOBAL_EXTERNAL(data_mine_mp_player_update_interval, _hs_type_long_integer, &g_mp_player_update_interval);
HS_GLOBAL_EXTERNAL(data_mine_debug_menu_interval, _hs_type_long_integer, &g_sp_debug_menu_update_interval);
HS_GLOBAL_EXTERNAL(data_mine_spam_enabled, _hs_type_long_integer, &g_datamine_spam_enabled);
HS_GLOBAL_EXTERNAL(webstats_file_zip_writes_per_frame, _hs_type_long_integer, &g_webstats_file_zip_writes_per_frame);
HS_GLOBAL_EXTERNAL(debug_projectiles, _hs_type_boolean, &g_debug_projectiles);
HS_GLOBAL_EXTERNAL(debug_projectiles_network, _hs_type_boolean, &g_debug_projectiles_network);
HS_GLOBAL_EXTERNAL(debug_projectiles_duration_post_death, _hs_type_real, &g_debug_projectiles_duration_post_death);
HS_GLOBAL_EXTERNAL(debug_projectiles_disable_authoritative_sticks, _hs_type_boolean, &g_debug_projectiles_disable_authoritative_sticks);
HS_GLOBAL_EXTERNAL(debug_damage_effects, _hs_type_boolean, &debug_damage_effects);
HS_GLOBAL_EXTERNAL(debug_damage_effect_obstacles, _hs_type_boolean, &debug_damage_effect_obstacles);
HS_GLOBAL_EXTERNAL(force_player_walking, _hs_type_boolean, &force_player_walking);
HS_GLOBAL_EXTERNAL(unit_animation_report_missing_animations, _hs_type_boolean, &unit_animation_report_missing_animations);
HS_GLOBAL_EXTERNAL(font_cache_status, _hs_type_boolean, &g_font_cache_status);
HS_GLOBAL_EXTERNAL(font_cache_debug_texture, _hs_type_boolean, &g_font_cache_debug_texture);
HS_GLOBAL_EXTERNAL(font_cache_debug_graph, _hs_type_boolean, &g_font_cache_debug_graph);
HS_GLOBAL_EXTERNAL(font_cache_debug_list, _hs_type_boolean, &g_font_cache_debug_list);
HS_GLOBAL_EXTERNAL(lruv_lirp_enabled, _hs_type_boolean, &lruv_lirp_enabled);
HS_GLOBAL_EXTERNAL(allow_sound_cache_file_editing, _hs_type_boolean, &g_allow_sound_cache_file_editing);
HS_GLOBAL_EXTERNAL(halt_on_stack_overflow, _hs_type_boolean, &g_halt_on_stack_overflow);
HS_GLOBAL_EXTERNAL(disable_progress_screen, _hs_type_boolean, &disable_progress_screen);
HS_GLOBAL_EXTERNAL(render_thread_enable, _hs_type_boolean, &g_render_thread_user_setting);
HS_GLOBAL_EXTERNAL(character_force_physics, _hs_type_character_physics, NULL); // $todo g_character_physics_override in omaha/physics/character_physics.cpp
HS_GLOBAL_EXTERNAL(enable_new_ik_method, _hs_type_boolean, &g_enable_new_ik_method);
HS_GLOBAL_EXTERNAL(animation_throttle_dampening_scale, _hs_type_real, &g_animation_throttle_dampening_scale);
HS_GLOBAL_EXTERNAL(animation_blend_change_scale, _hs_type_real, &g_animation_blend_change_scale);
HS_GLOBAL_EXTERNAL(debug_animation_force_subframe_on_loop, _hs_type_boolean, &debug_animation_force_subframe_on_loop);
HS_GLOBAL_EXTERNAL(debug_animation_fp_jump_land_disable, _hs_type_boolean, &debug_animation_fp_jump_land_disable);
HS_GLOBAL_EXTERNAL(debug_animation_fp_weapon_ik_disable, _hs_type_boolean, &debug_animation_fp_weapon_ik_disable);
HS_GLOBAL_EXTERNAL(debug_animation_fp_sprint_disable, _hs_type_boolean, &debug_animation_fp_sprint_disable);
HS_GLOBAL_EXTERNAL(animation_turn_speed_blend_scale, _hs_type_real, &g_animation_turn_speed_blend_scale);
HS_GLOBAL_EXTERNAL(biped_fitting_enable, _hs_type_boolean, &g_biped_fitting_enable);
HS_GLOBAL_EXTERNAL(biped_fitting_root_offset_enable, _hs_type_boolean, &g_biped_fitting_root_offset_enable);
HS_GLOBAL_EXTERNAL(biped_pivot_enable, _hs_type_boolean, &g_biped_pivot_enable);
HS_GLOBAL_EXTERNAL(biped_pivot_allow_player, _hs_type_boolean, &g_biped_pivot_allow_player);
HS_GLOBAL_EXTERNAL(ik_disable, _hs_type_boolean, &debug_ik_disable);
HS_GLOBAL_EXTERNAL(ik_chain_fixup_disable, _hs_type_boolean, &debug_ik_child_fixup_disable);
HS_GLOBAL_EXTERNAL(giant_hunt_player, _hs_type_long_integer, &g_giant_hunt_player);
HS_GLOBAL_EXTERNAL(giant_hunting_min_radius, _hs_type_real, &g_giant_hunting_min_radius);
HS_GLOBAL_EXTERNAL(giant_hunting_max_radius, _hs_type_real, &g_giant_hunting_max_radius);
HS_GLOBAL_EXTERNAL(giant_hunting_throttle_scale, _hs_type_real, &g_giant_hunting_throttle_scale);
HS_GLOBAL_EXTERNAL(giant_weapon_wait_time, _hs_type_long_integer, &g_giant_weapon_wait_time);
HS_GLOBAL_EXTERNAL(giant_weapon_trigger_time, _hs_type_long_integer, &g_giant_weapon_trigger_time);
HS_GLOBAL_EXTERNAL(giant_ik, _hs_type_boolean, &g_giant_ik);
HS_GLOBAL_EXTERNAL(giant_foot_ik, _hs_type_boolean, &g_giant_foot_ik);
HS_GLOBAL_EXTERNAL(giant_ankle_ik, _hs_type_boolean, &g_giant_ankle_ik);
HS_GLOBAL_EXTERNAL(giant_elevation_control, _hs_type_boolean, &g_giant_elevation_control);
HS_GLOBAL_EXTERNAL(giant_force_buckle, _hs_type_boolean, &g_giant_force_buckle);
HS_GLOBAL_EXTERNAL(giant_force_crouch, _hs_type_boolean, &g_giant_force_crouch);
HS_GLOBAL_EXTERNAL(giant_force_death, _hs_type_boolean, &g_giant_force_death);
HS_GLOBAL_EXTERNAL(giant_buckle_rotation, _hs_type_boolean, &g_giant_buckle_rotation);
HS_GLOBAL_EXTERNAL(debug_objects_giant_feet, _hs_type_boolean, &debug_objects_giant_feet);
HS_GLOBAL_EXTERNAL(debug_objects_giant_buckle, _hs_type_boolean, &debug_objects_giant_buckle);
HS_GLOBAL_EXTERNAL(enable_xsync_timings, _hs_type_boolean, &g_time_xsync);
HS_GLOBAL_EXTERNAL(allow_restricted_tag_groups_to_load, _hs_type_boolean, &allow_restricted_tag_groups_to_load);
HS_GLOBAL_EXTERNAL(xsync_restricted_tag_groups, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(enable_cache_build_resources, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(xma_compression_level, _hs_type_long_integer, NULL);
HS_GLOBAL_EXTERNAL(enable_console_window, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(display_colors_in_banded_gamma, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(use_tool_command_legacy, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(maximum_tool_command_history, _hs_type_long_integer, NULL);
HS_GLOBAL_EXTERNAL(disable_unit_aim_screens, _hs_type_boolean, &disable_unit_aim_screens);
HS_GLOBAL_EXTERNAL(disable_unit_look_screens, _hs_type_boolean, &disable_unit_look_screens);
HS_GLOBAL_EXTERNAL(disable_unit_eye_tracking, _hs_type_boolean, &disable_unit_eye_tracking);
HS_GLOBAL_EXTERNAL(enable_tag_resource_xsync, _hs_type_boolean, &g_enable_tag_resources_on_xsync);
HS_GLOBAL_EXTERNAL(dont_recompile_shaders, _hs_type_boolean, &g_dont_recompile_shaders);
HS_GLOBAL_EXTERNAL(insepcting_xenon_shader, _hs_type_boolean, &g_insepcting_xenon_shader);
HS_GLOBAL_EXTERNAL(use_temp_directory_for_files, _hs_type_boolean, &g_use_temporary_directory);
HS_GLOBAL_EXTERNAL(scenario_load_all_tags, _hs_type_boolean, &scripting_scenario_load_all_tags);
HS_GLOBAL_EXTERNAL(synchronization_debug, _hs_type_boolean, &g_display_synchronization_stats);
HS_GLOBAL_EXTERNAL(profiler_pulse_rates, _hs_type_boolean, &g_display_profiler_pulse_rates);
HS_GLOBAL_EXTERNAL(profiler_collection_interval, _hs_type_long_integer, &g_profiler_collection_interval);
HS_GLOBAL_EXTERNAL(debug_objects_scenery, _hs_type_boolean, &g_debug_objects_scenery);
HS_GLOBAL_EXTERNAL(disable_switch_zone_sets, _hs_type_boolean, &disable_switch_zone_sets);
HS_GLOBAL_EXTERNAL(facial_animation_testing_enabled, _hs_type_boolean, &g_facial_animation_testing_enabled);
HS_GLOBAL_EXTERNAL(profiler_datamine_uploads_enabled, _hs_type_boolean, &g_profiler_datamine_uploads_enabled);
HS_GLOBAL_EXTERNAL(debug_object_recycling, _hs_type_boolean, &debug_object_recycling);
HS_GLOBAL_EXTERNAL(enable_sound_over_network, _hs_type_boolean, &enable_sound_over_network);
HS_GLOBAL_EXTERNAL(lsp_allow_lsp_connections, _hs_type_boolean, &g_lsp_allow_lsp_connections);
HS_GLOBAL_EXTERNAL(lsp_allow_raw_connections, _hs_type_boolean, &g_lsp_allow_raw_connections);
HS_GLOBAL_EXTERNAL(lsp_service_id_override, _hs_type_long_integer, &g_lsp_override_server_service_id);
HS_GLOBAL_EXTERNAL(shared_files_enable, _hs_type_boolean, &g_shared_files_enable);
HS_GLOBAL_EXTERNAL(sound_manager_debug_suppression, _hs_type_boolean, &g_sound_manager_debug_suppression);
HS_GLOBAL_EXTERNAL(serialize_update_and_render, _hs_type_boolean, &g_serialize_update_and_render);
HS_GLOBAL_EXTERNAL(minidump_use_retail_provider, _hs_type_boolean, &g_minidump_use_retail_provider);
HS_GLOBAL_EXTERNAL(scenario_use_non_bsp_zones, _hs_type_boolean, &scripting_scenario_use_non_bsp_zones);
HS_GLOBAL_EXTERNAL(allow_restricted_active_zone_reloads, _hs_type_boolean, &allow_restricted_active_zone_reloads);
HS_GLOBAL_EXTERNAL(debug_scenario_content_status, _hs_type_boolean, &debug_scenario_content_status);
HS_GLOBAL_EXTERNAL(debug_cinematic_controls_enable, _hs_type_boolean, &g_debug_cinematic_controls_enable);
HS_GLOBAL_EXTERNAL(debug_skulls, _hs_type_boolean, &debug_skulls);
HS_GLOBAL_EXTERNAL(debug_campaign_metagame, _hs_type_boolean, &debug_campaign_metagame);
HS_GLOBAL_EXTERNAL(debug_campaign_metagame_verbose, _hs_type_boolean, &debug_campaign_metagame_verbose);
HS_GLOBAL_EXTERNAL(campaign_metagame_datamine, _hs_type_boolean, &campaign_metagame_datamine);
HS_GLOBAL_EXTERNAL(aiming_interpolation_stop_delta, _hs_type_real, &k_aiming_interpolation_stop_delta);
HS_GLOBAL_EXTERNAL(aiming_interpolation_start_delta, _hs_type_real, &k_aiming_interpolation_start_delta);
HS_GLOBAL_EXTERNAL(aiming_interpolation_rate, _hs_type_real, &k_aiming_interpolation_rate);
HS_GLOBAL_EXTERNAL(airborne_arc_enabled, _hs_type_boolean, &g_airborne_arc_enabled);
HS_GLOBAL_EXTERNAL(airborne_descent_test_duration, _hs_type_real, &k_airborne_descent_test_duration);
HS_GLOBAL_EXTERNAL(airborne_descent_test_count, _hs_type_long_integer, &k_airborne_descent_test_count);
HS_GLOBAL_EXTERNAL(enable_amortized_prediction, _hs_type_boolean, &enable_amortized_prediction);
HS_GLOBAL_EXTERNAL(amortized_prediction_object_batch_size, _hs_type_long_integer, &amortized_prediction_object_batch_size);
HS_GLOBAL_EXTERNAL(enable_tag_resource_prediction, _hs_type_boolean, &enable_tag_resource_prediction);
HS_GLOBAL_EXTERNAL(enable_entire_pvs_prediction, _hs_type_boolean, &enable_entire_pvs_prediction);
HS_GLOBAL_EXTERNAL(enable_cluster_objects_prediction, _hs_type_boolean, &enable_cluster_objects_prediction);
HS_GLOBAL_EXTERNAL(disable_main_loop_throttle, _hs_type_boolean, &disable_main_loop_throttle);
HS_GLOBAL_EXTERNAL(enable_partial_cache_flush, _hs_type_boolean, &enable_partial_cache_flush);
HS_GLOBAL_EXTERNAL(force_unit_walking, _hs_type_boolean, &g_force_unit_walking);
HS_GLOBAL_EXTERNAL(leap_force_start_rotation, _hs_type_boolean, &g_leap_force_start_rotation);
HS_GLOBAL_EXTERNAL(leap_force_end_rotation, _hs_type_boolean, &g_leap_force_end_rotation);
HS_GLOBAL_EXTERNAL(leap_force_flight_start_rotation, _hs_type_boolean, &g_leap_force_flight_start_rotation);
HS_GLOBAL_EXTERNAL(leap_force_flight_end_rotation, _hs_type_boolean, &g_leap_force_flight_end_rotation);
HS_GLOBAL_EXTERNAL(leap_flight_path_scale, _hs_type_real, &g_leap_flight_path_scale);
HS_GLOBAL_EXTERNAL(leap_departure_power, _hs_type_real, &g_leap_departure_power);
HS_GLOBAL_EXTERNAL(leap_departure_scale, _hs_type_real, &g_leap_departure_scale);
HS_GLOBAL_EXTERNAL(leap_arrival_power, _hs_type_real, &g_leap_arrival_power);
HS_GLOBAL_EXTERNAL(leap_arrival_scale, _hs_type_real, &g_leap_arrival_scale);
HS_GLOBAL_EXTERNAL(leap_twist_power, _hs_type_real, &g_leap_twist_power);
HS_GLOBAL_EXTERNAL(leap_cannonball_power, _hs_type_real, &g_leap_cannonball_power);
HS_GLOBAL_EXTERNAL(leap_cannonball_scale, _hs_type_real, &g_leap_cannonball_scale);
HS_GLOBAL_EXTERNAL(leap_idle_power, _hs_type_real, &g_leap_idle_power);
HS_GLOBAL_EXTERNAL(leap_idle_scale, _hs_type_real, &g_leap_idle_scale);
HS_GLOBAL_EXTERNAL(leap_overlay_power, _hs_type_real, &g_leap_overlay_power);
HS_GLOBAL_EXTERNAL(leap_overlay_scale, _hs_type_real, &g_leap_overlay_scale);
HS_GLOBAL_EXTERNAL(leap_interpolation_limit, _hs_type_real, &g_leap_interpolation_limit);
HS_GLOBAL_EXTERNAL(biped_fake_soft_landing, _hs_type_boolean, &g_biped_fake_soft_landing);
HS_GLOBAL_EXTERNAL(biped_fake_hard_landing, _hs_type_boolean, &g_biped_fake_hard_landing);
HS_GLOBAL_EXTERNAL(biped_soft_landing_recovery_scale, _hs_type_real, &g_biped_soft_landing_recovery_scale);
HS_GLOBAL_EXTERNAL(biped_hard_landing_recovery_scale, _hs_type_real, &g_biped_hard_landing_recovery_scale);
HS_GLOBAL_EXTERNAL(biped_landing_absorbtion, _hs_type_real, &g_biped_landing_absorbtion);
HS_GLOBAL_EXTERNAL(debug_player_network_aiming, _hs_type_boolean, &debug_player_network_aiming);
HS_GLOBAL_EXTERNAL(collision_hierarchy_objects_in_cone_enabled, _hs_type_boolean, &collision_hierarchy_objects_in_cone_enabled);
HS_GLOBAL_EXTERNAL(aim_assist_disable_target_lead_vector, _hs_type_boolean, &aim_assist_disable_target_lead_vector);
HS_GLOBAL_EXTERNAL(enable_tag_edit_sync, _hs_type_boolean, &enable_tag_edit_sync);
HS_GLOBAL_EXTERNAL(cache_file_builder_allow_sharing, _hs_type_boolean, &g_cache_file_builder_allow_sharing);
HS_GLOBAL_EXTERNAL(render_debug_dont_flash_low_res_textures, _hs_type_boolean, &g_debug_show_missing_hi_res_textures_no_flashing);
HS_GLOBAL_EXTERNAL(debug_objects_pendulum, _hs_type_boolean, &debug_objects_pendulum);
HS_GLOBAL_EXTERNAL(ui_alpha, _hs_type_boolean, &g_user_interface_is_alpha);
HS_GLOBAL_EXTERNAL(ui_alpha_lockdown, _hs_type_long_integer, NULL); // $todo g_user_interface_alpha_locked_down_state in omaha/interface/user_interface.cpp
HS_GLOBAL_EXTERNAL(ui_alpha_eula_accepted, _hs_type_boolean, &g_eula_accepted);
HS_GLOBAL_EXTERNAL(ui_alpha_custom_games_enabled, _hs_type_long_integer, &g_network_configuration_custom_games_enabled_override);
HS_GLOBAL_EXTERNAL(ui_new_user_experience_suppress, _hs_type_boolean, &g_new_user_experience_suppressed);
HS_GLOBAL_EXTERNAL(net_config_client_badness_rating_threshold_override, _hs_type_long_integer, &g_network_configuration_client_badness_rating_threshold_override);
HS_GLOBAL_EXTERNAL(net_config_disable_bad_client_anticheating_override, _hs_type_long_integer, &g_network_configuration_disable_bad_client_anticheating_override);
HS_GLOBAL_EXTERNAL(net_config_disable_bad_connectivity_anticheating_override, _hs_type_long_integer, &g_network_configuration_disable_bad_connectivity_anticheating_override);
HS_GLOBAL_EXTERNAL(net_config_disable_bad_bandwidth_anticheating_override, _hs_type_long_integer, &g_network_configuration_disable_bad_bandwidth_anticheating_override);
HS_GLOBAL_EXTERNAL(net_config_maximum_multiplayer_split_screen_override, _hs_type_long_integer, &g_network_configuration_maximum_multiplayer_split_screen_override);
HS_GLOBAL_EXTERNAL(net_config_crash_handling_minidump_type_override, _hs_type_long_integer, &g_network_configuration_crash_handling_minidump_type_override);
HS_GLOBAL_EXTERNAL(net_config_crash_handling_ui_display_override, _hs_type_long_integer, &g_network_configuration_crash_handling_ui_display_override);
HS_GLOBAL_EXTERNAL(online_files_slowdown, _hs_type_long_integer, &g_online_files_test_slowdown_milliseconds);
HS_GLOBAL_EXTERNAL(debug_trace_main_events, _hs_type_boolean, &debug_trace_main_events);
HS_GLOBAL_EXTERNAL(force_xsync_memory_buyback, _hs_type_boolean, &force_xsync_memory_buyback);
HS_GLOBAL_EXTERNAL(bitmaps_trim_unused_pixels, _hs_type_boolean, &bitmaps_trim_unused_pixels);
HS_GLOBAL_EXTERNAL(bitmaps_interleave_compressed_bitmaps, _hs_type_boolean, &bitmaps_interleave_compressed_bitmaps);
HS_GLOBAL_EXTERNAL(ignore_predefined_performance_throttles, _hs_type_boolean, NULL); // $todo c_performance_throttles::m_ignore_predefined_performance_throttles in omaha/rasterizer/rasterizer_performance_throttles.cpp
HS_GLOBAL_EXTERNAL(enable_first_person_prediction, _hs_type_boolean, &enable_first_person_prediction);
HS_GLOBAL_EXTERNAL(enable_structure_prediction, _hs_type_boolean, &enable_structure_prediction);
HS_GLOBAL_EXTERNAL(cache_file_builder_dump_tag_sections, _hs_type_boolean, &g_cache_file_builder_dump_tag_sections);
HS_GLOBAL_EXTERNAL(minidump_force_regular_minidump_with_ui, _hs_type_boolean, &g_minidump_always_force_regular_minidumps_with_ui);
HS_GLOBAL_EXTERNAL(giant_custom_anim_recovery_time, _hs_type_real, &g_giant_custom_animation_recovery_time);
HS_GLOBAL_EXTERNAL(facial_animation_enable_lipsync, _hs_type_boolean, &g_enable_facial_animation_lipsync);
HS_GLOBAL_EXTERNAL(facial_animation_enable_gestures, _hs_type_boolean, &g_enable_facial_animation_gestures);
HS_GLOBAL_EXTERNAL(facial_animation_enable_noise, _hs_type_boolean, &g_enable_facial_animation_noise);
HS_GLOBAL_EXTERNAL(render_alpha_to_coverage, _hs_type_boolean, NULL); // $todo c_surface_tiling::g_use_alpha_to_coverage in omaha/rasterizer/rasterizer_surfaces.cpp
HS_GLOBAL_EXTERNAL(use_command_buffers, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(clear_command_buffer_cache, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(command_buffers_generated_per_frame, _hs_type_long_integer, NULL);
HS_GLOBAL_EXTERNAL(command_buffers_released_per_frame, _hs_type_long_integer, NULL);
HS_GLOBAL_EXTERNAL(command_buffer_release_threshold, _hs_type_real, NULL);
HS_GLOBAL_EXTERNAL(command_buffer_use_asynchronous, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(enable_sound_transmission, _hs_type_boolean, &enable_sound_transmission);
HS_GLOBAL_EXTERNAL(enable_audibility_generation, _hs_type_boolean, &enable_audibility_generation);
HS_GLOBAL_EXTERNAL(motion_blur_expected_dt, _hs_type_real, &g_motion_blur_expected_dt);
HS_GLOBAL_EXTERNAL(motion_blur_max, _hs_type_real, &g_motion_blur_max);
HS_GLOBAL_EXTERNAL(motion_blur_scale, _hs_type_real, &g_motion_blur_scale);
HS_GLOBAL_EXTERNAL(motion_blur_center_falloff_x, _hs_type_real, &g_motion_blur_center_falloff_x);
HS_GLOBAL_EXTERNAL(motion_blur_center_falloff_y, _hs_type_real, &g_motion_blur_center_falloff_y);
HS_GLOBAL_EXTERNAL(motion_blur_fps_threshold, _hs_type_real, NULL); // $todo c_blur::g_motion_blur_fps_threshold in omaha/render/render_blurs.cpp
HS_GLOBAL_EXTERNAL(antialias_blur_compare, _hs_type_boolean, NULL); // $todo c_blur::g_antialias_compare in omaha/render/render_blurs.cpp
HS_GLOBAL_EXTERNAL(antialias_fps_threshold, _hs_type_real, NULL); // $todo c_blur::g_antialias_fps_threshold in omaha/render/render_blurs.cpp
HS_GLOBAL_EXTERNAL(unicode_warn_on_truncation, _hs_type_boolean, &g_unicode_warn_on_string_truncation);
HS_GLOBAL_EXTERNAL(debug_determinism_version, _hs_type_long_integer, &debug_determinism_version);
HS_GLOBAL_EXTERNAL(debug_determinism_compatible_version, _hs_type_long_integer, &debug_determinism_compatible_version);
HS_GLOBAL_EXTERNAL(debug_fire_teams, _hs_type_boolean, &debug_fire_teams);
HS_GLOBAL_EXTERNAL(player_can_issue_fireteam_directive, _hs_type_boolean, &g_player_can_issue_fireteam_directives);
HS_GLOBAL_EXTERNAL(g_fireteam_target_selection_preference_bonus, _hs_type_real, &g_fireteam_target_selection_preference_bonus);
HS_GLOBAL_EXTERNAL(ai_fireteam_hold_distance, _hs_type_real, &ai_fireteam_hold_distance);
HS_GLOBAL_EXTERNAL(ai_fireteam_protect_leader, _hs_type_boolean, &ai_fireteam_protect_leader);
HS_GLOBAL_EXTERNAL(error_geometry_environment_enabled, _hs_type_boolean, &error_geometry_environment_enabled);
HS_GLOBAL_EXTERNAL(error_geometry_lightmap_enabled, _hs_type_boolean, &error_geometry_lightmap_enabled);
HS_GLOBAL_EXTERNAL(error_geometry_seam_enabled, _hs_type_boolean, &error_geometry_seam_enabled);
HS_GLOBAL_EXTERNAL(error_geometry_instance_enabled, _hs_type_boolean, &error_geometry_instance_enabled);
HS_GLOBAL_EXTERNAL(error_geometry_object_enabled, _hs_type_boolean, &error_geometry_object_enabled);
HS_GLOBAL_EXTERNAL(debug_objects_unit_melee, _hs_type_boolean, &debug_objects_unit_melee);
HS_GLOBAL_EXTERNAL(force_buffer_2_frames, _hs_type_boolean, &g_force_buffer_2_frames);
HS_GLOBAL_EXTERNAL(disable_render_state_cache_optimization, _hs_type_boolean, &g_disable_render_state_cache_optimization);
HS_GLOBAL_EXTERNAL(utility_drive_enabled, _hs_type_boolean, &g_has_utility_drive);
HS_GLOBAL_EXTERNAL(debug_objects_root_node_print, _hs_type_boolean, &debug_objects_root_node_print);
HS_GLOBAL_EXTERNAL(enable_better_cpu_gpu_sync, _hs_type_boolean, &g_enable_better_cpu_gpu_sync_hs_setting);
HS_GLOBAL_EXTERNAL(require_secure_cache_files, _hs_type_boolean, &g_require_secure_cache_files);
HS_GLOBAL_EXTERNAL(require_secure_variants, _hs_type_boolean, &g_require_secure_variants);
HS_GLOBAL_EXTERNAL(debug_aim_assist_targets_enabled, _hs_type_boolean, &debug_aim_assist_targets_enabled);
HS_GLOBAL_EXTERNAL(debug_aim_assist_targets_names, _hs_type_boolean, &debug_aim_assist_targets_names);
HS_GLOBAL_EXTERNAL(debug_aim_assist_vectors, _hs_type_boolean, &debug_aim_assist_vectors);
HS_GLOBAL_EXTERNAL(motion_blur_max_viewport_count, _hs_type_long_integer, &g_motion_blur_max_viewport_count);
HS_GLOBAL_EXTERNAL(cinematic_prediction_enable, _hs_type_boolean, &g_cinematic_prediction_enable);
HS_GLOBAL_EXTERNAL(skies_delete_on_zone_set_switch_enable, _hs_type_boolean, &g_skies_delete_on_zone_set_switch_enable);
HS_GLOBAL_EXTERNAL(reduce_widescreen_fov_during_cinematics, _hs_type_boolean, &g_reduce_widescreen_fov_during_cinematics);
HS_GLOBAL_EXTERNAL(cinematic_debugging_enable, _hs_type_boolean, &g_cinematic_debugging_enable);
HS_GLOBAL_EXTERNAL(cinematic_debugging_verbose_enable, _hs_type_boolean, &g_cinematic_debugging_verbose_enable);
HS_GLOBAL_EXTERNAL(import_sound_write_diagnostic_files, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(import_sound_cut_samples_simple, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(import_sound_cut_samples_search_count, _hs_type_long_integer, NULL);
HS_GLOBAL_EXTERNAL(import_sound_cut_samples_slope_count, _hs_type_long_integer, NULL);
HS_GLOBAL_EXTERNAL(sound_no_hdd_turn_on_the_juice, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(sound_no_hdd_caching_enabled, _hs_type_boolean, &sound_no_hdd_caching_enabled);
HS_GLOBAL_EXTERNAL(game_state_allow_insecure, _hs_type_boolean, &game_state_allow_insecure);
HS_GLOBAL_EXTERNAL(dump_cache_builder_determinism_log, _hs_type_boolean, &dump_cache_builder_determinism_log);
HS_GLOBAL_EXTERNAL(dump_cache_builder_determinism_log_full, _hs_type_boolean, &dump_cache_builder_determinism_log_full);
HS_GLOBAL_EXTERNAL(allow_insecure_resources, _hs_type_boolean, &allow_insecure_resources);
HS_GLOBAL_EXTERNAL(use_new_dialogue_stripping, _hs_type_boolean, &use_new_dialogue_stripping);
HS_GLOBAL_EXTERNAL(ragdoll_immediately_on_death, _hs_type_boolean, &ragdoll_immediately_on_death);
HS_GLOBAL_EXTERNAL(xsync_all_language_for_sound, _hs_type_boolean, &xsync_all_language_for_sound);
HS_GLOBAL_EXTERNAL(debug_sound_totals, _hs_type_boolean, &debug_sound_totals);
HS_GLOBAL_EXTERNAL(debug_sound_class_totals, _hs_type_boolean, &debug_sound_class_totals);
HS_GLOBAL_EXTERNAL(debug_multiplayer_object_properties, _hs_type_boolean, &debug_multiplayer_object_properties);
HS_GLOBAL_EXTERNAL(g_enable_debug_animation_solving, _hs_type_boolean, &g_enable_debug_animation_solving);
HS_GLOBAL_EXTERNAL(g_animation_debug_initial_camera_distance, _hs_type_real, &g_animation_debug_initial_camera_distance);
HS_GLOBAL_EXTERNAL(g_animation_debug_initial_target_vertical_offset, _hs_type_real, &g_animation_debug_initial_target_vertical_offset);
HS_GLOBAL_EXTERNAL(objective_player_can_buy_while_dead, _hs_type_boolean, &g_player_can_buy_while_dead);
HS_GLOBAL_EXTERNAL(objective_auto_switch_to_dead_cam_delay, _hs_type_real, &g_objective_auto_switch_to_dead_cam_delay);
HS_GLOBAL_EXTERNAL(objective_dead_cam_respawning_delay_before_voluntary_control_of_spawn, _hs_type_real, &g_objective_dead_cam_respawning_delay_before_voluntary_control_of_spawn);
HS_GLOBAL_EXTERNAL(objective_dead_cam_respawn_suppression, _hs_type_boolean, &g_objective_dead_cam_respawn_suppression);
HS_GLOBAL_EXTERNAL(objective_dead_cam_respawn_time_resets_when_switching_targets, _hs_type_boolean, &g_objective_dead_cam_respawn_time_resets_when_switching_targets);
HS_GLOBAL_EXTERNAL(objective_dead_cam_extermination_allows_push_to_respawn, _hs_type_boolean, &g_objective_dead_cam_extermination_allows_push_to_respawn);
HS_GLOBAL_EXTERNAL(objective_dead_cam_enable_push_to_respawn, _hs_type_boolean, &g_objective_dead_cam_enable_push_to_respawn);
HS_GLOBAL_EXTERNAL(objective_dead_cam_respawning_respawn_time_on_player_seconds, _hs_type_real, &g_objective_dead_cam_respawning_respawn_time_on_player_seconds);
HS_GLOBAL_EXTERNAL(objective_dead_cam_respawning_respawn_time_at_base_seconds, _hs_type_real, &g_objective_dead_cam_respawning_respawn_time_at_base_seconds);
HS_GLOBAL_EXTERNAL(objective_dead_cam_respawning_respawn_time_at_base_after_extermination_seconds, _hs_type_real, &g_objective_dead_cam_respawning_respawn_time_at_base_after_extermination_seconds);
HS_GLOBAL_EXTERNAL(objective_allow_laser_designation_selection_of_objectives, _hs_type_boolean, &g_objective_allow_laser_designation_selection_of_objectives);
HS_GLOBAL_EXTERNAL(objective_buy_menu_screen_button_override_dpad_up, _hs_type_boolean, &g_objective_buy_menu_screen_button_override_dpad_up);
HS_GLOBAL_EXTERNAL(requisition_auto_enter_drivers_seat_of_purchased_vehicles, _hs_type_boolean, &g_requisition_auto_enter_drivers_seat_of_purchased_vehicles);
HS_GLOBAL_EXTERNAL(requisition_enable_budget_limits, _hs_type_boolean, &g_requisition_enable_budget_limits);
HS_GLOBAL_EXTERNAL(laser_designation_control_enable, _hs_type_boolean, &g_laser_designation_control_enable);
HS_GLOBAL_EXTERNAL(laser_designation_control_as_toggle, _hs_type_boolean, &g_laser_designation_control_as_toggle);
HS_GLOBAL_EXTERNAL(laser_designation_allow_firing_at_own_laser, _hs_type_boolean, &g_laser_designation_allow_firing_at_own_laser);
HS_GLOBAL_EXTERNAL(laser_designation_requires_equipment, _hs_type_boolean, &g_laser_designation_requires_equipment);
HS_GLOBAL_EXTERNAL(laser_designation_laser_point_fade_out_seconds, _hs_type_real, &g_laser_designation_laser_point_fade_out_seconds);
HS_GLOBAL_EXTERNAL(net_show_simulation_quality_machine_index, _hs_type_long_integer, &g_simulation_quality_machine_index);
HS_GLOBAL_EXTERNAL(simulation_interpolation_visualize, _hs_type_boolean, &g_simulation_interpolation_visualize);
HS_GLOBAL_EXTERNAL(simulation_interpolation_disable_all_position_interpolation, _hs_type_boolean, &g_simulation_interpolation_disable_all_position_interpolation);
HS_GLOBAL_EXTERNAL(simulation_interpolation_disable_all_rotation_interpolation, _hs_type_boolean, &g_simulation_interpolation_disable_all_rotation_interpolation);
HS_GLOBAL_EXTERNAL(simulation_interpolation_force_all_interpolation_to_use_velocity_bumps, _hs_type_boolean, &g_simulation_interpolation_force_all_interpolation_to_use_velocity_bumps);
HS_GLOBAL_EXTERNAL(simulation_interpolation_force_all_interpolation_to_use_blending, _hs_type_boolean, &g_simulation_interpolation_force_all_interpolation_to_use_blending);
HS_GLOBAL_EXTERNAL(simulation_interpolation_use_override_position_config, _hs_type_boolean, &g_simulation_interpolation_use_override_position_config);
HS_GLOBAL_EXTERNAL(simulation_interpolation_use_override_rotation_config, _hs_type_boolean, &g_simulation_interpolation_use_override_rotation_config);
HS_GLOBAL_EXTERNAL(simulation_interpolation_force_all_interpolation_to_use_warps, _hs_type_boolean, &g_simulation_interpolation_force_all_interpolation_to_use_warps);
HS_GLOBAL_EXTERNAL(simulation_interpolation_disable_velocity_bumps, _hs_type_boolean, &g_simulation_interpolation_disable_velocity_bumps);
HS_GLOBAL_EXTERNAL(simulation_interpolation_disable_blends, _hs_type_boolean, &g_simulation_interpolation_disable_blends);
HS_GLOBAL_EXTERNAL(debug_instance_imposters, _hs_type_boolean, &g_debug_instance_imposters);
HS_GLOBAL_EXTERNAL(debug_instance_groups, _hs_type_boolean, &g_debug_instance_groups);
HS_GLOBAL_EXTERNAL(debug_instance_group_decorator_type, _hs_type_boolean, &g_debug_instance_group_decorator_types);
HS_GLOBAL_EXTERNAL(debug_instance_group_non_decorator_type, _hs_type_boolean, &g_debug_instance_group_non_decorator_types);
HS_GLOBAL_EXTERNAL(debug_instance_group_members, _hs_type_boolean, &g_debug_instance_group_members);
HS_GLOBAL_EXTERNAL(debug_instance_group_bounds, _hs_type_boolean, &g_debug_instance_group_bounds);
HS_GLOBAL_EXTERNAL(render_debug_big_battle_squads, _hs_type_boolean, &g_render_debug_big_battle_squads);
HS_GLOBAL_EXTERNAL(megalo_debug, _hs_type_boolean, &megalo_debug);
HS_GLOBAL_EXTERNAL(megalo_debug_filter_lists, _hs_type_boolean, &megalo_debug_filter_lists);
HS_GLOBAL_EXTERNAL(debug_objects_physics_models_render_polyhedron_points, _hs_type_boolean, &debug_objects_physics_models_render_polyhedron_points);
HS_GLOBAL_EXTERNAL(net_pretend_latency, _hs_type_long_integer, &g_network_pretend_latency_msec);
HS_GLOBAL_EXTERNAL(net_force_voice_transmission_frequency, _hs_type_real, &g_voice_transmission_frequency_override);
HS_GLOBAL_EXTERNAL(cache_file_builder_allow_invalid_map_sizes, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(weapon_barrel_create_projectiles_log, _hs_type_boolean, &g_weapon_barrel_create_projectiles_log);
HS_GLOBAL_EXTERNAL(display_prefetch_progress, _hs_type_boolean, &display_prefetch_progress);
HS_GLOBAL_EXTERNAL(cache_file_builder_unshare_unique_map_locations, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(damage_response_ignore_seat_ejection, _hs_type_boolean, &g_damage_response_ignore_seat_ejection);
HS_GLOBAL_EXTERNAL(spawning_unseen_spawning_cone_distance, _hs_type_real, &g_unseen_spawning_cone_distance);
HS_GLOBAL_EXTERNAL(spawning_unseen_spawning_cone_angle, _hs_type_real, &g_unseen_spawning_cone_angle_degrees);
HS_GLOBAL_EXTERNAL(respawn_players_into_friendly_vehicle, _hs_type_boolean, &g_player_respawn_into_friendly_vehicle);
HS_GLOBAL_EXTERNAL(damage_use_prototype_logic, _hs_type_boolean, &g_damage_use_prototype_logic);
HS_GLOBAL_EXTERNAL(aim_assist_log, _hs_type_boolean, &g_aim_assist_log);
HS_GLOBAL_EXTERNAL(use_old_object_node_matrix_computation_method, _hs_type_boolean, &use_old_object_node_matrix_computation_method);
HS_GLOBAL_EXTERNAL(player_profile_read_minimum_duration_milliseconds, _hs_type_long_integer, &g_player_profile_read_minimum_duration_milliseconds);
HS_GLOBAL_EXTERNAL(player_profile_write_minimum_duration_milliseconds, _hs_type_long_integer, &g_player_profile_write_minimum_duration_milliseconds);
HS_GLOBAL_EXTERNAL(player_profile_bypass_hash_check, _hs_type_boolean, &g_player_profile_bypass_hash_check);
HS_GLOBAL_EXTERNAL(debug_main_time_throttle_when_matching_remote_time, _hs_type_boolean, &g_debug_main_time_throttle_when_matching_remote_time);
HS_GLOBAL_EXTERNAL(debug_performances, _hs_type_boolean, &debug_performances);
HS_GLOBAL_EXTERNAL(debug_performance_name, _hs_type_string_id, &debug_performance_name);
HS_GLOBAL_EXTERNAL(megalo_profiling_mode, _hs_type_long_integer, &megalo_profiling_mode);
HS_GLOBAL_EXTERNAL(megalo_filter_iteration_enabled, _hs_type_boolean, &megalo_filter_iteration_enabled);
HS_GLOBAL_EXTERNAL(net_force_sync_turbo_channel, _hs_type_long_integer, &net_force_sync_turbo_channel);
HS_GLOBAL_EXTERNAL(net_force_sync_turbo_all, _hs_type_boolean, &net_force_sync_turbo_all);
HS_GLOBAL_EXTERNAL(net_force_sync_turbo_none, _hs_type_boolean, &net_force_sync_turbo_none);
HS_GLOBAL_EXTERNAL(g_voice_force_global_repeater_use, _hs_type_boolean, &g_voice_force_global_repeater_use);
HS_GLOBAL_EXTERNAL(g_voice_randomize_repeater_allocation, _hs_type_boolean, &g_voice_randomize_repeater_allocation);
HS_GLOBAL_EXTERNAL(g_voice_force_host_to_be_only_repeater, _hs_type_boolean, &g_voice_force_host_to_be_only_repeater);
HS_GLOBAL_EXTERNAL(g_fade_to_black_enabled, _hs_type_boolean, &g_fade_to_black_enabled);
HS_GLOBAL_EXTERNAL(debug_weapon_tracking, _hs_type_boolean, &debug_weapon_tracking);
HS_GLOBAL_EXTERNAL(debug_unit_tracking, _hs_type_boolean, &debug_unit_tracking);
HS_GLOBAL_EXTERNAL(superforge, _hs_type_boolean, &superforge);
HS_GLOBAL_EXTERNAL(debug_melee_dash, _hs_type_boolean, &debug_melee_dash);
HS_GLOBAL_EXTERNAL(g_use_halo3_and_atlas_shipping_leftover_ticks_approach, _hs_type_boolean, &g_use_halo3_and_atlas_shipping_leftover_ticks_approach);
HS_GLOBAL_EXTERNAL(g_debug_draw_observer, _hs_type_boolean, &g_debug_draw_observer);
HS_GLOBAL_EXTERNAL(g_use_old_player_control_timing_algorithm, _hs_type_boolean, &g_use_old_player_control_timing_algorithm);
HS_GLOBAL_EXTERNAL(g_disable_input_adjustment, _hs_type_boolean, &g_disable_input_adjustment);
HS_GLOBAL_EXTERNAL(g_main_debug_fake_game_ticks, _hs_type_boolean, &g_main_debug_fake_game_ticks);
HS_GLOBAL_EXTERNAL(g_main_debug_fake_game_ticks_duration_milliseconds, _hs_type_long_integer, &g_main_debug_fake_game_ticks_duration_milliseconds);
HS_GLOBAL_EXTERNAL(g_wait_for_previous_frame_swap, _hs_type_boolean, &g_wait_for_previous_frame_swap);
HS_GLOBAL_EXTERNAL(g_force_main_time_update_seconds_elapsed, _hs_type_real, &g_force_main_time_update_seconds_elapsed);
HS_GLOBAL_EXTERNAL(g_main_always_publish_on_game_tick, _hs_type_boolean, &g_main_always_publish_on_game_tick);
HS_GLOBAL_EXTERNAL(display_client_synchronous_input_lag, _hs_type_boolean, &g_display_client_synchronous_input_lag);
HS_GLOBAL_EXTERNAL(g_player_reward_persistence_dump_lsp_upload_blf, _hs_type_boolean, &g_player_reward_persistence_dump_lsp_upload_blf);
HS_GLOBAL_EXTERNAL(reward_persistence_lsp_sync_minimum_duration_seconds, _hs_type_long_integer, &g_player_reward_persistence_lsp_sync_minimum_duration_seconds);
HS_GLOBAL_EXTERNAL(debug_use_omaha_synchronous_game_time_matching, _hs_type_boolean, &debug_use_omaha_synchronous_game_time_matching);
HS_GLOBAL_EXTERNAL(rewards_disable_lsp_synchronization, _hs_type_boolean, &g_player_reward_disable_lsp_syncs);
HS_GLOBAL_EXTERNAL(rewards_disable_cookie_daily_caps, _hs_type_boolean, &g_player_reward_disable_cookie_daily_caps);
HS_GLOBAL_EXTERNAL(rewards_commendations_allow_for_offline_rewards_users, _hs_type_boolean, &g_allow_offline_commendations);
HS_GLOBAL_EXTERNAL(rewards_disable_automatic_purchase_sanitization, _hs_type_boolean, &g_rewards_disable_automatic_purchase_sanitization);
HS_GLOBAL_EXTERNAL(assert_on_weak_damage_owner_code, _hs_type_boolean, &g_assert_on_weak_damage_owner_code);
HS_GLOBAL_EXTERNAL(watermark_enabled, _hs_type_boolean, &g_watermark_enabled);
HS_GLOBAL_EXTERNAL(watermark_compass_enabled, _hs_type_boolean, &g_watermark_compass_enabled);
HS_GLOBAL_EXTERNAL(chud_cache_render_data, _hs_type_boolean, &g_chud_cache_render_data);
HS_GLOBAL_EXTERNAL(net_debug_channel_to_graph, _hs_type_long_integer, &g_net_debug_channel_to_graph);
HS_GLOBAL_EXTERNAL(net_dump_network_statistics_on_upload, _hs_type_boolean, &net_dump_network_statistics_on_upload);
HS_GLOBAL_EXTERNAL(net_host_selection_logging_verbose, _hs_type_boolean, &net_host_selection_logging_verbose);
HS_GLOBAL_EXTERNAL(clients_always_respect_action_priority_for_weapon_switch, _hs_type_boolean, &g_clients_always_respect_action_priority_for_weapon_switch);
HS_GLOBAL_EXTERNAL(render_debug_visibility_bounding_sphere_scale, _hs_type_real, &g_visibility_bounding_sphere_scale);
HS_GLOBAL_EXTERNAL(game_engine_events_show_even_with_unparsed_tokens, _hs_type_boolean, &g_debug_show_game_engine_events_even_with_unparsed_tokens);
HS_GLOBAL_EXTERNAL(debug_button_action_mapping_active, _hs_type_boolean, &g_debug_button_action_mapping_active);
HS_GLOBAL_EXTERNAL(randomize_player_appearance_on_spawn, _hs_type_boolean, &g_randomize_player_appearance);
HS_GLOBAL_EXTERNAL(render_debug_pause_aging, _hs_type_boolean, &g_render_debug_pause_aging);
HS_GLOBAL_EXTERNAL(main_disable_pix_counters, _hs_type_boolean, &g_main_disable_pix_counters);
HS_GLOBAL_EXTERNAL(net_always_record_bandwidth, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(use_playtest_rasterizer_throttle, _hs_type_boolean, NULL); // $todo c_performance_throttles::m_force_playtest_performance_throttles in omaha/rasterizer/rasterizer_performance_throttles.cpp
HS_GLOBAL_EXTERNAL(render_debug_game_grief, _hs_type_boolean, &g_render_debug_game_grief);
HS_GLOBAL_EXTERNAL(render_debug_players_probability_of_winning, _hs_type_boolean, &g_render_debug_players_probability_of_winning);
HS_GLOBAL_EXTERNAL(chud_state_debug_flag, _hs_type_boolean, &g_chud_scripted_flag_enabled);
HS_GLOBAL_EXTERNAL(render_invisible_models, _hs_type_boolean, &render_invisible_models);
HS_GLOBAL_EXTERNAL(main_block_simulate_ms, _hs_type_long_integer, &g_main_block_simulate_ms);
HS_GLOBAL_EXTERNAL(net_block_simulate_ms, _hs_type_long_integer, &g_main_net_block_simulate_ms);
HS_GLOBAL_EXTERNAL(net_message_queue_stress_test_pct, _hs_type_long_integer, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(convex_decomposition_enabled, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(transport_force_shutdown, _hs_type_long_integer, &g_transport_force_shutdown);
HS_GLOBAL_EXTERNAL(prune_globals_for_gametype, _hs_type_boolean, &g_prune_globals_for_scenario_type);
HS_GLOBAL_EXTERNAL(disable_saved_film_history, _hs_type_boolean, &g_disable_saved_film_history);
HS_GLOBAL_EXTERNAL(allow_vehicle_to_vehicle_boarding, _hs_type_boolean, &g_allow_vehicle_to_vehicle_boarding);
HS_GLOBAL_EXTERNAL(visibility_query_plane_count, _hs_type_long_integer, &g_visibility_frustum_plane_count);
HS_GLOBAL_EXTERNAL(jumperjumper_enabled, _hs_type_boolean, &g_jumperjumper_enabled);
HS_GLOBAL_EXTERNAL(net_banhammer_lsp_sync_enabled, _hs_type_boolean, &g_network_banhammer_lsp_sync_enabled);
HS_GLOBAL_EXTERNAL(supply_depot_notification_enabled, _hs_type_boolean, &g_cui_supply_depot_notification_enabled);
HS_GLOBAL_EXTERNAL(nag_messages_enabled, _hs_type_boolean, &g_cui_nag_messages_enabled);
HS_GLOBAL_EXTERNAL(film_farm_enabled, _hs_type_boolean, &g_film_farm_enabled);
HS_GLOBAL_EXTERNAL(net_log_all_message_queue_state, _hs_type_boolean, NULL); // $todo unnamed global in omaha/networking/network_globals.cpp
HS_GLOBAL_EXTERNAL(debug_havok_memory, _hs_type_boolean, &debug_havok_memory);
HS_GLOBAL_EXTERNAL(render_transparents_bucket_low_res, _hs_type_long_integer, &render_transparents_bucket_low_res);
HS_GLOBAL_EXTERNAL(observer_collision_speed_scale, _hs_type_real, &observer_collision_speed_scale);
HS_GLOBAL_EXTERNAL(leave_bonobo_init_in_place, _hs_type_boolean, &g_leave_bonobo_init_in_place);
HS_GLOBAL_EXTERNAL(render_pre_placed_lights, _hs_type_boolean, NULL); // $todo c_lights_view::g_render_pre_placed_lights in omaha/render/render_lights.cpp
HS_GLOBAL_EXTERNAL(allow_spawning_with_no_spawn_points, _hs_type_boolean, &g_allow_spawning_with_no_spawn_points);
HS_GLOBAL_EXTERNAL(cui_service_record_test_enabled, _hs_type_boolean, &g_cui_service_record_test_enabled);
HS_GLOBAL_EXTERNAL(debug_aim_assist_lead_vectors_disabled, _hs_type_boolean, &debug_aim_assist_lead_vectors_disabled);
HS_GLOBAL_EXTERNAL(first_person_motion_blur_speed_mapping_scale, _hs_type_real, NULL); // $todo c_screenspace_antialias_scale_hack::first_person_speed_mapping_scale in graphicslib/screenspace_antialias_hack.cpp
HS_GLOBAL_EXTERNAL(first_person_motion_blur_speed_mapping_offset, _hs_type_real, NULL); // $todo c_screenspace_antialias_scale_hack::first_person_speed_mapping_offset in graphicslib/screenspace_antialias_hack.cpp
HS_GLOBAL_EXTERNAL(special_object_motion_blur_speed_mapping_scale, _hs_type_real, NULL); // $todo c_screenspace_antialias_scale_hack::special_object_speed_mapping_scale in graphicslib/screenspace_antialias_hack.cpp
HS_GLOBAL_EXTERNAL(special_object_motion_blur_speed_mapping_offset, _hs_type_real, NULL); // $todo c_screenspace_antialias_scale_hack::special_object_speed_mapping_offset in graphicslib/screenspace_antialias_hack.cpp
HS_GLOBAL_EXTERNAL(debug_suppress_crosshair_player_names, _hs_type_boolean, &g_debug_suppress_crosshair_player_names);
HS_GLOBAL_EXTERNAL(debug_suppress_all_game_engine_player_names, _hs_type_boolean, &g_debug_suppress_all_game_engine_player_names);
HS_GLOBAL_EXTERNAL(mirror_context_tracking_enabled, _hs_type_boolean, &mirror_context_tracking_enabled);
HS_GLOBAL_EXTERNAL(debug_airstrike, _hs_type_boolean, &debug_airstrike);
HS_GLOBAL_EXTERNAL(cui_debug_window_index, _hs_type_boolean, NULL); // $todo g_cui_debug_window_index in omaha/interface/cui/debug/cui_debug.cpp
HS_GLOBAL_EXTERNAL(cui_render_debug_enabled, _hs_type_boolean, &g_cui_render_debug_enabled);
HS_GLOBAL_EXTERNAL(guardian_kills_awarded_to_most_damage, _hs_type_boolean, &g_guardian_kills_awarded_to_most_damage);
HS_GLOBAL_EXTERNAL(render_coop_spawn_safety_status_tests, _hs_type_boolean, &g_render_coop_spawn_safety_status_tests);
HS_GLOBAL_EXTERNAL(network_friends_leaderboard_test_enabled, _hs_type_boolean, &g_network_friends_leaderboard_test_enabled);
HS_GLOBAL_EXTERNAL(decal_bias_coeff_d, _hs_type_real, &decal_bias_coeff_d);
HS_GLOBAL_EXTERNAL(decal_bias_coeff_e, _hs_type_real, &decal_bias_coeff_e);
HS_GLOBAL_EXTERNAL(dump_game_options_on_establish_fail, _hs_type_boolean, &g_dump_game_options_on_establish_fail);
HS_GLOBAL_EXTERNAL(shadow_apply_depth_bias, _hs_type_real, &g_shadow_apply_depth_bias);
HS_GLOBAL_EXTERNAL(shadow_apply_slope_depth_bias, _hs_type_real, &g_shadow_apply_slope_depth_bias);
HS_GLOBAL_EXTERNAL(campaign_save_tracker_test_content_item_exists, _hs_type_long_integer, &g_campaign_save_tracker_test_content_item_exists);
HS_GLOBAL_EXTERNAL(override_file_transfer_upstream_quota_bytes_per_second, _hs_type_long_integer, &g_test_upstream_quota_override);
HS_GLOBAL_EXTERNAL(enable_prefetch_resource_defragmentation, _hs_type_boolean, &g_enable_prefetch_resource_defragmentation);
HS_GLOBAL_EXTERNAL(player_respawn_check_airborne, _hs_type_boolean, &g_players_respawn_perform_airborne_safety_check);
HS_GLOBAL_EXTERNAL(profiler_export_enabled, _hs_type_boolean, &g_profiler_export_enabled);
HS_GLOBAL_EXTERNAL(use_command_buffer_shadow_generate, _hs_type_boolean, &g_use_command_buffer_shadow_generate);
HS_GLOBAL_EXTERNAL(rasterizer_profiler_single_callback_enabled, _hs_type_boolean, &g_rasterizer_profiler_single_callback_enabled);
HS_GLOBAL_EXTERNAL(shadow_generate_dynamic_lights_depth_bias, _hs_type_real, &g_shadow_generate_dynamic_lights_depth_bias);
HS_GLOBAL_EXTERNAL(shadow_generate_dynamic_lights_slope_depth_bias, _hs_type_real, &g_shadow_generate_dynamic_lights_slope_depth_bias);
HS_GLOBAL_EXTERNAL(shadow_generate_depth_bias, _hs_type_real, &g_shadow_generate_depth_bias);
HS_GLOBAL_EXTERNAL(shadow_generate_slope_depth_bias, _hs_type_real, &g_shadow_generate_slope_depth_bias);
HS_GLOBAL_EXTERNAL(imposter_cache_build, _hs_type_boolean, &g_imposter_cache_build);
HS_GLOBAL_EXTERNAL(mvar_files_enabled, _hs_type_boolean, &g_mvar_files_enabled);
HS_GLOBAL_EXTERNAL(mglo_files_enabled, _hs_type_boolean, &g_mglo_files_enabled);
HS_GLOBAL_EXTERNAL(imposter_capturing, _hs_type_boolean, &g_imposter_capturing);
HS_GLOBAL_EXTERNAL(debug_snap_to_map_variant, _hs_type_boolean, &g_debug_snap_to_map_variant);
HS_GLOBAL_EXTERNAL(enable_initial_bink_reclaim, _hs_type_boolean, &g_enable_initial_bink_reclaim);
HS_GLOBAL_EXTERNAL(map_variant_debug, _hs_type_boolean, &map_variant_debug);
HS_GLOBAL_EXTERNAL(map_variant_debug_objects, _hs_type_boolean, &map_variant_debug_objects);
HS_GLOBAL_EXTERNAL(display_simulation_profiler_events, _hs_type_boolean, NULL);
HS_GLOBAL_EXTERNAL(render_max_z_prepass_splitscreen_count, _hs_type_long_integer, &g_max_player_window_count_z_prepass);
HS_GLOBAL_EXTERNAL(player_grade_override_cap, _hs_type_long_integer, &g_player_grade_override_cap);
HS_GLOBAL_EXTERNAL(player_sub_grade_override_cap, _hs_type_long_integer, &g_player_sub_grade_override_cap);

hs_global_external * hs_external_globals[] =
{
	&enable_melee_action_definition,
	&debug_no_drawing_definition,
	&debug_force_all_player_views_to_default_player_definition,
	&debug_force_player_view_count_definition,
	&debug_render_freeze_definition,
	&debug_render_player_freeze_definition,
	&debug_render_horizontal_splitscreen_definition,
	&debug_load_panic_to_main_menu_definition,
	&display_framerate_definition,
	&display_pulse_rates_definition,
	&display_throttle_rates_definition,
	&display_lag_times_definition,
	&display_frame_deltas_definition,
	&console_status_string_render_definition,
	&console_pauses_game_definition,
	&framerate_infinite_definition,
	&framerate_debug_definition,
	&framerate_use_system_time_definition,
	&framerate_stabilization_definition,
	&g_animation_debug_rendering_on_definition,
	&g_animation_debug_view_type_selected_definition,
	&g_animation_debug_current_target_definition,
	&debug_controller_latency_definition,
	&debug_physical_memory_definition,
	&terminal_render_definition,
	&events_debug_spam_render_definition,
	&console_dump_to_debug_display_definition,
	&camera_fov_definition,
	&camera_yaw_scale_definition,
	&camera_pitch_scale_definition,
	&camera_forward_scale_definition,
	&camera_side_scale_definition,
	&camera_up_scale_definition,
	&flying_camera_maximum_boost_speed_definition,
	&flying_camera_movement_delay_definition,
	&flying_camera_has_collision_definition,
	&flying_camera_use_old_controls_definition,
	&editor_director_mouse_wheel_speed_enabled_definition,
	&async_display_statistics_definition,
	&suppress_upload_debug_definition,
	&lightmap_pointsample_definition,
	&debug_no_frustum_clip_definition,
	&debug_camera_projection_definition,
	&debug_bink_definition,
	&game_paused_definition,
	&game_speed_definition,
	&game_time_lock_definition,
	&game_time_statistics_definition,
	&map_info_debug_definition,
	&debug_game_save_definition,
	&recover_saved_games_hack_definition,
	&game_state_verify_on_write_definition,
	&game_state_verify_on_read_definition,
	&debug_verify_game_variant_settings_definition,
	&debug_globals_empty_definition,
	&dont_load_material_effects_definition,
	&editor_strip_dialogue_sounds_definition,
	&scenario_load_fast_definition,
	&scenario_load_fast_and_playable_definition,
	&prune_global_use_empty_definition,
	&prune_global_material_effects_definition,
	&prune_scenario_lightmaps_definition,
	&prune_scenario_add_single_bsp_zones_definition,
	&prune_scenario_force_single_bsp_zone_set_definition,
	&prune_scenario_for_environment_editing_definition,
	&prune_scenario_for_environment_finishing_definition,
	&prune_scenario_for_environment_pathfinding_definition,
	&prune_scenario_for_environment_editing_keep_cinematics_definition,
	&prune_scenario_for_environment_editing_keep_scenery_definition,
	&prune_scenario_use_gray_shader_definition,
	&prune_global_dialog_sounds_definition,
	&prune_facial_animation_data_definition,
	&prune_error_geometry_definition,
	&pruning_keep_scripts_definition,
	&prune_global_definition,
	&prune_global_keep_playable_definition,
	&variant_culling_enabled_definition,
	&material_culling_enabled_definition,
	&display_precache_progress_definition,
	&log_precache_progress_definition,
	&fake_precache_percentage_definition,
	&force_aligned_utility_drive_definition,
	&debug_object_garbage_collection_definition,
	&debug_object_dump_log_definition,
	&allow_all_sounds_on_player_definition,
	&disable_player_rotation_definition,
	&player_rotation_scale_definition,
	&debug_player_respawn_definition,
	&debug_survival_mode_definition,
	&survival_performance_mode_definition,
	&debug_survival_mode_infinite_lives_definition,
	&debug_survival_mode_respawn_if_iron_definition,
	&g_synchronous_client_maximum_catchup_chunk_size_definition,
	&g_editor_maximum_edited_object_speed_definition,
	&g_editor_edited_object_spring_constant_definition,
	&g_editor_maximum_rotation_speed_definition,
	&chud_enabled_definition,
	&chud_debug_grid_definition,
	&chud_debug_messages_definition,
	&chud_debug_crosshair_definition,
	&chud_debug_metagame_definition,
	&chud_debug_reticle_radius_definition,
	&chud_debug_highlight_object_definition,
	&chud_debug_highlight_object_color_red_definition,
	&chud_debug_highlight_object_color_green_definition,
	&chud_debug_highlight_object_color_blue_definition,
	&chud_debug_highlight_object_color_alpha_definition,
	&chud_debug_animation_speed_definition,
	&debug_animation_override_blend_channel_input_definition,
	&debug_animation_blend_test_parent_relative_definition,
	&debug_animation_blend_test_horizontal_definition,
	&debug_animation_blend_test_vertical_definition,
	&debug_animation_snap_nearest_pose_blend_definition,
	&debug_animation_object_space_offset_disable_definition,
	&debug_animation_fik_correction_enable_definition,
	&debug_animation_fik_subframe_precision_enable_definition,
	&debug_animation_object_space_offset_draw_definition,
	&debug_animation_ik_chains_disable_definition,
	&debug_animation_footlock_disable_definition,
	&debug_animation_footlock_locking_disable_definition,
	&debug_animation_precomputed_velocity_boundaries_disable_definition,
	&debug_animation_ik_sets_disable_definition,
	&debug_animation_gait_preserve_frame_ratio_definition,
	&debug_animation_move_preserve_frame_ratio_definition,
	&debug_animation_root_offset_disable_definition,
	&debug_animation_camera_offset_disable_definition,
	&debug_animation_unsafe_debug_enable_definition,
	&debug_animation_maximum_channels_displayed_definition,
	&debug_animation_footlock_draw_definition,
	&debug_animation_footlock_draw_raw_definition,
	&debug_animation_footlock_draw_turned_definition,
	&debug_animation_footlock_draw_fitted_definition,
	&debug_animation_footlock_draw_turn_sampling_definition,
	&debug_animation_footlock_draw_grid_sampling_definition,
	&debug_animation_footlock_draw_raycast_definition,
	&debug_animation_footlock_draw_contact_definition,
	&debug_animation_footlock_draw_displacement_definition,
	&debug_animation_turn_radius_draw_definition,
	&debug_animation_assassination_selection_definition,
	&debug_animation_phonebooth_test_draw_definition,
	&debug_animation_phonebooth_draw_time_definition,
	&debug_pose_overlay_force_interpolation_across_sphere_definition,
	&debug_enable_press_to_assassinate_definition,
	&debug_enable_same_team_assassinate_definition,
	&debug_enable_force_phonebooth_assassinate_definition,
	&debug_unit_all_animations_definition,
	&debug_unit_animations_definition,
	&debug_unit_illumination_definition,
	&debug_unit_active_camo_frequency_modulator_definition,
	&debug_unit_active_camo_frequency_modulator_bias_definition,
	&debug_player_melee_attack_definition,
	&debug_boarding_force_enemy_definition,
	&enable_animation_decompression_cache_definition,
	&enable_animation_influenced_flight_definition,
	&enable_flight_noise_definition,
	&enable_player_transitions_definition,
	&enable_pain_screen_aim_fixup_definition,
	&disable_node_interpolation_definition,
	&disable_analog_movement_definition,
	&disable_transition_animations_definition,
	&disable_animated_source_interpolation_definition,
	&debug_enable_easy_weapon_down_claw_definition,
	&debug_vehicle_animated_trick_animation_name_definition,
	&debug_vehicle_animated_trick_camera_name_definition,
	&debug_orbiting_camera_maximum_distance_override_definition,
	&cheat_deathless_player_definition,
	&cheat_valhalla_definition,
	&cheat_jetpack_definition,
	&cheat_infinite_ammo_definition,
	&cheat_bottomless_clip_definition,
	&cheat_bump_possession_definition,
	&cheat_super_jump_definition,
	&cheat_reflexive_damage_effects_definition,
	&cheat_medusa_definition,
	&cheat_omnipotent_definition,
	&cheat_controller_definition,
	&cheat_chevy_definition,
	&cheat_porcupine_definition,
	&cheat_infinite_equipment_energy_definition,
	&effects_corpse_nonviolent_definition,
	&debug_effects_nonviolent_definition,
	&debug_effects_locations_definition,
	&effects_enable_definition,
	&debug_effects_allocation_definition,
	&debug_effects_play_distances_definition,
	&debug_effects_lightprobe_sampling_definition,
	&player_effects_enabled_definition,
	&g_animation_statistic_accumulator_enabled_definition,
	&sound_global_room_gain_definition,
	&sound_direct_path_gain_definition,
	&enable_pc_sound_definition,
	&debug_sound_definition,
	&debug_looping_sound_definition,
	&debug_sound_channels_definition,
	&debug_sound_channels_fadeout_definition,
	&debug_sound_spatialized_definition,
	&debug_sound_spatialized_fadeout_definition,
	&debug_platform_sound_channels_definition,
	&debug_sound_reverb_definition,
	&sound_cache_list_definition,
	&debug_speaker_output_peak_definition,
	&debug_speaker_output_rms_definition,
	&debug_duckers_definition,
	&debug_sound_listeners_definition,
	&debug_sound_force_first_person_listener_definition,
	&debug_sound_reference_counts_definition,
	&debug_sound_environment_parameters_definition,
	&debug_sound_channel_overflow_definition,
	&debug_sound_impulse_time_definition,
	&debug_sound_impulse_spam_definition,
	&debug_sound_stabbed_definition,
	&sound_enable_expensive_obstruction_definition,
	&sound_enable_new_obstruction_collision_definition,
	&debug_sound_enable_multithreaded_definition,
	&debug_acoustics_definition,
	&light_local_basis_definition,
	&collision_log_render_definition,
	&collision_log_detailed_definition,
	&collision_log_extended_definition,
	&collision_log_totals_only_definition,
	&collision_log_time_definition,
	&havok_collision_tolerance_definition,
	&havok_debug_mode_definition,
	&havok_thread_count_definition,
	&havok_environment_type_definition,
	&havok_shape_radius_definition,
	&havok_jumping_beans_definition,
	&havok_disable_deactivation_definition,
	&havok_deactivation_reference_distance_definition,
	&havok_weld_environment_definition,
	&havok_batch_add_entities_disabled_definition,
	&havok_shape_cache_definition,
	&havok_shape_cache_debug_definition,
	&havok_enable_back_stepping_definition,
	&havok_enable_sweep_shapes_definition,
	&havok_display_stats_definition,
	&havok_initialize_profiling_definition,
	&impacts_debug_definition,
	&proxies_debug_definition,
	&collision_damage_debug_definition,
	&havok_play_impact_effects_definition,
	&havok_play_biped_impact_effects_definition,
	&physics_debug_definition,
	&havok_cleanup_inactive_agents_definition,
	&havok_render_environment_queries_definition,
	&havok_pause_time_on_find_initial_contact_points_definition,
	&disable_expensive_physics_rebuilding_definition,
	&minimum_havok_object_acceleration_definition,
	&minimum_havok_biped_object_acceleration_definition,
	&debug_object_scheduler_definition,
	&render_debug_turn_on_cache_state_definition,
	&debug_use_black_for_missing_instances_definition,
	&render_environment_definition,
	&render_structure_definition,
	&render_per_vertex_lit_environment_definition,
	&render_per_pixel_lit_enviroment_definition,
	&render_single_probe_lit_environment_definition,
	&render_cluster_enabled_definition,
	&render_objects_definition,
	&render_lightmap_shadows_definition,
	&render_rain_definition,
	&render_rain_particles_definition,
	&render_light_volume_rain_particles_definition,
	&render_light_volume_rain_sheets_definition,
	&render_rain_from_design_tag_definition,
	&render_rain_occluder_as_normal_object_definition,
	&render_debug_enable_first_person_squish_definition,
	&render_tessellated_mesh_definition,
	&render_lightmap_shadows_apply_definition,
	&render_lights_definition,
	&render_water_tessellated_definition,
	&render_water_wireframe_definition,
	&render_water_interaction_definition,
	&render_water_definition,
	&render_water_refraction_definition,
	&render_debug_occlusion_bsp_index_definition,
	&render_debug_occlusion_instance_index_definition,
	&render_tessellated_wireframe_definition,
	&render_first_person_definition,
	&render_debug_mode_definition,
	&render_debug_safe_frame_bounds_definition,
	&render_debug_aspect_ratio_scale_definition,
	&render_debug_force_4x3_aspect_ratio_definition,
	&render_debug_transparents_definition,
	&render_debug_slow_transparents_definition,
	&render_transparents_definition,
	&render_low_res_transparents_definition,
	&render_debug_transparent_cull_definition,
	&render_debug_transparent_cull_flip_definition,
	&render_debug_transparent_sort_method_definition,
	&render_debug_lens_flares_definition,
	&render_debug_shield_instrumentation_definition,
	&render_instanced_geometry_definition,
	&render_sky_definition,
	&render_lens_flares_definition,
	&render_decals_definition,
	&neuticle_render_definition,
	&neuticle_update_definition,
	&neuticle_spawn_definition,
	&render_decorators_definition,
	&render_infinite_decorators_definition,
	&render_decorators_lod_mask_definition,
	&render_decorators_decimation_test_definition,
	&light_decorators_definition,
	&render_decorator_bounds_definition,
	&render_decorator_spheres_definition,
	&render_decorator_descriptions_definition,
	&render_debug_force_cinematic_lights_definition,
	&render_debug_pix_events_definition,
	&render_atmosphere_cluster_blend_data_definition,
	&render_debug_display_command_buffer_data_definition,
	&render_cloud_texture_definition,
	&render_debug_enable_z_prepass_definition,
	&render_debug_instance_occlusion_definition,
	&render_debug_screen_shaders_definition,
	&render_debug_screen_effects_definition,
	&render_screen_effects_definition,
	&render_debug_acoustic_sectors_definition,
	&render_debug_weather_dumplings_definition,
	&render_debug_atmosphere_dumplings_definition,
	&render_debug_min_single_pass_rendering_distance_definition,
	&render_pc_specular_definition,
	&render_pc_albedo_lighting_definition,
	&render_debug_save_surface_definition,
	&render_screen_flashes_definition,
	&texture_camera_near_plane_definition,
	&texture_camera_exposure_definition,
	&texture_camera_illum_scale_definition,
	&render_near_clip_distance_definition,
	&render_far_clip_distance_definition,
	&render_exposure_stops_definition,
	&display_exposure_definition,
	&render_HDR_target_stops_definition,
	&render_surface_LDR_mode_definition,
	&render_surface_HDR_mode_definition,
	&render_first_person_fov_scale_definition,
	&rasterizer_triliner_threshold_definition,
	&rasterizer_present_immediate_threshold_definition,
	&tiling_definition,
	&render_screen_res_definition,
	&render_tiling_resolve_fragment_index_definition,
	&render_tiling_viewport_offset_x_definition,
	&render_tiling_viewport_offset_y_definition,
	&render_force_anisotropic_mode_definition,
	&render_force_anisotropic_level_definition,
	&render_force_max_mipmap_level_definition,
	&render_force_min_mipmap_level_definition,
	&render_force_mipmap_lodbias_definition,
	&render_alpha_test_reference_definition,
	&render_true_gamma_definition,
	&render_shadow_bounds_definition,
	&render_shadow_bounds_solid_definition,
	&render_shadow_opaque_definition,
	&render_shadow_screenspace_definition,
	&render_shadow_histencil_definition,
	&render_shadow_hires_definition,
	&render_shadow_objectspace_stencil_clip_definition,
	&render_shadow_force_fancy_definition,
	&render_shadow_force_old_definition,
	&render_postprocess_definition,
	&render_accum_definition,
	&render_bloom_source_definition,
	&render_bloom_definition,
	&render_downsample_definition,
	&render_show_alpha_definition,
	&render_postprocess_exposure_definition,
	&render_accum_filter_definition,
	&render_tone_curve_definition,
	&render_tone_curve_white_definition,
	&render_exposure_lock_definition,
	&render_postprocess_hue_definition,
	&render_postprocess_saturation_definition,
	&render_postprocess_red_filter_definition,
	&render_postprocess_green_filter_definition,
	&render_postprocess_blue_filter_definition,
	&render_screenspace_center_definition,
	&render_bounce_light_intensity_definition,
	&render_bounce_light_only_definition,
	&render_disable_prt_definition,
	&force_render_lightmap_mesh_definition,
	&render_use_single_pass_rendering_definition,
	&render_force_single_pass_rendering_definition,
	&render_debug_foliage_enable_definition,
	&render_debug_enable_pc_transparents_definition,
	&screenshot_anisotropic_level_definition,
	&screenshot_gamma_definition,
	&render_light_intensity_definition,
	&render_light_clip_planes_definition,
	&render_light_opaque_definition,
	&cubemap_debug_definition,
	&render_debug_cloth_definition,
	&render_debug_antennas_definition,
	&render_debug_leaf_systems_definition,
	&render_debug_object_lighting_definition,
	&render_debug_object_lighting_refresh_definition,
	&render_debug_use_cholocate_mountain_definition,
	&render_debug_use_contrast_adjustment_definition,
	&render_debug_use_min_luminance_definition,
	&render_debug_use_bounce_to_ambient_definition,
	&render_debug_object_lighting_use_scenery_probe_definition,
	&render_debug_object_lighting_use_device_probe_definition,
	&render_debug_object_lighting_use_air_probe_definition,
	&render_debug_show_air_probes_definition,
	&render_debug_infinite_framerate_definition,
	&render_debug_toggle_default_lightmaps_texaccum_definition,
	&render_debug_object_lighting_interpolation_difference_factor_definition,
	&render_debug_depth_render_definition,
	&render_debug_depth_render_scale_r_definition,
	&render_debug_depth_render_scale_g_definition,
	&render_debug_depth_render_scale_b_definition,
	&render_debug_show_4x3_bounds_definition,
	&render_weather_bounds_definition,
	&render_debug_object_imposter_definition,
	&render_debug_object_imposter_always_definition,
	&render_debug_object_imposter_never_definition,
	&render_debug_instance_imposters_definition,
	&render_debug_instance_imposter_always_definition,
	&render_debug_instance_imposter_never_definition,
	&render_debug_instance_imposter_hide_rainbows_definition,
	&render_debug_enable_imposter_alpha_blend_definition,
	&build_instance_imposters_definition,
	&render_debug_cinematic_clip_definition,
	&render_buffer_gamma_definition,
	&render_screen_gamma_definition,
	&render_buffer_gamma_curve_definition,
	&render_color_balance_red_definition,
	&render_color_balance_green_definition,
	&render_color_balance_blue_definition,
	&render_black_level_red_definition,
	&render_black_level_green_definition,
	&render_black_level_blue_definition,
	&debug_volume_samples_definition,
	&decal_create_definition,
	&decal_frame_advance_definition,
	&decal_render_definition,
	&decal_render_preplaced_definition,
	&decal_render_debug_definition,
	&decal_render_debug_info_definition,
	&decal_render_latest_debug_definition,
	&decal_cull_definition,
	&decal_fade_definition,
	&decal_dump_definition,
	&particle_create_definition,
	&particle_frame_advance_definition,
	&particle_render_definition,
	&particle_render_debug_definition,
	&particle_collision_debug_definition,
	&particle_collision_debug_priority_definition,
	&particle_render_debug_spheres_definition,
	&particle_cull_definition,
	&particle_dump_definition,
	&particle_force_cpu_definition,
	&particle_force_gpu_definition,
	&effect_priority_cutoff_definition,
	&render_debug_effect_text_definition,
	&render_debug_effect_distance_from_camera_definition,
	&render_debug_effect_name_definition,
	&render_debug_effect_active_emitter_counts_definition,
	&render_debug_effect_particle_counts_definition,
	&render_debug_effect_light_volume_counts_definition,
	&render_debug_effect_contrail_counts_definition,
	&render_debug_effect_beam_counts_definition,
	&render_debug_effect_bounding_speres_definition,
	&render_debug_effect_emitter_shape_definition,
	&render_debug_effect_toggle_particle_mode_definition,
	&render_debug_effect_toggle_light_mode_definition,
	&render_debug_effect_toggle_contrail_mode_definition,
	&render_debug_effect_toggle_beam_mode_definition,
	&weather_occlusion_max_height_definition,
	&render_debug_viewport_scale_definition,
	&render_debug_light_probes_definition,
	&effect_property_culling_definition,
	&contrail_create_definition,
	&contrail_pulse_definition,
	&contrail_frame_advance_definition,
	&contrail_submit_definition,
	&contrail_dump_definition,
	&light_volume_create_definition,
	&light_volume_frame_advance_definition,
	&light_volume_submit_definition,
	&light_volume_dump_definition,
	&beam_create_definition,
	&beam_frame_advance_definition,
	&beam_submit_definition,
	&beam_dump_definition,
	&debug_pvs_definition,
	&debug_pvs_render_all_definition,
	&debug_pvs_activation_definition,
	&pvs_building_disabled_definition,
	&debug_pvs_editor_mode_definition,
	&render_debug_full_bsp_definition,
	&render_default_lighting_definition,
	&render_debug_analytical_lightmap_light_enabled_definition,
	&render_debug_vmf_lightmap_light_enabled_definition,
	&render_debug_bounce_light_enabled_definition,
	&visibility_debug_portals_2d_definition,
	&visibility_debug_portals_2d_verbose_definition,
	&visibility_debug_portals_3d_definition,
	&visibility_debug_visible_cluster_portals_3d_definition,
	&visibility_debug_all_portals_3d_definition,
	&visibility_disable_conditional_portals_definition,
	&visibility_debug_visible_clusters_definition,
	&visibility_debug_portals_structure_bsp_index_definition,
	&visibility_debug_portals_cluster_index_definition,
	&visibility_debug_select_bsp_instance_visible_definition,
	&visibility_debug_select_bsp_instance_bsp_index_definition,
	&visibility_debug_select_bsp_instance_index_definition,
	&visibility_enable_occlusion_definition,
	&visibility_enable_multithreading_definition,
	&error_geometry_draw_names_definition,
	&error_geometry_tangent_space_definition,
	&error_geometry_lightmap_lights_definition,
	&debug_objects_definition,
	&debug_objects_position_velocity_definition,
	&debug_objects_origin_definition,
	&debug_objects_root_node_definition,
	&debug_objects_bounding_spheres_definition,
	&debug_objects_attached_aabbs_definition,
	&debug_objects_light_overlaps_definition,
	&debug_objects_attached_bounding_spheres_definition,
	&debug_objects_dynamic_render_bounding_spheres_definition,
	&debug_objects_render_models_definition,
	&debug_objects_collision_models_definition,
	&debug_objects_cookie_cutters_definition,
	&debug_objects_early_movers_definition,
	&debug_objects_contact_points_definition,
	&debug_objects_constraints_definition,
	&debug_objects_vehicle_physics_definition,
	&debug_objects_vehicle_effects_definition,
	&debug_objects_vehicle_engines_definition,
	&debug_objects_jetwash_definition,
	&debug_objects_mass_definition,
	&debug_objects_size_definition,
	&debug_objects_speed_definition,
	&debug_objects_havok_group_definition,
	&debug_objects_physics_models_definition,
	&debug_objects_expensive_physics_definition,
	&debug_objects_water_physics_definition,
	&water_physics_velocity_minimum_definition,
	&water_physics_velocity_maximum_definition,
	&debug_objects_names_definition,
	&debug_objects_collision_hierarchy_definition,
	&debug_objects_names_full_definition,
	&debug_objects_indices_definition,
	&debug_objects_indices_decimal_definition,
	&debug_objects_functions_definition,
	&debug_objects_functions_all_definition,
	&debug_objects_model_targets_definition,
	&debug_objects_pathfinding_definition,
	&debug_objects_node_bounds_definition,
	&debug_objects_unit_vectors_definition,
	&debug_objects_unit_boost_definition,
	&debug_objects_unit_seats_definition,
	&debug_objects_unit_mouth_apeture_definition,
	&debug_objects_unit_firing_definition,
	&debug_objects_unit_lipsync_definition,
	&debug_objects_unit_lipsync_verbose_definition,
	&debug_objects_unit_emotion_definition,
	&debug_objects_unit_acceleration_definition,
	&debug_objects_unit_camera_definition,
	&debug_objects_biped_autoaim_pills_definition,
	&debug_objects_physics_control_node_definition,
	&debug_objects_ground_plane_definition,
	&debug_objects_movement_mode_definition,
	&debug_objects_unit_pathfinding_surface_definition,
	&debug_objects_devices_definition,
	&debug_objects_machines_definition,
	&debug_objects_garbage_definition,
	&debug_objects_type_mask_definition,
	&debug_objects_sound_spheres_definition,
	&debug_objects_active_nodes_definition,
	&debug_objects_unit_soft_ping_damage_regions_definition,
	&debug_objects_animation_times_definition,
	&debug_objects_animation_definition,
	&debug_objects_spawn_timers_definition,
	&debug_objects_freeze_ragdolls_definition,
	&debug_objects_disable_relaxation_definition,
	&debug_objects_sentinel_physics_ignore_lag_definition,
	&debug_objects_ignore_node_masks_definition,
	&objects_move_multithreading_enabled_definition,
	&objects_compute_node_orientation_multithreading_enabled_definition,
	&objects_assert_on_job_inconsistancy_definition,
	&debug_objects_force_awake_definition,
	&debug_objects_disable_node_animation_definition,
	&debug_objects_dump_memory_stats_definition,
	&debug_objects_object_definition,
	&debug_objects_by_index_definition,
	&debug_objects_player_only_definition,
	&debug_objects_vehicle_suspension_definition,
	&debug_objects_skeletons_definition,
	&debug_objects_cluster_counts_definition,
	&debug_objects_cluster_count_threshold_definition,
	&debug_objects_networking_definition,
	&debug_objects_animation_pose_channel_definition,
	&render_model_nodes_definition,
	&render_model_point_counts_definition,
	&render_model_vertex_counts_definition,
	&render_model_names_definition,
	&render_model_triangle_counts_definition,
	&render_model_collision_vertex_counts_definition,
	&render_model_collision_surface_counts_definition,
	&render_model_texture_usage_definition,
	&render_model_geometry_usage_definition,
	&render_model_cost_definition,
	&render_model_markers_definition,
	&render_model_no_geometry_definition,
	&render_model_skinning_disable_definition,
	&debug_weapons_definition,
	&debug_weapons_triggers_definition,
	&debug_weapons_barrels_definition,
	&debug_weapons_magazines_definition,
	&debug_weapons_primary_definition,
	&debug_weapons_secondary_definition,
	&debug_damage_definition,
	&debug_player_damage_definition,
	&debug_damage_verbose_definition,
	&debug_damage_radius_definition,
	&debug_damage_transfer_definition,
	&debug_damage_acceleration_definition,
	&debug_damage_response_definition,
	&debug_damage_aoe_definition,
	&debug_damage_armor_definition,
	&debug_damage_material_definition,
	&debug_damage_networking_definition,
	&debug_damage_filter_output_definition,
	&debug_damage_large_font_definition,
	&debug_damage_player_inflicted_recent_definition,
	&debug_damage_player_inflicted_duration_definition,
	&hs_verbose_definition,
	&breakpoints_enabled_definition,
	&debug_trigger_volumes_definition,
	&debug_trigger_volume_triangulation_definition,
	&debug_point_physics_definition,
	&water_physics_debug_definition,
	&collision_debug_definition,
	&collision_debug_attached_definition,
	&collision_debug_water_proxy_definition,
	&collision_debug_spray_definition,
	&collision_debug_objects_in_sphere_definition,
	&collision_debug_objects_in_sphere_attached_definition,
	&collision_debug_features_definition,
	&collision_debug_phantom_bsp_definition,
	&collision_debug_lightmaps_definition,
	&collision_debug_geometry_sampling_definition,
	&collision_debug_print_position_definition,
	&collision_kd_tree_exhaustive_debugging_enabled_definition,
	&collision_kd_tree_debug_definition,
	&collision_kd_tree_minimum_radius_definition,
	&collision_kd_tree_maximum_depth_definition,
	&collision_debug_flags_definition,
	&collision_debug_flag_structure_definition,
	&collision_debug_flag_water_definition,
	&collision_debug_flag_instanced_geometry_definition,
	&collision_debug_flag_objects_definition,
	&collision_debug_flag_objects_bipeds_definition,
	&collision_debug_flag_objects_giants_definition,
	&collision_debug_flag_objects_effect_scenery_definition,
	&collision_debug_flag_objects_vehicles_definition,
	&collision_debug_flag_objects_weapons_definition,
	&collision_debug_flag_objects_equipment_definition,
	&collision_debug_flag_objects_terminals_definition,
	&collision_debug_flag_objects_projectiles_definition,
	&collision_debug_flag_objects_scenery_definition,
	&collision_debug_flag_objects_machines_definition,
	&collision_debug_flag_objects_controls_definition,
	&collision_debug_flag_objects_sound_scenery_definition,
	&collision_debug_flag_objects_crates_definition,
	&collision_debug_flag_objects_creatures_definition,
	&collision_debug_flag_ignore_child_objects_definition,
	&collision_debug_flag_ignore_nonpathfindable_objects_definition,
	&collision_debug_flag_ignore_cinematic_objects_definition,
	&collision_debug_flag_ignore_dead_bipeds_definition,
	&collision_debug_flag_ignore_passthrough_bipeds_definition,
	&collision_debug_flag_front_facing_surfaces_definition,
	&collision_debug_flag_back_facing_surfaces_definition,
	&collision_debug_flag_ignore_two_sided_surfaces_definition,
	&collision_debug_flag_ignore_invisible_surfaces_definition,
	&collision_debug_flag_ignore_breakable_surfaces_definition,
	&collision_debug_flag_allow_early_out_definition,
	&collision_debug_flag_try_to_keep_location_valid_definition,
	&collision_debug_repeat_definition,
	&collision_debug_point_x_definition,
	&collision_debug_point_y_definition,
	&collision_debug_point_z_definition,
	&collision_debug_vector_i_definition,
	&collision_debug_vector_j_definition,
	&collision_debug_vector_k_definition,
	&collision_debug_length_definition,
	&collision_debug_width_definition,
	&collision_debug_height_definition,
	&collision_debug_ignore_object_index_definition,
	&collision_debug_fill_face_definition,
	&debug_obstacle_path_definition,
	&debug_obstacle_path_on_failure_definition,
	&debug_obstacle_path_start_point_x_definition,
	&debug_obstacle_path_start_point_y_definition,
	&debug_obstacle_path_goal_point_x_definition,
	&debug_obstacle_path_goal_point_y_definition,
	&suppress_pathfinding_generation_definition,
	&enable_pathfinding_generation_xbox_definition,
	&ai_generate_flood_sector_wrl_definition,
	&ai_pathfinding_generate_stats_definition,
	&ai_pathfinding_use_exclusion_definition,
	&ai_pathfinding_no_outlines_on_poopie_cutters_definition,
	&debug_zone_set_critical_portals_definition,
	&debug_camera_definition,
	&debug_tangent_space_definition,
	&debug_player_definition,
	&debug_player_control_autoaim_always_active_definition,
	&debug_structure_definition,
	&debug_structure_occlude_definition,
	&debug_structure_complexity_definition,
	&debug_structure_water_definition,
	&debug_structure_invisible_definition,
	&debug_structure_cluster_skies_definition,
	&debug_structure_slip_surfaces_definition,
	&debug_structure_soft_ceilings_definition,
	&debug_structure_soft_ceilings_biped_definition,
	&debug_structure_soft_ceilings_vehicle_definition,
	&debug_structure_soft_ceilings_huge_vehicle_definition,
	&debug_structure_soft_ceilings_camera_definition,
	&debug_structure_soft_ceilings_test_observer_definition,
	&soft_ceilings_disable_definition,
	&debug_structure_soft_kill_definition,
	&debug_structure_cookie_cutters_definition,
	&debug_structure_seam_edges_definition,
	&debug_structure_seams_definition,
	&debug_structure_seam_triangles_definition,
	&debug_structure_seam_index_definition,
	&debug_structure_seam_triangles_status_definition,
	&debug_structure_seam_identical_instances_definition,
	&debug_structure_automatic_definition,
	&debug_structure_unique_colors_definition,
	&debug_instanced_geometry_definition,
	&debug_instanced_geometry_bounding_spheres_definition,
	&debug_instanced_geometry_names_definition,
	&debug_instanced_geometry_vertex_counts_definition,
	&debug_instanced_geometry_collision_geometry_definition,
	&debug_instanced_geometry_cookie_cutters_definition,
	&debug_instanced_geometry_physics_definition,
	&debug_instanced_geometry_physics_memory_definition,
	&debug_instanced_geometry_physics_memory_threshold_definition,
	&debug_structure_surface_references_definition,
	&debug_structure_markers_definition,
	&debug_bsp_definition,
	&debug_kd_definition,
	&debug_plane_index_definition,
	&debug_surface_index_definition,
	&debug_input_definition,
	&debug_leaf0_index_definition,
	&debug_leaf1_index_definition,
	&debug_leaf_connection_index_definition,
	&debug_cluster_index_definition,
	&debug_first_person_weapons_definition,
	&debug_first_person_models_definition,
	&breakable_surfaces_definition,
	&lightmap_light_preview_mode_definition,
	&debug_lights_definition,
	&debug_preplaced_lights_definition,
	&debug_cheap_lights_definition,
	&debug_light_passes_definition,
	&debug_biped_landing_definition,
	&debug_biped_throttle_definition,
	&debug_biped_physics_nodes_definition,
	&debug_biped_death_program_selector_definition,
	&debug_biped_node_velocities_definition,
	&debug_biped_proximity_feelers_definition,
	&debug_collision_skip_instanced_geometry_definition,
	&debug_collision_skip_objects_definition,
	&debug_collision_skip_vectors_definition,
	&debug_collision_object_payload_collision_definition,
	&debug_collision_test_line_attached_disabled_definition,
	&debug_objects_in_sphere_attached_disabled_definition,
	&debug_material_effects_definition,
	&debug_material_default_effects_definition,
	&player_training_debug_definition,
	&player_training_disable_definition,
	&game_engine_debug_statborg_definition,
	&jaime_control_hack_definition,
	&bertone_control_hack_definition,
	&motor_system_debug_definition,
	&ai_profile_disable_definition,
	&ai_profile_random_definition,
	&ai_show_definition,
	&ai_show_stats_definition,
	&ai_show_actors_definition,
	&ai_show_swarms_definition,
	&ai_show_paths_definition,
	&ai_show_line_of_sight_definition,
	&ai_show_prop_types_definition,
	&ai_show_sound_distance_definition,
	&ai_render_definition,
	&ai_render_all_actors_definition,
	&ai_render_inactive_actors_definition,
	&ai_render_lineoffire_crouching_definition,
	&ai_render_lineoffire_definition,
	&ai_render_lineofsight_definition,
	&ai_render_ballistic_lineoffire_definition,
	&ai_render_vision_cones_definition,
	&ai_render_current_state_definition,
	&ai_render_detailed_state_definition,
	&ai_render_props_definition,
	&ai_render_props_web_definition,
	&ai_render_props_no_friends_definition,
	&ai_render_props_unreachable_definition,
	&ai_render_props_unopposable_definition,
	&ai_render_props_stimulus_definition,
	&ai_render_props_dialogue_definition,
	&ai_render_props_salience_definition,
	&ai_render_props_update_definition,
	&ai_render_props_search_definition,
	&ai_render_idle_look_definition,
	&ai_render_support_surfaces_definition,
	&ai_render_recent_damage_definition,
	&ai_render_current_damage_definition,
	&ai_render_threats_definition,
	&ai_render_emotions_definition,
	&ai_render_audibility_definition,
	&ai_render_aiming_vectors_definition,
	&ai_render_secondary_looking_definition,
	&ai_render_targets_definition,
	&ai_render_targets_all_definition,
	&ai_render_targets_last_visible_definition,
	&ai_render_target_groups_definition,
	&ai_render_states_definition,
	&ai_render_vitality_definition,
	&ai_render_vehicle_anchor_definition,
	&ai_render_flying_vehicle_movement_vectors_definition,
	&ai_render_flying_target_tail_cone_definition,
	&ai_render_evaluations_definition,
	&ai_render_evaluations_detailed_definition,
	&ai_render_evaluations_text_definition,
	&ai_render_evaluations_shading_type_definition,
	&ai_render_pursuit_definition,
	&ai_render_shooting_definition,
	&ai_render_trigger_definition,
	&ai_render_projectile_aiming_definition,
	&ai_render_aiming_validity_definition,
	&ai_render_speech_definition,
	&ai_render_leadership_definition,
	&ai_render_status_flags_definition,
	&ai_render_goal_state_definition,
	&ai_render_behavior_debug_definition,
	&ai_render_active_camo_definition,
	&ai_render_vehicle_attachment_definition,
	&ai_render_vehicle_reservations_definition,
	&ai_render_actor_blinddeaf_definition,
	&ai_render_morphing_definition,
	&ai_render_look_orders_definition,
	&ai_render_character_names_definition,
	&ai_render_character_definition_definition,
	&ai_render_behavior_failure_definition,
	&ai_render_bunkering_definition,
	&ai_render_pathfinding_influence_map_definition,
	&ai_render_dialogue_definition,
	&ai_render_dialogue_queue_definition,
	&ai_render_dialogue_records_definition,
	&ai_render_dialogue_player_weights_definition,
	&ai_dialogue_test_mode_definition,
	&ai_dialogue_verbose_pattern_errors_definition,
	&ai_dialogue_datamine_enable_definition,
	&ai_dialogue_datamine_failed_patterns_enable_definition,
	&ai_dialogue_log_failed_pattern_errors_definition,
	&ai_dialogue_debug_specific_vocalization_definition,
	&ai_render_teams_definition,
	&ai_render_actor_types_definition,
	&ai_render_player_ratings_definition,
	&ai_render_spatial_effects_definition,
	&ai_render_firing_positions_definition,
	&ai_render_firing_position_statistics_definition,
	&ai_render_firing_position_obstacles_definition,
	&ai_render_firing_position_bunkering_definition,
	&ai_render_mission_critical_definition,
	&ai_render_gun_positions_definition,
	&ai_render_aiming_positions_definition,
	&ai_render_burst_geometry_definition,
	&ai_render_vehicle_avoidance_definition,
	&ai_render_vehicles_enterable_definition,
	&ai_render_melee_check_definition,
	&ai_render_dialogue_variants_definition,
	&ai_render_grenades_definition,
	&ai_render_danger_zones_definition,
	&ai_render_control_definition,
	&ai_render_activation_definition,
	&ai_render_paths_definition,
	&ai_render_paths_text_definition,
	&ai_render_paths_selected_only_definition,
	&ai_render_paths_destination_definition,
	&ai_render_paths_raw_definition,
	&ai_render_paths_current_definition,
	&ai_render_paths_failed_definition,
	&ai_render_paths_smoothed_definition,
	&ai_render_paths_avoided_definition,
	&ai_render_paths_error_thresholds_definition,
	&ai_render_paths_avoidance_segment_definition,
	&ai_render_paths_avoidance_obstacles_definition,
	&ai_render_paths_avoidance_search_definition,
	&ai_render_paths_nodes_definition,
	&ai_render_paths_nodes_all_definition,
	&ai_render_paths_nodes_polygons_definition,
	&ai_render_paths_nodes_costs_definition,
	&ai_render_paths_nodes_closest_definition,
	&ai_render_paths_distance_definition,
	&ai_render_player_aiming_blocked_definition,
	&ai_render_squad_patrol_state_definition,
	&ai_render_deceleration_obstacles_definition,
	&ai_render_recent_obstacles_definition,
	&ai_render_inertia_definition,
	&ai_render_throttle_control_definition,
	&ai_render_stopping_distance_definition,
	&ai_render_destination_tolerance_definition,
	&ai_max_path_traverse_iterations_definition,
	&ai_use_path_attractor_bounds_definition,
	&ai_render_pathfinding_performance_definition,
	&ai_render_pathfinding_performance_threshold_definition,
	&ai_render_pathfinding_performance_cell_size_definition,
	&ai_render_combat_range_definition,
	&ai_render_dynamic_firing_positions_definition,
	&ai_render_clumps_definition,
	&ai_render_clump_props_definition,
	&ai_render_clump_props_all_definition,
	&ai_render_clump_dialogue_definition,
	&ai_render_sectors_definition,
	&ai_render_sector_bsps_definition,
	&ai_render_giant_sector_bsps_definition,
	&ai_render_sector_link_errors_definition,
	&ai_render_intersection_links_definition,
	&ai_render_non_walkable_sectors_definition,
	&ai_render_threshold_links_definition,
	&ai_render_sector_geometry_errors_definition,
	&ai_pathfinding_generation_verbose_definition,
	&ai_render_timeslices_definition,
	&ai_render_sectors_range_max_definition,
	&ai_render_sectors_range_min_definition,
	&ai_render_link_specific_definition,
	&ai_render_links_definition,
	&ai_render_link_detailed_definition,
	&ai_render_user_hints_definition,
	&ai_render_area_flight_hints_definition,
	&ai_render_hints_definition,
	&ai_render_hints_detailed_definition,
	&ai_render_object_hints_definition,
	&ai_render_object_hints_all_definition,
	&ai_render_object_properties_definition,
	&ai_render_hints_movement_definition,
	&ai_render_movement_mapping_definition,
	&ai_render_persistent_movement_override_definition,
	&ai_orders_print_entries_definition,
	&ai_orders_print_entries_verbose_definition,
	&ai_render_orders_definition,
	&ai_render_suppress_combat_definition,
	&ai_render_squad_patrol_definition,
	&ai_render_formations_definition,
	&ai_render_objectives_definition,
	&ai_render_strength_definition,
	&ai_render_squad_fronts_definition,
	&ai_render_squad_fronts_detailed_definition,
	&ai_render_ai_iterator_definition,
	&ai_render_child_stack_definition,
	&ai_render_behavior_movement_type_definition,
	&ai_render_behavior_stack_definition,
	&ai_render_behavior_stack_all_definition,
	&ai_render_stimuli_definition,
	&ai_render_stimuli_all_definition,
	&ai_render_combat_status_definition,
	&ai_render_decisions_definition,
	&ai_render_decisions_all_definition,
	&ai_render_command_scripts_definition,
	&ai_render_script_data_definition,
	&ai_hide_actor_errors_definition,
	&ai_debug_tracking_data_definition,
	&ai_debug_perception_data_definition,
	&ai_debug_combat_status_definition,
	&ai_render_tracked_props_definition,
	&ai_render_tracked_props_all_definition,
	&ai_debug_vignettes_definition,
	&ai_render_joint_behaviors_definition,
	&ai_render_swarm_definition,
	&ai_render_flocks_definition,
	&ai_render_flock_boid_destination_definition,
	&ai_render_flock_danger_definition,
	&ai_render_flock_boid_properties_definition,
	&ai_render_vehicle_interest_definition,
	&ai_render_player_battle_vector_definition,
	&ai_render_player_needs_vehicle_definition,
	&ai_debug_prop_refresh_definition,
	&ai_debug_all_disposable_definition,
	&ai_debug_disable_high_priority_timeslices_definition,
	&ai_current_squad_definition,
	&ai_current_actor_definition,
	&ai_current_performance_definition,
	&ai_render_vehicle_turns_definition,
	&ai_render_discarded_firing_positions_definition,
	&ai_render_firing_positions_all_definition,
	&ai_render_firing_position_info_definition,
	&ai_render_firing_position_index_definition,
	&ai_inspect_avoidance_failure_definition,
	&ai_render_action_selection_failure_definition,
	&ai_render_debug_pathfinding_definition,
	&ai_render_debug_pathfinding_wall_height_definition,
	&ai_render_debug_pathfinding_wall_opacity_definition,
	&ai_volume_avoidance_render_definition,
	&ai_volume_avoidance_render_cuts_definition,
	&ai_volume_avoidance_render_volumes_definition,
	&ai_volume_avoidance_render_step_choices_definition,
	&ai_volume_avoidance_render_step_definition,
	&ai_volume_avoidance_render_tolerance_definition,
	&ai_volume_avoidance_render_start_object_name_definition,
	&ai_volume_avoidance_render_end_object_name_definition,
	&ai_render_flying_cover_definition,
	&ai_render_flying_area_definition,
	&render_melee_sync_scoring_definition,
	&ai_combat_status_asleep_definition,
	&ai_combat_status_idle_definition,
	&ai_combat_status_alert_definition,
	&ai_combat_status_active_definition,
	&ai_combat_status_uninspected_definition,
	&ai_combat_status_definite_definition,
	&ai_combat_status_certain_definition,
	&ai_combat_status_visible_definition,
	&ai_combat_status_clear_los_definition,
	&ai_combat_status_dangerous_definition,
	&ai_task_status_never_definition,
	&ai_task_status_occupied_definition,
	&ai_task_status_empty_definition,
	&ai_task_status_inactive_definition,
	&ai_task_status_exhausted_definition,
	&ai_evaluator_preference_definition,
	&ai_evaluator_avoidance_definition,
	&ai_evaluator_sum_definition,
	&ai_action_berserk_definition,
	&ai_action_surprise_front_definition,
	&ai_action_surprise_back_definition,
	&ai_action_evade_left_definition,
	&ai_action_evade_right_definition,
	&ai_action_dive_forward_definition,
	&ai_action_dive_back_definition,
	&ai_action_dive_left_definition,
	&ai_action_dive_right_definition,
	&ai_action_advance_definition,
	&ai_action_cheer_definition,
	&ai_action_fallback_definition,
	&ai_action_hold_definition,
	&ai_action_point_definition,
	&ai_action_posing_definition,
	&ai_action_shakefist_definition,
	&ai_action_signal_attack_definition,
	&ai_action_signal_move_definition,
	&ai_action_taunt_definition,
	&ai_action_warn_definition,
	&ai_action_wave_definition,
	&ai_activity_none_definition,
	&ai_activity_patrol_definition,
	&ai_activity_stand_definition,
	&ai_activity_crouch_definition,
	&ai_activity_stand_drawn_definition,
	&ai_activity_crouch_drawn_definition,
	&ai_activity_combat_definition,
	&ai_activity_backup_definition,
	&ai_activity_guard_definition,
	&ai_activity_guard_crouch_definition,
	&ai_activity_guard_wall_definition,
	&ai_activity_typing_definition,
	&ai_activity_kneel_definition,
	&ai_activity_gaze_definition,
	&ai_activity_poke_definition,
	&ai_activity_sniff_definition,
	&ai_activity_track_definition,
	&ai_activity_watch_definition,
	&ai_activity_examine_definition,
	&ai_activity_sleep_definition,
	&ai_activity_at_ease_definition,
	&ai_activity_cower_definition,
	&ai_activity_tai_chi_definition,
	&ai_activity_pee_definition,
	&ai_activity_doze_definition,
	&ai_activity_eat_definition,
	&ai_activity_medic_definition,
	&ai_activity_work_definition,
	&ai_activity_cheering_definition,
	&ai_activity_injured_definition,
	&ai_activity_captured_definition,
	&ai_movement_patrol_definition,
	&ai_movement_asleep_definition,
	&ai_movement_combat_definition,
	&ai_movement_flee_definition,
	&ai_movement_flaming_definition,
	&ai_movement_stunned_definition,
	&ai_movement_berserk_definition,
	&ai_print_major_upgrade_definition,
	&ai_print_evaluation_statistics_definition,
	&ai_print_communication_definition,
	&ai_print_communication_player_definition,
	&ai_print_vocalizations_definition,
	&ai_print_placement_definition,
	&ai_print_speech_definition,
	&ai_print_allegiance_definition,
	&ai_print_lost_speech_definition,
	&ai_print_migration_definition,
	&ai_print_scripting_definition,
	&ai_print_disposal_definition,
	&ai_print_killing_sprees_definition,
	&ai_naimad_spew_definition,
	&ai_maxd_spew_definition,
	&ai_debug_fast_los_definition,
	&ai_debug_evaluate_all_positions_definition,
	&ai_debug_path_definition,
	&ai_debug_path_start_freeze_definition,
	&ai_debug_path_end_freeze_definition,
	&ai_debug_path_flood_definition,
	&ai_debug_path_maximum_radius_definition,
	&ai_debug_path_attractor_definition,
	&ai_debug_path_attractor_radius_definition,
	&ai_debug_path_attractor_weight_definition,
	&ai_debug_path_accept_radius_definition,
	&ai_debug_path_radius_definition,
	&ai_debug_path_destructible_definition,
	&ai_debug_path_giant_definition,
	&ai_debug_ballistic_lineoffire_freeze_definition,
	&ai_debug_path_naive_estimate_definition,
	&ai_debug_blind_definition,
	&ai_debug_deaf_definition,
	&ai_debug_invisible_player_definition,
	&ai_debug_ignore_player_definition,
	&ai_debug_force_all_active_definition,
	&ai_debug_path_disable_smoothing_definition,
	&ai_debug_path_disable_obstacle_avoidance_definition,
	&ai_render_level_of_detail_definition,
	&ai_flocks_disable_timeslicing_definition,
	&net_bitstream_debug_definition,
	&net_bitstream_display_errors_definition,
	&net_bitstream_capture_structure_definition,
	&net_never_timeout_definition,
	&net_replication_requests_print_definition,
	&net_packet_print_mask_definition,
	&net_experimental_definition,
	&net_rate_unlimited_definition,
	&net_rate_server_definition,
	&net_rate_client_definition,
	&net_bandwidth_unlimited_definition,
	&net_bandwidth_per_channel_definition,
	&net_skip_countdown_definition,
	&net_host_delegation_disable_definition,
	&net_speculative_host_migration_disable_definition,
	&net_streams_disable_definition,
	&net_ignore_version_definition,
	&net_maximum_machine_count_definition,
	&net_maximum_player_count_definition,
	&net_allow_out_of_sync_definition,
	&net_distributed_always_definition,
	&net_distributed_never_definition,
	&net_matchmaking_force_gather_definition,
	&net_matchmaking_force_search_definition,
	&net_matchmaking_fail_arbitration_definition,
	&net_nat_override_definition,
	&net_matchmaking_nat_check_enabled_definition,
	&net_matchmaking_hopper_id_adjustment_definition,
	&net_matchmaking_jackpot_override_definition,
	&net_channel_manager_tear_down_secure_connection_early_definition,
	&net_matchmaking_allow_early_start_definition,
	&net_matchmaking_skip_host_migration_definition,
	&net_matchmaking_force_disband_definition,
	&net_enable_host_migration_loop_definition,
	&net_enable_matchmaking_latency_definition,
	&net_matchmaking_fake_progress_definition,
	&net_matchmaking_force_no_joining_definition,
	&net_matchmaking_allow_idle_controllers_definition,
	&net_force_matchmaking_sync_halt_config_definition,
	&net_set_channel_disconnect_interval_definition,
	&net_disable_detatched_controller_check_definition,
	&net_always_upload_matchmade_films_definition,
	&net_never_block_for_film_uploading_definition,
	&net_disable_active_roster_presence_hack_definition,
	&net_disable_synchronous_halt_boots_definition,
	&net_disable_lsp_leaderboards_definition,
	&net_status_memory_definition,
	&net_status_link_definition,
	&net_status_channels_definition,
	&net_status_connections_definition,
	&net_status_message_queues_definition,
	&net_status_observer_definition,
	&net_status_sessions_definition,
	&net_status_leaderboard_definition,
	&net_status_leaderboard_mask_definition,
	&net_status_idle_detection_definition,
	&net_test_definition,
	&net_test_rate_definition,
	&net_test_debug_spheres_definition,
	&net_test_matchmaking_playlist_index_definition,
	&net_voice_diagnostics_definition,
	&net_http_failure_ratio_definition,
	&net_show_latency_and_framerate_metrics_on_chud_definition,
	&net_fake_latency_and_framerate_metrics_on_chud_definition,
	&net_drop_fraction_incoming_definition,
	&net_disable_out_of_order_packet_handling_definition,
	&sim_status_world_definition,
	&sim_status_views_definition,
	&sim_entity_validate_definition,
	&sim_disable_aim_assist_definition,
	&debug_player_teleport_definition,
	&debug_players_definition,
	&debug_player_input_definition,
	&debug_player_input_stick_throws_definition,
	&display_rumble_status_lines_definition,
	&enable_pc_joystick_definition,
	&rumble_enable_in_playback_definition,
	&texture_cache_show_mipmap_bias_definition,
	&texture_cache_graph_definition,
	&texture_cache_list_definition,
	&texture_cache_force_low_detail_definition,
	&texture_cache_force_medium_detail_definition,
	&texture_cache_force_high_detail_definition,
	&texture_cache_status_definition,
	&texture_cache_usage_definition,
	&texture_cache_block_warning_definition,
	&texture_cache_lod_bias_definition,
	&texture_cache_dynamic_low_detail_texture_definition,
	&render_debug_low_res_textures_definition,
	&geometry_cache_graph_definition,
	&geometry_cache_list_definition,
	&geometry_cache_status_definition,
	&geometry_cache_block_warning_definition,
	&geometry_cache_never_block_definition,
	&geometry_cache_debug_display_definition,
	&director_camera_switch_fast_definition,
	&director_camera_switch_disable_definition,
	&debug_animation_camera_enable_definition,
	&director_camera_speed_scale_definition,
	&director_disable_first_person_definition,
	&director_use_dt_definition,
	&observer_collision_enabled_definition,
	&observer_collision_anticipation_enabled_definition,
	&observer_collision_water_flags_definition,
	&observer_collision_debug_definition,
	&g_observer_wave_height_definition,
	&debug_recording_definition,
	&debug_recording_newlines_definition,
	&cinematic_letterbox_style_definition,
	&run_game_scripts_definition,
	&vehicle_status_display_definition,
	&biped_meter_display_definition,
	&display_verbose_disk_usage_definition,
	&display_disk_usage_definition,
	&default_scenario_ai_type_definition,
	&debug_menu_enabled_definition,
	&catch_exceptions_definition,
	&debug_first_person_hide_base_definition,
	&debug_first_person_hide_movement_definition,
	&debug_first_person_hide_jitter_definition,
	&debug_first_person_hide_overlay_definition,
	&debug_first_person_hide_pitch_turn_definition,
	&debug_first_person_hide_ammo_definition,
	&debug_first_person_hide_ik_definition,
	&global_playtest_mode_definition,
	&g_override_logon_task_definition,
	&g_logon_task_override_result_code_definition,
	&ui_time_scale_definition,
	&ui_display_memory_definition,
	&ui_memory_verify_definition,
	&xov_display_memory_definition,
	&gui_debug_text_bounds_global_definition,
	&gui_debug_bitmap_bounds_global_definition,
	&gui_debug_model_bounds_global_definition,
	&gui_debug_list_item_bounds_global_definition,
	&gui_debug_list_bounds_global_definition,
	&gui_debug_group_bounds_global_definition,
	&gui_debug_screen_bounds_global_definition,
	&gui_network_force_warning_index_definition,
	&gui_network_force_error_index_definition,
	&render_comment_flags_definition,
	&render_comment_flags_text_definition,
	&render_comment_flags_look_at_definition,
	&enable_controller_flag_drop_definition,
	&sapien_keyboard_toggle_for_camera_movement_definition,
	&override_player_character_type_definition,
	&e3_definition,
	&debug_tag_dependencies_definition,
	&check_system_heap_definition,
	&data_mine_player_update_interval_definition,
	&data_mine_mp_player_update_interval_definition,
	&data_mine_debug_menu_interval_definition,
	&data_mine_spam_enabled_definition,
	&webstats_file_zip_writes_per_frame_definition,
	&debug_projectiles_definition,
	&debug_projectiles_network_definition,
	&debug_projectiles_duration_post_death_definition,
	&debug_projectiles_disable_authoritative_sticks_definition,
	&debug_damage_effects_definition,
	&debug_damage_effect_obstacles_definition,
	&force_player_walking_definition,
	&unit_animation_report_missing_animations_definition,
	&font_cache_status_definition,
	&font_cache_debug_texture_definition,
	&font_cache_debug_graph_definition,
	&font_cache_debug_list_definition,
	&lruv_lirp_enabled_definition,
	&allow_sound_cache_file_editing_definition,
	&halt_on_stack_overflow_definition,
	&disable_progress_screen_definition,
	&render_thread_enable_definition,
	&character_force_physics_definition,
	&enable_new_ik_method_definition,
	&animation_throttle_dampening_scale_definition,
	&animation_blend_change_scale_definition,
	&debug_animation_force_subframe_on_loop_definition,
	&debug_animation_fp_jump_land_disable_definition,
	&debug_animation_fp_weapon_ik_disable_definition,
	&debug_animation_fp_sprint_disable_definition,
	&animation_turn_speed_blend_scale_definition,
	&biped_fitting_enable_definition,
	&biped_fitting_root_offset_enable_definition,
	&biped_pivot_enable_definition,
	&biped_pivot_allow_player_definition,
	&ik_disable_definition,
	&ik_chain_fixup_disable_definition,
	&giant_hunt_player_definition,
	&giant_hunting_min_radius_definition,
	&giant_hunting_max_radius_definition,
	&giant_hunting_throttle_scale_definition,
	&giant_weapon_wait_time_definition,
	&giant_weapon_trigger_time_definition,
	&giant_ik_definition,
	&giant_foot_ik_definition,
	&giant_ankle_ik_definition,
	&giant_elevation_control_definition,
	&giant_force_buckle_definition,
	&giant_force_crouch_definition,
	&giant_force_death_definition,
	&giant_buckle_rotation_definition,
	&debug_objects_giant_feet_definition,
	&debug_objects_giant_buckle_definition,
	&enable_xsync_timings_definition,
	&allow_restricted_tag_groups_to_load_definition,
	&xsync_restricted_tag_groups_definition,
	&enable_cache_build_resources_definition,
	&xma_compression_level_definition,
	&enable_console_window_definition,
	&display_colors_in_banded_gamma_definition,
	&use_tool_command_legacy_definition,
	&maximum_tool_command_history_definition,
	&disable_unit_aim_screens_definition,
	&disable_unit_look_screens_definition,
	&disable_unit_eye_tracking_definition,
	&enable_tag_resource_xsync_definition,
	&dont_recompile_shaders_definition,
	&insepcting_xenon_shader_definition,
	&use_temp_directory_for_files_definition,
	&scenario_load_all_tags_definition,
	&synchronization_debug_definition,
	&profiler_pulse_rates_definition,
	&profiler_collection_interval_definition,
	&debug_objects_scenery_definition,
	&disable_switch_zone_sets_definition,
	&facial_animation_testing_enabled_definition,
	&profiler_datamine_uploads_enabled_definition,
	&debug_object_recycling_definition,
	&enable_sound_over_network_definition,
	&lsp_allow_lsp_connections_definition,
	&lsp_allow_raw_connections_definition,
	&lsp_service_id_override_definition,
	&shared_files_enable_definition,
	&sound_manager_debug_suppression_definition,
	&serialize_update_and_render_definition,
	&minidump_use_retail_provider_definition,
	&scenario_use_non_bsp_zones_definition,
	&allow_restricted_active_zone_reloads_definition,
	&debug_scenario_content_status_definition,
	&debug_cinematic_controls_enable_definition,
	&debug_skulls_definition,
	&debug_campaign_metagame_definition,
	&debug_campaign_metagame_verbose_definition,
	&campaign_metagame_datamine_definition,
	&aiming_interpolation_stop_delta_definition,
	&aiming_interpolation_start_delta_definition,
	&aiming_interpolation_rate_definition,
	&airborne_arc_enabled_definition,
	&airborne_descent_test_duration_definition,
	&airborne_descent_test_count_definition,
	&enable_amortized_prediction_definition,
	&amortized_prediction_object_batch_size_definition,
	&enable_tag_resource_prediction_definition,
	&enable_entire_pvs_prediction_definition,
	&enable_cluster_objects_prediction_definition,
	&disable_main_loop_throttle_definition,
	&enable_partial_cache_flush_definition,
	&force_unit_walking_definition,
	&leap_force_start_rotation_definition,
	&leap_force_end_rotation_definition,
	&leap_force_flight_start_rotation_definition,
	&leap_force_flight_end_rotation_definition,
	&leap_flight_path_scale_definition,
	&leap_departure_power_definition,
	&leap_departure_scale_definition,
	&leap_arrival_power_definition,
	&leap_arrival_scale_definition,
	&leap_twist_power_definition,
	&leap_cannonball_power_definition,
	&leap_cannonball_scale_definition,
	&leap_idle_power_definition,
	&leap_idle_scale_definition,
	&leap_overlay_power_definition,
	&leap_overlay_scale_definition,
	&leap_interpolation_limit_definition,
	&biped_fake_soft_landing_definition,
	&biped_fake_hard_landing_definition,
	&biped_soft_landing_recovery_scale_definition,
	&biped_hard_landing_recovery_scale_definition,
	&biped_landing_absorbtion_definition,
	&debug_player_network_aiming_definition,
	&collision_hierarchy_objects_in_cone_enabled_definition,
	&aim_assist_disable_target_lead_vector_definition,
	&enable_tag_edit_sync_definition,
	&cache_file_builder_allow_sharing_definition,
	&render_debug_dont_flash_low_res_textures_definition,
	&debug_objects_pendulum_definition,
	&ui_alpha_definition,
	&ui_alpha_lockdown_definition,
	&ui_alpha_eula_accepted_definition,
	&ui_alpha_custom_games_enabled_definition,
	&ui_new_user_experience_suppress_definition,
	&net_config_client_badness_rating_threshold_override_definition,
	&net_config_disable_bad_client_anticheating_override_definition,
	&net_config_disable_bad_connectivity_anticheating_override_definition,
	&net_config_disable_bad_bandwidth_anticheating_override_definition,
	&net_config_maximum_multiplayer_split_screen_override_definition,
	&net_config_crash_handling_minidump_type_override_definition,
	&net_config_crash_handling_ui_display_override_definition,
	&online_files_slowdown_definition,
	&debug_trace_main_events_definition,
	&force_xsync_memory_buyback_definition,
	&bitmaps_trim_unused_pixels_definition,
	&bitmaps_interleave_compressed_bitmaps_definition,
	&ignore_predefined_performance_throttles_definition,
	&enable_first_person_prediction_definition,
	&enable_structure_prediction_definition,
	&cache_file_builder_dump_tag_sections_definition,
	&minidump_force_regular_minidump_with_ui_definition,
	&giant_custom_anim_recovery_time_definition,
	&facial_animation_enable_lipsync_definition,
	&facial_animation_enable_gestures_definition,
	&facial_animation_enable_noise_definition,
	&render_alpha_to_coverage_definition,
	&use_command_buffers_definition,
	&clear_command_buffer_cache_definition,
	&command_buffers_generated_per_frame_definition,
	&command_buffers_released_per_frame_definition,
	&command_buffer_release_threshold_definition,
	&command_buffer_use_asynchronous_definition,
	&enable_sound_transmission_definition,
	&enable_audibility_generation_definition,
	&motion_blur_expected_dt_definition,
	&motion_blur_max_definition,
	&motion_blur_scale_definition,
	&motion_blur_center_falloff_x_definition,
	&motion_blur_center_falloff_y_definition,
	&motion_blur_fps_threshold_definition,
	&antialias_blur_compare_definition,
	&antialias_fps_threshold_definition,
	&unicode_warn_on_truncation_definition,
	&debug_determinism_version_definition,
	&debug_determinism_compatible_version_definition,
	&debug_fire_teams_definition,
	&player_can_issue_fireteam_directive_definition,
	&g_fireteam_target_selection_preference_bonus_definition,
	&ai_fireteam_hold_distance_definition,
	&ai_fireteam_protect_leader_definition,
	&error_geometry_environment_enabled_definition,
	&error_geometry_lightmap_enabled_definition,
	&error_geometry_seam_enabled_definition,
	&error_geometry_instance_enabled_definition,
	&error_geometry_object_enabled_definition,
	&debug_objects_unit_melee_definition,
	&force_buffer_2_frames_definition,
	&disable_render_state_cache_optimization_definition,
	&utility_drive_enabled_definition,
	&debug_objects_root_node_print_definition,
	&enable_better_cpu_gpu_sync_definition,
	&require_secure_cache_files_definition,
	&require_secure_variants_definition,
	&debug_aim_assist_targets_enabled_definition,
	&debug_aim_assist_targets_names_definition,
	&debug_aim_assist_vectors_definition,
	&motion_blur_max_viewport_count_definition,
	&cinematic_prediction_enable_definition,
	&skies_delete_on_zone_set_switch_enable_definition,
	&reduce_widescreen_fov_during_cinematics_definition,
	&cinematic_debugging_enable_definition,
	&cinematic_debugging_verbose_enable_definition,
	&import_sound_write_diagnostic_files_definition,
	&import_sound_cut_samples_simple_definition,
	&import_sound_cut_samples_search_count_definition,
	&import_sound_cut_samples_slope_count_definition,
	&sound_no_hdd_turn_on_the_juice_definition,
	&sound_no_hdd_caching_enabled_definition,
	&game_state_allow_insecure_definition,
	&dump_cache_builder_determinism_log_definition,
	&dump_cache_builder_determinism_log_full_definition,
	&allow_insecure_resources_definition,
	&use_new_dialogue_stripping_definition,
	&ragdoll_immediately_on_death_definition,
	&xsync_all_language_for_sound_definition,
	&debug_sound_totals_definition,
	&debug_sound_class_totals_definition,
	&debug_multiplayer_object_properties_definition,
	&g_enable_debug_animation_solving_definition,
	&g_animation_debug_initial_camera_distance_definition,
	&g_animation_debug_initial_target_vertical_offset_definition,
	&objective_player_can_buy_while_dead_definition,
	&objective_auto_switch_to_dead_cam_delay_definition,
	&objective_dead_cam_respawning_delay_before_voluntary_control_of_spawn_definition,
	&objective_dead_cam_respawn_suppression_definition,
	&objective_dead_cam_respawn_time_resets_when_switching_targets_definition,
	&objective_dead_cam_extermination_allows_push_to_respawn_definition,
	&objective_dead_cam_enable_push_to_respawn_definition,
	&objective_dead_cam_respawning_respawn_time_on_player_seconds_definition,
	&objective_dead_cam_respawning_respawn_time_at_base_seconds_definition,
	&objective_dead_cam_respawning_respawn_time_at_base_after_extermination_seconds_definition,
	&objective_allow_laser_designation_selection_of_objectives_definition,
	&objective_buy_menu_screen_button_override_dpad_up_definition,
	&requisition_auto_enter_drivers_seat_of_purchased_vehicles_definition,
	&requisition_enable_budget_limits_definition,
	&laser_designation_control_enable_definition,
	&laser_designation_control_as_toggle_definition,
	&laser_designation_allow_firing_at_own_laser_definition,
	&laser_designation_requires_equipment_definition,
	&laser_designation_laser_point_fade_out_seconds_definition,
	&net_show_simulation_quality_machine_index_definition,
	&simulation_interpolation_visualize_definition,
	&simulation_interpolation_disable_all_position_interpolation_definition,
	&simulation_interpolation_disable_all_rotation_interpolation_definition,
	&simulation_interpolation_force_all_interpolation_to_use_velocity_bumps_definition,
	&simulation_interpolation_force_all_interpolation_to_use_blending_definition,
	&simulation_interpolation_use_override_position_config_definition,
	&simulation_interpolation_use_override_rotation_config_definition,
	&simulation_interpolation_force_all_interpolation_to_use_warps_definition,
	&simulation_interpolation_disable_velocity_bumps_definition,
	&simulation_interpolation_disable_blends_definition,
	&debug_instance_imposters_definition,
	&debug_instance_groups_definition,
	&debug_instance_group_decorator_type_definition,
	&debug_instance_group_non_decorator_type_definition,
	&debug_instance_group_members_definition,
	&debug_instance_group_bounds_definition,
	&render_debug_big_battle_squads_definition,
	&megalo_debug_definition,
	&megalo_debug_filter_lists_definition,
	&debug_objects_physics_models_render_polyhedron_points_definition,
	&net_pretend_latency_definition,
	&net_force_voice_transmission_frequency_definition,
	&cache_file_builder_allow_invalid_map_sizes_definition,
	&weapon_barrel_create_projectiles_log_definition,
	&display_prefetch_progress_definition,
	&cache_file_builder_unshare_unique_map_locations_definition,
	&damage_response_ignore_seat_ejection_definition,
	&spawning_unseen_spawning_cone_distance_definition,
	&spawning_unseen_spawning_cone_angle_definition,
	&respawn_players_into_friendly_vehicle_definition,
	&damage_use_prototype_logic_definition,
	&aim_assist_log_definition,
	&use_old_object_node_matrix_computation_method_definition,
	&player_profile_read_minimum_duration_milliseconds_definition,
	&player_profile_write_minimum_duration_milliseconds_definition,
	&player_profile_bypass_hash_check_definition,
	&debug_main_time_throttle_when_matching_remote_time_definition,
	&debug_performances_definition,
	&debug_performance_name_definition,
	&megalo_profiling_mode_definition,
	&megalo_filter_iteration_enabled_definition,
	&net_force_sync_turbo_channel_definition,
	&net_force_sync_turbo_all_definition,
	&net_force_sync_turbo_none_definition,
	&g_voice_force_global_repeater_use_definition,
	&g_voice_randomize_repeater_allocation_definition,
	&g_voice_force_host_to_be_only_repeater_definition,
	&g_fade_to_black_enabled_definition,
	&debug_weapon_tracking_definition,
	&debug_unit_tracking_definition,
	&superforge_definition,
	&debug_melee_dash_definition,
	&g_use_halo3_and_atlas_shipping_leftover_ticks_approach_definition,
	&g_debug_draw_observer_definition,
	&g_use_old_player_control_timing_algorithm_definition,
	&g_disable_input_adjustment_definition,
	&g_main_debug_fake_game_ticks_definition,
	&g_main_debug_fake_game_ticks_duration_milliseconds_definition,
	&g_wait_for_previous_frame_swap_definition,
	&g_force_main_time_update_seconds_elapsed_definition,
	&g_main_always_publish_on_game_tick_definition,
	&display_client_synchronous_input_lag_definition,
	&g_player_reward_persistence_dump_lsp_upload_blf_definition,
	&reward_persistence_lsp_sync_minimum_duration_seconds_definition,
	&debug_use_omaha_synchronous_game_time_matching_definition,
	&rewards_disable_lsp_synchronization_definition,
	&rewards_disable_cookie_daily_caps_definition,
	&rewards_commendations_allow_for_offline_rewards_users_definition,
	&rewards_disable_automatic_purchase_sanitization_definition,
	&assert_on_weak_damage_owner_code_definition,
	&watermark_enabled_definition,
	&watermark_compass_enabled_definition,
	&chud_cache_render_data_definition,
	&net_debug_channel_to_graph_definition,
	&net_dump_network_statistics_on_upload_definition,
	&net_host_selection_logging_verbose_definition,
	&clients_always_respect_action_priority_for_weapon_switch_definition,
	&render_debug_visibility_bounding_sphere_scale_definition,
	&game_engine_events_show_even_with_unparsed_tokens_definition,
	&debug_button_action_mapping_active_definition,
	&randomize_player_appearance_on_spawn_definition,
	&render_debug_pause_aging_definition,
	&main_disable_pix_counters_definition,
	&net_always_record_bandwidth_definition,
	&use_playtest_rasterizer_throttle_definition,
	&render_debug_game_grief_definition,
	&render_debug_players_probability_of_winning_definition,
	&chud_state_debug_flag_definition,
	&render_invisible_models_definition,
	&main_block_simulate_ms_definition,
	&net_block_simulate_ms_definition,
	&net_message_queue_stress_test_pct_definition,
	&convex_decomposition_enabled_definition,
	&transport_force_shutdown_definition,
	&prune_globals_for_gametype_definition,
	&disable_saved_film_history_definition,
	&allow_vehicle_to_vehicle_boarding_definition,
	&visibility_query_plane_count_definition,
	&jumperjumper_enabled_definition,
	&net_banhammer_lsp_sync_enabled_definition,
	&supply_depot_notification_enabled_definition,
	&nag_messages_enabled_definition,
	&film_farm_enabled_definition,
	&net_log_all_message_queue_state_definition,
	&debug_havok_memory_definition,
	&render_transparents_bucket_low_res_definition,
	&observer_collision_speed_scale_definition,
	&leave_bonobo_init_in_place_definition,
	&render_pre_placed_lights_definition,
	&allow_spawning_with_no_spawn_points_definition,
	&cui_service_record_test_enabled_definition,
	&debug_aim_assist_lead_vectors_disabled_definition,
	&first_person_motion_blur_speed_mapping_scale_definition,
	&first_person_motion_blur_speed_mapping_offset_definition,
	&special_object_motion_blur_speed_mapping_scale_definition,
	&special_object_motion_blur_speed_mapping_offset_definition,
	&debug_suppress_crosshair_player_names_definition,
	&debug_suppress_all_game_engine_player_names_definition,
	&mirror_context_tracking_enabled_definition,
	&debug_airstrike_definition,
	&cui_debug_window_index_definition,
	&cui_render_debug_enabled_definition,
	&guardian_kills_awarded_to_most_damage_definition,
	&render_coop_spawn_safety_status_tests_definition,
	&network_friends_leaderboard_test_enabled_definition,
	&decal_bias_coeff_d_definition,
	&decal_bias_coeff_e_definition,
	&dump_game_options_on_establish_fail_definition,
	&shadow_apply_depth_bias_definition,
	&shadow_apply_slope_depth_bias_definition,
	&campaign_save_tracker_test_content_item_exists_definition,
	&override_file_transfer_upstream_quota_bytes_per_second_definition,
	&enable_prefetch_resource_defragmentation_definition,
	&player_respawn_check_airborne_definition,
	&profiler_export_enabled_definition,
	&use_command_buffer_shadow_generate_definition,
	&rasterizer_profiler_single_callback_enabled_definition,
	&shadow_generate_dynamic_lights_depth_bias_definition,
	&shadow_generate_dynamic_lights_slope_depth_bias_definition,
	&shadow_generate_depth_bias_definition,
	&shadow_generate_slope_depth_bias_definition,
	&imposter_cache_build_definition,
	&mvar_files_enabled_definition,
	&mglo_files_enabled_definition,
	&imposter_capturing_definition,
	&debug_snap_to_map_variant_definition,
	&enable_initial_bink_reclaim_definition,
	&map_variant_debug_definition,
	&map_variant_debug_objects_definition,
	&display_simulation_profiler_events_definition,
	&render_max_z_prepass_splitscreen_count_definition,
	&player_grade_override_cap_definition,
	&player_sub_grade_override_cap_definition,
};
short const k_hs_external_global_count = NUMBEROF(hs_external_globals);

/* ---------- prototypes */

/* ---------- globals */

bool e3;

/* ---------- public code */

/* ---------- private code */

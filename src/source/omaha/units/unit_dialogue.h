#pragma once
#ifndef __UNIT_DIALOGUE_H__
#define __UNIT_DIALOGUE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_game_sound_deterministic_permutation;
struct unit_speech_item;
struct ai_information_packet;
struct s_animation_event_data;
struct s_unit_speech;

/* ---------- prototypes */

extern long unit_get_dialogue_variant(long unit_index);
extern long unit_get_dialogue(long unit_index);
extern bool unit_can_vocalize(long unit_index, short vocalization_index, long * out_sound_definition_index);
extern bool unit_test_speech(long unit_index, short priority, short vocalization_index, long * sound_definition_index_reference);
extern short unit_dialogue_get_speech_duration(short priority, long sound_definition_index, s_game_sound_deterministic_permutation const * deterministic_permutation);
extern void unit_speak(long unit_index, unit_speech_item const * speech_item);
extern void unit_notify_impulse_sound(long unit_index, long sound_definition_index, s_game_sound_deterministic_permutation const * deterministic_permutation, long impulse_sound_index);
extern bool unit_is_speaking(long unit_index);
extern long unit_get_current_dialogue_effect_id(long unit_index);
extern bool unit_make_damage_dialogue(long unit_index, long damage_effect_definition_index, bool died, bool died_instantly, float body_damage, float shield_damage, long unit_ping_type);
extern bool unit_grunt(long unit_index, short grunt_type);
extern bool unit_grunt(long unit_index, short grunt_type, short vocalization_index, short priority);
extern bool unit_grunt(long unit_index, short grunt_type, short vocalization_index, short priority, s_game_sound_deterministic_permutation * deterministic_permutation);
extern bool unit_scream(long unit_index, short scream_type, short vocalization_index, ai_information_packet const * ai_packet);
extern bool unit_scream(long unit_index, short scream_type, short vocalization_index, short priority, ai_information_packet const * ai_packet);
extern bool unit_scream(long unit_index, short scream_type, short vocalization_index, short priority, ai_information_packet const * ai_packet, s_game_sound_deterministic_permutation * deterministic_permutation);
extern void unit_dialogue_update_loops(long unit_index);
extern void unit_dialogue_update(long unit_index);
extern bool unit_dialog_pick_deterministic_sound_permutation(long unit_index, short vocalization_index, bool allow_skip, long sound_definition_index, long * out_final_sound_definition_index, s_game_sound_deterministic_permutation * out_sound_permutation, bool * out_succeeded);
extern void unit_dialogue_interrupt(long unit_index);
extern void unit_dialogue_handle_unit_death(long unit_index);
extern void unit_dialogue_handle_object_deleted(long unit_index, long deleted_object_index);
extern void unit_handle_animation_dialogue_event(long unit_index, s_animation_event_data const * event_data);
extern char * unit_describe_speech(long unit_index, bool full_path, short buffer_size, char * buffer);
extern void unit_dialogue_set(long unit_index, long dialogue_index, long designator, long dialogue_effect_id);
extern void unit_dialogue_setup(long unit_index, long dialogue_index, long dialogue_effect_id);
extern void unit_dialogue_setup_from_model(long unit_index, bool female_voice);
extern void data_mine_insert_unit_dialogue(long unit_index, s_unit_speech const * unit_speech, bool spoken);

/* ---------- globals */

/* ---------- public code */

#endif // __UNIT_DIALOGUE_H__


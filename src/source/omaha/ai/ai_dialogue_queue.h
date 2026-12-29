#pragma once
#ifndef __AI_DIALOGUE_QUEUE_H__
#define __AI_DIALOGUE_QUEUE_H__

/* ---------- headers */

#include "omaha\ai\ai_dialogue.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void ai_dialogue_initialize_queues(void);
extern float ai_dialogue_queue_unit_vocalization_weight(long unit_index, short vocalization_index);
extern long ai_queue_dialogue(c_dialogue_event const * event, long unit_index, short vocalization_index, long sound_definition_index, long sound_permutation_index, long desired_start_time, long responding_to_record_index, ai_information_packet const * ai_packet);
extern void ai_dialogue_queue_update(void);
extern void ai_dialogue_queue_vocalization_notify(long unit_index, long record_index, ai_information_packet * ai_information);
extern void ai_dialogue_queue_vocalization_finished(long unit_index, long record_index);
extern void multi_deletion_remove_marked(team_dialogue_state * dialogue_state);
extern void ai_dialogue_queue_vocalization_interrupted(long unit_index, long record_index);
extern void ai_dialogue_queue_handle_unit_death(long unit_index);
extern void ai_dialogue_queue_handle_object_deleted(long object_deleted_index);
extern void ai_dialogue_queue_obsess(long unit_index);
extern s_vocalization_record * ai_dialogue_queue_next_vocalization_for_unit(long unit_index);
extern void ai_dialogue_render_queue(void);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_DIALOGUE_QUEUE_H__


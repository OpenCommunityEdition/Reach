#pragma once
#ifndef __AI_DIALOGUE_IMPORTER_H__
#define __AI_DIALOGUE_IMPORTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct ai_dialogue_definitions;
struct s_dialogue_definition;
struct s_tag_block;

/* ---------- prototypes */

extern void ai_fix_dialogue_tag(long dialogue_index);
extern void ai_fix_dialogue_vocalization(ai_dialogue_definitions * globals, s_dialogue_definition * dialogue, s_tag_block * old_vocalizations);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_DIALOGUE_IMPORTER_H__


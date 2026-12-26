#pragma once
#ifndef __AI_DIALOGUE_H__
#define __AI_DIALOGUE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_vocalization_record
{
    unsigned short identifier;
    unsigned char pad_02[0x60 - 0x02];
};

/* ---------- prototypes */

extern void ai_dialogue_type_get_name(short dialogue_type, char * buffer, long buffer_size);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_DIALOGUE_H__


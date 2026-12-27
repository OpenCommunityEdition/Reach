#pragma once
#ifndef __AI_DIALOGUE_H__
#define __AI_DIALOGUE_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct ai_information_packet;
struct unit_speech_item;

struct s_vocalization_definition
{
    unsigned char pad_00[0x06];
    short priority;                 // 0x06
    unsigned long flags;            // 0x08
    unsigned char pad_0C[0x40 - 0x0C];
    float skip_fraction;            // 0x40
    unsigned char pad_44[0x54 - 0x44];
    long m_unknown_54;              // 0x54
    unsigned char pad_58[0x64 - 0x58];
};

#ifndef __AI_DIALOGUE_DEFINITIONS_STRUCT_DEFINED__
#define __AI_DIALOGUE_DEFINITIONS_STRUCT_DEFINED__
struct ai_dialogue_definitions
{
    unsigned char pad_00[0x28];
    s_tag_block stimuli;            // 0x28
    s_tag_block vocalizations;      // 0x34
};
#endif

struct s_vocalization_record
{
    union
    {
        struct
        {
            unsigned short identifier;
            unsigned char pad_02[0x60 - 0x02];
        };
        struct
        {
            unsigned char pad_00_to_18[0x18];
            long start_time;        // 0x18
            unsigned char pad_1C[0x60 - 0x1C];
        };
    };
};

/* ---------- prototypes */

extern void ai_dialogue_type_get_name(short dialogue_type, char * buffer, long buffer_size);
extern ai_dialogue_definitions * ai_dialogue_globals_get(void);
extern s_vocalization_record * ai_dialogue_queue_next_vocalization_for_unit(long unit_index);
extern void ai_dialogue_queue_vocalization_interrupted(long unit_index, long vocalization_record_index);
extern void ai_dialogue_started(long unit_index, unit_speech_item * speech_item);
extern void ai_dialogue_notify(long unit_index, short priority, short vocalization_index, long vocalization_record_index, ai_information_packet * ai_packet);
extern void ai_dialogue_finished(long unit_index, short priority, short vocalization_index, long vocalization_record_index, ai_information_packet * ai_packet);
extern short ai_dialogue_get_involuntary_vocalization_index(short vocalization_type);
extern void vocalization_get_name(short vocalization_index, char * buffer, long buffer_size);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_DIALOGUE_H__


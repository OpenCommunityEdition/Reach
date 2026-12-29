#pragma once
#ifndef __AI_DIALOGUE_DEFINITIONS_H__
#define __AI_DIALOGUE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_dialogue_type_count = 156,
    _dialogue_curse = 107,
    _dialogue_threaten = 108,
    _dialogue_strike = 113,
    _dialogue_gloat = 118,
    _dialogue_betray = 130,
    _dialogue_forgive = 131,
    _dialogue_reanimate = 143,
    k_dialogue_priority_count = 16,
};

enum
{
    AI_DIALOGUE_GLOBALS_TAG = 'adlg',
};

/* ---------- definitions */

struct s_tag_block;

struct vocalization_pattern
{
    short dialogue_type;
    short vocalization_index;
    long vocalization_name;
    short speaker_type;
    short listener_target;
    short hostility;
    unsigned short flags;
    short cause_actor_type;
    short cause_type;
    long cause_ai_type_name;
    long cause_equipment_type_name;
    short speaker_object_type;
    short speaker_behavior;
    short danger_level;
    signed char speaker_subject_position;
    signed char speaker_cause_position;
    unsigned long conditions;
    short spatial_relation;
    short damage_type;
    short game_type;
    short subject_actor_type;
    short subject_type;
    long subject_ai_type_name;
};

struct vocalization
{
    unsigned char pad0[0x06];
    short priority;
    unsigned char pad8[0x12 - 0x08];
    short max_combat_status;
    unsigned char pad14[0x1C - 0x14];
    float allowable_queue_delay;
    float pre_delay;
    float notification_delay;
    float post_delay;
    unsigned char pad2C[0x64 - 0x2C];
};

struct vocalization_definition
{
    long name;
    unsigned char pad_04[0x64 - 0x04];
};

#ifndef __AI_DIALOGUE_DEFINITIONS_STRUCT_DEFINED__
#define __AI_DIALOGUE_DEFINITIONS_STRUCT_DEFINED__
struct ai_dialogue_definitions
{
    union
    {
        unsigned char pad_00[0x34];
        struct
        {
            unsigned char pad_00_to_28[0x28];
            s_tag_block stimuli;
        };
    };
    s_tag_block vocalizations;
};
#endif

/* ---------- prototypes */

extern char * format_pattern_name(long tag_index, __int64 locator_offset, s_tag_block * block, long element_index, char * formatted_buffer, long buffer_size);
extern bool ai_dialogue_globals_postprocess(long tag_index, bool for_editor);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_DIALOGUE_DEFINITIONS_H__


#pragma once
#ifndef __AI_DIALOGUE_H__
#define __AI_DIALOGUE_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"
#include "omaha\ai\ai_dialogue_definitions.h"
#include "omaha\ai\ai_information.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

enum
{
    _dialogue_team_player_friend = 0,
    _dialogue_team_player_enemy = 1,
    k_dialogue_team_count = 2
};

enum e_dialogue_state
{
    _prop_dialogue_state_none = 0,
};

/* ---------- definitions */

struct ai_information_packet;
struct ai_information_data;
struct unit_speech_item;
struct s_data_array;

struct s_priority_definition
{
    short priority;
    short overlap_priority;
    float allowable_queue_delay;
    float pre_delay;
    float notification_delay;
    float post_delay;
    short max_combat_status;
    short perception_type;
};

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
        struct
        {
            short pad_00_id;
            short vocalization_index;
            long speaker_unit_index;
            long sound_definition_index;
            long sound_permutation_index;
            short dialogue_team_index;
            bool same_team_response;
            unsigned char pad13;
            long creation_time;
            long pad_18_start;
            short notification_delay;
            short post_delay;
            short duration;
            short allowable_queue_delay;
            s_game_sound_deterministic_permutation deterministic_permutation;
            short priority;
            e_dialogue_state required_dialogue_state;
            ai_information_packet ai_packet;
            bool started;
            bool notified;
            unsigned char pad4E[2];
            long responding_to_record_index;
            bool remove;
            unsigned char pad55[3];
            long variant_designator;
            long next_record_index;
        };
    };
};

struct team_dialogue_state
{
    long dialogue_vocalization_suppression_timer[500];
    long first_record_index;
    short queued_records;
    unsigned char pad7D6[2];
    long obsess_unit_index;
};

class c_dialogue_event
{
public:
    unsigned char pad0[0x0C];
    e_dialogue_state m_required_state;
    unsigned char m_storage_tail[0x40];
    c_dialogue_event(short vocalization_type, long speaker_object_index, long cause_object_index, long target_object_index, short priority, ai_information_data const * information_data);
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
extern short dialogue_team_get(e_campaign_team team_index);
extern team_dialogue_state * team_dialogue_state_get(e_campaign_team team_index);
extern char const * vocalization_get_line(short vocalization_index);
extern bool ai_dialogue_event(c_dialogue_event * dialogue_event);

/* ---------- globals */

extern s_priority_definition const global_dialogue_priorities[k_dialogue_priority_count];
extern __declspec(thread) team_dialogue_state * g_team_dialogue_state;
extern __declspec(thread) s_data_array * vocalization_record_data;

/* ---------- public code */

#endif // __AI_DIALOGUE_H__


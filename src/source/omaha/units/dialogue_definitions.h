#pragma once
#ifndef __DIALOGUE_DEFINITIONS_H__
#define __DIALOGUE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    DIALOGUE_DEFINITION_TAG = 'udlg',
};

/* ---------- definitions */

struct s_vocalization_sound_v1
{
    unsigned short flags;
    char unused[22];
    long vocalization;
    s_tag_reference sound;
};

struct s_vocalization_stimulus
{
    unsigned short flags;
    long stimulus;
    s_tag_reference sound;
};

struct s_vocalization_sound
{
    long vocalization;
    s_tag_block stimuli;
};

struct s_dialogue_definition_v1
{
    s_tag_reference global_dialogue_info;
    unsigned long flags;
    char unused[20];
    s_tag_block vocalizations;
    long mission_dialogue_designator;
};

struct s_dialogue_definition
{
    s_tag_reference global_dialogue_info;
    unsigned long flags;
    s_tag_block vocalizations;
    long mission_dialogue_designator;
};

class c_dialogue_definition_tag_vtable
{
public:
    static bool postprocess_tag(long tag_index, bool new_tag);
    static unsigned long get_xsync_version_flags(unsigned long version);
    static bool on_new_proc(void * address);
};

/* ---------- prototypes */

/* ---------- globals */

extern s_tag_block_definition sound_references_block;

/* ---------- public code */

#endif // __DIALOGUE_DEFINITIONS_H__


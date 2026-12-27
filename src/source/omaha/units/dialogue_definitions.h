#pragma once
#ifndef __DIALOGUE_DEFINITIONS_H__
#define __DIALOGUE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    DIALOGUE_DEFINITION_TAG = 'udlg',
};

enum e_dialog_definition_stimulus_flags
{
    _dialog_definition_stimulus_flag_0 = 0,
    _dialog_definition_stimulus_flag_1 = 1,
    k_dialog_definition_stimulus_flag_count = 2,
};

/* ---------- definitions */

struct s_dialogue_vocalization_mapping
{
    c_flags_no_init<e_dialog_definition_stimulus_flags, unsigned short, k_dialog_definition_stimulus_flag_count> flags; // 0x00
    unsigned char pad_02[2];
    long stimulus; // 0x04
    s_tag_reference sound; // 0x08 (index at 0x14)
};

struct s_dialogue_vocalization_entry
{
    unsigned char pad_00[0x04];
    s_tag_block mappings; // 0x04
};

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


#pragma once
#ifndef __SOUND_REMOTE_H__
#define __SOUND_REMOTE_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    _sound_command_start_sound = 0,
    _sound_command_stop_sound,
    _sound_command_set_scale,
    _sound_command_set_alternate,
    k_number_of_remote_sound_commands,
};

/* ---------- definitions */

struct s_sound_command_header
{
    unsigned long group_tag;
    char tag_name[256];
};

/* ---------- prototypes */

extern bool process_remote_sound_command(long sound_command, void const * command_data, long command_length);
extern bool send_remote_sound_command(long sound_command, void const * command_data, long command_length);
extern void sound_command_update_remote_parameter(long tag_index, long parameter_type, long pitch_range_index, long permutation_index, float minimum_value, float maximum_value, float scale);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_REMOTE_H__


#pragma once
#ifndef __EFFECTS_H__
#define __EFFECTS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct effect_datum
{
    unsigned short identifier;
    unsigned char pad_02[0xB0 - 0x02];
};

struct event_datum
{
    unsigned short identifier;
    unsigned char flags;
    unsigned char block_index;
    unsigned short counter;
    long next_datum_index;
    float time;
    float duration;
};

struct effect_location_datum
{
    unsigned short identifier;
    unsigned char pad_02[0x4C - 0x02];
};

/* ---------- prototypes */

extern void effects_handle_game_state_after_load(long game_state_proc_flags);
extern void effects_globals_initialize_from_tags(void);
extern void effects_handle_tag_changes(void);

/* ---------- globals */

/* ---------- public code */

#endif // __EFFECTS_H__


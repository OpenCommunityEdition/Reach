#pragma once
#ifndef __ANIMATION_EVENTS_H__
#define __ANIMATION_EVENTS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_animation_dialogue_event_data
{
    short dialogue_event_index; // 0x08 inside s_animation_event_data
};

struct s_animation_event_data
{
    unsigned char pad_00[0x08];
    s_animation_dialogue_event_data dialogue_event; // 0x08
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_EVENTS_H__

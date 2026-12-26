#pragma once
#ifndef __PROPS_H__
#define __PROPS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct prop_datum
{
    unsigned short identifier;
    unsigned char pad_02[0xB0 - 0x02];
};

struct prop_ref_datum
{
    unsigned short identifier;
    unsigned char pad_02[0x40 - 0x02];
};

struct tracking_datum
{
    unsigned short identifier;
    unsigned char pad_02[0xEC - 0x02];
};

/* ---------- prototypes */

extern bool prop_perceive(long actor_index, long object_index, short modality, long current_prop_index, long friend_actor_index, long friend_prop_index);

/* ---------- globals */

/* ---------- public code */

#endif // __PROPS_H__


#pragma once
#ifndef __AI_FLOCKS_H__
#define __AI_FLOCKS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct flock_datum
{
    unsigned short identifier;
    unsigned char pad_02[0xFC - 0x02];
};

struct s_boid_datum
{
    unsigned short identifier;
    unsigned char pad_02[0x40 - 0x02];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __AI_FLOCKS_H__


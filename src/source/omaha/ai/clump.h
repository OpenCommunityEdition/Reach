#pragma once
#ifndef __CLUMP_H__
#define __CLUMP_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct clump_datum
{
    unsigned short identifier;
    unsigned char pad_02[0x10C - 0x02];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CLUMP_H__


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

/* ---------- globals */

/* ---------- public code */

#endif // __PROPS_H__


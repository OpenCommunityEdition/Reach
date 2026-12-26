#pragma once
#ifndef __WEAPON_DEFINITIONS_H__
#define __WEAPON_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct weapon_definition
{
    unsigned char pad_000[0x3E0];
    long weapon_class; // 0x3E0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WEAPON_DEFINITIONS_H__


#pragma once
#ifndef __DAMAGE_EFFECT_DEFINITIONS_H__
#define __DAMAGE_EFFECT_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    DAMAGE_EFFECT_DEFINITION_TAG = 'jpt!',
};

/* ---------- definitions */

struct s_damage_effect_definition
{
    unsigned char pad0[0x5C];
    float instantaneous_acceleration; // 0x5C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DAMAGE_EFFECT_DEFINITIONS_H__


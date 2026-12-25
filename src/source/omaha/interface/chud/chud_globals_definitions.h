#pragma once
#ifndef __CHUD_GLOBALS_DEFINITIONS_H__
#define __CHUD_GLOBALS_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_chud_minimap_ping_definition
{
    float duration;
    unsigned char pad_04[0x1C - 0x04];
};

struct s_chud_globals_definition
{
    unsigned char pad_00[0xFC];
    float minimap_activation_duration; // 0xFC
    unsigned char pad_100[0x12C - 0x100];
    s_chud_minimap_ping_definition minimap_pings[1]; // 0x12C, indexed by e_minimap_ping_cause (count unknown)
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CHUD_GLOBALS_DEFINITIONS_H__


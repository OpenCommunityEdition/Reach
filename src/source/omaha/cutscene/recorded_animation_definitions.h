#pragma once
#ifndef __RECORDED_ANIMATION_DEFINITIONS_H__
#define __RECORDED_ANIMATION_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    RECORDED_ANIMATION_VERSION = 4,
    RECORDED_ANIMATION_UNIT_CONTROL_DATA_VERSION = 4,
};

/* ---------- definitions */

struct scenario;

struct recorded_animation_definition
{
    char name[32];
    unsigned char version;
    unsigned char raw_animation_data;
    unsigned char unit_control_data_version;
    unsigned char pad_23[0x40 - 0x23];
};

/* ---------- prototypes */

extern void byte_swap_recording(void * element, void * data, long size, bool to_disk);
extern short scenario_get_animation_by_name(scenario const * scenario, char const * animation_name);

/* ---------- globals */

/* ---------- public code */

#endif // __RECORDED_ANIMATION_DEFINITIONS_H__

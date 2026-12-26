#pragma once
#ifndef __CRATE_DEFINITIONS_H__
#define __CRATE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\objects\objects.h"

/* ---------- constants */

enum
{
    k_crate_definition_tag = 'bloc',
};

enum e_crate_definition_flags
{
    _crate_definition_does_not_block_aoe_bit = 0,
    _crate_definition_is_a_texture_camera_hack_bit,
    k_crate_definition_flag_count,
};

/* ---------- definitions */

struct s_crate_definition_fields
{
    unsigned short flags;               // 0x00
    unsigned char pad02[0x10 - 0x02];
    long self_destruction_timer;        // 0x10
};

struct s_crate_definition
{
    s_object_definition object;         // 0x000
    unsigned char pad15C[0x178 - 0x15C];
    s_crate_definition_fields crate;    // 0x178
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CRATE_DEFINITIONS_H__


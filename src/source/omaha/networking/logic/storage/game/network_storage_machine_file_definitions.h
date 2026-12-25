#pragma once
#ifndef __NETWORK_STORAGE_MACHINE_FILE_DEFINITIONS_H__
#define __NETWORK_STORAGE_MACHINE_FILE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

static real const k_machine_locality_bounds_min = -10000.0f;
static real const k_machine_locality_bounds_max = 10000.0f;

/* ---------- definitions */

struct s_machine_locality
{
    real locality_x; // 0x00
    real locality_y; // 0x04
    real locality_z; // 0x08
}; // 0x0C

/* ---------- prototypes */

class c_bitstream;

extern void machine_locality_encode(c_bitstream * packet, s_machine_locality const * machine_locality);
extern bool machine_locality_decode(c_bitstream * packet, s_machine_locality * machine_locality_out);
extern void machine_locality_sanitize(s_machine_locality * machine_locality_in_out);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_STORAGE_MACHINE_FILE_DEFINITIONS_H__

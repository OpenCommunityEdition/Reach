#pragma once
#ifndef __CAMERA_GLOBALS_H__
#define __CAMERA_GLOBALS_H__

/* ---------- headers */

#include "omaha\camera\camera_obstruction.h"

#include "omaha\math\function_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct s_game_globals_camera
{
    unsigned char pad_00[0x10];
    c_function_definition sandbox_pitch_offset; // 0x10
    unsigned char pad_24[0xD8 - 0x24];
};

struct s_camera_globals
{
    unsigned char pad_00[0x9C];
    s_camera_obstruction_parameters sandbox_obstruction; // 0x9C
};

/* ---------- prototypes */

extern void camera_globals_initialize_from_tags(void);

/* ---------- globals */

extern s_camera_globals g_camera_globals;

/* ---------- public code */

#endif // __CAMERA_GLOBALS_H__


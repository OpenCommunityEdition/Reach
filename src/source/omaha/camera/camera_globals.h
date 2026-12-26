#pragma once
#ifndef __CAMERA_GLOBALS_H__
#define __CAMERA_GLOBALS_H__

/* ---------- headers */

#include "omaha\camera\camera_obstruction.h"

/* ---------- constants */

/* ---------- definitions */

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


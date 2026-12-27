#pragma once
#ifndef __CAMERA_SPACE_CUBEMAPS_H__
#define __CAMERA_SPACE_CUBEMAPS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_camera_space_cubemaps
{
public:
    static void initialize(void);
    static void dispose(void);
    static void initialize_for_new_map(void);
    static void dispose_from_old_map(void);
    static void udpate_cubemaps(long view_index);
    static bool submit_cubemaps_to_shader(void);
    static bool prepare_for_structure_shader(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CAMERA_SPACE_CUBEMAPS_H__


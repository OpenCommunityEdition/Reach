#pragma once
#ifndef __CS_SCENARIO_DEFINITIONS_H__
#define __CS_SCENARIO_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\ai\sector.h"
#include "omaha\ai\squad_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct scenario;

struct cs_point
{
    char name[32];
    long name_id;
    c_ai_point3d position;
    c_sector_ref sector;
    euler_angles2d facing;
};

struct cs_point_set
{
    char name[32];
    s_tag_block points;
    short bsp_index;
    short manual_reference_frame;
    unsigned long flags;
    short editor_folder_index;
    short reserved;
};

struct cs_script_data
{
    s_tag_block point_sets;
    unsigned char reserved[0x78];
};

class c_cs_point_vtable
{
public:
    static bool on_new_proc(void * data);
};

/* ---------- prototypes */

extern cs_script_data * cs_scenario_get_script_data(scenario const * scenario_ptr);
extern cs_point_set * cs_get_point_set(long point_set_index);
extern short cs_point_set_index_by_name(char const * name);
extern short cs_point_index_by_name(cs_point_set const * point_set, char const * name);
extern bool valid_point_ref(long point_ref);

extern float ai_distance_squared3d(c_ai_point3d const * point, real_point3d const * position);

/* ---------- globals */

/* ---------- public code */

#endif // __CS_SCENARIO_DEFINITIONS_H__


#pragma once
#ifndef __HAVOK_DUMP_H__
#define __HAVOK_DUMP_H__

/* ---------- headers */

#include <stdio.h>

/* ---------- constants */

/* ---------- definitions */

class c_environment_surface_shape;
class hkpRigidBody;
class hkpShape;

struct s_havok_dump_globals
{
    s_havok_dump_globals(void) :
        state_file(NULL),
        movie_file(NULL)
    {
    }

    FILE * state_file;
    FILE * movie_file;
    short indent_level;
};

/* ---------- prototypes */

extern void havok_dump_world(char const * file_name, bool dump_movie);
extern void havok_dump_environment(void);
extern void havok_dump_environment_shape(c_environment_surface_shape const * environment_shape);
extern void havok_dump_havok_component(long havok_component_index);
extern void havok_dump_specific_havok_components(char const * file_name, long const * havok_component_indices, long havok_component_count);
extern void havok_dump_world_close_movie(void);
extern void havok_dump_world_record_frame(void);
extern void havok_dump_open_tag(char const * tag_name);
extern void havok_dump_indent(void);
extern void havok_dump_close_tag(char const * tag_name);
extern void havok_dump_camera(void);
extern void havok_dump_shape(hkpShape const * shape);
extern void havok_dump_construction_info(hkpRigidBody const * rigid_body);
extern void havok_dump_hex_string(long count, char const * data);

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_DUMP_H__


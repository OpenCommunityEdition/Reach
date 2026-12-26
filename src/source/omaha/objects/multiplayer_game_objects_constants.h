#pragma once
#ifndef __MULTIPLAYER_GAME_OBJECTS_CONSTANTS_H__
#define __MULTIPLAYER_GAME_OBJECTS_CONSTANTS_H__

/* ---------- headers */

#include "omaha\objects\multiplayer_game_objects.h"

/* ---------- constants */

/* ---------- definitions */

struct s_multiplayer_object_type_string_resolver
{
    static void to_string(e_multiplayer_object_type value, c_static_string<64> * buffer);
};

typedef c_enum<e_multiplayer_object_type, char, 0, k_multiplayer_object_type_count, s_multiplayer_object_type_string_resolver> c_multiplayer_object_type;

/* ---------- prototypes */

/* ---------- globals */

extern char const * g_multiplayer_object_boundary_shape_names[k_multiplayer_object_boundary_shape_count];
extern char const * g_multiplayer_object_type_names[k_multiplayer_object_type_count];

extern struct s_string_list_definition multiplayer_object_boundary_shape;
extern struct s_string_list_definition multiplayer_object_type;

/* ---------- public code */

#endif // __MULTIPLAYER_GAME_OBJECTS_CONSTANTS_H__


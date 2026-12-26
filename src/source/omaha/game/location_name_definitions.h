#pragma once
#ifndef __LOCATION_NAME_DEFINITIONS_H__
#define __LOCATION_NAME_DEFINITIONS_H__

#include "omaha/math/real_math.h"
#include "omaha/tag_files/tag_groups.h"
#include "omaha/text/static_wchar_string.h"
/* ---------- headers */

struct s_scenario_location_name_layout
{
    unsigned char pad_000[0x820];
    s_tag_reference location_name_globals;
};
/* ---------- constants */

struct s_location_name
{
    long name;
};
/* ---------- definitions */

struct s_location_name_globals_tag_definition
{
    s_tag_block location_names;
    s_tag_reference location_name_strings;
};
/* ---------- prototypes */

extern long location_names_get_name_count(void);
extern void location_names_get_name_string(long string_id, c_static_wchar_string<256> * buffer);
extern long location_names_get_name_index_from_string_id(long string_id);
extern long location_names_get_name(long name_index);
extern long location_names_get_name_index_for_player(long player_index);
extern long location_names_get_name_index_for_point(real_point3d const * point);
extern void location_names_print_hs(void);
extern s_location_name_globals_tag_definition const * try_and_get_location_name_globals(void);
/* ---------- globals */

/* ---------- public code */

#endif // __LOCATION_NAME_DEFINITIONS_H__


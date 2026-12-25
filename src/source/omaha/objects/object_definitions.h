#pragma once
#ifndef __OBJECT_DEFINITIONS_H__
#define __OBJECT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    OBJECT_DEFINITION_TAG = 'obje',
};

enum e_multiplayer_object_type
{
    _multiplayer_object_type_ordinary = 0,
    _multiplayer_object_type_scenery = 15,
    k_multiplayer_object_type_count = 28
};

/* ---------- definitions */

struct s_multiplayer_object_type_string_resolver;

struct s_multiplayer_object_properties
{
    unsigned char game_engine_flags;
    c_enum_no_init<e_multiplayer_object_type, char, 0, k_multiplayer_object_type_count, s_multiplayer_object_type_string_resolver> type;
    unsigned char m_data_02[0xBC - 0x02];
};

struct s_object_definition_fields
{
    short type;
    unsigned char m_pad_02[0x64 - 0x02];
    s_tag_reference model;
    unsigned char m_pad_74[0x150 - 0x74];
    s_tag_block multiplayer_object;
};

struct object_definition
{
    s_object_definition_fields object;
};

/* ---------- prototypes */

/* ---------- globals */

static char const * g_hard_coded_object_marker_names[] =
{
    "NONE",
    "world",
    "self",
    "parent",
    "primary_weapon",
    "secondary_weapon",
    "assassination",
};

/* ---------- public code */

#endif // __OBJECT_DEFINITIONS_H__

#pragma once
#ifndef __OBJECT_DEFINITIONS_H__
#define __OBJECT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    OBJECT_DEFINITION_TAG = 'obje',
};

#ifndef __MULTIPLAYER_GAME_OBJECTS_H__
enum e_multiplayer_object_type
{
    _multiplayer_object_type_ordinary = 0,
    _multiplayer_object_type_scenery = 15,
    k_multiplayer_object_type_count = 28
};
#endif

enum e_object_definition_flags
{
    _object_early_mover_bit = 6,
    _object_early_mover_localized_physics_bit = 7,
    _object_definition_flag_bit_1 = 1,
    _object_definition_flag_bit_12 = 12,
    _object_definition_flag_bit_13 = 13,
    k_object_definition_flag_count = 19,
};

enum e_water_density_type
{
    _water_density_type_default = 0,
    _water_density_type_super_floater,
    _water_density_type_floater,
    _water_density_type_neutral,
    _water_density_type_sinker,
    _water_density_type_super_sinker,
    _water_density_type_none,
    k_water_density_count,
};

/* ---------- definitions */

struct s_multiplayer_object_type_string_resolver;

#ifndef __MULTIPLAYER_GAME_OBJECTS_H__
struct s_multiplayer_object_properties
{
    unsigned char game_engine_flags;
    c_enum_no_init<e_multiplayer_object_type, char, 0, k_multiplayer_object_type_count, s_multiplayer_object_type_string_resolver> type;
    unsigned char m_data_02[0xBC - 0x02];
};
#endif

struct s_object_early_mover_obb_definition
{
    long node_name;
    long runtime_node_index;
    real_rectangle3d bounds;
    euler_angles3d angles;
};

struct s_object_definition_fields
{
    union
    {
        struct
        {
    short type;
    unsigned char m_pad_02[0x26 - 0x02];
    unsigned char sweetener_size;
    unsigned char water_density_type;
    unsigned char m_pad_28[0x64 - 0x28];
    s_tag_reference model;
    unsigned char m_pad_74[0xC0 - 0x74];
        };
        struct
        {
            unsigned char m_pad_00_to_04[0x04];
            c_flags_no_init<e_object_definition_flags, unsigned long, k_object_definition_flag_count> flags; // 0x04
            unsigned char m_pad_08_to_A4[0xA4 - 0x08];
            s_tag_block early_mover_obb_definition_block; // 0xA4
        };
    };
    s_tag_reference material_effects;
    union
    {
    unsigned char m_pad_D0[0x114 - 0xD0];
        struct
        {
            unsigned char unknown_D0_to_108[0x108 - 0xD0];
            s_tag_block attachments;
        };
    };
    s_tag_block water_physics_hull_surfaces;
    unsigned char m_pad_120[0x150 - 0x120];
    s_tag_block multiplayer_object;
};

struct object_definition
{
    s_object_definition_fields object;
};

enum e_change_color_reference
{
    _change_color_none = 0,
    k_change_color_reference_count = 5,
};

struct s_global_object_attachment_block
{
    s_tag_reference type;
    long marker;
    union
    {
    char change_color;
        c_enum_no_init<e_change_color_reference, char, 0, k_change_color_reference_count, s_default_enum_string_resolver> change_color_reference;
    };
    unsigned char flags;
    unsigned short pad;
    long primary_scale;
    long secondary_scale;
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

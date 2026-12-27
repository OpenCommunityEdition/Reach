#pragma once
#ifndef __OBJECT_TYPES_H__
#define __OBJECT_TYPES_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

enum e_object_type
{
    _object_type_none = -1,
    _object_type_biped = 0,
    _object_type_vehicle = 1,
    _object_type_weapon = 2,
    _object_type_equipment = 3,
    _object_type_terminal = 4,
    _object_type_projectile = 5,
    _object_type_scenery = 6,
    _object_type_machine = 7,
    _object_type_control = 8,
    _object_type_sound_scenery = 9,
    _object_type_crate = 10,
    _object_type_creature = 11,
    _object_type_giant = 12,
    _object_type_effect_scenery = 13,
    _object_type_spawner = 14,
    k_object_type_count = 15,
    k_object_types_count = 14,

    _object_type_mask_unit = FLAG(_object_type_biped) | FLAG(_object_type_vehicle) | FLAG(_object_type_giant),
    _object_type_mask_mover = _object_type_mask_unit | FLAG(_object_type_creature),
    _object_type_mask_weapon = FLAG(_object_type_weapon),
    _object_type_mask_equipment = FLAG(_object_type_equipment),
    _object_type_mask_item = _object_type_mask_weapon | _object_type_mask_equipment,
    _object_type_mask_projectile = FLAG(_object_type_projectile),
    _object_type_mask_crate = FLAG(_object_type_crate),
    _object_type_mask_biped = FLAG(_object_type_biped),
    _object_type_mask_vehicle = FLAG(_object_type_vehicle),
    _object_type_mask_giant = FLAG(_object_type_giant),
    _object_type_mask_device = FLAG(_object_type_terminal) | FLAG(_object_type_machine) | FLAG(_object_type_control),
    _object_type_mask_physically_simulated = _object_type_mask_unit | FLAG(_object_type_weapon) | FLAG(_object_type_equipment) | FLAG(_object_type_terminal) | FLAG(_object_type_scenery) | FLAG(_object_type_machine) | FLAG(_object_type_crate) | FLAG(_object_type_creature),
};

enum
{
    NUMBER_OF_OBJECT_TYPES = 14,
};

/* ---------- definitions */

class c_object_identifier
{
public:
#ifdef __OBJECT_IDENTIFIER_DECLARE_CONSTRUCTOR__
    c_object_identifier(void);
#endif
    e_object_type get_type(void) const;
    long get_unique_id_direct(void) const;
    short get_origin_bsp(void) const;
    void create_from_parent(e_object_type type);
    void create_from_structure(e_object_type type, short origin_bsp_index, long unique_id);
    void create_from_legacy_scenario(e_object_type type, long unique_id);
    bool is_equal(c_object_identifier const * other) const;
    void create_from_sky(e_object_type type, long sky_index);
    long find_object_index(void) const;
    long get_sky_identifier(void) const;

private:
    long m_unique_id;
    short m_origin_bsp_index;
    unsigned char m_type;
    unsigned char m_source;
};

struct s_tag_block_definition;
struct s_string_list_definition;

struct object_type_definition
{
    char const * name;
    unsigned long group_tag;
    union
    {
        unsigned char pad_08[0xBC - 0x08];
        struct
        {
            short datum_size;
            short placement_tag_block_offset;
            short palette_tag_block_offset;
            short placement_tag_block_element_size;
        };
    };
    s_tag_block_definition * scenario_block;
    s_tag_block_definition * scenario_palette_block;
    s_string_list_definition * function_string_list;
    unsigned char pad_C8[0x110 - 0xC8];
};

extern object_type_definition * object_type_definition_get(e_object_type type);

/* ---------- prototypes */

extern long debug_objects_type_mask;

extern short object_type_get_datum_size(e_object_type type);

extern char const * object_type_get_name(e_object_type type);

struct s_scenario_object;

extern void object_type_place(long object_index, s_scenario_object const * scenario_object);
extern void object_type_unplace(long object_index);

#endif // __OBJECT_TYPES_H__

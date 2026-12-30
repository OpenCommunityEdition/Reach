#pragma once
#ifndef __CREATURE_DEFINITIONS_H__
#define __CREATURE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\objects\object_definitions.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\physics\character_physics_definitions.h"

/* ---------- constants */

enum
{
    CREATURE_DEFINITION_TAG = 'crea',
};

enum e_creature_definition_flags
{
    _creature_definition_unused_0_bit = 0,
    _creature_definition_unused_1_bit = 1,
    _creature_definition_unused_2_bit = 2,
    _creature_definition_zapped_by_shields_bit = 3,
    _creature_definition_attach_upon_impact_bit = 4,
    _creature_definition_hide_on_motion_sensor_bit = 5,
    k_creature_definition_flags_count = 7
};

/* ---------- definitions */

struct s_creature_definition_data
{
    c_flags_no_init<e_creature_definition_flags, unsigned long, k_creature_definition_flags_count, s_default_enum_string_resolver> flags;
    short default_team;
    union
    {
        short blip_type; // 0x17E
    unsigned char movement_data[0x190 - 0x17E];
    };
    s_character_physics_definition physics;
    s_tag_reference impact_damage;
    s_tag_reference impact_shield_damage;
    unsigned char death_data[0x274 - 0x268];
    float destroy_after_death_timer_min;
    float destroy_after_death_timer_max;
};

struct creature_definition
{
    s_object_definition_fields object;
    unsigned char object_extension[0x178 - 0x15C];
    s_creature_definition_data creature;
};

struct s_creature_motor_definition
{
    unsigned char m_object_and_creature_definition[0x190];
    union
    {
        s_character_physics_definition physics;
        c_flags_no_init<s_character_physics_definition::e_flag, unsigned long, s_character_physics_definition::k_flag_count> physics_flags;
    };
};

/* ---------- prototypes */

extern bool creature_effects_timing_new_block_proc(void * element);
extern bool creature_postprocess(long creature_definition_index, bool for_editor);
extern void creature_definition_fixup(long creature_definition_index);
extern void creature_definition_teardown(long creature_definition_index);

extern bool postprocess_character_physics_field_struct(long tag_index, void * address, bool for_editor);
extern void character_physics_definition_fixup(s_character_physics_definition * physics);
extern void character_physics_definition_teardown(s_character_physics_definition * physics);

/* ---------- globals */

extern long const k_creature_marker_name_center_of_mass;
extern long const k_creature_marker_name_head;

/* ---------- public code */

#endif // __CREATURE_DEFINITIONS_H__


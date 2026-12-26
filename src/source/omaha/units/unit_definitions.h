#pragma once
#ifndef __UNIT_DEFINITIONS_H__
#define __UNIT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    UNIT_DEFINITION_TAG = 'unit',
};

enum e_unit_seat_flags
{
    _unit_seat_is_invisible_bit = 0,
    _unit_seat_is_locked_bit,
    _unit_seat_is_driver_bit,
    _unit_seat_is_gunner_bit,
    _unit_seat_allows_weapons_bit = 5,
    _unit_seat_boarding_bit = 10,
    k_unit_seat_flag_count = 32,
};

#define unit_definition_get(definition_index) (static_cast< ::unit_definition *>(tag_get(UNIT_DEFINITION_TAG, (definition_index))))

/* ---------- definitions */

struct unit_seat
{
    c_flags_no_init<e_unit_seat_flags, unsigned long, k_unit_seat_flag_count> flags; // 0x0
    c_old_string_id label; // 0x4
    union
    {
        struct
        {
            unsigned char pad_08_10[0x10 - 0x08];
            long boarding_grenade_marker; // 0x10
            long boarding_grenade_string_id; // 0x14
            long boarding_melee_string_id; // 0x18
            long in_seat_string_id; // 0x1C
            unsigned char pad_20[0xF4 - 0x20];
            long enter_seat_string_id; // 0xF4
        };
    unsigned char pad_08[0x13C - 0x08];
    };
};

struct _unit_definition
{
    unsigned char pad_000[0x488];
    s_tag_block seats; // 0x488
    unsigned char pad_494[0x4C4 - 0x494];
    float boost_peak_power; // 0x4C4
};

struct unit_definition
{
    _unit_definition unit;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __UNIT_DEFINITIONS_H__


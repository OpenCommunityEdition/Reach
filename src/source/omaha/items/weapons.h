#pragma once
#ifndef __WEAPONS_H__
#define __WEAPONS_H__

/* ---------- headers */

#include "omaha\items\items.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\objects\target_tracking.h"

/* ---------- constants */

enum e_weapon_purchase_slot
{
    _weapon_purchase_slot_primary = 0,
};

/* ---------- definitions */

struct s_weapon_datum_target_tracking_layout
{
    unsigned char pad0[0x1F8];
    c_opaque_data<c_target_tracking_system, 60, 4> target_tracking; // 0x1F8
};

struct weapon_datum
{
    union
    {
        long definition_index;
        s_object_data object;
        s_item_datum_layout item;
        s_weapon_datum_target_tracking_layout weapon;
    };
};

/* ---------- prototypes */

extern long weapon_get_owner_unit_index(long weapon_index);
extern bool weapon_get_trigger_position(long weapon_index, short trigger_index, union real_point3d * position);
extern bool weapon_can_be_fired(long weapon_index);

extern struct weapon_datum * object_try_and_dynamic_cast_to_weapon(long object_index);

extern bool weapon_can_track(long weapon_index);
extern long weapon_get_owner_unit_inventory_index(long weapon_index);

/* ---------- globals */

/* ---------- public code */

#endif // __WEAPONS_H__


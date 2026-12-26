#pragma once
#ifndef __ITEMS_H__
#define __ITEMS_H__

/* ---------- headers */

#include "omaha\objects\objects.h"
#include "omaha\physics\grounded_friction.h"

/* ---------- constants */

/* ---------- definitions */

struct item_datum
{
    union
    {
        long definition_index;
        s_object_data object;
        s_item_datum_layout item;
        struct
        {
    unsigned char m_object_data[0x1B4];
    long inventory_unit_index; // 0x1B4
    long previous_inventory_unit_index; // 0x1B8
    c_grounded_friction_component grounded_friction; // 0x1BC
        };
    };
};

/* ---------- prototypes */

#define item_get(item_index) static_cast<item_datum *>(object_get_and_verify_type((item_index), _object_type_mask_item))
extern void item_fix_position(long item_index);
extern void item_update_ignore_object_index(long item_index);
extern void item_adjust_scale_and_variant(long item_index, long parent_index);
extern void item_update_player_inventory(long item_index);
extern void item_show_inventory_unattached(long item_index, long unit_index);
extern s_grounded_friction_definition * item_get_grounded_friction_definition(long item_index);

extern bool item_stowed(long item_index);

extern void item_mark_relevance(long item_index);
extern void item_multiplayer_at_rest_state_initialize(long item_index);

extern bool dangerous_items_near_player(long * out_object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __ITEMS_H__


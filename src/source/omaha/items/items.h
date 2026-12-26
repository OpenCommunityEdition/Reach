#pragma once
#ifndef __ITEMS_H__
#define __ITEMS_H__

/* ---------- headers */

#include "omaha\objects\objects.h"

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
        };
    };
};

/* ---------- prototypes */

extern void item_mark_relevance(long item_index);
extern void item_multiplayer_at_rest_state_initialize(long item_index);

/* ---------- globals */

/* ---------- public code */

#endif // __ITEMS_H__


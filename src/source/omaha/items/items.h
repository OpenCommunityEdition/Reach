#pragma once
#ifndef __ITEMS_H__
#define __ITEMS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct item_datum
{
    unsigned char m_object_data[0x1B4];
    long inventory_unit_index; // 0x1B4
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ITEMS_H__


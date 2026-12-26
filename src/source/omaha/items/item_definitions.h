#pragma once
#ifndef __ITEM_DEFINITIONS_H__
#define __ITEM_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    ITEM_DEFINITION_TAG = 'item',
};

/* ---------- definitions */

struct s_item_definition_fields
{
    unsigned char item_data_000[0x188];
    long pickup_primary_message;          // 0x188
    long swap_primary_message;            // 0x18C
    long pickup_secondary_message;        // 0x190
    long swap_secondary_message;          // 0x194
    long picked_up_message;               // 0x198
    long switch_to_message;               // 0x19C
    long switch_to_from_ai_message;       // 0x1A0
    long notify_empty_message;            // 0x1A4
    long notify_dual_wield_empty_message; // 0x1A8
};

struct item_definition
{
    s_item_definition_fields item;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ITEM_DEFINITIONS_H__


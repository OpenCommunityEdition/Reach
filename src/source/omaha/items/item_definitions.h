#pragma once
#ifndef __ITEM_DEFINITIONS_H__
#define __ITEM_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\objects\objects.h"

/* ---------- constants */

enum
{
    ITEM_DEFINITION_TAG = 'item',
};

enum e_item_definition_flags
{
    _item_maintain_z_up_bit,
    k_item_definition_flag_count
};

enum { k_item_scale_setting_count = 9 };

/* ---------- definitions */

struct s_item_definition_fields
{
    union
    {
        struct
        {
            unsigned char object_definition_data[0x178];
            c_flags_no_init<e_item_definition_flags, unsigned long, k_item_definition_flag_count> flags;
        };
    unsigned char item_data_000[0x188];
    };
    long pickup_primary_message;          // 0x188
    long swap_primary_message;            // 0x18C
    long pickup_secondary_message;        // 0x190
    long swap_secondary_message;          // 0x194
    long picked_up_message;               // 0x198
    long switch_to_message;               // 0x19C
    long switch_to_from_ai_message;       // 0x1A0
    long notify_empty_message;            // 0x1A4
    long notify_dual_wield_empty_message; // 0x1A8
    unsigned char item_data_1AC[0x1BC - 0x1AC];
    s_tag_block predicted_bitmaps; // 0x1BC
    s_tag_reference detonation_damage;
    float detonation_delay_min;
    float detonation_delay_max;
    s_tag_reference detonating_effect;
    s_tag_reference detonation_effect;
    float scale[k_item_scale_setting_count];
    s_tag_reference grounded_friction;
};

struct item_definition
{
    union
    {
        s_object_definition object;
    s_item_definition_fields item;
    };
};

/* ---------- prototypes */

#define item_definition_get(index) static_cast<item_definition *>(tag_get(ITEM_DEFINITION_TAG, (index)))

/* ---------- globals */

/* ---------- public code */

#endif // __ITEM_DEFINITIONS_H__


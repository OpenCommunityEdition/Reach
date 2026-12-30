#pragma once
#ifndef __PLAYER_COOKIE_PURCHASE_DEFINITIONS_H__
#define __PLAYER_COOKIE_PURCHASE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_max_cookie_purchase_total_items = 256
};

enum e_cookie_purchase_flags
{
    _cookie_purchase_flag_auto_buy = 0,
    _cookie_purchase_flag_default = 1,
    _cookie_purchase_flag_does_not_count_toward_percent_complete = 2,
    _cookie_purchase_flag_does_not_count_toward_new_items = 3,
    _cookie_purchase_flag_lsp_authoritative = 4,
    k_cookie_purchase_flags_count = 5
};

/* ---------- definitions */

struct s_purchase_player_appearance
{
    s_tag_block permutations; // 0x0
    s_tag_block armor_effects_permutations; // 0xC
    s_tag_block visor_tints; // 0x18
    s_tag_block emblem_indices; // 0x24
    s_tag_block voices; // 0x30
}; // 0x3C

struct s_purchase_prerequisites_definition
{
    s_tag_block prerequisite_grades; // 0x0
    s_tag_block prerequisite_purchased_items; // 0xC
    long prerequisite_purchased_item_error_string; // 0x18
    s_tag_block prerequisite_unlockables; // 0x1C
    long prerequisite_unlockable_error_string; // 0x28
}; // 0x2C

struct s_cookie_purchase_definition
{
    long purchase_id; // 0x0
    long display_name; // 0x4
    long display_description; // 0x8
    c_flags_no_init<e_cookie_purchase_flags, unsigned char, k_cookie_purchase_flags_count> flags; // 0xC
    unsigned char m_pad_0D[0x10 - 0x0D];
    s_tag_reference display_bitmap; // 0x10
    long sprite_index; // 0x20
    long cookie_cost; // 0x24
    s_purchase_player_appearance purchase_player_appearance; // 0x28
    s_purchase_prerequisites_definition visible_prerequisites; // 0x64
    s_purchase_prerequisites_definition purchasable_prerequisites; // 0x90
}; // 0xBC

/* ---------- prototypes */

extern long cookie_purchase_get_global_item_count(void);
extern s_cookie_purchase_definition const * cookie_purchase_global_item_get_definition(long item_absolute_index);
extern unsigned long cookie_purchase_definition_generate_checksum(void);
extern bool cookie_purchase_item_unlocked_by_dlc(unsigned long dlc_unlock_flags, long item_absolute_index);
extern bool cookie_purchase_item_can_be_unlocked_by_dlc(long item_absolute_index);
extern bool cookie_purchase_item_unlocked_by_waypoint(unsigned long waypoint_unlock_flags, long item_absolute_index);

/* ---------- globals */

/* ---------- public code */

enum
{
    COOKIE_PURCHASE_GLOBALS_DEFINITION_TAG = 'cpgd'
};

struct s_cookie_purchase_definition_reference
{
    short item_reference; // 0x0
    unsigned char unused[2]; // 0x2
}; // 0x4

struct s_cookie_purchase_external_unlockable_definition
{
    s_tag_block purchasable_items; // 0x0
}; // 0xC

struct s_cookie_purchase_globals_definition
{
    s_tag_block purchasable_families_by_category[13]; // 0x00 .. 0x9C
    s_tag_block purchasable_items; // 0x9C
    s_tag_block dlc_unlockables; // 0xA8
    s_tag_block waypoint_unlockables; // 0xB4
}; // 0xC0

#endif // __PLAYER_COOKIE_PURCHASE_DEFINITIONS_H__

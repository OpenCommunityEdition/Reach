#pragma once
#ifndef __MULTIPLAYER_OBJECT_LIST_DEFINITIONS_H__
#define __MULTIPLAYER_OBJECT_LIST_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_multiplayer_object_type
{
    long name; // 0x0
    s_tag_reference object; // 0x4
};

struct s_multiplayer_object_collection_entry
{
    long object_type_index; // 0x0
    long unknown_4; // 0x4
    float weight; // 0x8
    long loadout_menu_sprite_frame; // 0xC
};

struct s_multiplayer_object_type_list
{
    long get_total_object_type_count(void) const;
    s_multiplayer_object_type const * get_multiplayer_object_type(long object_type_index) const;
    long get_multiplayer_weapon_count(void) const;
    s_multiplayer_object_collection_entry const * get_multiplayer_weapon(long absolute_index) const;
    long find_multiplayer_weapon_index_by_name(long name) const;
    long get_multiplayer_vehicle_count(void) const;
    s_multiplayer_object_collection_entry const * get_multiplayer_vehicle(long absolute_index) const;
    long find_multiplayer_vehicle_index_by_name(long name) const;
    long get_multiplayer_equipment_count(void) const;
    s_multiplayer_object_collection_entry const * get_multiplayer_equipment(long absolute_index) const;
    long find_multiplayer_equipment_index_by_name(long name) const;

    s_tag_block object_types; // 0x0
    s_tag_block weapons; // 0xC
    s_tag_block vehicles; // 0x18
    s_tag_block grenades; // 0x24
    s_tag_block equipment; // 0x30
};

/* ---------- prototypes */

extern s_multiplayer_object_type_list const * try_and_get_global_multiplayer_object_type_list(void);
extern bool multiplayer_object_type_list_verify_mapinfo_for_scenario(void);

/* ---------- globals */

/* ---------- public code */

#endif // __MULTIPLAYER_OBJECT_LIST_DEFINITIONS_H__


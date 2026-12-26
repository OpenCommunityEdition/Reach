#pragma once
#ifndef __MULTIPLAYER_OBJECT_LIST_DEFINITIONS_H__
#define __MULTIPLAYER_OBJECT_LIST_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    MULTIPLAYER_OBJECT_TYPE_LIST_TAG = 'motl',
    k_multiplayer_object_type_maximum_count = 2048,
    k_maximum_number_of_multiplayer_remap_table_entries = 32,
    k_maximum_number_of_multiplayer_weapon_sets = 32,
};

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

struct s_multiplayer_object_remap_table_entry
{
    long from_object;
    long to_object;
};

struct s_multiplayer_object_remap_table
{
    long name;
    s_tag_block entries;
};

struct s_multiplayer_object_type_list
{
    long get_total_object_type_count(void) const;
    long find_multiplayer_object_type_index_by_name(long name) const;
    s_multiplayer_object_type const * find_multiplayer_object_type_by_name(long name) const;
    s_multiplayer_object_type const * get_multiplayer_object_type(long object_type_index) const;
    s_multiplayer_object_type * get_multiplayer_object_type(long object_type_index);
    long get_multiplayer_weapon_count(void) const;
    s_multiplayer_object_collection_entry const * get_multiplayer_weapon(long absolute_index) const;
    long find_multiplayer_weapon_index_by_name(long name) const;
    long find_multiplayer_weapon_absolute_index_by_tag_index(long tag_index) const;
    long find_multiplayer_weapon_name_by_tag_index(long tag_index) const;
    s_multiplayer_object_collection_entry const * find_multiplayer_weapon_object_collection_entry_by_tag_index(long tag_index) const;
    long find_multiplayer_weapon_loadout_menu_sprite_frame_by_tag_index(long tag_index) const;
    long get_multiplayer_vehicle_count(void) const;
    s_multiplayer_object_collection_entry const * get_multiplayer_vehicle(long absolute_index) const;
    long find_multiplayer_vehicle_index_by_name(long name) const;
    long find_multiplayer_vehicle_absolute_index_by_tag_index(long tag_index) const;
    long find_multiplayer_vehicle_name_by_tag_index(long tag_index) const;
    s_multiplayer_object_collection_entry const * find_multiplayer_vehicle_object_collection_entry_by_tag_index(long tag_index) const;
    long find_multiplayer_vehicle_loadout_menu_sprite_frame_by_tag_index(long tag_index) const;
    long find_multiplayer_grenade_name_by_tag_index(long tag_index) const;
    s_multiplayer_object_collection_entry const * find_multiplayer_grenade_object_collection_entry_by_tag_index(long tag_index) const;
    long find_multiplayer_grenade_loadout_menu_sprite_frame_by_tag_index(long tag_index) const;
    long get_multiplayer_equipment_count(void) const;
    s_multiplayer_object_collection_entry const * get_multiplayer_equipment(long absolute_index) const;
    long find_multiplayer_equipment_index_by_name(long name) const;
    long find_multiplayer_equipment_absolute_index_by_tag_index(long tag_index) const;
    long find_multiplayer_equipment_name_by_tag_index(long tag_index) const;
    s_multiplayer_object_collection_entry const * find_multiplayer_equipment_object_collection_entry_by_tag_index(long tag_index) const;
    long find_multiplayer_equipment_loadout_menu_sprite_frame_by_tag_index(long tag_index) const;

    s_tag_block object_types; // 0x0
    s_tag_block weapons; // 0xC
    s_tag_block vehicles; // 0x18
    s_tag_block grenades; // 0x24
    s_tag_block equipment; // 0x30
    s_tag_block weapon_remapping; // 0x3C
    s_tag_block vehicle_remapping; // 0x48
    long random_weapon_menu_sprite_frame; // 0x54
    long random_equipment_menu_sprite_frame; // 0x58
};

struct s_tag_block_resolve_custom_result;

struct s_multiplayer_collection_search_definition
{
    char const * name;
    bool (*resolve)(long, s_tag_field const *, void const *, void const *, __int64, s_tag_block_resolve_custom_result *);
    bool (*can_match)(s_tag_field const *, s_tag_block_definition const *);
};

/* ---------- prototypes */

extern s_multiplayer_object_type_list const * try_and_get_global_multiplayer_object_type_list(void);
extern long multiplayer_get_weapon_set_index_by_name(long name);
extern long multiplayer_get_vehicle_set_index_by_name(long name);
extern long multiplayer_get_weapon_set_name(long index);
extern long multiplayer_get_vehicle_set_name(long index);
extern long multiplayer_remap_weapon_definition_index(long definition_index, long table_index);
extern long multiplayer_remap_vehicle_definition_index(long definition_index, long table_index);
extern void multiplayer_object_type_list_dump_bitvector_for_scenario(void);
extern bool multiplayer_object_type_list_verify_mapinfo_for_scenario(void);
extern void resolve_multiplayer_object_type_list_references(s_multiplayer_object_type_list * list, bool resolve);

/* ---------- globals */

/* ---------- public code */

#endif // __MULTIPLAYER_OBJECT_LIST_DEFINITIONS_H__


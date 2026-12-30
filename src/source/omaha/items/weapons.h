#pragma once
#ifndef __WEAPONS_H__
#define __WEAPONS_H__

/* ---------- headers */

#include "omaha\items\items.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\objects\target_tracking.h"

/* ---------- constants */

#ifndef __WEAPON_DEFINITION_TAG_DEFINED__
#define __WEAPON_DEFINITION_TAG_DEFINED__
enum
{
    WEAPON_DEFINITION_TAG = 'weap',
};
#endif

enum e_weapon_purchase_slot
{
    _weapon_purchase_slot_primary = 0,
};

enum e_weapon_flags
{
    _weapon_overheated_bit = 1,
    _weapon_overheated_exit_bit = 2,
    k_weapon_flag_count = 6,
};

enum e_weapon_set
{
    _weapon_set_primary,
    _weapon_set_secondary,
    k_weapon_set_count
};

/* ---------- definitions */

struct weapon_interface_state
{
    long unknown_00;                // +0x00
    float battery;                  // +0x04
    unsigned char state_data_08[0x10 - 0x08];
    bool has_second_flag;           // +0x10
    unsigned char state_data_11[0x30 - 0x11];
    short magazine_count;           // +0x30
    unsigned char state_data_32[0x36 - 0x32];
    unsigned short rounds_loaded;           // +0x36
    unsigned short rounds_loaded_maximum;   // +0x38
    unsigned short rounds_inventory;        // +0x3A
    unsigned char state_data_3C[0x50 - 0x3C];
};

struct s_weapon_datum_target_tracking_layout
{
    unsigned char pad0[0x1F8];
    c_opaque_data<c_target_tracking_system, 60, 4> target_tracking; // 0x1F8
};

struct s_weapon_magazine_state
{
    unsigned char pad0[6];
    short rounds_inventory; // +0x06
    unsigned char pad08[0x1A - 0x08];
};

struct s_weapon_datum_state_layout
{
    unsigned char pad0[0x1C4];
    c_flags_no_init<e_weapon_flags, unsigned short, k_weapon_flag_count> flags; // 0x1C4
    unsigned char pad_1C6[0x1DC - 0x1C6];
    float age; // 0x1DC
    unsigned char pad_1E0[0x300 - 0x1E0];
    short vent_state; // 0x300
};

struct s_weapon_datum_magazine_layout
{
    unsigned char pad0[0x2C0];
    s_weapon_magazine_state magazines[2]; // +0x2C0
};

struct weapon_datum
{
    union
    {
        long definition_index;
        s_object_data object;
        s_item_datum_layout item;
        s_weapon_datum_target_tracking_layout weapon;
        s_weapon_datum_magazine_layout magazine_state;
        s_weapon_datum_state_layout state;
    };
};

/* ---------- prototypes */

extern void weapon_notify_inventory_ownership_changed(long weapon_index);

extern void weapon_build_weapon_interface_state(long weapon_index, weapon_interface_state * state);

extern long weapon_get_owner_unit_index(long weapon_index);
extern bool weapon_get_trigger_position(long weapon_index, short trigger_index, union real_point3d * position);
extern float weapon_estimate_time_to_target(long weapon_index, short barrel_index, float distance, bool use_primary_speed);
extern bool weapon_can_be_fired(long weapon_index);

extern struct weapon_datum * object_try_and_dynamic_cast_to_weapon(long object_index);

extern bool weapon_can_track(long weapon_index);
extern long weapon_get_owner_unit_inventory_index(long weapon_index);

extern float weapon_get_field_of_view_change_time(long weapon_index);

struct s_weapon_definition
{
    unsigned char pad0[0x70];
    long model_definition_index;
    unsigned char pad74[0x434 - 0x74];
    s_tag_block magazines;
};

extern void weapon_delay_predicted_state(long weapon_index);
extern bool weapon_is_support_weapon(long weapon_index);
extern long weapon_get_rounds_loaded(long weapon_index, long magazine_index);
extern long weapon_get_rounds_total(long weapon_index, long magazine_index, bool include_loaded);
extern bool weapon_is_melee_only(long weapon_index);
extern void weapon_ready(long weapon_index, bool force, bool immediate);

/* ---------- globals */

/* ---------- public code */

#endif // __WEAPONS_H__


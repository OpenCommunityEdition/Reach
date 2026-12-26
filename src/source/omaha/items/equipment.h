#pragma once
#ifndef __EQUIPMENT_H__
#define __EQUIPMENT_H__

/* ---------- headers */

#include "omaha\objects\objects.h"
#include "omaha\objects\damage_owner.h"

/* ---------- constants */

enum e_equipment_request_type
{
    _equipment_request_type_deactivate = 0,
    _equipment_request_type_activate,
    k_equipment_request_type_count
};

enum e_equipment_activation_source
{
    _equipment_activation_source_local = 0,
    _equipment_activation_source_client_request = 1
};

enum e_equipment_datum_flag
{
    _equipment_datum_jet_pack_active_bit = 2,
    k_equipment_datum_flag_count = 4
};

/* ---------- definitions */

class c_player_traits;
struct equipment_datum;

struct s_equipment_datum_energy_layout
{
    unsigned char pad0[0x1EC];
    float energy; // 0x1EC
};

struct s_equipment_datum_activation_layout
{
    s_item_datum_layout item;
    unsigned char pad1B8[0x1C4 - 0x1B8];
    c_flags_no_init<e_equipment_datum_flag, unsigned short, k_equipment_datum_flag_count> flags;
    unsigned char pad1C6[1];
    unsigned char trigger_ticks; // 0x1C7
    unsigned char damage_owner[sizeof(s_damage_owner)]; // 0x1C8
    unsigned char pad1D4[4];
    long activation_time; // 0x1D8
    unsigned char pad1DC[0x1F0 - 0x1DC];
    float jet_pack_thrust; // 0x1F0
    float previous_jet_pack_thrust; // 0x1F4
    long hologram_index; // 0x1F8
    long special_weapon_index; // 0x1FC
    long spawned_object_index; // 0x200
    long warmup_ticks_elapsed; // 0x204
};

struct equipment_datum
{
    union
    {
        long definition_index;
        s_object_data object;
        s_equipment_datum_energy_layout equipment;
        s_equipment_datum_activation_layout activation;
    };
};

/* ---------- prototypes */

extern void equipment_calculate_spawn_location(long unit_index, float radius, float offset, float height, short spawn_type, real_point3d * position, vector3d * direction);
extern long equipment_get_age(long equipment_index);
extern float equipment_active_fraction(long equipment_index);

extern void equipment_apply_player_traits(long player_index, c_player_traits * traits);
extern bool equipment_is_active(long equipment_index);
extern bool equipment_is_warming_up(long equipment_index);

extern bool equipment_activate(long equipment_index, e_equipment_activation_source source);
extern bool equipment_deactivate(long equipment_index, e_equipment_activation_source source);

/* ---------- globals */

/* ---------- public code */

#endif // __EQUIPMENT_H__


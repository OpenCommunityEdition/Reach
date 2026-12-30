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
    ,
    _equipment_activation_source_host_update = 2
};

enum e_equipment_datum_flag
{
    _equipment_datum_jet_pack_active_bit = 2,
    _equipment_datum_queued_sprint_bit = 0,
    _equipment_datum_activation_animation_queued_bit = 3,
    k_equipment_datum_flag_count = 4
};

enum e_ai_sound_volume
{
    _ai_sound_volume_silent = 0,
    _ai_sound_volume_medium = 1,
    _ai_sound_volume_maximum = 4,
    k_ai_sound_volume_count = 5,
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
        struct
        {
            unsigned char runtime_pad_000[0x1A8];
            c_flags_no_init<e_item_datum_flags, unsigned char, k_item_datum_flag_count> item_flags;
            unsigned char runtime_pad_1A9[0x1B4 - 0x1A9];
            long inventory_unit_index;
            union
            {
            unsigned char runtime_pad_1B8[0x1C4 - 0x1B8];
                long previous_inventory_unit_index; // 0x1B8
            };
            c_flags_no_init<e_equipment_datum_flag, unsigned short, k_equipment_datum_flag_count> runtime_flags;
            unsigned char charges_used;
            unsigned char runtime_trigger_ticks;
            unsigned char runtime_damage_owner_storage[sizeof(s_damage_owner)];
            long creation_time;
            long runtime_activation_time;
            long recharge_delay_ticks;
            long action_suppression_ticks;
            long active_effect_index;
            long activation_effect_index;
            float runtime_energy;
            float runtime_jet_pack_thrust;
            float runtime_previous_jet_pack_thrust;
            long runtime_hologram_index;
            long runtime_special_weapon_index;
            long runtime_spawned_object_index;
            long runtime_warmup_ticks_elapsed;
            long authoritative_activation_time;
            long prediction_timer;
        } runtime;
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

extern bool equipment_is_active_noise_maker(long equipment_index);

#endif // __EQUIPMENT_H__


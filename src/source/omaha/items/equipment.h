#pragma once
#ifndef __EQUIPMENT_H__
#define __EQUIPMENT_H__

/* ---------- headers */

#include "omaha\objects\objects.h"

/* ---------- constants */

enum e_equipment_request_type
{
    _equipment_request_type_deactivate = 0,
    _equipment_request_type_activate,
    k_equipment_request_type_count
};

/* ---------- definitions */

class c_player_traits;
struct equipment_datum;

struct s_equipment_datum_energy_layout
{
    unsigned char pad0[0x1EC];
    float energy; // 0x1EC
};

struct equipment_datum
{
    union
    {
        long definition_index;
        s_object_data object;
        s_equipment_datum_energy_layout equipment;
    };
};

/* ---------- prototypes */

extern void equipment_apply_player_traits(long player_index, c_player_traits * traits);
extern bool equipment_is_active(long equipment_index);

/* ---------- globals */

/* ---------- public code */

#endif // __EQUIPMENT_H__


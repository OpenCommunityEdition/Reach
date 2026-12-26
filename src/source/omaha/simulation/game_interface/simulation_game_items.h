#pragma once
#ifndef __SIMULATION_GAME_ITEMS_H__
#define __SIMULATION_GAME_ITEMS_H__

/* ---------- headers */

/* ---------- constants */

enum e_simulation_item_update_flag
{
    _simulation_item_update_first_bit = 17,
    _simulation_item_update_equipment_energy_bit = 21,
};

/* ---------- definitions */

class c_bitstream;

/* ---------- prototypes */

extern void encode_equipment_energy(c_bitstream * packet, float energy);
extern float decode_equipment_energy(c_bitstream * packet);
extern bool compare_quantized_equipment_energy(float energy1, float energy2);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ITEMS_H__


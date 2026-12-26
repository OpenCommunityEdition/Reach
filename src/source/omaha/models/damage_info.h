#pragma once
#ifndef __DAMAGE_INFO_H__
#define __DAMAGE_INFO_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern float object_get_body_vitality(long object_index);
extern float object_get_shield_vitality(long object_index);
extern void object_set_body_vitality(long object_index, float body_vitality);
extern void object_set_shield_vitality(long object_index, float shield_vitality);
extern short object_get_shield_stun_ticks(long object_index);
extern short object_get_shield_stun_duration(long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __DAMAGE_INFO_H__


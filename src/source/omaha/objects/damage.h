#pragma once
#ifndef __DAMAGE_H__
#define __DAMAGE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

struct s_damage_owner;
struct s_damage_reporting_info;

extern void object_kill_instantly(long object_index, bool silent, bool no_statistics, bool act_of_god, s_damage_owner const * damage_owner, s_damage_reporting_info const & damage_reporting_info);
extern void object_deplete_shield(long object_index, bool permanently, s_damage_owner const * damage_owner);
extern void object_deplete_body_silent(long object_index, s_damage_owner const * damage_owner, s_damage_reporting_info const & damage_reporting_info);

/* ---------- globals */

/* ---------- public code */

#endif // __DAMAGE_H__


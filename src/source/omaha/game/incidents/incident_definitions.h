#pragma once
#ifndef __INCIDENT_DEFINITIONS_H__
#define __INCIDENT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_incident_special_kill_type
{
    _incident_special_kill_headshot = 0,
    _incident_special_kill_grenade_stick = 1,
    _incident_special_kill_stealth_kill = 2,
    _incident_special_kill_fancy_assassination = 3,
    _incident_special_kill_superdetonation = 4,
    _incident_special_kill_emp_kill = 5,
    _incident_special_kill_melee = 6,
    _incident_special_kill_collision = 7,
    _incident_special_kill_leader_killed = 8,
    _incident_special_kill_team_elimination_kill = 9,
    _incident_special_kill_ffa_elimination_kill = 10,
    k_incident_special_kill_type_count = 11
};

/* ---------- definitions */

typedef c_flags<e_incident_special_kill_type, unsigned long, k_incident_special_kill_type_count> t_incident_special_kill_flags;

struct s_incident_definition
{
    long name;
    unsigned char m_pad_04[0x3C - 0x04];
};

class c_incident_iterator
{
public:
    void begin(void);
    bool next(void);
    s_incident_definition const * get_incident_definition(void) const;

private:
    long m_incident_globals_index; // 0x0
    long m_incident_index; // 0x4
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __INCIDENT_DEFINITIONS_H__


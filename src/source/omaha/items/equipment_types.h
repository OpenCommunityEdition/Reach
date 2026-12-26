#pragma once
#ifndef __EQUIPMENT_TYPES_H__
#define __EQUIPMENT_TYPES_H__

/* ---------- headers */

/* ---------- constants */

enum e_equipment_type
{
    _equipment_type_daddy = 11,
    _equipment_type_laser_designation = 12
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool equipment_definition_has_type(long equipment_definition_index, e_equipment_type type);

/* ---------- globals */

/* ---------- public code */

#endif // __EQUIPMENT_TYPES_H__


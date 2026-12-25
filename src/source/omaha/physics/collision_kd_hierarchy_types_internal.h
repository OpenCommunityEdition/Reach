#pragma once
#ifndef __COLLISION_KD_HIERARCHY_TYPES_INTERNAL_H__
#define __COLLISION_KD_HIERARCHY_TYPES_INTERNAL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_collision_hierarchy_node_header
{
    unsigned short identifier;
    unsigned char pad_02[0x1C - 0x02];
};

struct s_collision_hierarchy_element_header
{
    unsigned short identifier;
    unsigned char pad_02[0x30 - 0x02];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __COLLISION_KD_HIERARCHY_TYPES_INTERNAL_H__


#pragma once
#ifndef __AI_SECTOR_STRUCTURES_H__
#define __AI_SECTOR_STRUCTURES_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct pathfinding_data
{
    s_tag_block sectors;
    s_tag_block links;
    s_tag_block bsp2d_refs;
    s_tag_block bsp2d_nodes;
    s_tag_block vertices;
    s_tag_block object_refs;
    s_tag_block pathfinding_hints;
    s_tag_block instanced_geometry_refs;
    long structure_checksum;
    s_tag_block giant_pathfinding_data;
    s_tag_block seams;
    s_tag_block jump_seams;
    s_tag_block doors;
};

struct pathfinding_hint_data
{
    short hint_type;
    short next_hint_index;
    long hint_data[4];
};

class c_hint_ref
{
public:
    short m_structure_index;
    short m_hint_index;

    bool valid(void) const;
    pathfinding_hint_data * get_hint(void) const;
    void set(short bsp_index, short hint_index);
    void clear(void);
    bool operator==(c_hint_ref const & other_ref) const
    {
        return m_structure_index == other_ref.m_structure_index
            && m_hint_index == other_ref.m_hint_index;
    }
};

/* ---------- prototypes */

extern pathfinding_data const * pathfinding_data_get(short bsp_index);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_SECTOR_STRUCTURES_H__


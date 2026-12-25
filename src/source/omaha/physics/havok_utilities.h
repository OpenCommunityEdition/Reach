#ifndef __HAVOK_UTILITIES_H__
#define __HAVOK_UTILITIES_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_runtime_node_to_havok_component_rigid_body_index_mapping
{
public:
    c_runtime_node_to_havok_component_rigid_body_index_mapping(long object_index);
    long get_rigid_body_index(long node_index) const;

private:
    long m_node_count;                  // 0x00
    char m_node_to_rigid_body_mapping[256]; // 0x04
    char m_object_space_node_to_rigid_body_mapping; // 0x104
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_UTILITIES_H__


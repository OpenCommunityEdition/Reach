#pragma once
#ifndef __SIMULATION_DEFINITION_TABLE_H__
#define __SIMULATION_DEFINITION_TABLE_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    k_simulation_definition_table_max_groups = 16,
    k_simulation_definition_table_max_elements = 4096,
};

/* ---------- definitions */

class c_bitstream;

struct s_simulation_definition_table
{
    long element_count;
    long * elements;
    long group_count;
    unsigned long group_tags[k_simulation_definition_table_max_groups];
    long group_start_indices[k_simulation_definition_table_max_groups];
};

/* ---------- prototypes */

extern void simulation_definition_table_initialize_for_new_map(void);
extern void simulation_definition_table_dispose_from_old_map(void);
extern void simulation_write_definition_index(char const * name, c_bitstream * packet, long definition_index, unsigned long tag_group);
extern long simulation_read_definition_index(char const * name, c_bitstream * packet, unsigned long tag_group);
extern long simulation_definition_index_required_bits(unsigned long tag_group);
extern bool build_simulation_definition_table(s_simulation_definition_table * table);
extern bool simulation_definition_table_element_compare(void const * a, void const * b, void const * user_data);

/* ---------- globals */

extern s_simulation_definition_table g_definition_table;
extern s_simulation_definition_table * g_current_definition_table;

/* ---------- public code */

#endif // __SIMULATION_DEFINITION_TABLE_H__

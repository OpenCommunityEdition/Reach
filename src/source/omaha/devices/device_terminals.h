#pragma once
#ifndef __DEVICE_TERMINALS_H__
#define __DEVICE_TERMINALS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    TERMINAL_DEFINITION_TAG = 'term',
};

/* ---------- definitions */

struct s_scenario_terminal;
struct s_object_placement_data;
union real_point3d;

struct s_terminal_page_definition
{
    short bitmap_sequence_index;                    // 0x0000
    short bitmap_sprite_index;                      // 0x0002
    long text;                                      // 0x0004
};

struct _terminal_definition
{
    long bah_bah;                                   // 0x0210
    long action_string;                             // 0x0214
    long m_unknown_218;                             // 0x0218
    s_tag_reference activation_sound;               // 0x021C
    s_tag_reference bitmap;                         // 0x022C
    s_tag_reference strings;                        // 0x023C
    s_tag_block pages;                              // 0x024C
};

struct terminal_definition
{
    unsigned char m_pad_000[0x210];
    _terminal_definition terminal;                  // 0x0210
};

/* ---------- prototypes */

extern void device_terminal_place(long terminal_index, s_scenario_terminal * scenario_terminal);
extern bool device_terminal_new(long terminal_index, s_object_placement_data * placement_data, bool * out_of_memory);
extern void device_terminal_delete(long terminal_index);
extern bool device_terminal_update(long terminal_index);
extern long device_terminal_get_action_string(long terminal_index);
extern bool device_terminal_allow_interaction(long terminal_index, real_point3d const * point);
extern void device_terminal_touched(long terminal_index, long unit_index);
extern bool device_terminal_compute_function_value(long terminal_index, long function, long function_owner_definition_index, float * value, bool * active, bool * deterministic);
extern void start_terminal(long terminal_index, long unit_index);

/* ---------- globals */

/* ---------- public code */

#endif // __DEVICE_TERMINALS_H__


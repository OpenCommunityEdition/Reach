#pragma once
#ifndef __AI_DEBUG_H__
#define __AI_DEBUG_H__

union real_point3d;
extern void ai_debug_drawstack_setup(real_point3d const * position);
extern real_point3d * ai_debug_drawstack(void);

/* ---------- prototypes */

extern void ai_debug_initialize_for_new_map(long game_state_proc_flags);


#include "omaha\ai\squad_definitions.h"

/* ---------- definitions */

struct ai_debug_state
{
    unsigned char m_data_00[0x3E];
    bool draw_pathfinding_obstacles;
    bool draw_pathfinding_connections;
    union
    {
        unsigned char m_data_40[0x17C - 0x40];
        struct
        {
            unsigned char m_data_40_to_BC[0xBC - 0x40];
            bool ai_dialogue_test_mode; // 0xBC
            unsigned char m_data_BD[0x17C - 0xBD];
        };
    };
    float pathfinding_radius;
    float pathfinding_height;
    unsigned char m_data_184[0x4B24 - 0x184];
    c_ai_point3d debug_point;
};

/* ---------- globals */

extern ai_debug_state ai_debug;

#endif // __AI_DEBUG_H__

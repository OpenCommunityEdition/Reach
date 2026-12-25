#pragma once
#ifndef __AI_DEBUG_H__
#define __AI_DEBUG_H__

union real_point3d;
extern void ai_debug_drawstack_setup(real_point3d const * position);
extern real_point3d * ai_debug_drawstack(void);

/* ---------- prototypes */

extern void ai_debug_initialize_for_new_map(long game_state_proc_flags);

#endif // __AI_DEBUG_H__

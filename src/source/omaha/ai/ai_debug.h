#pragma once
#ifndef __AI_DEBUG_H__
#define __AI_DEBUG_H__

union real_point3d;
extern void ai_debug_drawstack_setup(real_point3d const * position);
extern real_point3d * ai_debug_drawstack(void);

#endif // __AI_DEBUG_H__

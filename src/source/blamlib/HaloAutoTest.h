#pragma once
#ifndef __HALOAUTOTEST_H__
#define __HALOAUTOTEST_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct gamepad_state;

/* ---------- prototypes */

extern void HATInit(void);
extern void HATCleanup(void);
extern void HATReadMain(void);
extern void HATRun(gamepad_state * state);
extern void HATRawRead(gamepad_state * state);
extern void HATRawLoopRead(gamepad_state * state);
extern void HATRawWrite(gamepad_state const * state);

/* ---------- globals */

/* ---------- public code */

#endif // __HALOAUTOTEST_H__


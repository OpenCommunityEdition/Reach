#pragma once
#ifndef __GAME_ENGINE_TIMER_H__
#define __GAME_ENGINE_TIMER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_game_engine_timer
{
private:
    unsigned long m_ticks_left_and_rate; // ticks left in the high 24 bits, e_game_engine_timer_rate in the low byte
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_TIMER_H__


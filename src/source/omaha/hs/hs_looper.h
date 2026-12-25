#pragma once
#ifndef __HS_LOOPER_H__
#define __HS_LOOPER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_hs_looper
{
public:
    c_hs_looper(void);
    void reinitialize(void);
    void set_loop_expression(char const * new_loop_expression);
    void clear(void);
    void game_tick(void);
    void reboot_loop(void);
    void handle_thread_delete(long thread_index);
    void restore_from_saved_game(void);

private:
    long create_suspended_loop_thread(void);

    c_static_string<4096> m_loop_expression; // 0x0
    long m_loop_thread_index; // 0x1000
    bool m_loop_enabled; // 0x1004
};

/* ---------- prototypes */

extern void hs_looper_setup(char const * expression);
extern void hs_looper_clear(void);
extern void hs_looper_handle_thread_delete(long thread_index);
extern void hs_looper_game_tick(void);
extern void hs_looper_reboot(void);
extern void hs_looper_reinitialize(void);
extern void hs_looper_restore_from_saved_game(void);

/* ---------- globals */

extern c_hs_looper g_hs_looper;

/* ---------- public code */

#endif // __HS_LOOPER_H__


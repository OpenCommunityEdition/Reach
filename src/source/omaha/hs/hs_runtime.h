#pragma once
#ifndef __HS_RUNTIME_H__
#define __HS_RUNTIME_H__

/* ---------- headers */

/* ---------- constants */

enum e_hs_thread_type
{
    _hs_thread_type_script = 0,
    _hs_thread_type_global_initialize,
    _hs_thread_type_runtime_evaluate,
    _hs_thread_type_runtime_internal_evaluate,
    _hs_thread_type_command_script,
    NUMBER_OF_HS_THREAD_TYPES,
};

enum
{
    _hs_thread_in_function_call_bit = 0,
    _hs_thread_latent_sleep_bit,
    _hs_thread_terminated_bit = 6,
};

/* ---------- definitions */

struct hs_stack_pointer
{
    short stack_offset; // 0x0
};

struct hs_destination_pointer
{
    short destination_type; // 0x0
    union
    {
        hs_stack_pointer stack_pointer; // 0x2
        short runtime_global_index; // 0x2
    };
    hs_destination_pointer(void);
};

struct hs_thread
{
    short identifier; // 0x0
    short script_index; // 0x2
    short cleanup_script_index; // 0x4
    long tracking_index; // 0x8
    long sleep_until; // 0xC
    long latent_sleep_until; // 0x10
    hs_stack_pointer stack; // 0x14
    unsigned char pad16[0xA]; // 0x16
    unsigned char type; // 0x20
    unsigned char flags; // 0x21
    unsigned char pad22[0x52C - 0x22]; // 0x22
};

struct s_hs_thread_iterator
{
    long thread_index;
    bool scripts;
    bool globals;
};

/* ---------- prototypes */

extern void hs_runtime_require_object_list_gc(void);
extern bool hs_runtime_safe_to_gc(void);
extern long hs_thread_new(enum e_hs_thread_type type, long script_index, bool deterministic);
extern long hs_runtime_script_begin(short script_index, enum e_hs_script_type script_type, enum e_hs_thread_type thread_type);
extern hs_thread * hs_thread_get(long thread_index);
extern hs_thread * hs_thread_try_and_get(long thread_index);
extern void hs_thread_try_to_delete(long thread_index, bool validate);
extern void hs_thread_delete(long thread_index, bool validate);
extern void hs_thread_iterator_new(s_hs_thread_iterator * iterator, bool scripts, bool globals);
extern long hs_thread_iterator_next(s_hs_thread_iterator * iterator);
extern void hs_thread_main(long thread_index);
extern bool hs_evaluate(long thread_index, long expression_index, hs_destination_pointer destination, long * out_cast);
extern void hs_restore_from_saved_game(long game_state_proc_flags);

extern bool hs_runtime_evaluate(long expression_index, long * out_result, bool deterministic);

extern bool hs_runtime_nondeterministic_threads_running(void);

/* ---------- globals */

/* ---------- public code */

#endif // __HS_RUNTIME_H__


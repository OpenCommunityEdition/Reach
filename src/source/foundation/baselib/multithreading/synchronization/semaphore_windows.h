#pragma once
#ifndef __SEMAPHORE_WINDOWS_H__
#define __SEMAPHORE_WINDOWS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_object.h"

/* ---------- constants */

/* ---------- definitions */

struct s_semaphore
{
    s_synchronization_handle handle;
};

struct s_semaphore_definition
{
    char const * name;
    long initial_count;
    long maximum_count;
    bool universal_reference_count;
};

class c_semaphore_instance : public c_synchronization_handle
{
public:
    c_semaphore_instance(void) : m_universal_reference_count(false)
    {
    }
    bool is_universal(void) const;
    long get_reference_count(void) const;
    void add_reference(void);
    void remove_reference(void);
    void reset_reference_counts(bool universal_reference_count);
    void force_release_if_owned_by_thread(long thread_index);

private:
    bool m_universal_reference_count;
    s_static_array<long, k_synchronization_maximum_registered_threads> m_reference_counts;
};

/* ---------- prototypes */

extern s_semaphore semaphore_declare(long block_id, s_semaphore_definition const * definition);
extern void semaphore_take_internal(s_semaphore sem);
extern bool semaphore_try_and_take_internal(s_semaphore sem);
extern long semaphore_release_internal(s_semaphore sem, bool * out_released);
extern long semaphore_get_maximum_count(s_semaphore sem);
extern long semaphore_get_initial_count(s_semaphore sem);
extern long semaphore_get_current_thread_reference_count(s_semaphore sem);
extern void semaphore_create(c_semaphore_instance * semaphore, unsigned long object_id, long lock_node_index, s_semaphore_definition const * definition);
extern void semaphore_destroy(c_semaphore_instance * semaphore);
extern bool semaphore_is_valid(s_semaphore sem);

/* ---------- globals */

extern s_semaphore const k_semaphore_invalid;

/* ---------- public code */

#endif // __SEMAPHORE_WINDOWS_H__


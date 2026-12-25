#pragma once
#ifndef __RESTRICTED_MEMORY_SECTION_H__
#define __RESTRICTED_MEMORY_SECTION_H__

/* ---------- headers */

#include "foundation\baselib\multithreading\datatypes\read_write_lock.h"
#include "omaha\multithreading\synchronization_spasm.h"

/* ---------- constants */

enum e_memory_protection;

/* ---------- definitions */

class c_restricted_section
{
public:
    c_restricted_section(void);
    ~c_restricted_section(void);

    void initialize(void * base_address, unsigned int size, e_critical_sections critical_section_id, e_synchronization_semaphore semaphore_id);
    bool initialized(void) const;
    void destroy(void);
    bool locked_for_current_thread(void) const;

private:
    friend class c_restricted_memory;

    void set_protection_scheme(e_memory_protection protection);
    void erase(void);
    void * lock(void);
    void * lock_read_only(void);
    void * try_and_lock(void);
    void * try_and_lock_read_only(void);
    void unlock(void);
    void unlock_read_only(void);

    unsigned long m_internal_flags;
    e_memory_protection m_protection;
    e_critical_sections m_external_write_lock;
    e_synchronization_semaphore m_external_read_lock;
    c_read_write_lock m_lock;
    void * m_address;
    unsigned int m_size;
    long m_owner_thread;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RESTRICTED_MEMORY_SECTION_H__


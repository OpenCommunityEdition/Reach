#pragma once
#ifndef __SAVED_FILM_SCRATCH_MEMORY_H__
#define __SAVED_FILM_SCRATCH_MEMORY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_saved_film_scratch_memory
{
public:
    enum e_system
    {
        _system_none = 0,
        _system_screenshot = 1,
        k_system_count = 2
    };

    struct s_system_data
    {
        unsigned char * memory;
        e_system system;
        unsigned char * buffer;
        unsigned int size;
    };

    static c_saved_film_scratch_memory * get(void);
    s_system_data * try_and_acquire(e_system system);
    void release(e_system system);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_FILM_SCRATCH_MEMORY_H__


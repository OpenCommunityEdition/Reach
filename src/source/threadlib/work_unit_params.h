#pragma once
#ifndef __WORK_UNIT_PARAMS_H__
#define __WORK_UNIT_PARAMS_H__

/* ---------- headers */

#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "foundation\baselib\multithreading\synchronization\semaphore_windows.h"

/* ---------- constants */

/* ---------- definitions */

struct s_work_unit_params
{
    s_work_unit_params(
        unsigned long num_workers,
        s_critical_section cs_activelist,
        s_critical_section cs_freelist,
        s_critical_section cs_deps,
        s_semaphore sem);

    unsigned long m_num_workers;
    s_critical_section m_cs_activelist;
    s_critical_section m_cs_freelist;
    s_critical_section m_cs_deps;
    s_semaphore m_semaphore;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WORK_UNIT_PARAMS_H__


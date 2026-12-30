/* ---------- headers */

#include "threadlib\work_unit_params.h"

/* ---------- public code */

s_work_unit_params::s_work_unit_params(
    unsigned long num_workers,
    s_critical_section cs_activelist,
    s_critical_section cs_freelist,
    s_critical_section cs_deps,
    s_semaphore sem) :
    m_num_workers(num_workers),
    m_cs_activelist(cs_activelist),
    m_cs_freelist(cs_freelist),
    m_cs_deps(cs_deps),
    m_semaphore(sem)
{
}

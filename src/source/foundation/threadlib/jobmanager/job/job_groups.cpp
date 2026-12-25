#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib\\jobmanager\\job\\job_groups.cpp"

/* ---------- headers */

#include "foundation\threadlib\jobmanager\job\job_groups.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_memory.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_job_group::c_job_group(c_jm_work_unit_handle & work_unit)
{
    csmemset(m_setup, e_job_group_unset, sizeof(m_setup));
    m_work_unit = &work_unit;
    m_num_allocated = 0;
    m_unknown6808 = false;
}

c_job_group::~c_job_group(void)
{
    for (unsigned long i = 0; i < m_num_allocated; i++)
    {
        if ((m_setup[i] & e_job_group_activated) == 0)
        {
            m_work_unit->free_unused_job(m_jobs[i]);
            m_jobs[i] = NULL;
        }
    }
}

void c_job_group::activate_jobs(unsigned long start, unsigned long end)
{
    assert_tag_debug_untracked_jul_11_2011(43, start <= m_num_allocated);
    assert_tag_debug_untracked_jul_11_2011(44, end >= start);
    assert_tag_debug_untracked_jul_11_2011(45, end <= m_num_allocated);
    for (unsigned long i = start; i < end; i++)
    {
        assert_tag_debug_untracked_jul_11_2011(49, m_setup[i] == e_job_group_setup);
        m_setup[i] = e_job_group_setup | e_job_group_activated;
    }
    m_work_unit->add_to_active(static_cast<c_job_handle *>(&m_handles[start]), end - start);
    m_work_unit->activate_array(static_cast<c_job_handle *>(&m_handles[start]), end - start);
}

void c_job_group::allocate_jobs(unsigned long count)
{
    bool success = m_work_unit->allocate_inactive(count, static_cast<c_job_handle *>(m_handles), m_jobs);
    vassert_tag_debug_untracked_jul_11_2011(71, success, c_assert_string("failed to allocate job group"));
    m_num_allocated = count;
}

c_job_handle c_job_group::setup(
    unsigned long index,
    c_job_signature & signature,
    unsigned long p0,
    unsigned long p1,
    unsigned long p2,
    unsigned long p3)
{
    assert_tag_debug_untracked_jul_11_2011(82, index < m_num_allocated);
    assert_tag_debug_untracked_jul_11_2011(83, m_setup[index]==e_job_group_unset);
    m_jobs[index]->setup(signature, p0, p1, p2, p3);
    m_setup[index] = e_job_group_setup;
    return static_cast<c_job_handle &>(m_handles[index]);
}

/* ---------- private code */

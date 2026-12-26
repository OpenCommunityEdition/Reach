#include "threadlib\job.h"
#include "foundation\threadlib\jobmanager\work_unit\work_unit.h"
#include "foundation\threadlib\multithreading\profiler\mt_profiler_context.h"

void c_job::setup(c_job_signature & signature, unsigned long p0, unsigned long p1, unsigned long p2, unsigned long p3)
{
    m_entry_point = reinterpret_cast<unsigned long>(signature.get_entry_point());
    if (signature.get_pre_post())
        m_parameters.m_pre_post = *signature.get_pre_post();

    m_unknown4 = p0;
    m_unknown8 = p1;
    m_unknownC = p2;
    m_unknown10 = p3;
}

job_entry_point c_job_signature::get_entry_point(void)
{
    return m_entry_point;
}

c_job_pre_post const * c_job_signature::get_pre_post(void) const
{
    return m_pre_post;
}

void c_job::execute(unsigned long flags, c_job_handle handle, c_jm_work_unit_handle & work_unit)
{
    static unsigned short const profiler_index = profiler_get_index("job", "job2", static_cast<e_mt_color>(6));
    c_mtp_profiler_context context(profiler_index);

    if (m_entry_point)
        reinterpret_cast<job_entry_point>(m_entry_point)(m_unknown4, m_unknown8, m_unknownC, m_unknown10, flags, handle, work_unit);
}

unsigned long c_job::execute_pre(unsigned long previous_context)
{
    if (m_parameters.m_pre_post.m_context && previous_context != m_parameters.m_pre_post.m_context)
        m_parameters.m_pre_post.m_pre();

    return m_parameters.m_pre_post.m_context;
}

unsigned long c_job::execute_post(unsigned long next_context)
{
    unsigned long context = m_parameters.m_pre_post.m_context;
    if (m_parameters.m_pre_post.m_context && m_parameters.m_pre_post.m_context != next_context)
    {
        m_parameters.m_pre_post.m_post();
        context = 0;
    }

    return context;
}

/* ---------- headers */

#include "threadlib\jm_types.h"
#include "foundation\threadlib\jobmanager\work_unit\work_unit.h"

/* ---------- public code */

c_job_handle::c_job_handle(c_job_handle_internal & internal_handle)
{
    m_usage = internal_handle.get_usage();
    m_index = internal_handle.get_index();
    m_unused = 0;
}

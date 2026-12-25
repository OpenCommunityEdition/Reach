/* ---------- headers */

#include "foundation\threadlib\jobmanager\scheduler\job_list.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "foundation\threadlib\multithreading\profiler\mt_profiler_context.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib\\jobmanager\\scheduler\\job_list.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_job_list::initialize(
    s_critical_section cs_activelist,
    s_critical_section cs_freelist,
    s_critical_section cs_deps,
    s_semaphore sem,
    unsigned long num_threads)
{
    m_cs_activelist = cs_activelist;
    m_cs_freelist = cs_freelist;
    m_cs_deps = cs_deps;
    m_semaphore = sem;
    m_num_threads = num_threads;
    m_active_list.initialize();
    m_free_list.initialize();

    for (unsigned long i = 0; i < k_jm_max_num_jobs_per_work_unit; i++)
    {
        m_handles[i].m_index = static_cast<unsigned short>(i);
        unsigned short index = static_cast<unsigned short>(i);
        m_free_list.push_back(index);
    }

    m_dep_pool.initialize();
}

void c_job_list::dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(55, m_free_list.count() == m_free_list.max_count());
    m_free_list.clear();
    m_free_list.dispose();
    m_active_list.dispose();
    m_dep_pool.dispose();
}

bool c_job_list::active_list_empty(void)
{
    return m_active_list.empty();
}

bool c_job_list::free_list_full(void)
{
    return m_free_list.count() == k_jm_max_num_jobs_per_work_unit;
}

bool c_job_list::is_done(c_job_handle const & external_handle)
{
    unsigned short index = external_handle.get_index();
    assert_tag_debug_untracked_jul_11_2011(81, index < k_jm_max_num_jobs_per_work_unit);
    c_job_handle_internal & internal_handle = m_handles[index];
    assert_tag_debug_untracked_jul_11_2011(85, internal_handle.get_index() == index);
    if (internal_handle.get_usage() != external_handle.get_usage())
    {
        return true;
    }
    return false;
}

c_job_handle c_job_list::add(c_job const & job, unsigned long flags)
{
    lock_freelist();
    unsigned short index = m_free_list.pop_head();
    unlock_freelist();

    assert_tag_debug_untracked_jul_11_2011(114, index != k_il_index_null);
    c_job_handle_internal & internal_handle = m_handles[index];
    assert_tag_debug_untracked_jul_11_2011(120, internal_handle.get_state() == _e_job_inactive);
    internal_handle.increment_usage();

    m_job_repository[index] = job;

    if (TEST_BIT(flags, 1))
    {
        m_job_repository[index].dependencies().increment_depcount();
        internal_handle.set_state(_e_job_inactive);
    }
    else
    {
        internal_handle.set_state(_e_job_active);
    }

    c_job_handle handle(internal_handle);

    if (TEST_BIT(flags, 2))
    {
        m_job_repository[index].dependencies().m_flags |= 4;
    }

    lock_activelist();
    m_active_list.push_back(index);
    unlock_activelist();

    if (!TEST_BIT(flags, 1))
    {
        kick_semaphore();
    }

    return handle;
}

void c_job_list::lock_activelist(void)
{
    critical_section_enter_internal(m_cs_activelist, _critical_section_recursive_0);
}

void c_job_list::unlock_activelist(void)
{
    critical_section_leave_internal(m_cs_activelist, _critical_section_recursive_0);
}

void c_job_list::lock_freelist(void)
{
    critical_section_enter_internal(m_cs_freelist, _critical_section_recursive_0);
}

void c_job_list::unlock_freelist(void)
{
    critical_section_leave_internal(m_cs_freelist, _critical_section_recursive_0);
}

void c_job_list::activate(c_job_handle const & external_handle, bool kick)
{
    unsigned short index = external_handle.get_index();
    assert_tag_debug_untracked_jul_11_2011(176, m_job_repository[index].dependencies().depcount() > 0);
    c_job_handle_internal & internal_handle = m_handles[index];
    assert_tag_debug_untracked_jul_11_2011(180, internal_handle.get_state() == _e_job_inactive);
    internal_handle.set_state(_e_job_active);
    m_job_repository[index].dependencies().decrement_depcount();
    if (kick)
    {
        kick_semaphore();
    }
}

void c_job_list::activate_array(c_job_handle * handles, unsigned long count)
{
    for (unsigned long i = 0; i < count; i++)
    {
        activate(handles[i], false);
    }
    kick_semaphore();
}

void c_job_list::add_to_active(c_job_handle * handles, unsigned long count)
{
    lock_activelist();
    for (unsigned long i = 0; i < count; i++)
    {
        unsigned short index = handles[i].get_index();
        m_active_list.push_back(index);
    }
    unlock_activelist();
}

void c_job_list::block_until_work_available(bool wait)
{
    semaphore_take_internal(m_semaphore);
}

void c_job_list::kick_semaphore(void)
{
    for (unsigned long i = 0; i < m_num_threads; i++)
    {
        semaphore_release_internal(m_semaphore, NULL);
    }
}

unsigned long c_job_list::get_executable_jobs(c_job ** out_jobs, c_job_handle * out_handles, unsigned long max_jobs)
{
    lock_activelist();
    unsigned long timed_jobs = 0;
    c_indexed_list<unsigned short, k_jm_max_num_jobs_per_work_unit>::iterator iter = m_active_list.begin();
    c_indexed_list<unsigned short, k_jm_max_num_jobs_per_work_unit>::iterator end_iter = m_active_list.end();
    unsigned long num_executable = 0;
    bool issued_timed = false;

    while (!issued_timed && iter != end_iter && timed_jobs == 0 && num_executable < max_jobs)
    {
        unsigned short index = *iter;
        if (m_job_repository[index].dependencies().depcount() == 0)
        {
            out_handles[num_executable].m_index = index;
            out_jobs[num_executable] = &m_job_repository[index];
            m_active_list.remove(iter);
            m_handles[index].set_state(_e_job_running);
            issued_timed = (out_jobs[num_executable]->dependencies().m_flags & 4) > 0;
            num_executable++;
        }
        ++iter;
    }

    vassert_tag_debug_untracked_jul_11_2011(
        421,
        !issued_timed || num_executable == 1,
        c_assert_string("only issue 1 timed job per call"));

    unlock_activelist();
    return num_executable;
}

void c_job_list::free_job_array(c_job ** jobs, unsigned long count)
{
    lock_freelist();
    for (unsigned long i = 0; i < count; i++)
    {
        unsigned short index = static_cast<unsigned short>(jobs[i] - m_job_repository);
        m_free_list.push_back(index);
    }
    unlock_freelist();
}

void c_job_list::return_to_free_list(c_job ** jobs, unsigned long count)
{
    static unsigned short profiler_index = profiler_get_index("c_job_list", "return_to_free_list", _mt_color_10);
    c_mtp_profiler_context profiler_context(profiler_index);

    bool free_jobs = true;
    for (unsigned long i = 0; i < count; i++)
    {
        unsigned short index = static_cast<unsigned short>(jobs[i] - m_job_repository);
        m_handles[index].set_state(_e_job_inactive);
        lock_deps();
        m_handles[index].increment_usage();
        unlock_deps();

        unsigned short deplist = jobs[i]->dependencies().get_deplist();
        if (deplist != k_il_index_null)
        {
            lock_deps();
            while (deplist != k_il_index_null)
            {
                s_il_node * node = m_dep_pool.get_element(deplist);
                unsigned short dep_index = node->prev;
                m_job_repository[dep_index].dependencies().decrement_depcount();
                unsigned short to_free = deplist;
                deplist = node->next;
                m_dep_pool.free_handle(to_free);
            }
            unlock_deps();
            kick_semaphore();
        }
    }

    if (free_jobs)
    {
        free_job_array(jobs, count);
    }
}

void c_job_list::lock_deps(void)
{
    critical_section_enter_internal(m_cs_deps, _critical_section_recursive_0);
}

void c_job_list::unlock_deps(void)
{
    critical_section_leave_internal(m_cs_deps, _critical_section_recursive_0);
}

bool c_job_list::depends(c_job_handle const & external_handle_a, c_job_handle const & external_handle_b)
{
    unsigned short index_b = external_handle_b.get_index();
    c_job_handle_internal & internal_handle_b = m_handles[index_b];
    bool result = false;

    lock_deps();
    if (internal_handle_b.get_usage() == external_handle_b.get_usage())
    {
        result = true;
        unsigned short index_a = external_handle_a.get_index();
        c_job_handle_internal & internal_handle_a = m_handles[index_a];
        assert_tag_debug_untracked_jul_11_2011(584, internal_handle_a.get_state() == _e_job_inactive);
        assert_tag_debug_untracked_jul_11_2011(585, internal_handle_a.get_usage() == external_handle_a.get_usage());
        c_job & job_b = m_job_repository[internal_handle_b.get_index()];
        vassert_tag_debug_untracked_jul_11_2011(
            593,
            !TEST_BIT(job_b.dependencies().m_flags, 2),
            c_assert_string("timed jobs cannot be depended upon"));

        unsigned short dep_handle = m_dep_pool.alloc_handle();
        s_il_node * node = m_dep_pool.get_element(dep_handle);
        node->prev = internal_handle_a.get_index();
        node->next = job_b.dependencies().set_dependant(dep_handle);

        c_job & job_a = m_job_repository[internal_handle_a.get_index()];
        job_a.dependencies().increment_depcount();
    }
    unlock_deps();

    return result;
}

bool c_job_list::allocate_inactive(unsigned long num, c_job_handle * out_handles, c_job ** out_jobs)
{
    assert_tag_debug_untracked_jul_11_2011(620, m_free_list.count() > static_cast<int32>(num));
    lock_freelist();
    for (unsigned long i = 0; i < num; i++)
    {
        unsigned short index = m_free_list.pop_head();
        assert_tag_debug_untracked_jul_11_2011(627, index != k_il_index_null);
        c_job_handle_internal & internal_handle = m_handles[index];
        internal_handle.increment_usage();
        assert_tag_debug_untracked_jul_11_2011(634, internal_handle.get_state() == _e_job_inactive);
        assert_tag_debug_untracked_jul_11_2011(635, index == internal_handle.get_index());
        internal_handle.set_state(_e_job_inactive);
        out_handles[i] = c_job_handle(internal_handle);
        out_jobs[i] = &m_job_repository[index];
        out_jobs[i]->clear();
        out_jobs[i]->dependencies().increment_depcount();
    }
    unlock_freelist();
    return true;
}

/* ---------- private code */

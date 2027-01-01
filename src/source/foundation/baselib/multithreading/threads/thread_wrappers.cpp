#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\threads\\thread_wrappers.cpp"

/* ---------- headers */

#include <xtl.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\multithreading\threads\thread_wrappers.h"
#include "baselib\system_exception_windows.h"
#include "baselib\thread_execution_windows.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void synchronization_declare_threads(long count, long * thread_indices);
extern void synchronization_register_thread(long thread_index);
extern void synchronization_unregister_thread(long thread_index);
extern void thread_set_xenon_processor(s_thread_handle thread, e_thread_xenon_processor processor);

unsigned long thread_exception_handler(
    c_thread_base * thread,
    s_exception_pointers * exception_pointers,
    s_exception_information * exception_information);

/* ---------- globals */

/* ---------- public code */

c_thread_base::c_thread_base(void) :
    m_thread_index(NONE),
    m_exit_code(NONE),
    m_has_crashed(0)
{
    reinterpret_cast<s_static_string<32> *>(m_name)->set("unnamed thread");
    m_thread_handle = k_thread_handle_invalid;
    m_thread_id = k_thread_id_invalid;
    csmemset(m_exception_information_storage, 0, sizeof(m_exception_information_storage));
}

c_thread_base::~c_thread_base(void)
{
    stop();
}

void c_thread_base::start_with_parameters(s_thread_platform_parameters const * platform_parameters)
{
    bool resume_immediately = true;
    unsigned int stack_size = 0;

    if (platform_parameters != NULL)
    {
        stack_size = platform_parameters->stack_size;
    }

    assert_tag_debug_untracked_jul_11_2011(64, m_thread_index!=NONE);

    m_thread_handle = thread_create(
        &c_thread_base::entry_point,
        this,
        _thread_creation_state_suspended,
        _thread_creation_inheritance_none,
        stack_size,
        &m_thread_id);

    assert_tag_debug_untracked_jul_11_2011(74, thread_handle_valid(m_thread_handle));
    assert_tag_debug_untracked_jul_11_2011(75, thread_id_valid(m_thread_id));

    if (platform_parameters != NULL)
    {
        thread_set_priority(m_thread_handle, platform_parameters->priority);
        thread_set_xenon_processor(m_thread_handle, platform_parameters->xenon_processor);
        resume_immediately = !platform_parameters->flags.test(_thread_platform_start_suspended_bit);
    }

    if (resume_immediately)
    {
        resume();
    }
}

void c_thread_base::start(void)
{
    start_with_parameters(NULL);
}

void c_thread_base::resume(void)
{
    assert_tag_debug_untracked_jul_11_2011(108, thread_handle_valid(m_thread_handle));
    thread_resume(m_thread_handle);
}

void c_thread_base::wait(void)
{
    bool finished = false;
    long const wait_timeout_milliseconds = 5000;
    while (!finished)
    {
        finished = thread_wait_timeout(m_thread_handle, 5000);
        assert_tag_debug_untracked_jul_11_2011(127, !m_has_crashed);
    }
    validate_graceful_exit();
}

bool c_thread_base::wait_timeout(long timeout_milliseconds)
{
    bool finished = thread_wait_timeout(m_thread_handle, timeout_milliseconds);
    if (finished)
    {
        validate_graceful_exit();
    }
    return finished;
}

void c_thread_base::stop(void)
{
    if (thread_handle_valid(m_thread_handle))
    {
        thread_destroy(m_thread_handle);
        m_thread_handle = k_thread_handle_invalid;
    }
}

char const * c_thread_base::get_name(void) const
{
    char const * name = "";
    name = reinterpret_cast<s_static_string<32> const *>(m_name)->get_string();
    return name;
}

void c_thread_base::set_name(char const * name)
{
    reinterpret_cast<s_static_string<32> *>(m_name)->set(name);
}

void c_thread_base::set_name_by_group(char const * group_name, long index, long count)
{
    reinterpret_cast<s_static_string<32> *>(m_name)->print("%s #%d/%d", group_name, index, count);
}

long c_thread_base::get_thread_index(void) const
{
    return m_thread_index;
}

void c_thread_base::set_thread_index(long thread_index)
{
    assert_tag_debug_untracked_jul_11_2011(197, thread_index!=NONE);
    m_thread_index = thread_index;
}

void c_thread_base::allocate_thread_indices(long count, long * thread_indices)
{
    synchronization_declare_threads(count, thread_indices);
}

s_thread_id c_thread_base::get_thread_id(void) const
{
    assert_tag_debug_untracked_jul_11_2011(211, thread_id_valid(m_thread_id));
    return m_thread_id;
}

unsigned long c_thread_base::do_work_wrapper(void)
{
    __try
    {
        m_exit_code.set(do_work());
    }
    __except (thread_exception_handler(
        this,
        reinterpret_cast<s_exception_pointers *>(GetExceptionInformation()),
        reinterpret_cast<s_exception_information *>(m_exception_information_storage)))
    {
    }
    return m_exit_code;
}

unsigned long c_thread_base::get_exit_code(void) const
{
    return m_exit_code;
}

bool c_thread_base::has_been_started(void) const
{
    return thread_handle_valid(m_thread_handle);
}

bool c_thread_base::has_crashed(void) const
{
    return m_has_crashed != 0;
}

void c_thread_base::validate_graceful_exit(void) const
{
    vassert_tag_debug_untracked_jul_11_2011(258, has_been_started(), "you never started this thread");
    vassert_tag_debug_untracked_jul_11_2011(259, !m_has_crashed, c_assert_string("thread id %d handle %p has crashed, see m_exception_information for information", m_thread_id, m_thread_handle));
    vassert_tag_debug_untracked_jul_11_2011(260, static_cast<unsigned long>(m_exit_code) == 0, "thread returned error on exit");
}

void c_thread_base::on_crash(void)
{
    m_exit_code.set(NONE);
    m_has_crashed.set(1);
}

unsigned long c_thread_base::entry_point(void * parameter)
{
    unsigned long result = static_cast<unsigned long>(NONE);
    if (c_thread_base * thread = static_cast<c_thread_base *>(parameter))
    {
        long thread_index = thread->get_thread_index();
        vassert_tag_debug_untracked_jul_11_2011(282, thread_index!=NONE, "must set index before starting thread, use c_thread_base::allocate_thread_indices");
        synchronization_register_thread(thread_index);
        thread_set_current_thread_name(thread->get_name());
        result = thread->do_work_wrapper();
        synchronization_unregister_thread(thread_index);
    }

    return result;
}

c_thread_wrapper::c_thread_wrapper(void) :
    m_function(NULL),
    m_parameter(NULL)
{
}

c_thread_wrapper::c_thread_wrapper(thread_function_t function, void * parameter)
{
    setup(function, parameter);
}

void c_thread_wrapper::setup(thread_function_t function, void * parameter)
{
    long thread_index = NONE;
    c_thread_base::allocate_thread_indices(1, &thread_index);
    setup_with_thread_index(function, parameter, thread_index);
}

void c_thread_wrapper::setup_with_thread_index(thread_function_t function, void * parameter, long thread_index)
{
    vassert_tag_debug_untracked_jul_11_2011(332, function!=NULL, "thread_function!=NULL");
    m_function = function;
    m_parameter = parameter;
    set_thread_index(thread_index);
}

unsigned long c_thread_wrapper::do_work(void)
{
    unsigned long result = static_cast<unsigned long>(NONE);
    vassert_tag_debug_untracked_jul_11_2011(344, m_function!=NULL, "m_thread_function");
    if (m_function != NULL)
    {
        result = m_function(m_parameter);
    }
    return result;
}

c_thread_crew::c_thread_crew(void) :
    m_count(0)
{
}

void c_thread_crew::setup(char const * name, long count, thread_function_t function, void ** parameters)
{
    vassert_tag_debug_untracked_jul_11_2011(369, count>0 && count<=m_threads.get_count(), "count>0 && count<=m_threads.get_count()");
    m_count = count;

    s_static_array<long, 16> thread_indices;
    c_thread_base::allocate_thread_indices(count, thread_indices.get_elements());

    for (long thread_index = 0; thread_index < count; thread_index++)
    {
        m_threads[thread_index].setup_with_thread_index(function, parameters[thread_index], thread_indices[thread_index]);
        m_threads[thread_index].set_name_by_group(name, thread_index, count);
    }
}

void c_thread_crew::setup_array(char const * name, long count, thread_function_t function, void * parameters, unsigned int parameter_size)
{
    s_static_array<void *, 16> parameter_pointers;
    for (long thread_index = 0; thread_index < count; thread_index++)
    {
        parameter_pointers[thread_index] = offset_pointer(parameters, thread_index * parameter_size);
    }
    setup(name, count, function, parameter_pointers.get_elements());
}

void c_thread_crew::start(void)
{
    start_with_parameters(NULL, 0);
}

void c_thread_crew::start_with_parameters(s_thread_platform_parameters const * platform_parameters, long count)
{
    vassert_tag_debug_untracked_jul_11_2011(412, m_count==count || (platform_parameters==NULL && count==0), "m_count==count || (platform_parameters==NULL && count==0)");
    for (long thread_index = 0; thread_index < m_count; thread_index++)
    {
        s_thread_platform_parameters const * parameters = platform_parameters ? &platform_parameters[thread_index] : NULL;
        m_threads[thread_index].start_with_parameters(parameters);
    }
}

void c_thread_crew::resume(void)
{
    for (long thread_index = 0; thread_index < m_count; thread_index++)
    {
        m_threads[thread_index].resume();
    }
}

void c_thread_crew::wait(void)
{
    for (long thread_index = 0; thread_index < m_count; thread_index++)
    {
        m_threads[thread_index].wait();
    }
}

c_thread_wrapper * c_thread_crew::get_thread(long thread_index)
{
    return &m_threads[thread_index];
}

unsigned long thread_exception_handler(
    c_thread_base * thread,
    s_exception_pointers * exception_pointers,
    s_exception_information * exception_information)
{
    system_build_exception_information(exception_pointers, exception_information);
    if (thread != NULL)
    {
        thread->on_crash();
        while (true)
        {
            thread_sleep(1000);
        }
    }
    return 1;
}

/* ---------- private code */

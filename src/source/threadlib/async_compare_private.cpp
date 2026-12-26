/* ---------- headers */

#include "threadlib\async_compare_private.h"
#include "core\corelib\cseries\cseries_memory.h"

/* ---------- public code */

c_async_task_element_comparer::c_async_task_element_comparer(long thread_index) :
    m_thread_index(thread_index)
{
    csmemset(m_context, 0, sizeof(m_context));
}

c_async_task_element_comparer::~c_async_task_element_comparer(void)
{
    s_async_task_compare_interface * compare_interface = async_setup_get_compare_interface_for_thread(m_thread_index);
    if (compare_interface && compare_interface->end)
        compare_interface->end(m_context);
}

bool c_async_task_element_comparer::operator()(s_async_task_element const & a, s_async_task_element const & b)
{
    bool result = true;
    s_async_task_compare_interface * compare_interface = async_setup_get_compare_interface_for_thread(m_thread_index);
    if (compare_interface && compare_interface->compare)
    {
        s_async_task_compare_data left_data = { a.priority, a.work_callback, a.task_data };
        s_async_task_compare_data right_data = { b.priority, b.work_callback, b.task_data };
        result = compare_interface->compare(m_context, &left_data, &right_data);
    }
    return result;
}


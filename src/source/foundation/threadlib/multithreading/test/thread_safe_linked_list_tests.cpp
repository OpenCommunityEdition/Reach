#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib\\multithreading\\test\\thread_safe_linked_list_tests.cpp"

/* ---------- headers */

#include "foundation\threadlib\multithreading\test\thread_safe_linked_list_tests.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_manager.h"
#include "foundation\baselib\multithreading\threads\thread_wrappers.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_list>
c_test_scoped_setup<t_list>::c_test_scoped_setup(long group_index, t_list * list)
{
    m_list = list;
    s_critical_section_definition definition = { "CS: threadlib unit tests", 0, false, false };
    s_critical_section critical_section = critical_section_declare(group_index, &definition);
    m_list->initialize(critical_section);
}

template<typename t_list>
c_test_scoped_setup<t_list>::~c_test_scoped_setup(void)
{
    m_list->dispose();
}

template<typename t_type>
bool c_list_comparer_ordered<t_type>::operator()(t_type const & a, t_type const & b)
{
    return a < b;
}

template<typename t_type>
void c_validator<t_type>::visit(typename t_thread_safe_list<t_type>::s_list_element * head)
{
    long list_count = 0;
    typename t_thread_safe_list<t_type>::s_list_element * current = head;
    while (current != NULL)
    {
        list_count++;
        current = current->next;
    }
    assert_tag_debug_untracked_jul_11_2011(117, list_count==m_expected_count);
    long list_index = 0;
    current = head;
    while (current != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(124, m_expected_data[list_index]==current->data);
        list_index++;
        current = current->next;
    }
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void thread_safe_linked_list_run_unit_test(void)
{
    test_head_removal();
    test_default_ordering();
    test_custom_ordering();
    test_basic_thread_safety();
    test_manual_locking();
}

void test_head_removal(void)
{
    long group_index = synchronization_declare_object_group();
    long list_data[] = { 1, 2, 3, 4 };
    t_thread_safe_list<long> safe_list;
    t_thread_safe_list<long>::s_list_element list_elements[NUMBEROF(list_data)];
    {
        c_test_scoped_setup<t_thread_safe_list<long> > setup(group_index, &safe_list);
        synchronization_create_object_group(group_index);
        for (long index = 0; index < NUMBEROF(list_data); index++)
        {
            list_elements[index].data = list_data[index];
        }
        for (long index = 0; index < NUMBEROF(list_elements); index++)
        {
            safe_list.add_element_to_front(&list_elements[index]);
        }
        assert_tag_debug_untracked_jul_11_2011(197, !safe_list.is_empty());
        assert_tag_debug_untracked_jul_11_2011(198, safe_list.get_and_remove_head_element()->data==4);
        assert_tag_debug_untracked_jul_11_2011(200, !safe_list.is_empty());
        assert_tag_debug_untracked_jul_11_2011(201, safe_list.get_and_remove_head_element()->data==3);
        assert_tag_debug_untracked_jul_11_2011(203, !safe_list.is_empty());
        assert_tag_debug_untracked_jul_11_2011(204, safe_list.get_and_remove_head_element()->data==2);
        assert_tag_debug_untracked_jul_11_2011(206, !safe_list.is_empty());
        assert_tag_debug_untracked_jul_11_2011(207, safe_list.get_and_remove_head_element()->data==1);
        assert_tag_debug_untracked_jul_11_2011(210, safe_list.is_empty());
    }
    synchronization_destroy_object_group(group_index);
}

void test_default_ordering(void)
{
    long group_index = synchronization_declare_object_group();
    long list_data[] = { 1, 2, 3, 4 };
    long expected_order[] = { 4, 3, 2, 1 };
    t_thread_safe_list<long> safe_list;
    t_thread_safe_list<long>::s_list_element list_elements[NUMBEROF(list_data)];
    {
        c_test_scoped_setup<t_thread_safe_list<long> > setup(group_index, &safe_list);
        synchronization_create_object_group(group_index);
        for (long index = 0; index < NUMBEROF(list_data); index++)
        {
            list_elements[index].data = list_data[index];
        }
        for (long index = 0; index < NUMBEROF(list_elements); index++)
        {
            safe_list.add_element_to_front(&list_elements[index]);
        }
        c_validator<long> validator = { expected_order, NUMBEROF(expected_order) };
        safe_list.visit_list(&validator);
    }
    synchronization_destroy_object_group(group_index);
}

void test_custom_ordering(void)
{
    long group_index = synchronization_declare_object_group();
    long list_data[] = { 3, 1, 4, 2, 5 };
    long expected_order[] = { 1, 2, 3, 4, 5 };
    t_thread_safe_list<long> safe_list;
    t_thread_safe_list<long>::s_list_element list_elements[NUMBEROF(list_data)];
    {
        c_test_scoped_setup<t_thread_safe_list<long> > setup(group_index, &safe_list);
        synchronization_create_object_group(group_index);
        for (long index = 0; index < NUMBEROF(list_data); index++)
        {
            list_elements[index].data = list_data[index];
        }
        for (long index = 0; index < NUMBEROF(list_elements); index++)
        {
            c_list_comparer_ordered<long> comparer;
            safe_list.add_element_ordered(&list_elements[index], comparer);
        }
        c_validator<long> validator = { expected_order, NUMBEROF(expected_order) };
        safe_list.visit_list(&validator);
    }
    synchronization_destroy_object_group(group_index);
}

void test_basic_thread_safety(void)
{
    long synchronization_group = synchronization_declare_object_group();
    long list_data[] = { 21, 1, 18, 2, 4, 15, 5, 7, 12, 8, 10, 9, 11, 13, 14, 6, 16, 17, 3, 19, 20 };
    long expected_order[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21 };
    t_thread_safe_list<long> source_list;
    t_thread_safe_list<long> destination_list;
    t_thread_safe_list<long>::s_list_element elements[NUMBEROF(list_data)];
    {
        c_test_scoped_setup<t_thread_safe_list<long> > source_setup_scope(synchronization_group, &source_list);
        c_test_scoped_setup<t_thread_safe_list<long> > destination_setup_scope(synchronization_group, &destination_list);
        synchronization_create_object_group(synchronization_group);
        for (long index = 0; index < NUMBEROF(list_data); index++)
        {
            elements[index].data = list_data[index];
        }
        for (long index = 0; index < NUMBEROF(elements); index++)
        {
            source_list.add_element_to_front(&elements[index]);
        }
        long const k_worker_count = 3;
        c_thread_crew crew;
        s_static_array<s_thread_work_parameters<t_thread_safe_list<long> >, k_worker_count> parameters_array;
        for (long index = 0; index < k_worker_count; index++)
        {
            parameters_array[index].source_list = &source_list;
            parameters_array[index].destination_list = &destination_list;
        }
        crew.setup_array("test thread safe list", k_worker_count, thread_safe_list_test_worker_function, parameters_array.get_elements(), parameters_array.get_element_size());
        crew.start();
        crew.wait();
        c_validator<long> validator = { expected_order, NUMBEROF(expected_order) };
        assert_tag_debug_untracked_jul_11_2011(345, source_list.is_empty());
        destination_list.visit_list(&validator);
    }
    synchronization_destroy_object_group(synchronization_group);
}

unsigned long thread_safe_list_test_worker_function(void * thread_parameter)
{
    s_thread_work_parameters<t_thread_safe_list<long> > * parameters = static_cast<s_thread_work_parameters<t_thread_safe_list<long> > *>(thread_parameter);
    t_thread_safe_list<long>::s_list_element * current_element = parameters->source_list->get_and_remove_head_element();
    while (current_element != NULL)
    {
        c_list_comparer_ordered<long> comparer;
        parameters->destination_list->add_element_ordered(current_element, comparer);
        current_element = parameters->source_list->get_and_remove_head_element();
    }
    return 0;
}

void test_manual_locking(void)
{
    long synchronization_group = synchronization_declare_object_group();
    long list_data[] = { 21, 1, 18, 2, 4, 15, 5, 7, 12, 8, 10, 9, 11, 13, 14, 6, 16, 17, 3, 19, 20 };
    t_thread_safe_list<long> source_list;
    t_thread_safe_list<long>::s_list_element elements[NUMBEROF(list_data)];
    {
        c_test_scoped_setup<t_thread_safe_list<long> > source_setup_scope(synchronization_group, &source_list);
        synchronization_create_object_group(synchronization_group);
        for (long index = 0; index < NUMBEROF(list_data); index++)
        {
            elements[index].data = list_data[index];
        }
        for (long index = 0; index < NUMBEROF(elements); index++)
        {
            c_list_comparer_ordered<long> comparer;
            source_list.add_element_ordered(&elements[index], comparer);
        }
        long const k_worker_count = 2;
        c_thread_crew crew;
        s_static_array<s_thread_work_parameters<t_thread_safe_list<long> >, k_worker_count> parameters_array;
        for (long index = 0; index < k_worker_count; index++)
        {
            parameters_array[index].source_list = &source_list;
            parameters_array[index].destination_list = NULL;
        }
        crew.setup_array("test thread safe list", k_worker_count, thread_safe_list_pop_test_worker_function, parameters_array.get_elements(), parameters_array.get_element_size());
        source_list.lock();
        crew.start();
        bool element_removed = false;
        for (long index = 0; index < NUMBEROF(elements); index++)
        {
            element_removed = source_list.remove_element_assumes_locked(&elements[index]);
            assert_tag_debug_untracked_jul_11_2011(406, element_removed);
        }
        for (long index = 0; index < NUMBEROF(elements); index++)
        {
            c_list_comparer_ordered<long> comparer;
            source_list.add_element_ordered_assumes_locked(&elements[index], comparer);
        }
        for (long index = 0; index < NUMBEROF(elements); index++)
        {
            element_removed = source_list.remove_element_assumes_locked(&elements[index]);
            assert_tag_debug_untracked_jul_11_2011(421, element_removed);
        }
        source_list.unlock();
        crew.wait();
        assert_tag_debug_untracked_jul_11_2011(431, source_list.is_empty());
    }
    synchronization_destroy_object_group(synchronization_group);
}

unsigned long thread_safe_list_pop_test_worker_function(void * thread_parameter)
{
    long const k_pop_count = 50;
    s_thread_work_parameters<t_thread_safe_list<long> > * parameters = static_cast<s_thread_work_parameters<t_thread_safe_list<long> > *>(thread_parameter);
    for (long index = 0; index < k_pop_count; index++)
    {
        parameters->source_list->get_and_remove_head_element();
    }
    return 0;
}

/* ---------- private code */

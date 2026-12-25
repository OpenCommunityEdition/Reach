#pragma once
#ifndef __THREAD_SAFE_LINKED_LIST_TESTS_H__
#define __THREAD_SAFE_LINKED_LIST_TESTS_H__

/* ---------- headers */

#include "foundation\threadlib\multithreading\datatypes\thread_safe_linked_list.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_list>
struct s_thread_work_parameters
{
    t_list * source_list;
    t_list * destination_list;
};

template<typename t_list>
class c_test_scoped_setup
{
public:
    c_test_scoped_setup(long group_index, t_list * list);
    ~c_test_scoped_setup(void);

private:
    t_list * m_list;
};

template<typename t_type>
class c_list_comparer_ordered
{
public:
    bool operator()(t_type const & a, t_type const & b);
};

template<typename t_type>
class c_validator
{
public:
    void visit(typename t_thread_safe_list<t_type>::s_list_element * head);

    t_type const * m_expected_data;
    long m_expected_count;
};

/* ---------- prototypes */

extern void thread_safe_linked_list_run_unit_test(void);
extern void test_head_removal(void);
extern void test_default_ordering(void);
extern void test_custom_ordering(void);
extern void test_basic_thread_safety(void);
extern void test_manual_locking(void);
extern unsigned long thread_safe_list_test_worker_function(void * thread_parameter);
extern unsigned long thread_safe_list_pop_test_worker_function(void * thread_parameter);

/* ---------- globals */

/* ---------- public code */

#endif // __THREAD_SAFE_LINKED_LIST_TESTS_H__


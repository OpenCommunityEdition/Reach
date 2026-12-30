#pragma once
#ifndef __CRITICAL_SECTION_WINDOWS_H__
#define __CRITICAL_SECTION_WINDOWS_H__

/* ---------- headers */

#include "foundation\baselib\multithreading\synchronization\synchronization_object.h"

/* ---------- constants */

/* ---------- definitions */

enum e_critical_section_recursive
{
    _critical_section_recursive_0 = 0,
    _critical_section_recursive_1 = 1
};

struct s_critical_section
{
    union
    {
        s_synchronization_handle handle;
        unsigned long object_id;
    };
};

struct s_critical_section_definition
{
    char const * name;
    long spin_count;
    bool _unk8;
    bool non_stack_ordering;
    bool _unkA;
    bool _unkB;
};

class c_critical_section_scope
{
    s_critical_section m_cs;
    long m_unk;
public:
    c_critical_section_scope(s_critical_section cs);
    ~c_critical_section_scope(void);
};

class c_critical_section_instance : public c_synchronization_object
{
private:
    long m_critical_section[7];
};

/* ---------- prototypes */

extern s_critical_section critical_section_declare(long block_id, s_critical_section_definition const * definition);
extern void critical_section_create(c_critical_section_instance * critical_section, unsigned long object_id, long lock_node_index, s_critical_section_definition const * definition);
extern void critical_section_destroy(c_critical_section_instance * critical_section);
extern void critical_section_force_release_if_owned_by_thread(c_critical_section_instance * critical_section, long thread_index);
extern bool critical_section_try_and_enter_internal(s_critical_section cs);
extern void critical_section_leave_internal(s_critical_section cs, e_critical_section_recursive recursive);
extern void critical_section_enter_internal(s_critical_section cs, e_critical_section_recursive recursive);
extern bool critical_section_inside(s_critical_section cs);

/* ---------- globals */

extern s_critical_section const k_critical_section_invalid;

/* ---------- public code */

#endif // __CRITICAL_SECTION_WINDOWS_H__


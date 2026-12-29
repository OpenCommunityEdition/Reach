#ifndef __CUI_ACTIVE_ANIMATION_COLLECTION_H__
#define __CUI_ACTIVE_ANIMATION_COLLECTION_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\animation\cui_animation.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cui_animation_component_definition;
class c_cui_property_animator;

class c_cui_active_animation
{
public:
    enum e_flags
    {
        _flag_allow_looping = 0,
        _flag_auto_stop,
        _flag_finished,
        _flag_looping,
        k_flag_count
    };

    c_cui_active_animation(void);
    long get_name(void) const;
    void set_name(long name);
    void set_definition(struct s_cui_animation_component_definition const * definition);
    void set_start_milliseconds(unsigned long start_milliseconds);
    void set_allow_looping(bool allow_looping);
    void set_auto_stop(bool auto_stop);
    void set_finished(bool finished);
    void set_looping(bool looping);
    bool should_stop(void) const;
    bool get_auto_stop(void) const;
    bool is_terminal(void) const;
    bool is_finished(void) const;
    bool is_looping(void) const;
    void animate(unsigned long current_milliseconds, class c_cui_property_animator * const * animators, unsigned int animator_count);

private:
    long m_name;
    struct s_cui_animation_component_definition const * m_definition;
    unsigned long m_start_milliseconds;
    c_flags<e_flags, unsigned char, k_flag_count> m_flags;
};

class c_cui_active_animation_collection
{
public:
    static unsigned int const k_maximum_count = 4;

    c_cui_active_animation_collection(void);
    bool add(class c_cui_active_animation const * animation);
    class c_cui_active_animation * add(void);
    void sort(void);
    class c_cui_active_animation * remove(class c_cui_active_animation * iter);
    class c_cui_active_animation const * find(long name) const;
    class c_cui_active_animation * find(long name);
    class c_cui_active_animation * begin(void);
    class c_cui_active_animation const * begin(void) const;
    class c_cui_active_animation * end(void);
    class c_cui_active_animation const * end(void) const;

private:
    c_cui_active_animation m_elements[k_maximum_count];
    unsigned int m_size;
};

struct s_compare_active_animation_search
{
    static long compare(long name, class c_cui_active_animation const * animation);
};

/* ---------- prototypes */

void qsort_elements(
    void * elements,
    long count,
    unsigned int element_size,
    bool (* const compare)(void const *, void const *, void const *),
    void const * user_data);

bool cui_active_animation_compare_sort(
    void const * element_a,
    void const * element_b,
    void const * user_data);

/* ---------- globals */

/* ---------- public code */

inline c_cui_active_animation::c_cui_active_animation(void) :
    m_name(-1),
    m_definition(0),
    m_start_milliseconds(0),
    m_flags(FLAG(_flag_finished) | FLAG(_flag_looping))
{
}

inline c_cui_active_animation_collection::c_cui_active_animation_collection(void) :
    m_elements(),
    m_size(0)
{
}

inline class c_cui_active_animation const * c_cui_active_animation_collection::end(void) const
{
    return &m_elements[m_size];
}

inline void c_cui_active_animation::set_name(long name)
{
    m_name = name;
}

inline void c_cui_active_animation::set_definition(struct s_cui_animation_component_definition const * definition)
{
    m_definition = definition;
}

inline void c_cui_active_animation::set_start_milliseconds(unsigned long start_milliseconds)
{
    m_start_milliseconds = start_milliseconds;
}

inline void c_cui_active_animation::set_allow_looping(bool allow_looping)
{
    m_flags.set(_flag_allow_looping, allow_looping);
}

inline void c_cui_active_animation::set_auto_stop(bool auto_stop)
{
    m_flags.set(_flag_auto_stop, auto_stop);
}

inline void c_cui_active_animation::set_finished(bool finished)
{
    m_flags.set(_flag_finished, finished);
}

inline void c_cui_active_animation::set_looping(bool looping)
{
    m_flags.set(_flag_looping, looping);
}

inline bool c_cui_active_animation::should_stop(void) const
{
    return get_auto_stop() && is_terminal();
}

inline bool c_cui_active_animation::get_auto_stop(void) const
{
    return m_flags.test(_flag_auto_stop);
}

inline bool c_cui_active_animation::is_terminal(void) const
{
    return is_finished() && !is_looping();
}

inline bool c_cui_active_animation::is_finished(void) const
{
    return m_flags.test(_flag_finished);
}

inline bool c_cui_active_animation::is_looping(void) const
{
    return m_flags.test(_flag_looping);
}

inline void c_cui_active_animation::animate(
    unsigned long current_milliseconds,
    class c_cui_property_animator * const * animators,
    unsigned int animator_count)
{
    if (m_definition != NULL)
    {
        bool finished = is_finished();
        bool looping = is_looping();
        cui_component_animation_animate(
            m_definition,
            m_start_milliseconds,
            current_milliseconds,
            m_flags.test(_flag_allow_looping),
            animators,
            animator_count,
            &finished,
            &looping);
        set_finished(finished);
        set_looping(looping);
    }
    else
    {
        set_finished(true);
        set_looping(false);
    }
}

inline class c_cui_active_animation * c_cui_active_animation_collection::add(void)
{
    return (m_size < k_maximum_count) ? &m_elements[m_size++] : NULL;
}

inline class c_cui_active_animation * c_cui_active_animation_collection::begin(void)
{
    return m_elements;
}

inline class c_cui_active_animation * c_cui_active_animation_collection::end(void)
{
    return &m_elements[m_size];
}

template<typename t_comparator, typename t_key, typename t_element>
long binary_search_elements_fast_inlined(t_key key, t_element const * elements, long count)
{
    long index = NONE;
    t_element const * array_base = elements;
    long limit = count;
    t_element const * probe;
    long cmp_val;

    for (; limit != 0; limit >>= 1)
    {
        probe = &array_base[limit >> 1];
        cmp_val = t_comparator::compare(key, probe);
        if (cmp_val == 0)
        {
            index = probe - elements;
            break;
        }
        else if (cmp_val > 0)
        {
            array_base = probe + 1;
            limit--;
        }
    }

    return index;
}

template<typename t_comparator, typename t_key, typename t_element>
long binary_search_elements_fast(t_key key, t_element const * elements, long count)
{
    return binary_search_elements_fast_inlined<t_comparator>(key, elements, count);
}

#endif // __CUI_ACTIVE_ANIMATION_COLLECTION_H__

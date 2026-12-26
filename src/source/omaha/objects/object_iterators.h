#pragma once
#ifndef __OBJECT_ITERATORS_H__
#define __OBJECT_ITERATORS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

enum
{
    _object_mask_all = -1,
};

enum e_object_iteration_match_flags
{
    _object_iteration_match_multiplayer_object_bit = 0,
    _object_iteration_match_safe_or_kill_volume_bit = 13,
};

/* ---------- definitions */

struct object_datum;

class c_object_iterator_base
{
public:
    long get_index(void) const
    {
        return m_iterator.index;
    }

protected:
    void object_iterator_begin_internal(unsigned long type_flags, unsigned long header_flags, unsigned long iteration_match_flags, long next_absolute_index);
    bool object_iterator_next_internal(void);
    bool object_iterator_next_with_match_flags_internal(void);
    object_datum * get_datum_internal(void);

private:
    struct s_object_iterator
    {
        unsigned long type_flags;
        unsigned long header_flags;
        unsigned long iteration_match_flags;
        long next_absolute_index;
        long index;
        unsigned long signature;
    };

    object_datum * m_object;
    s_object_iterator m_iterator;
};

template<typename t_object_type>
class c_object_iterator :
    public c_object_iterator_base
{
public:
    void begin(unsigned long type_flags, unsigned char header_flags)
    {
        object_iterator_begin_internal(type_flags, header_flags, 0, NONE);
    }

    bool next(void)
    {
        return object_iterator_next_internal();
    }

    t_object_type * get_datum(void)
    {
        return reinterpret_cast<t_object_type *>(get_datum_internal());
    }
};

template<typename t_object_type>
class c_multiplayer_object_iterator :
    public c_object_iterator_base
{
public:
    void begin(unsigned long type_flags, unsigned char header_flags, unsigned long iteration_match_flags)
    {
        object_iterator_begin_internal(type_flags, header_flags, iteration_match_flags | FLAG(_object_iteration_match_multiplayer_object_bit), NONE);
    }

    bool next(void)
    {
        return object_iterator_next_with_match_flags_internal();
    }

    t_object_type * get_datum(void)
    {
        return reinterpret_cast<t_object_type *>(get_datum_internal());
    }
};

/* ---------- prototypes */

extern void object_delete_immediately(long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __OBJECT_ITERATORS_H__

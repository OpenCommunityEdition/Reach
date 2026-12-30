#pragma once
#ifndef __DATA_ARRAY_H__
#define __DATA_ARRAY_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

#define DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index) ((datum_index) & 0xFFFF)
#define BUILD_DATUM_INDEX(identifier, absolute_index) ((absolute_index) | ((identifier) << 16))
#define DATA_ARRAY_GET_DATA(data) (*static_cast<void * const *>(offset_pointer((data), 68)))
#define DATUM_GET(DATA, TYPE, INDEX) (static_cast<TYPE *>(datum_get((DATA), (INDEX))))

/* ---------- definitions */

class c_datum_index
{
public:
    c_datum_index(long value);
    long get_absolute_index(void) const;
    long get_identifier(void) const;

private:
    long m_value;
};

struct s_datum_header
{
    short identifier;
};

struct s_data_array
{
    s_static_string<32> name;
    unsigned int size;
    long alignment_bits;
    long maximum_count;
    bool m_unknown2C;

    bool valid;

    unsigned char pad1[10];
    long active_count;
    long actual_count;
};

struct s_data_iterator
{
    s_data_array const * data;
    long index;
    long absolute_index;
    unsigned long signature;
};

template<typename t_datum>
class c_data_iterator
{
public:
    void begin(s_data_array * data);
    bool next(void);
    t_datum * get_datum(void) const;
    long get_index(void) const;
    long get_absolute_index(void) const;

    t_datum * m_datum;
    s_data_iterator m_iterator;
};

template<typename t_datum>
class c_data_iterator_const
{
public:
    void begin(s_data_array const * data);
    bool next(void);
    t_datum const * get_datum(void) const;
    long get_index(void) const;
    long get_absolute_index(void) const;

    t_datum const * m_datum;
    s_data_iterator m_iterator;
};

/* ---------- prototypes */

extern s_data_array * data_new(char const * name, long maximum_count, unsigned int size, long alignment_bits, char const * file, long line, c_allocation_interface * allocation);
extern void data_dispose(s_data_array * data, char const * file, long line);
extern unsigned int data_allocation_size(long maximum_count, unsigned int size, long alignment_bits);
extern void data_initialize(s_data_array * data, char const * name, long maximum_count, unsigned int size, long alignment_bits, c_allocation_interface * allocation);
extern void data_make_valid(s_data_array * data);
extern void data_make_invalid(s_data_array * data);
extern void data_verify(s_data_array const * data);
extern void data_copy(s_data_array const * source, s_data_array * destination);
extern void data_delete_all(s_data_array * data);
extern long datum_new(s_data_array * data);
extern long datum_new_at_index(s_data_array * data, long index);
extern bool datum_available_at_index(s_data_array const * data, long index);
extern long datum_absolute_index_to_index(s_data_array const * data, long absolute_index);
extern void datum_delete(s_data_array * data, long datum_index);
extern void * datum_get(s_data_array * data, long datum_index);
extern void * datum_get_absolute(s_data_array * data, long index);
extern void * datum_try_and_get_absolute(s_data_array * data, long index);
extern void * datum_try_and_get(s_data_array * data, long datum_index);
inline void const * datum_try_and_get_const(s_data_array const * data, long datum_index)
{
    return datum_try_and_get(const_cast<s_data_array *>(data), datum_index);
}
template<typename t_datum>
class c_data_iterator_with_word_flags
{
public:
    void begin(s_data_array * data, long flag_offset, unsigned short flag_mask, unsigned short flag_value);
    bool next(void);
    t_datum * get_datum(void) const;
    long get_index(void) const;
    long get_absolute_index(void) const;

    t_datum * m_datum;
    long m_flag_offset;
    unsigned short m_flag_mask;
    unsigned short m_flag_value;
    s_data_iterator m_iterator;
};

extern void * data_iterator_next_with_word_flags(s_data_iterator * iterator, long flag_offset, unsigned short flag_mask, unsigned short flag_value);

extern void data_iterator_begin(s_data_iterator * iterator, s_data_array const * data);
extern void const * data_iterator_next(s_data_iterator * iterator);
extern long data_previous_index(s_data_array const * data, long datum_index);
extern long data_next_index(s_data_array const * data, long datum_index);
extern long data_get_count(s_data_array const * data);
extern bool data_is_empty(s_data_array const * data);
extern bool data_is_full(s_data_array const * data);
extern long data_get_watermark(s_data_array const * data);
extern void data_set_new_base_address(s_data_array ** address, s_data_array * data);

/* ---------- globals */

/* ---------- public code */

template<typename t_datum>
void c_data_iterator<t_datum>::begin(s_data_array * data)
{
    data_iterator_begin(&m_iterator, data);
}

template<typename t_datum>
bool c_data_iterator<t_datum>::next(void)
{
    m_datum = const_cast<t_datum *>(static_cast<t_datum const *>(data_iterator_next(&m_iterator)));
    return m_datum != NULL;
}

template<typename t_datum>
t_datum * c_data_iterator<t_datum>::get_datum(void) const
{
    return m_datum;
}

template<typename t_datum>
long c_data_iterator<t_datum>::get_index(void) const
{
    return m_iterator.index;
}

template<typename t_datum>
long c_data_iterator<t_datum>::get_absolute_index(void) const
{
    return DATUM_INDEX_TO_ABSOLUTE_INDEX(m_iterator.index);
}

template<typename t_datum>
void c_data_iterator_const<t_datum>::begin(s_data_array const * data)
{
    data_iterator_begin(&m_iterator, data);
}

template<typename t_datum>
bool c_data_iterator_const<t_datum>::next(void)
{
    m_datum = static_cast<t_datum const *>(data_iterator_next(&m_iterator));
    return m_datum != NULL;
}

template<typename t_datum>
t_datum const * c_data_iterator_const<t_datum>::get_datum(void) const
{
    return m_datum;
}

template<typename t_datum>
long c_data_iterator_const<t_datum>::get_index(void) const
{
    return m_iterator.index;
}

template<typename t_datum>
long c_data_iterator_const<t_datum>::get_absolute_index(void) const
{
    return DATUM_INDEX_TO_ABSOLUTE_INDEX(m_iterator.index);
}

template<typename t_datum>
void c_data_iterator_with_word_flags<t_datum>::begin(s_data_array * data, long flag_offset, unsigned short flag_mask, unsigned short flag_value)
{
    m_flag_offset = flag_offset;
    m_flag_mask = flag_mask;
    m_flag_value = flag_value;
    data_iterator_begin(&m_iterator, data);
}

template<typename t_datum>
bool c_data_iterator_with_word_flags<t_datum>::next(void)
{
    m_datum = static_cast<t_datum *>(data_iterator_next_with_word_flags(&m_iterator, m_flag_offset, m_flag_mask, m_flag_value));
    return m_datum != NULL;
}

template<typename t_datum>
t_datum * c_data_iterator_with_word_flags<t_datum>::get_datum(void) const
{
    return m_datum;
}

template<typename t_datum>
long c_data_iterator_with_word_flags<t_datum>::get_index(void) const
{
    return m_iterator.index;
}

template<typename t_datum>
long c_data_iterator_with_word_flags<t_datum>::get_absolute_index(void) const
{
    return DATUM_INDEX_TO_ABSOLUTE_INDEX(m_iterator.index);
}

#endif // __DATA_ARRAY_H__

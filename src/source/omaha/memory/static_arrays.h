#ifndef __STATIC_ARRAYS_H__
#define __STATIC_ARRAYS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

template<long k_maximum_count>
class c_static_string;

extern long bit_vector_count_bits(unsigned long const * bit_vector, long bit_count);
extern long lowest_bit_set(unsigned long value);

#ifndef __CSERIES_MEMORY_H__
extern void * memset_big_crossplatform_internal(void * destination, int c, size_t size);
extern bool pointer_is_aligned(void const * pointer, long alignment_bits);
#endif
#ifndef _XBOX_H_
extern "C" void * __stdcall XMemSet(void * pDest, int c, unsigned long count);
#endif

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

#ifdef __STATIC_STRING_H__
struct s_default_enum_string_resolver
{
    static void to_string(long value, c_static_string<64> * buffer);
};
#else
struct s_default_enum_string_resolver;
#endif

template<typename t_enum, typename t_storage, t_storage k_min, t_storage k_max_plus_one, typename t_string_resolver = s_default_enum_string_resolver>
class c_enum_no_init
{
public:
    typedef t_enum t_enum_type;

    enum
    {
        k_enum_min_value = k_min,
        k_enum_max_value_plus_one = k_max_plus_one
    };

    static int const k_minimum_value = k_min;
    static t_enum const k_maximum_value_plus_one = static_cast<t_enum>(k_max_plus_one);

    operator t_enum(void) const
    {
        return static_cast<t_enum>(m_value);
    }

    template<typename t_other>
    static t_enum cast_to_enum(t_other value)
    {
        return static_cast<t_enum>(value);
    }

    template<typename t_other>
    static t_storage cast_to_storage(t_other value)
    {
        return static_cast<t_storage>(value);
    }

    void set_raw_value(t_storage raw_value)
    {
        m_value = raw_value;
#line 566
        assert_tag_debug_untracked_jul_11_2011(566, in_range());
    }

    bool in_range(void) const
    {
        return (m_value >= k_min && m_value < k_max_plus_one);
    }

    bool operator==(t_enum rhs) const
    {
        return rhs == static_cast<t_enum>(m_value);
    }

    c_enum_no_init & operator=(t_enum rhs)
    {
        m_value = static_cast<t_storage>(rhs);
        return *this;
    }

    c_enum_no_init operator++(int)
    {
        c_enum_no_init previous_value = *this;
        m_value++;
        return previous_value;
    }

#ifdef __STATIC_STRING_H__
    c_static_string<64> to_string(void) const
    {
        c_static_string<64> result;
#line 574
        assert_tag_debug_untracked_jul_11_2011(574, in_range());
        if (!in_range())
        {
            result.set("enum_out_of_range");
        }
        else
        {
            t_string_resolver::to_string(static_cast<t_enum>(m_value), &result);
        }
        return result;
    }
#else
    c_static_string<64> to_string(void) const;
#endif

protected:
    t_storage m_value;
};

template<typename t_enum, typename t_storage, t_storage k_min, t_storage k_max_plus_one, typename t_string_resolver = s_default_enum_string_resolver>
class c_enum :
    public c_enum_no_init<t_enum, t_storage, k_min, k_max_plus_one, t_string_resolver>
{
public:
    c_enum(void) {}
    c_enum(t_enum value)
    {
        this->m_value = static_cast<t_storage>(value);
    }
};

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver = s_default_enum_string_resolver>
class c_flags_no_init
{
public:
    typedef t_enum t_flag_enum;
    enum { k_maximum_flag_count = k_max };
    static t_enum const k_maximum_count = static_cast<t_enum>(k_max);

    void clear(void);
    void set_all(void);
    static c_flags_no_init make_flag(t_enum bit);
    static c_flags_no_init make_mask_from_range(t_enum first_bit, t_enum last_bit);
    bool test(t_enum bit) const;
    bool test_range(t_enum first_bit, t_enum last_bit) const;
    bool any_flagged_outside_range(t_enum first_bit, t_enum last_bit) const;
    c_flags_no_init get_flagged_inside_range(t_enum first_bit, t_enum last_bit) const;
    void toggle(t_enum bit);
    void set(t_enum bit, bool enable);
    void set_range(t_enum first_bit, t_enum last_bit, bool enable);
    long count_set(void) const;
    t_enum get_lowest_bit_set(void) const;
    t_enum get_highest_bit_set(void) const;
    t_enum get_highest_bit_set_in_range(t_enum first_bit, t_enum last_bit) const;
    void and_not(c_flags_no_init const * rsa);
    void and_not_range(c_flags_no_init const * rsa, t_enum first_bit, t_enum last_bit);
#ifdef __STATIC_STRING_H__
    c_static_string<1024> to_string(void) const;
#endif
    t_storage get_unsafe(void) const;
    void set_unsafe(t_storage value);
    void set_really_unsafe(t_storage value);
    bool is_clear(void) const;
    static bool valid_bit(t_enum bit);
    bool valid(void) const;
    c_flags_no_init & operator&=(c_flags_no_init const & rhs);
    c_flags_no_init & operator|=(c_flags_no_init const & rhs);
    c_flags_no_init & operator^=(c_flags_no_init const & rhs);
    c_flags_no_init & operator<<=(long shift);
    c_flags_no_init & operator>>=(long shift);
    c_flags_no_init operator|(c_flags_no_init const & rhs) const;
    c_flags_no_init operator&(c_flags_no_init const & rhs) const;
    c_flags_no_init operator^(c_flags_no_init const & rhs) const;
    c_flags_no_init operator~(void) const;
    bool operator==(c_flags_no_init const & rsa) const;
    bool operator!=(c_flags_no_init const & rsa) const;

private:
    static t_storage flag_size_type(t_enum bit);
    static t_storage make_mask_with_all_valid_bits_on_size_type(void);
    static t_storage make_N_bit_mask_size_type(t_enum bit_count);

    t_storage m_flags;
};

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver = s_default_enum_string_resolver>
class c_flags :
    public c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>
{
public:
    c_flags(void);
    c_flags(t_storage value)
    {
        this->set_unsafe(value);
    }
    c_flags(c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> other)
    {
        this->set_unsafe(other.get_unsafe());
    }
    c_flags & operator=(c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> const & rhs)
    {
        this->set_unsafe(rhs.get_unsafe());
        return *this;
    }
};

/* ---------- public code */

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::make_flag(t_enum bit)
{
#line 2083
    assert_tag_debug_untracked_jul_11_2011(2083, valid_bit(bit));
    c_flags_no_init result;
    result.set_unsafe(flag_size_type(bit));
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::make_mask_from_range(t_enum first_bit, t_enum last_bit)
{
#line 2100
    assert_tag_debug_untracked_jul_11_2011(2100, valid_bit(first_bit) && valid_bit(last_bit) && (first_bit <= last_bit));
    t_storage base_mask = make_N_bit_mask_size_type(static_cast<t_enum>(last_bit - first_bit + 1));
    t_storage shifted_mask = base_mask << first_bit;
    c_flags_no_init result;
    result.set_unsafe(shifted_mask);
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
void c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::set_all(void)
{
    *this = make_mask_from_range(static_cast<t_enum>(0), static_cast<t_enum>(k_max - 1));
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
void c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::clear(void)
{
    m_flags = 0;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
bool c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::test(t_enum bit) const
{
#line 1704
    assert_tag_debug_untracked_jul_11_2011(1704, valid_bit(bit));
    bool result = (m_flags & flag_size_type(bit)) != 0;
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
bool c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::test_range(t_enum first_bit, t_enum last_bit) const
{
#line 1736
    assert_tag_debug_untracked_jul_11_2011(1736, valid_bit(first_bit) && valid_bit(last_bit) && (first_bit <= last_bit));
    c_flags_no_init mask;
    c_flags_no_init masked;
    mask = make_mask_from_range(first_bit, last_bit);
    masked = *this & mask;
    return !masked.is_clear();
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::get_flagged_inside_range(t_enum first_bit, t_enum last_bit) const
{
#line 1813
    assert_tag_debug_untracked_jul_11_2011(1813, valid_bit(first_bit) && valid_bit(last_bit) && (first_bit <= last_bit));
    c_flags_no_init mask = make_mask_from_range(first_bit, last_bit);
    c_flags_no_init result = *this & mask;
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
void c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::set(t_enum bit, bool enable)
{
#line 1715
    assert_tag_debug_untracked_jul_11_2011(1715, valid_bit(bit));
    if (enable)
    {
        m_flags |= flag_size_type(bit);
    }
    else
    {
        m_flags &= ~flag_size_type(bit);
    }
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
void c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::toggle(t_enum bit)
{
    assert_tag_debug_untracked_jul_11_2011(1770, valid_bit(bit));
    m_flags ^= flag_size_type(bit);
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
t_storage c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::get_unsafe(void) const
{
    return m_flags;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
void c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::set_unsafe(t_storage value)
{
    m_flags = value;
#line 2143
    assert_tag_debug_untracked_jul_11_2011(2143, valid());
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
bool c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::is_clear(void) const
{
    return (m_flags & make_mask_with_all_valid_bits_on_size_type()) == 0;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
bool c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::valid_bit(t_enum bit)
{
    bool result = (bit >= 0 && bit < static_cast<long>(k_max));
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
bool c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::valid(void) const
{
    t_storage mask = make_mask_with_all_valid_bits_on_size_type();
    bool bad_mask = (m_flags & ~mask) != 0;
    bool ok = !bad_mask;
    return ok;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::operator|(c_flags_no_init const & rhs) const
{
    c_flags_no_init result;
    result.set_unsafe(m_flags | rhs.m_flags);
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::operator&(c_flags_no_init const & rhs) const
{
    c_flags_no_init result;
    result.set_unsafe(m_flags & rhs.m_flags);
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::operator^(c_flags_no_init const & rhs) const
{
    c_flags_no_init result;
    result.set_unsafe(m_flags ^ rhs.m_flags);
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::operator~(void) const
{
    c_flags_no_init result;
    result.set_unsafe(~m_flags & make_mask_with_all_valid_bits_on_size_type());
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
t_storage c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::flag_size_type(t_enum bit)
{
    t_storage result = static_cast<t_storage>(1) << bit;
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
t_storage c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::make_mask_with_all_valid_bits_on_size_type(void)
{
    t_storage mask = make_N_bit_mask_size_type(static_cast<t_enum>(k_max));
    return mask;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
t_storage c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::make_N_bit_mask_size_type(t_enum bit_count)
{
    t_storage all_bits = static_cast<t_storage>(-1);
    t_storage mask = all_bits >> (8 * sizeof(t_storage) - bit_count);
    return mask;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
bool c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::operator==(c_flags_no_init const & rsa) const
{
    return m_flags == rsa.m_flags;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
bool c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::operator!=(c_flags_no_init const & rsa) const
{
    return m_flags != rsa.m_flags;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
void c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::set_range(t_enum first_bit, t_enum last_bit, bool enable)
{
#line 1750
    assert_tag_debug_untracked_jul_11_2011(1750, valid_bit(first_bit) && valid_bit(last_bit) && (first_bit <= last_bit));
    if (enable == true)
    {
        *this |= make_mask_from_range(first_bit, last_bit);
    }
    else
    {
        *this &= ~make_mask_from_range(first_bit, last_bit);
    }
#line 1761
    assert_tag_debug_untracked_jul_11_2011(1761, valid());
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
long c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::count_set(void) const
{
    t_storage flags = m_flags;
    long set_count = 0;
    for (long bit_index = 0; bit_index < static_cast<t_enum>(k_max); bit_index++)
    {
        if ((flags & 1) != 0)
        {
            set_count++;
        }
        flags = flags >> 1;
    }
    return set_count;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
t_enum c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::get_lowest_bit_set(void) const
{
    t_enum result = static_cast<t_enum>(NONE);
    generate_event(_event_verbose, "PERF WARNING: Inefficient get_lowest_bit_set call - if this is happening a lot, talk to daldridge.");
    if (!is_clear())
    {
        long bit_index = 0;
        while (!test(static_cast<t_enum>(bit_index)) && bit_index < static_cast<long>(k_max))
        {
            bit_index++;
        }
        if (bit_index < static_cast<long>(k_max))
        {
            result = static_cast<t_enum>(bit_index);
        }
    }
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
t_enum c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::get_highest_bit_set(void) const
{
    return get_highest_bit_set_in_range(static_cast<t_enum>(0), static_cast<t_enum>(k_max - 1));
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
t_enum c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::get_highest_bit_set_in_range(t_enum first_bit, t_enum last_bit) const
{
    t_enum result = static_cast<t_enum>(NONE);
#line 1860
    assert_tag_debug_untracked_jul_11_2011(1860, valid_bit(first_bit) && valid_bit(last_bit) && (first_bit <= last_bit));
    generate_event(_event_verbose, "PERF WARNING: Inefficient get_highest_bit_set_in_range call - if this is happening a lot, talk to daldridge.");
    if (test_range(first_bit, last_bit))
    {
        long bit_index = last_bit;
        while (!test(static_cast<t_enum>(bit_index)) && bit_index >= first_bit)
        {
            bit_index--;
        }
        if (bit_index >= first_bit)
        {
            result = static_cast<t_enum>(bit_index);
        }
    }
    return result;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
void c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::and_not(c_flags_no_init const * rsa)
{
    and_not_range(rsa, static_cast<t_enum>(0), static_cast<t_enum>(k_max - 1));
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
void c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::and_not_range(c_flags_no_init const * rsa, t_enum first_bit, t_enum last_bit)
{
    c_flags_no_init mask = make_mask_from_range(first_bit, last_bit);
    c_flags_no_init kept_flags = *rsa | ~mask;
    *this &= ~kept_flags;
}

#ifdef __STATIC_STRING_H__
template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_static_string<1024> c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::to_string(void) const
{
    c_static_string<1024> string;
    long count = 0;
#line 2210
    assert_tag_debug_untracked_jul_11_2011(2210, valid());
    if (!valid())
    {
        string.set("flags_invalid");
    }
    else
    {
        for (long flag_index = 0; flag_index < static_cast<long>(k_max); flag_index++)
        {
            if (test(static_cast<t_enum>(flag_index)))
            {
                c_static_string<64> flag_string;
                t_string_resolver::to_string(static_cast<t_enum>(flag_index), &flag_string);
                flag_string.replace('|', '.');
                if (count > 0)
                {
                    string.append("|");
                }
                string.append(flag_string);
                count++;
            }
        }
    }
    return string;
}
#endif

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
void c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::set_really_unsafe(t_storage value)
{
    m_flags = value;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> & c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::operator&=(c_flags_no_init const & rhs)
{
    m_flags &= rhs.m_flags;
#line 1975
    assert_tag_debug_untracked_jul_11_2011(1975, valid());
    return *this;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> & c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::operator|=(c_flags_no_init const & rhs)
{
    m_flags |= rhs.m_flags;
#line 1985
    assert_tag_debug_untracked_jul_11_2011(1985, valid());
    return *this;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> & c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::operator^=(c_flags_no_init const & rhs)
{
    m_flags ^= rhs.m_flags;
#line 1995
    assert_tag_debug_untracked_jul_11_2011(1995, valid());
    return *this;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> & c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::operator<<=(long shift)
{
    if (static_cast<unsigned long>(shift) >= sizeof(t_storage) * 8)
    {
        m_flags = 0;
    }
    else
    {
        m_flags <<= shift;
    }
    m_flags &= make_mask_with_all_valid_bits_on_size_type();
#line 2021
    assert_tag_debug_untracked_jul_11_2011(2021, valid());
    return *this;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> & c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::operator>>=(long shift)
{
    if (static_cast<unsigned long>(shift) >= sizeof(t_storage) * 8)
    {
        m_flags = 0;
    }
    else
    {
        m_flags >>= shift;
    }
#line 2043
    assert_tag_debug_untracked_jul_11_2011(2043, valid());
    return *this;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
c_flags<t_enum, t_storage, k_max, t_string_resolver>::c_flags(void)
{
    this->clear();
#line 2301
    assert_tag_debug_untracked_jul_11_2011(2301, is_clear());
}

template<typename t_enum, long k_bit_count>
class c_big_flags_typed_no_init
{
public:
    typedef t_enum t_flag_enum;
    static long const k_maximum_count = k_bit_count;
    static long const k_flag_chunk_count = (k_bit_count + 31) / 32;

    void clear(void);
    void set_all(void);
    void set(t_enum bit_index, bool value);
    bool test(t_enum bit_index) const;
    bool is_clear(void) const;
    t_enum get_lowest_bit_set(void) const;
    long count_set(void) const;
    static bool valid_bit(t_enum bit);
    bool valid(void) const;
    void invert(void);
    void set_range(t_enum first_bit, t_enum last_bit, bool enable);
    void set_bits_direct_destructive(long count, unsigned long const * bits);
    bool operator==(c_big_flags_typed_no_init const & rhs) const;
    bool operator!=(c_big_flags_typed_no_init const & rhs) const { return !(*this == rhs); }
    c_big_flags_typed_no_init & operator<<=(long shift);
    c_big_flags_typed_no_init & operator>>=(long shift);
    c_big_flags_typed_no_init & operator&=(c_big_flags_typed_no_init const & rhs);
    c_big_flags_typed_no_init & operator|=(c_big_flags_typed_no_init const & rhs);
    void and_not(c_big_flags_typed_no_init const * rsa);
    void and_not_range(c_big_flags_typed_no_init const * rsa, long first_bit, long last_bit);
    long get_highest_bit_set(void) const;
    unsigned long const * get_bits_direct(void) const
    {
        return m_storage;
    }
    unsigned long * get_writeable_bits_direct(void)
    {
        return m_storage;
    }

protected:
    void make_valid(void);
    static long bit_index_to_flag_chunk_index(long bit_index);
    static long flag_chunk_index_to_bit_index(long chunk_index);
    static unsigned long get_mask_of_first_slice_of_chunk_inclusive(long bit_index);
    static unsigned long get_mask_of_first_slice_of_chunk_exclusive(long bit_index);
    static unsigned long get_mask_of_second_slice_of_chunk_inclusive(long bit_index);
    static unsigned long get_valid_mask_of_last_chunk(void);

    unsigned long m_storage[(k_bit_count + 31) >> 5];
};

template<typename t_enum, long k_bit_count>
long c_big_flags_typed_no_init<t_enum, k_bit_count>::bit_index_to_flag_chunk_index(long bit_index)
{
    return bit_index >> 5;
}

template<typename t_enum, long k_bit_count>
long c_big_flags_typed_no_init<t_enum, k_bit_count>::flag_chunk_index_to_bit_index(long chunk_index)
{
    return chunk_index << 5;
}

template<typename t_enum, long k_bit_count>
unsigned long c_big_flags_typed_no_init<t_enum, k_bit_count>::get_mask_of_first_slice_of_chunk_inclusive(long bit_index)
{
    unsigned long mask = 0;
    long flag_chunk_index = bit_index_to_flag_chunk_index(bit_index);
    if (flag_chunk_index < k_flag_chunk_count)
    {
        long bit_count = (bit_index - flag_chunk_index_to_bit_index(flag_chunk_index)) + 1;
        mask = static_cast<unsigned long>((__int64(1) << bit_count) - 1);
    }
    return mask;
}

template<typename t_enum, long k_bit_count>
unsigned long c_big_flags_typed_no_init<t_enum, k_bit_count>::get_mask_of_first_slice_of_chunk_exclusive(long bit_index)
{
    unsigned long mask = 0;
    long flag_chunk_index = bit_index_to_flag_chunk_index(bit_index);
    if (flag_chunk_index < k_flag_chunk_count)
    {
        long bit_count = bit_index - flag_chunk_index_to_bit_index(flag_chunk_index);
        mask = static_cast<unsigned long>((__int64(1) << bit_count) - 1);
    }
    return mask;
}

template<typename t_enum, long k_bit_count>
unsigned long c_big_flags_typed_no_init<t_enum, k_bit_count>::get_mask_of_second_slice_of_chunk_inclusive(long bit_index)
{
    unsigned long mask = 0;
    long flag_chunk_index = bit_index_to_flag_chunk_index(bit_index);
    if (flag_chunk_index < k_flag_chunk_count)
    {
        long bit_offset = bit_index - flag_chunk_index_to_bit_index(flag_chunk_index);
        mask = ~static_cast<unsigned long>((__int64(1) << bit_offset) - 1);
        if (flag_chunk_index == k_flag_chunk_count - 1)
        {
            mask &= get_valid_mask_of_last_chunk();
        }
    }
    return mask;
}

template<typename t_enum, long k_bit_count>
unsigned long c_big_flags_typed_no_init<t_enum, k_bit_count>::get_valid_mask_of_last_chunk(void)
{
    unsigned long mask = get_mask_of_first_slice_of_chunk_exclusive(k_maximum_count);
    if (mask == 0)
    {
        mask = 0xFFFFFFFFUL;
    }
    return mask;
}

template<typename t_enum, long k_bit_count>
void c_big_flags_typed_no_init<t_enum, k_bit_count>::make_valid(void)
{
    long last_chunk_index = k_flag_chunk_count - 1;
    if (last_chunk_index >= 0)
    {
        m_storage[last_chunk_index] &= get_valid_mask_of_last_chunk();
    }
}

template<typename t_enum, long k_bit_count>
void c_big_flags_typed_no_init<t_enum, k_bit_count>::clear(void)
{
    if (sizeof(m_storage) >= 64 || (sizeof(m_storage) % sizeof(unsigned long)) != 0)
    {
        memset_big_crossplatform_internal(&m_storage[0], 0, sizeof(m_storage));
    }
    else
    {
        do
        {
            if (!(pointer_is_aligned(&m_storage[0], 2)))
            {
                if (!assert_handle("pointer_is_aligned(&m_flag_chunks[0], 2)", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2312))
                {
                    do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0);
                }
            }
            break;
            do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0);
        } while (0);
        if (!(pointer_is_aligned(&m_storage[0], 2) && (sizeof(m_storage) % sizeof(unsigned long)) == 0))
        {
            static volatile long x_event_category_index = -1;
            s_event_properties properties = { _event_error, 0, x_event_category_index };
            if (event_query(&properties))
            {
                long event_id = event_process(
                    &properties,
                    "memory: memset_fast (or a variant) has been called with at least one unaligned parameter (%s, %d, 0x%x, 0x%x, 0x%x).  Falling back on memset.",
                    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                    2312,
                    &m_storage[0],
                    0,
                    sizeof(m_storage));
                if (properties.category_index == -1)
                {
                    event_store_category(event_id, &x_event_category_index);
                }
            }
            memset_big_crossplatform_internal(&m_storage[0], 0, sizeof(m_storage));
        }
        else
        {
            unsigned long word_count = sizeof(m_storage) / sizeof(unsigned long);
            unsigned long byte_val = 0;
            unsigned long fill_word = 0;
            for (unsigned long word_index = 0; word_index < sizeof(m_storage) / sizeof(unsigned long); word_index++)
            {
                m_storage[word_index] = 0;
            }
        }
    }
#line 2313
    assert_tag_debug_untracked_jul_11_2011(2313, is_clear());
}

template<typename t_enum, long k_bit_count>
void c_big_flags_typed_no_init<t_enum, k_bit_count>::set(t_enum bit, bool value)
{
    assert_tag_debug_untracked_jul_11_2011(2362, valid_bit(bit));
    unsigned long chunk_value;
    unsigned long result;
    if (value)
    {
        chunk_value = m_storage[bit >> 5] | (1UL << (bit & 31));
        m_storage[bit >> 5] = chunk_value;
        result = chunk_value;
    }
    else
    {
        unsigned long cleared_chunk = m_storage[bit >> 5] & ~(1UL << (bit & 31));
        m_storage[bit >> 5] = cleared_chunk;
        result = cleared_chunk;
    }
    assert_tag_debug_untracked_jul_11_2011(2366, valid());
}

template<typename t_enum, long k_bit_count>
bool c_big_flags_typed_no_init<t_enum, k_bit_count>::test(t_enum bit) const
{
#line 2353
    assert_tag_debug_untracked_jul_11_2011(2353, valid_bit(bit));
    return (m_storage[bit >> 5] & (1 << (bit & 31))) != 0;
}

template<typename t_enum, long k_bit_count>
bool c_big_flags_typed_no_init<t_enum, k_bit_count>::is_clear(void) const
{
    bool clear = true;
    for (long chunk_index = 0; chunk_index < k_flag_chunk_count; chunk_index++)
    {
        clear &= (m_storage[chunk_index] == 0);
    }
    return clear;
}

template<typename t_enum, long k_bit_count>
long c_big_flags_typed_no_init<t_enum, k_bit_count>::count_set(void) const
{
    return bit_vector_count_bits(m_storage, k_maximum_count);
}

template<typename t_enum, long k_bit_count>
bool c_big_flags_typed_no_init<t_enum, k_bit_count>::valid_bit(t_enum bit)
{
    bool valid = (bit >= 0 && bit < k_maximum_count);
    return valid;
}

template<typename t_enum, long k_bit_count>
bool c_big_flags_typed_no_init<t_enum, k_bit_count>::valid(void) const
{
    bool result = true;
    long last_chunk_index = k_flag_chunk_count - 1;
    if (last_chunk_index >= 0)
    {
        unsigned long invalid_mask = get_mask_of_second_slice_of_chunk_inclusive(k_maximum_count);
        result = result && ((m_storage[last_chunk_index] & invalid_mask) == 0);
    }
    return result;
}

template<typename t_enum, long k_bit_count>
void c_big_flags_typed_no_init<t_enum, k_bit_count>::set_all(void)
{
    memset(m_storage, -1, sizeof(m_storage));
    if (k_flag_chunk_count > 0)
    {
        unsigned long invalid_mask = get_mask_of_second_slice_of_chunk_inclusive(k_maximum_count);
        m_storage[k_flag_chunk_count - 1] &= ~invalid_mask;
    }
#line 2345
    assert_tag_debug_untracked_jul_11_2011(2345, valid());
}

template<typename t_enum, long k_bit_count>
void c_big_flags_typed_no_init<t_enum, k_bit_count>::set_range(t_enum first_bit, t_enum last_bit, bool enable)
{
#line 2414
    assert_tag_debug_untracked_jul_11_2011(2414, valid_bit(first_bit));
#line 2415
    assert_tag_debug_untracked_jul_11_2011(2415, valid_bit(last_bit));
#line 2416
    assert_tag_debug_untracked_jul_11_2011(2416, valid());
#line 2417
    assert_tag_debug_untracked_jul_11_2011(2417, last_bit>=first_bit);
    long first_chunk_index = bit_index_to_flag_chunk_index(first_bit);
    long last_chunk_index = bit_index_to_flag_chunk_index(last_bit);
    if (first_chunk_index == last_chunk_index)
    {
        unsigned long mask = get_mask_of_second_slice_of_chunk_inclusive(first_bit) & get_mask_of_first_slice_of_chunk_inclusive(last_bit);
        if (enable)
        {
            m_storage[first_chunk_index] |= mask;
        }
        else
        {
            m_storage[first_chunk_index] &= ~mask;
        }
    }
    else
    {
        if (enable)
        {
            m_storage[first_chunk_index] |= get_mask_of_second_slice_of_chunk_inclusive(first_bit);
        }
        else
        {
            m_storage[first_chunk_index] &= ~get_mask_of_second_slice_of_chunk_inclusive(first_bit);
        }
        if (enable)
        {
            m_storage[last_chunk_index] |= get_mask_of_first_slice_of_chunk_inclusive(last_bit);
        }
        else
        {
            m_storage[last_chunk_index] &= ~get_mask_of_first_slice_of_chunk_inclusive(last_bit);
        }
        if (last_chunk_index > first_chunk_index + 1)
        {
            unsigned long * target = &m_storage[first_chunk_index + 1];
            unsigned int bytes = static_cast<unsigned int>((last_chunk_index - first_chunk_index - 1) * sizeof(unsigned long));
            unsigned char fill = 0;
            if (enable)
            {
                fill = 0xFF;
            }
            XMemSet(target, fill, bytes);
        }
    }
#line 2478
    assert_tag_debug_untracked_jul_11_2011(2478, valid());
}

template<typename t_enum, long k_bit_count>
bool c_big_flags_typed_no_init<t_enum, k_bit_count>::operator==(c_big_flags_typed_no_init const & rhs) const
{
    bool equal = true;
    for (long chunk_index = 0; chunk_index < k_flag_chunk_count; chunk_index++)
    {
        equal &= (m_storage[chunk_index] == rhs.m_storage[chunk_index]);
        if (!equal)
        {
            break;
        }
    }
    return equal;
}

template<typename t_enum, long k_bit_count>
c_big_flags_typed_no_init<t_enum, k_bit_count> & c_big_flags_typed_no_init<t_enum, k_bit_count>::operator<<=(long shift)
{
    long chunk_shift = static_cast<unsigned long>(shift) / 32;
    long bit_offset = shift - (chunk_shift << 5);
    if (chunk_shift > 0)
    {
        for (long chunk_index = k_flag_chunk_count - 1; chunk_index >= 0; chunk_index--)
        {
            if (chunk_index >= chunk_shift)
            {
                m_storage[chunk_index] = m_storage[chunk_index - chunk_shift];
            }
            else
            {
                m_storage[chunk_index] = 0;
            }
        }
    }
    if (bit_offset > 0)
    {
        for (long chunk_index = k_flag_chunk_count - 1; chunk_index >= 0; chunk_index--)
        {
            if (chunk_index >= 1)
            {
                long carry_shift = 32 - bit_offset;
                unsigned long mask = static_cast<unsigned long>((__int64(1) << bit_offset) - 1) << carry_shift;
                unsigned long carry = (m_storage[chunk_index - 1] & mask) >> carry_shift;
                m_storage[chunk_index] = (m_storage[chunk_index] << bit_offset) | carry;
            }
            else
            {
                m_storage[chunk_index] <<= bit_offset;
            }
        }
    }
    make_valid();
#line 2859
    assert_tag_debug_untracked_jul_11_2011(2859, valid());
    return *this;
}

template<typename t_enum, long k_bit_count>
c_big_flags_typed_no_init<t_enum, k_bit_count> & c_big_flags_typed_no_init<t_enum, k_bit_count>::operator>>=(long shift)
{
    long chunk_shift = static_cast<unsigned long>(shift) / 32;
    long bit_offset = shift - (chunk_shift << 5);
    if (chunk_shift > 0)
    {
        for (long chunk_index = 0; chunk_index < k_flag_chunk_count; chunk_index++)
        {
            if (chunk_index + chunk_shift < k_flag_chunk_count)
            {
                m_storage[chunk_index] = m_storage[chunk_index + chunk_shift];
            }
            else
            {
                m_storage[chunk_index] = 0;
            }
        }
    }
    if (bit_offset > 0)
    {
        for (long chunk_index = 0; chunk_index < k_flag_chunk_count; chunk_index++)
        {
            if (chunk_index < k_flag_chunk_count - 1)
            {
                long carry_shift = 32 - bit_offset;
                unsigned long shift_mask = static_cast<unsigned long>((__int64(1) << bit_offset) - 1);
                unsigned long carry = (m_storage[chunk_index + 1] & shift_mask) << carry_shift;
                m_storage[chunk_index] = (m_storage[chunk_index] >> bit_offset) | carry;
            }
            else
            {
                m_storage[chunk_index] >>= bit_offset;
            }
        }
    }
#line 2913
    assert_tag_debug_untracked_jul_11_2011(2913, valid());
    return *this;
}

template<typename t_enum, long k_bit_count>
c_big_flags_typed_no_init<t_enum, k_bit_count> & c_big_flags_typed_no_init<t_enum, k_bit_count>::operator&=(c_big_flags_typed_no_init const & rhs)
{
    for (long chunk_index = 0; chunk_index < k_flag_chunk_count; chunk_index++)
    {
        m_storage[chunk_index] = m_storage[chunk_index] & rhs.m_storage[chunk_index];
    }
#line 2770
    assert_tag_debug_untracked_jul_11_2011(2770, valid());
    return *this;
}

template<typename t_enum, long k_bit_count>
class c_big_flags_typed :
    public c_big_flags_typed_no_init<t_enum, k_bit_count>
{
public:
    typedef t_enum t_flag_enum;
    explicit c_big_flags_typed(bool value)
    {
        this->m_storage[this->k_flag_chunk_count - 1] = 0;
        this->set_range(0, k_bit_count - 1, value);
#line 3238
        assert_tag_debug_untracked_jul_11_2011(3238, valid());
    }

    c_big_flags_typed(void)
    {
        this->clear();
#line 3225
        assert_tag_debug_untracked_jul_11_2011(3225, is_clear());
    }
};

template<long k_bit_count>
class c_big_flags :
    public c_big_flags_typed<long, k_bit_count>
{
public:
    explicit c_big_flags(bool value) :
        c_big_flags_typed<long, k_bit_count>(value)
    {
    }

    c_big_flags(void)
    {
    }
};

template<typename t_enum>
long required_encoding_bits_for_enum(void)
{
    return (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 2 ? 1 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 4 ? 2 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 8 ? 3 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 16 ? 4 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 32 ? 5 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 64 ? 6 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 128 ? 7 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 256 ? 8 : 16;
}

template<typename t_enum>
long required_encoding_bits_for_enum(t_enum enum_value)
{
    (void)enum_value;
    return (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 2 ? 1 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 4 ? 2 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 8 ? 3 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 16 ? 4 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 32 ? 5 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 64 ? 6 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 128 ? 7 :
        (t_enum::k_enum_max_value_plus_one - t_enum::k_enum_min_value) <= 256 ? 8 : 16;
}

template<typename t_enum, long k_bit_count>
void c_big_flags_typed_no_init<t_enum, k_bit_count>::and_not(c_big_flags_typed_no_init const * rsa)
{
    and_not_range(rsa, 0, k_maximum_count - 1);
}

template<typename t_enum, long k_bit_count>
void c_big_flags_typed_no_init<t_enum, k_bit_count>::and_not_range(c_big_flags_typed_no_init const * rsa, long first_bit, long last_bit)
{
    long first_chunk_index = bit_index_to_flag_chunk_index(first_bit);
    long last_chunk_index = bit_index_to_flag_chunk_index(last_bit);
#line 2974
    assert_tag_debug_untracked_jul_11_2011(2974, valid_bit(first_bit));
#line 2975
    assert_tag_debug_untracked_jul_11_2011(2975, valid_bit(last_bit));
#line 2976
    assert_tag_debug_untracked_jul_11_2011(2976, valid());
#line 2977
    assert_tag_debug_untracked_jul_11_2011(2977, rsa->valid());
    if (first_chunk_index == last_chunk_index)
    {
        unsigned long mask = get_mask_of_second_slice_of_chunk_inclusive(first_bit) & get_mask_of_first_slice_of_chunk_inclusive(last_bit);
        m_storage[first_chunk_index] = m_storage[first_chunk_index] & ~(rsa->m_storage[first_chunk_index] | ~mask);
    }
    else
    {
        unsigned long first_slice_mask = get_mask_of_second_slice_of_chunk_inclusive(first_bit);
        m_storage[first_chunk_index] = m_storage[first_chunk_index] & ~(rsa->m_storage[first_chunk_index] | ~first_slice_mask);
        unsigned long last_slice_mask = get_mask_of_first_slice_of_chunk_inclusive(first_bit);
        m_storage[last_chunk_index] = m_storage[last_chunk_index] & ~(rsa->m_storage[last_chunk_index] | ~last_slice_mask);
        for (long chunk_index = first_chunk_index + 1; chunk_index < last_chunk_index; chunk_index++)
        {
            m_storage[chunk_index] = m_storage[chunk_index] & ~rsa->m_storage[chunk_index];
        }
    }
#line 3009
    assert_tag_debug_untracked_jul_11_2011(3009, valid());
}

template<typename t_enum, long k_bit_count>
t_enum c_big_flags_typed_no_init<t_enum, k_bit_count>::get_lowest_bit_set(void) const
{
    t_enum bit_index = static_cast<t_enum>(NONE);
    for (long chunk_index = 0; chunk_index < k_flag_chunk_count; chunk_index++)
    {
        if (m_storage[chunk_index] != 0)
        {
            bit_index = static_cast<t_enum>(lowest_bit_set(m_storage[chunk_index]));
            bit_index = static_cast<t_enum>(bit_index + flag_chunk_index_to_bit_index(chunk_index));
#line 2677
            assert_tag_debug_untracked_jul_11_2011(2677, bit_index!=NONE);
            break;
        }
    }
    return bit_index;
}

template<typename t_enum, long k_bit_count>
void c_big_flags_typed_no_init<t_enum, k_bit_count>::invert(void)
{
#line 2505
    assert_tag_debug_untracked_jul_11_2011(2505, valid());
    for (long chunk_index = 0; chunk_index < k_flag_chunk_count; chunk_index++)
    {
        m_storage[chunk_index] = ~m_storage[chunk_index];
    }
    if (k_flag_chunk_count > 0)
    {
        long leftover_bits = k_bit_count % 32;
        unsigned long mask = 0xFFFFFFFFUL;
        if (leftover_bits > 0)
        {
            mask >>= (32 - leftover_bits);
        }
        m_storage[k_flag_chunk_count - 1] &= mask;
    }
#line 2523
    assert_tag_debug_untracked_jul_11_2011(2523, valid());
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
bool c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver>::any_flagged_outside_range(t_enum first_bit, t_enum last_bit) const
{
#line 1829
    assert_tag_debug_untracked_jul_11_2011(1829, valid_bit(first_bit) && valid_bit(last_bit) && (first_bit <= last_bit));
    c_flags_no_init mask;
    c_flags_no_init outside;
    mask = make_mask_from_range(first_bit, last_bit);
    outside = *this & ~mask;
    return !outside.is_clear();
}

template<typename t_enum, long k_bit_count>
void c_big_flags_typed_no_init<t_enum, k_bit_count>::set_bits_direct_destructive(long count, unsigned long const * bits)
{
    vassert_tag_debug_untracked_jul_11_2011(3090, (count >= 0 && count <= k_bit_count), "IN_RANGE_INCLUSIVE(count, 0, t_maximum_count)");
    memcpy(m_storage, bits, ((count + 31) >> 5) * sizeof(unsigned long));
    assert_tag_debug_untracked_jul_11_2011(3093, valid());
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")



#endif // __STATIC_ARRAYS_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"

#include <xtl.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long c_interlocked_int32::set(long value)
{
    return InterlockedExchange(&m_value, value);
}

long c_interlocked_int32::set_if_equal(long new_value, long comparand)
{
    return InterlockedCompareExchange(&m_value, new_value, comparand);
}

long c_interlocked_int32::set_if_equal_external(long volatile * destination, long new_value, long comparand)
{
    return InterlockedCompareExchange(destination, new_value, comparand);
}

long c_interlocked_int32::add(long value) volatile
{
    return InterlockedExchangeAdd(&m_value, value);
}

long c_interlocked_int32::increment(void) volatile
{
    return InterlockedIncrement(&m_value);
}

long c_interlocked_int32::decrement(void) volatile
{
    return InterlockedDecrement(&m_value);
}

long c_interlocked_int32::and(long value) volatile
{
    return InterlockedAnd(&m_value, value);
}

long c_interlocked_int32::or(long value) volatile
{
    return InterlockedOr(&m_value, value);
}

long c_interlocked_int32::xor(long value) volatile
{
    return InterlockedXor(&m_value, value);
}

long c_interlocked_int32::set_bit(long bit_index, bool value) volatile
{
    long result;
    if (value)
    {
        result = or(1L << bit_index);
    }
    else
    {
        result = and(~(1L << bit_index));
    }
    return result;
}

bool c_interlocked_int32::test_bit(long bit_index) const volatile
{
    long value = peek();
    return (value & (1L << bit_index)) != 0;
}

long c_synchronized_int32::set(long value)
{
    __lwsync();
    return InterlockedExchange(&m_value, value);
}

long c_synchronized_int32::set_if_equal(long new_value, long comparand)
{
    __lwsync();
    return InterlockedCompareExchange(&m_value, new_value, comparand);
}

long c_synchronized_int32::set_if_equal_external(long volatile * destination, long new_value, long comparand)
{
    __lwsync();
    return InterlockedCompareExchange(destination, new_value, comparand);
}

long c_synchronized_int32::peek(void) const volatile
{
    long value = m_value;
    __lwsync();
    return value;
}

long c_synchronized_int32::add(long value) volatile
{
    __lwsync();
    return InterlockedExchangeAdd(&m_value, value);
}

long c_synchronized_int32::increment(void) volatile
{
    __lwsync();
    return InterlockedIncrement(&m_value);
}

long c_synchronized_int32::decrement(void) volatile
{
    __lwsync();
    return InterlockedDecrement(&m_value);
}

long c_synchronized_int32::and(long value) volatile
{
    __lwsync();
    return InterlockedAnd(&m_value, value);
}

long c_synchronized_int32::or(long value) volatile
{
    __lwsync();
    return InterlockedOr(&m_value, value);
}

long c_synchronized_int32::xor(long value) volatile
{
    __lwsync();
    return InterlockedXor(&m_value, value);
}

long c_synchronized_int32::set_bit(long bit_index, bool value) volatile
{
    long result;
    if (value)
    {
        result = or(1L << bit_index);
    }
    else
    {
        result = and(~(1L << bit_index));
    }
    return result;
}

bool c_synchronized_int32::test_bit(long bit_index) const volatile
{
    long value = peek();
    return (value & (1L << bit_index)) != 0;
}

__int64 c_interlocked_int64::set(__int64 value)
{
    return InterlockedExchange64(&m_value, value);
}

__int64 c_interlocked_int64::set_if_equal(__int64 new_value, __int64 comparand)
{
    return InterlockedCompareExchange64(&m_value, new_value, comparand);
}

__int64 c_interlocked_int64::add(__int64 value) volatile
{
    return InterlockedExchangeAdd64(&m_value, value);
}

__int64 c_interlocked_int64::increment(void) volatile
{
    return InterlockedIncrement64(&m_value);
}

__int64 c_interlocked_int64::decrement(void) volatile
{
    return InterlockedDecrement64(&m_value);
}

__int64 c_interlocked_int64::and(__int64 value) volatile
{
    return InterlockedAnd64(&m_value, value);
}

__int64 c_interlocked_int64::or(__int64 value) volatile
{
    return InterlockedOr64(&m_value, value);
}

__int64 c_interlocked_int64::xor(__int64 value) volatile
{
    return InterlockedXor64(&m_value, value);
}

__int64 c_synchronized_int64::set(__int64 value)
{
    __lwsync();
    return InterlockedExchange64(&m_value, value);
}

__int64 c_synchronized_int64::set_if_equal(__int64 new_value, __int64 comparand)
{
    __lwsync();
    return InterlockedCompareExchange64(&m_value, new_value, comparand);
}

__int64 c_synchronized_int64::peek(void) const volatile
{
    __int64 value = m_value;
    __lwsync();
    return value;
}

__int64 c_synchronized_int64::add(__int64 value) volatile
{
    __lwsync();
    return InterlockedExchangeAdd64(&m_value, value);
}

__int64 c_synchronized_int64::increment(void) volatile
{
    __lwsync();
    return InterlockedIncrement64(&m_value);
}

__int64 c_synchronized_int64::decrement(void) volatile
{
    __lwsync();
    return InterlockedDecrement64(&m_value);
}

__int64 c_synchronized_int64::and(__int64 value) volatile
{
    __lwsync();
    return InterlockedAnd64(&m_value, value);
}

__int64 c_synchronized_int64::or(__int64 value) volatile
{
    __lwsync();
    return InterlockedOr64(&m_value, value);
}

__int64 c_synchronized_int64::xor(__int64 value) volatile
{
    __lwsync();
    return InterlockedXor64(&m_value, value);
}

/* ---------- private code */

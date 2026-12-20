#pragma once
#ifndef __CSERIES_H__
#define __CSERIES_H__

/* ---------- headers */

/* ---------- constants */

enum e_none_sentinel
{
    NONE = -1,
};

template<typename t_type>
extern bool operator==(t_type const & lhs, e_none_sentinel const & rhs);
template<typename t_type>
extern bool operator!=(t_type const & lhs, e_none_sentinel const & rhs);

/* ---------- definitions */

/* ---------- prototypes */

extern __int64 make_int64(long low, long high);
extern long extract_high_long(__int64 value);
extern long extract_low_long(__int64 value);
extern void * align_pointer(void * pointer, long alignment_bits);

template<typename t_type>
t_type int_min(t_type const & a, t_type const & b)
{
    return a > b ? b : a;
}

/* ---------- globals */

/* ---------- public code */

#endif // __CSERIES_H__

#pragma once
#ifndef __CSERIES_H__
#define __CSERIES_H__

/* ---------- headers */

/* ---------- constants */

enum e_none_sentinel
{
    NONE = -1,
};

/* ---------- definitions */

/* ---------- prototypes */

extern __int64 make_int64(long low, long high);
extern long extract_high_long(__int64 value);
extern long extract_low_long(__int64 value);

/* ---------- globals */

/* ---------- public code */

#endif // __CSERIES_H__

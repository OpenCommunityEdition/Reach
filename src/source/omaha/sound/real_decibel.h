#pragma once
#ifndef __REAL_DECIBEL_H__
#define __REAL_DECIBEL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct real_decibel
{
    float db;

    bool operator<(real_decibel const & other) const;
    bool operator>(real_decibel const & other) const;
    real_decibel operator+(real_decibel const & other) const;
    real_decibel & operator+=(real_decibel const & other);
    float to_real(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __REAL_DECIBEL_H__

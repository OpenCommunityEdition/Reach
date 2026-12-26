#pragma once
#ifndef __ATMOSPHERE_H__
#define __ATMOSPHERE_H__

/* ---------- headers */

/* ---------- constants */

enum e_atmosphere_constants_type
{
    _atmosphere_constants_type_none = 0,
};

/* ---------- definitions */

class c_atmosphere_fog_interface
{
public:
    static void enable_atmosphere(e_atmosphere_constants_type type, int enable);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ATMOSPHERE_H__


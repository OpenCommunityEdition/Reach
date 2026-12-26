#pragma once
#ifndef __HKSINGLETON_H__
#define __HKSINGLETON_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<typename T>
class hkSingleton
{
public:
    static T & getInstance();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSINGLETON_H__


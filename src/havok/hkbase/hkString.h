#pragma once
#ifndef __HKSTRING_H__
#define __HKSTRING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkString
{
public:
    static int strCmp(char const * left, char const * right);
    static void memCpy(void * destination, void const * source, int size);
    static void memMove(void * destination, void const * source, int size);
    static int strCasecmp(char const * a, char const * b);
    static int strLen(char const * str);
    static void memSet4(void * dst, int value, int numWords);
    static void memClear16(void * dst, int numQuads);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTRING_H__


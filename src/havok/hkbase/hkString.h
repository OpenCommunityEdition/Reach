#pragma once
#ifndef __HKSTRING_H__
#define __HKSTRING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkMemoryAllocator;

class hkString
{
public:
    static char * strDup(char const * src);
    static int sprintf(char * buffer, char const * format, ...);

    static int strCmp(char const * left, char const * right);
    static void memSet(void * destination, int value, int size);
    static void memCpy(void * destination, void const * source, int size);
    static void memMove(void * destination, void const * source, int size);
    static char * strDup(char const * src, hkMemoryAllocator & allocator);
    static void strFree(char * str, hkMemoryAllocator & allocator);
    static void strCpy(char * dest, char const * src);
    static void strNcpy(char * dest, char const * src, int count);
    static int vsnprintf(char * buffer, int capacity, char const * format, void * args);
    static int strCasecmp(char const * a, char const * b);
    static int strLen(char const * str);
    static void memSet4(void * dst, int value, int numWords);
    static void memClear16(void * dst, int numQuads);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTRING_H__


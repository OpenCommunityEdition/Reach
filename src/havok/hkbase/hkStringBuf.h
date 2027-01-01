#pragma once
#ifndef __HKSTRINGBUF_H__
#define __HKSTRINGBUF_H__

/* ---------- headers */
#include "havok\hkbase\hkArrayInline.h"


/* ---------- constants */

/* ---------- definitions */

class hkStringBuf
{
public:
    hkStringBuf();

    void printf(char const * format, ...);
    enum ReplaceType
    {
        REPLACE_ONE,
        REPLACE_ALL
    };

    hkStringBuf(char const * text);
    ~hkStringBuf();
    hkStringBuf & operator=(char const * text);
    hkStringBuf & operator+=(char const * text);
    char operator[](int i) const { return m_string[i]; }
    char const * cString() const;
    int split(int delimiter, hkArray<char const *, hkContainerTempAllocator> & parts);
    void clear();
    int startsWith(char const * prefix) const;
    int indexOf(char value, int start = 0, int end = 0x7fffffff) const;
    void chompStart(int count);
    void prepend(char const * text, int length = -1);
    int replace(char from, char to, ReplaceType type);
    int replace(char const * from, char const * to, ReplaceType type);

private:
    hkInplaceArray<char, 32, hkContainerTempAllocator> m_string;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTRINGBUF_H__


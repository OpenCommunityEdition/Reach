#pragma once
#ifndef __HKSTRINGBUF_H__
#define __HKSTRINGBUF_H__

/* ---------- headers */
#include "havok\hkbase\hkArrayInline.h"


/* ---------- constants */

/* ---------- definitions */

class hkStringPtr;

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
    operator char const *() const;
    int getLength() const;
    int endsWith(char const * s) const;
    int startsWith(char const * prefix) const;
    int indexOf(char value, int start = 0, int end = 0x7fffffff) const;
    void chompStart(int count);
    void prepend(char const * text, int length = -1);
    int replace(char from, char to, ReplaceType type);
    int replace(char const * from, char const * to, ReplaceType type);

    hkStringBuf(hkStringPtr const & s);
    hkStringBuf(char const * a, char const * b, char const * c, char const * d, char const * e, char const * f);
    hkStringBuf(char const * s, int length);
    hkStringBuf(hkStringBuf const & other);
    hkStringBuf & operator=(hkStringBuf const & other);
    int indexOf(char const * s, int startIndex, int endIndex = 0x7fffffff) const;
    int indexOfCase(char const * s) const;
    int lastIndexOf(char c, int startIndex = 0, int endIndex = 0x7fffffff) const;
    int lastIndexOf(char const * s, int startIndex, int endIndex = 0x7fffffff) const;
    int compareTo(char const * s) const;
    int compareToIgnoreCase(char const * s) const;
    hkBool operator<(char const * s) const;
    int operator==(char const * s) const;
    int startsWithCase(char const * s) const;
    int endsWithCase(char const * s) const;
    void appendPrintf(char const * format, ...);
    void appendJoin(char const * a, char const * b, char const * c, char const * d, char const * e, char const * f);
    void setJoin(char const * a, char const * b, char const * c, char const * d, char const * e, char const * f);
    void chompEnd(int length);
    void slice(int startOffset, int length);
    void set(char const * s, int length);
    void append(char const * s, int length = -1);
    void insert(int index, char const * s, int length);
    void pathBasename();
    void pathDirname();
    void lowerCase();
    void upperCase();
    hkArray<char, hkContainerTempAllocator> & getArray();
private:
    void setLength(int length);
    hkInplaceArray<char, 32, hkContainerTempAllocator> m_string;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTRINGBUF_H__


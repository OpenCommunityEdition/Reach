#pragma once
#ifndef __HKRTTIPARSER_H__
#define __HKRTTIPARSER_H__

/* ---------- headers */

#include "havok\hkbase\hkSubString.h"

/* ---------- constants */

/* ---------- definitions */

class hkRttiParser
{
public:
    enum Type;

    struct Node
    {
        Type m_type;
        hkSubString m_name;
        Node * m_contains;
        Node * m_next;
        int m_dimension;
    };

    struct Allocator
    {
        virtual ~Allocator() {}
        virtual Node * newNode(Type type) = 0;
        virtual void * newBuffer(int size) = 0;
        virtual void clear() = 0;
    };
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKRTTIPARSER_H__


#pragma once
#ifndef __HKRTTIPARSER_H__
#define __HKRTTIPARSER_H__

/* ---------- headers */

#include "havok\hkbase\hkSubString.h"

#include <typeinfo>

/* ---------- constants */

/* ---------- definitions */

class hkRttiParser
{
public:
    enum Type;
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_POINTER,
        TYPE_REFERENCE,
        TYPE_TEMPLATE,
        TYPE_INT8,
        TYPE_INT16,
        TYPE_INT32,
        TYPE_INT64,
        TYPE_UINT8,
        TYPE_UINT16,
        TYPE_UINT32,
        TYPE_UINT64,
        TYPE_FLOAT32,
        TYPE_FLOAT64,
        TYPE_BOOL,
        TYPE_VOID,
        TYPE_CLASS,
        TYPE_ENUM,
        TYPE_NAMED,
        TYPE_ARRAY
    };

    struct Node
    {
        Type m_type;
        hkSubString m_name;
        int m_dimension;
        Node * m_contains;
        Node * m_next;
    };

    struct Allocator
    {
        virtual ~Allocator() {}
        virtual Node * newNode(Type type) = 0;
        virtual void * newBuffer(int size) = 0;
        virtual void clear() = 0;
    };

    static void dumpType(Node * node, hkOstream & stream);
    static Node * parseType(type_info const & type, Allocator & allocator);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKRTTIPARSER_H__


#pragma once
#ifndef __HKMONITORSTREAMANALYZER_H__
#define __HKMONITORSTREAMANALYZER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkMonitorStreamAnalyzerClass.h"

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_SINGLE,
            NODE_TYPE_DIRECTORY
        };

        static void * operator new(unsigned int size);
        static void operator delete(void * p);

        Node();
        Node(Node * parent, char const * name, NodeType type);
        ~Node();

        float m_value[8];
        unsigned short m_count[8];
        hkArray<Node *> m_children;
        double m_absoluteStartTime;
        Node * m_parent;
        char const * m_name;
        unsigned int m_userFlags;
        hkEnum<NodeType, unsigned int> m_type;
    };

    static void extractStringMap(char const * begin, char const * end, hkPointerMap<void const *, char const *> & strings);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMONITORSTREAMANALYZER_H__



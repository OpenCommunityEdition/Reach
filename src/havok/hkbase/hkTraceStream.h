#pragma once
#ifndef __HKTRACESTREAM_H__
#define __HKTRACESTREAM_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"


/* ---------- constants */

/* ---------- definitions */

class hkTraceStream : public hkReferencedObject, public hkSingleton<hkTraceStream>
{
public:
    struct Title
    {
        static hkClass const & staticClass();

        char m_value[32];
    };

    static hkClass const & staticClass();

    hkTraceStream();
    explicit hkTraceStream(hkFinishLoadedObjectFlag flag)
        : m_titles(flag)
    {
    }

    void printf(char const * title, char const * format, ...);
    void dontPrintf(char const * title, char const * format, ...);

    hkOstream * m_stream;
    int m_counter;
    hkArray<Title> m_titles;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKTRACESTREAM_H__


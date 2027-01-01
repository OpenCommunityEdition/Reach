#pragma once
#ifndef __HKOBJECTSERIALIZE_H__
#define __HKOBJECTSERIALIZE_H__

/* ---------- headers */

/* ---------- constants */

#include "havok/hkserialize/hkRelocationInfo.h"
#include "havok/hkbase/hkStreamReader.h"

/* ---------- definitions */

#include "havok/hkserialize/hkStructureLayout.h"

class hkObjectSerialize
{
public:
    struct LocalFixup
    {
        int m_fromOffset;
        int m_toOffset;
    };

    struct GlobalFixup
    {
        int m_fromOffset;
        unsigned __int64 m_toID;
        unsigned __int64 m_toClassID;
    };

    static unsigned __int64 readObject(hkStreamReader * reader, void * & data, unsigned int & dataSize,
        hkArray<GlobalFixup> & globalFixups, unsigned __int64 & classID);
    static int writeObject(hkStreamWriter * writer, hkStructureLayout const & layout, unsigned __int64 dataID,
        void const * data, hkClass const & klass, hkArray<GlobalFixup> & globalFixups);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKOBJECTSERIALIZE_H__


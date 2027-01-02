#pragma once
#ifndef __HKOBJECTCOPIER_H__
#define __HKOBJECTCOPIER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkStreamWriter.h"
#include "havok/hkserialize/hkStructureLayout.h"

class hkRelocationInfo;

class hkObjectCopier : public hkReferencedObject
{
public:
    enum ObjectCopierFlagBits
    {
        FLAGS_NONE = 0
    };
    typedef hkFlags<ObjectCopierFlagBits, unsigned int> Flags;

    hkObjectCopier(hkStructureLayout const & layoutIn, hkStructureLayout const & layoutOut, Flags flags);
    virtual ~hkObjectCopier();
    virtual hkResult copyObject(void const * object, hkClass const & klass, hkStreamWriter * writer, hkClass const & klassOut, hkRelocationInfo & relocations);
    hkStructureLayout const & getLayoutOut() const { return m_layoutOut; }

protected:
    virtual int areMembersCompatible(hkClassMember const & src, hkClassMember const & dst);

private:
    virtual hkClass const * lookupClass(hkClass const & klass)
    {
        return &klass;
    }

    hkStructureLayout m_layoutIn;
    hkStructureLayout m_layoutOut;
    Flags m_flags;
    hkBool m_byteSwap;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKOBJECTCOPIER_H__


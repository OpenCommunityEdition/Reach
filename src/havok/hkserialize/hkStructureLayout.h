#pragma once
#ifndef __HKSTRUCTURELAYOUT_H__
#define __HKSTRUCTURELAYOUT_H__

/* ---------- headers */

#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkMap.h"

/* ---------- constants */

/* ---------- definitions */

namespace hkSerializerHostDetection
{
    enum { vtableAlwaysFirst = 1 };
}

class hkStructureLayout
{
public:
    struct LayoutRules
    {
        hkUint8 m_bytesInPointer;
        hkUint8 m_littleEndian;
        hkUint8 m_reusePaddingOptimization;
        hkUint8 m_emptyBaseClassOptimization;

        hkBool operator==(LayoutRules const & other) const;
    };

    static LayoutRules const MsvcWin32LayoutRules;
    static LayoutRules const HostLayoutRules;
    LayoutRules const & getRules() const;
    hkStructureLayout();
    hkStructureLayout(LayoutRules const & rules);
    void computeMemberOffsetsInplace(hkClass & klass, hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> & classesDone, int recursive) const;

private:
    LayoutRules m_rules;
};

inline hkStructureLayout::LayoutRules const & hkStructureLayout::getRules() const
{
    return m_rules;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTRUCTURELAYOUT_H__

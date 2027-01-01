#pragma once
#ifndef __HKMEMORYMESHSHAPECLASS_H__
#define __HKMEMORYMESHSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkGeometryUtilities/hkMeshShapeClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkStringPtr.h"

/* ---------- constants */

/* ---------- definitions */

template<>
struct hkIsPodType<hkMeshSectionCinfo> : public hkTraitBool<true>
{
};

class hkMemoryMeshShape : public hkMeshShape
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkMemoryMeshShape(hkMeshSectionCinfo const * sections, int numSections);

    explicit hkMemoryMeshShape(hkFinishLoadedObjectFlag flag)
        : hkMeshShape(flag), m_sections(flag), m_indices16(flag), m_indices32(flag), m_name(flag)
    {
    }

    virtual ~hkMemoryMeshShape();
    virtual hkClass const * getClassType() const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual int getNumSections() const;
    virtual void lockSection(int section, unsigned char access, hkMeshSection & result) const;
    virtual void unlockSection(hkMeshSection const & section) const;
    virtual char const * getName() const { return m_name; }

    hkArray<hkMeshSectionCinfo> m_sections;
    hkArray<unsigned short> m_indices16;
    hkArray<unsigned int> m_indices32;
    hkStringPtr m_name;
};


/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkMemoryMeshShapeClass;
extern hkTypeInfo const hkMemoryMeshShapeTypeInfo;

/* ---------- public code */

#endif // __HKMEMORYMESHSHAPECLASS_H__


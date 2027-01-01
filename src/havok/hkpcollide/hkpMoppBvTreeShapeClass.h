#pragma once
#ifndef __HKPMOPPBVTREESHAPECLASS_H__
#define __HKPMOPPBVTREESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpBvTreeShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppCode;

class hkMoppBvTreeShapeBase : public hkpBvTreeShape
{
public:
    virtual void queryObb(hkTransform const & transform, hkVector4 const & halfExtents, float tolerance, hkArray<unsigned int> & hits) const;
    virtual void queryAabb(hkAabb const & aabb, hkArray<unsigned int> & hits) const;
    virtual unsigned int queryAabbImpl(hkAabb const & aabb, unsigned int * hits, int maxHits) const;

    hkpMoppCode const * m_code;
    unsigned char const * m_moppData;
    unsigned int m_moppDataSize;
    hkVector4 m_codeInfoCopy;
};

class hkpMoppBvTreeShape : public hkMoppBvTreeShapeBase
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpMoppBvTreeShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpMoppBvTreeShape();

    class hkpShapeCollection const * getShapeCollection() const;
    hkpMoppCode const * getMoppCode() const;
    hkpSingleShapeContainer m_child;
    int m_childSize;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpMoppCodeClass;
extern hkClass const hkpSingleShapeContainerClass;
extern hkClass const hkpBvTreeShapeClass;
extern hkClass const hkMoppBvTreeShapeBaseClass;
extern hkClass const hkpMoppBvTreeShapeClass;
extern hkTypeInfo const hkpMoppBvTreeShapeTypeInfo;

/* ---------- public code */

#endif // __HKPMOPPBVTREESHAPECLASS_H__


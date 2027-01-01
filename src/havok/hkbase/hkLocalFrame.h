#pragma once
#ifndef __HKLOCALFRAME_H__
#define __HKLOCALFRAME_H__

/* ---------- headers */

#include "havok\hkbase\hkTransform.h"
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkbase\hkArrayInline.h"
#undef HK_SOURCE_ROOT
#include "havok\hkbase\hkStringPtr.h"

#include "havok/hkbase/hkMathTypes.h"

inline hkSimdReal hkVector4::distanceTo3(hkVector4 const & v) const
{
    hkVector4 delta;
    delta.setSub4(*this, v);
    return delta.length3();
}

/* ---------- constants */

/* ---------- definitions */

class hkLocalFrame;

class hkLocalFrameGroup : public hkReferencedObject
{
private:
    hkStringPtr m_name;
};

class hkLocalFrameCollector : public hkReferencedObject
{
public:
    virtual void addFrame(hkLocalFrame const * frame, float distance) = 0;
};

class hkLocalFrame : public hkReferencedObject
{
public:
    virtual ~hkLocalFrame();
    virtual void getLocalTransform(hkTransform & transform) const = 0;
    virtual void setLocalTransform(hkTransform const & transform) = 0;
    virtual void getLocalPosition(hkVector4 & position) const;
    virtual void getNearbyFrames(hkVector4 const & position, float maxDistance, hkLocalFrameCollector & collector) const = 0;
    virtual char const * getName() const = 0;
    virtual hkLocalFrame const * getParentFrame() const = 0;
    virtual void setParentFrame(hkLocalFrame const * parent) = 0;
    virtual int getNumChildFrames() const = 0;
    virtual hkLocalFrame * getChildFrame(int index) const = 0;
    virtual hkLocalFrameGroup const * getGroup() const = 0;
    virtual void setGroup(hkLocalFrameGroup const * group) = 0;

    void getTransformToRoot(hkTransform & transform) const;
    void getPositionInRoot(hkVector4 & position) const;
};

class hkSimpleLocalFrame : public hkLocalFrame
{
public:
    virtual ~hkSimpleLocalFrame();
    virtual void getLocalTransform(hkTransform & transform) const;
    virtual void setLocalTransform(hkTransform const & transform);
    virtual void getLocalPosition(hkVector4 & position) const;
    virtual void getNearbyFrames(hkVector4 const & position, float maxDistance, hkLocalFrameCollector & collector) const;
    virtual char const * getName() const;
    virtual hkLocalFrame const * getParentFrame() const;
    virtual void setParentFrame(hkLocalFrame const * parent);
    virtual int getNumChildFrames() const;
    virtual hkLocalFrame * getChildFrame(int index) const;
    virtual hkLocalFrameGroup const * getGroup() const;
    virtual void setGroup(hkLocalFrameGroup const * group);

private:
    hkTransform m_transform;
    hkArray<hkLocalFrame *> m_children;
    hkLocalFrame const * m_parentFrame;
    hkLocalFrameGroup const * m_group;
    hkStringPtr m_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKLOCALFRAME_H__


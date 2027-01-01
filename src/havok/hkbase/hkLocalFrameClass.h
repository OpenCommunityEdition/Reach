#pragma once
#ifndef __HKLOCALFRAMECLASS_H__
#define __HKLOCALFRAMECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkTransform.h"

/* ---------- constants */

/* ---------- definitions */

class hkLocalFrameCollector;

class hkLocalFrameGroup : public hkReferencedObject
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

    explicit hkLocalFrameGroup(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_name(flag)
    {
    }

    hkStringPtr m_name;
};

class hkLocalFrame : public hkReferencedObject
{
public:
    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkLocalFrame(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    virtual void getLocalTransform(hkTransform & transform) const = 0;
    virtual void setLocalTransform(hkTransform const & transform) = 0;
    virtual void getLocalPosition(hkVector4 & position) const;
    virtual void getNearbyFrames(hkVector4 const & position, float distance, hkLocalFrameCollector & collector) const = 0;
    virtual char const * getName() const = 0;
    virtual hkLocalFrame const * getParentFrame() const = 0;
    virtual void setParentFrame(hkLocalFrame const * parent) = 0;
    virtual int getNumChildFrames() const = 0;
    virtual hkLocalFrame * getChildFrame(int index) const = 0;
    virtual hkLocalFrameGroup const * getGroup() const = 0;
    virtual void setGroup(hkLocalFrameGroup const * group) = 0;
};

class hkSimpleLocalFrame : public hkLocalFrame
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkSimpleLocalFrame(hkFinishLoadedObjectFlag flag)
        : hkLocalFrame(flag), m_children(flag), m_name(flag)
    {
    }

    virtual ~hkSimpleLocalFrame();
    virtual void getLocalTransform(hkTransform & transform) const;
    virtual void setLocalTransform(hkTransform const & transform);
    virtual void getLocalPosition(hkVector4 & position) const;
    virtual void getNearbyFrames(hkVector4 const & position, float distance, hkLocalFrameCollector & collector) const;
    virtual char const * getName() const { return m_name; }
    virtual hkLocalFrame const * getParentFrame() const { return m_parentFrame; }
    virtual void setParentFrame(hkLocalFrame const * parent) { m_parentFrame = parent; }
    virtual int getNumChildFrames() const;
    virtual hkLocalFrame * getChildFrame(int index) const;
    virtual hkLocalFrameGroup const * getGroup() const { return m_group; }
    virtual void setGroup(hkLocalFrameGroup const * group);

    hkTransform m_transform;
    hkArray<hkLocalFrame *> m_children;
    hkLocalFrame const * m_parentFrame;
    hkLocalFrameGroup const * m_group;
    hkStringPtr m_name;
};


/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkLocalFrameClass;
extern hkClass const hkLocalFrameGroupClass;
extern hkTypeInfo const hkLocalFrameGroupTypeInfo;
extern hkClass const hkSimpleLocalFrameClass;
extern hkTypeInfo const hkSimpleLocalFrameTypeInfo;

/* ---------- public code */

#endif // __HKLOCALFRAMECLASS_H__


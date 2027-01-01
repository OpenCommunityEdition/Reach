#pragma once
#ifndef __HKRESOURCEHANDLECLASS_H__
#define __HKRESOURCEHANDLECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkRefVariant.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkClassEnum.h"

/* ---------- constants */

/* ---------- definitions */

class hkStringBuf;
class hkResourceMap;

class hkResourceBase : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_RESOURCE,
        TYPE_CONTAINER
    };

    virtual ~hkResourceBase();
    virtual Type getType() const = 0;
    virtual char const * getName(hkStringBuf & buffer) const = 0;
    virtual void tryToResolveLinks(hkResourceMap & map) = 0;
};

class hkResourceHandle : public hkResourceBase
{
public:
    virtual Type getType() const;
    virtual void tryToResolveLinks(hkResourceMap & map);
    virtual void * getObject() const = 0;
    virtual hkClass const * getClass() const = 0;
};

class hkResourceContainer : public hkResourceBase
{
public:
    virtual Type getType() const;
    virtual void tryToResolveLinks(hkResourceMap & map);
    virtual hkResourceContainer * getParent() = 0;
    virtual int getNumResources() = 0;
    virtual int getNumContainers() = 0;
};

class hkMemoryResourceHandle : public hkResourceHandle
{
public:
    struct ExternalLink
    {
        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(ExternalLink) && hkSingleton<hkError>::getInstance().message(
                    hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkMemoryResourceHandle::ExternalLink)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Serialize/ResourceDatabase/hkResourceHandle.h", 248))
            {
                __debugbreak();
            }
            return storage;
        }

        static void operator delete(void * p)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(ExternalLink));
            }
        }

        explicit ExternalLink(hkFinishLoadedObjectFlag flag)
            : m_memberName(flag), m_externalId(flag)
        {
        }

        hkStringPtr m_memberName;
        hkStringPtr m_externalId;
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    explicit hkMemoryResourceHandle(hkFinishLoadedObjectFlag flag);
    virtual ~hkMemoryResourceHandle();
    virtual char const * getName(hkStringBuf & buffer) const;
    virtual void * getObject() const;
    virtual hkClass const * getClass() const;

    hkRefVariant m_variant;
    hkStringPtr m_name;
    hkArray<ExternalLink> m_references;
};

class hkMemoryResourceContainer : public hkResourceContainer
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    explicit hkMemoryResourceContainer(hkFinishLoadedObjectFlag flag);
    virtual ~hkMemoryResourceContainer();
    virtual char const * getName(hkStringBuf & buffer) const;
    virtual hkResourceContainer * getParent();
    virtual int getNumResources();
    virtual int getNumContainers();

    hkStringPtr m_name;
    hkMemoryResourceContainer * m_parent;
    hkArray<hkRefPtr<hkMemoryResourceHandle> > m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer> > m_children;
};


/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkReferencedObjectClass;
extern hkClassEnum const * hkResourceBaseTypeEnum;
extern hkClass const hkResourceBaseClass;
extern hkClass const hkResourceHandleClass;
extern hkClass const hkResourceContainerClass;
extern hkClass const hkMemoryResourceHandleExternalLinkClass;
extern hkTypeInfo const hkMemoryResourceHandleExternalLinkTypeInfo;
extern hkClass const hkMemoryResourceHandleClass;
extern hkTypeInfo const hkMemoryResourceHandleTypeInfo;
extern hkClass const hkMemoryResourceContainerClass;
extern hkTypeInfo const hkMemoryResourceContainerTypeInfo;

/* ---------- public code */

#endif // __HKRESOURCEHANDLECLASS_H__


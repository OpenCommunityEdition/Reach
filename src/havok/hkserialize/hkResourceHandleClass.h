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

#include "havok/hkbase/hkClassMemberAccessor.h"
#include "havok/hkbase/hkStringMap.h"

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

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkResourceBase() {}
    explicit hkResourceBase(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    virtual Type getType() const = 0;
    virtual char const * getName(hkStringBuf & buffer) const = 0;
};

class hkResourceHandle : public hkResourceBase
{
public:
    virtual Type getType() const;
    struct Link
    {
        char const * m_memberName;
        char const * m_externalId;
        hkClassMemberAccessor m_member;
    };

    virtual void setName(char const * name) = 0;
    virtual void * getObject() const = 0;
    virtual hkClass const * getClass() const = 0;
    virtual void setObject(void * object, hkClass const * klass) = 0;
    virtual void addExternalLink(char const * memberName, char const * externalId) = 0;
    virtual void removeExternalLink(char const * memberName) = 0;
    virtual void getExternalLinks(hkArray<Link> & links) = 0;
    virtual void clearExternalLinks() = 0;
    virtual void tryToResolveLinks(hkResourceMap & map);
    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    hkResourceHandle() {}
    explicit hkResourceHandle(hkFinishLoadedObjectFlag flag) : hkResourceBase(flag) {}
    virtual ~hkResourceHandle() {}
};

class hkResourceContainer : public hkResourceBase
{
public:
    virtual Type getType() const;
    virtual hkResourceHandle * createResource(char const * name, void * object, hkClass const * klass) = 0;
    virtual void destroyResource(hkResourceHandle * resource) = 0;
    virtual int getNumResources() = 0;
    virtual hkResourceHandle * findResourceByName(char const * name, hkClass const * klass, hkResourceHandle const * previous) const = 0;
    virtual hkResourceContainer * getParent() = 0;
    virtual hkResourceContainer * createContainer(char const * name) = 0;
    virtual void destroyContainer(hkResourceContainer * container) = 0;
    virtual int getNumContainers() = 0;
    virtual hkResourceContainer * findContainerByName(char const * name, hkResourceContainer const * previous) const = 0;
    virtual hkResult parentTo(hkResourceContainer * parent) = 0;
    virtual void tryToResolveLinks(hkResourceMap & map);

    void getPath(hkStringBuf & path);
    void findAllResourceRecursively(hkArray<hkResourceHandle *> & resources);
    void findAllContainersRecursively(hkArray<hkResourceContainer *> & containers);
    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    hkResourceContainer() {}
    explicit hkResourceContainer(hkFinishLoadedObjectFlag flag) : hkResourceBase(flag) {}
    virtual ~hkResourceContainer() {}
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

        ExternalLink() {}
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

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }
    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
        object->m_memSizeAndFlags = static_cast<hkUint16>(size);
        return object;
    }

    hkMemoryResourceHandle();
    virtual void setName(char const * name);
    virtual void setObject(void * object, hkClass const * klass);
    virtual void addExternalLink(char const * memberName, char const * externalId);
    virtual void removeExternalLink(char const * memberName);
    virtual void getExternalLinks(hkArray<Link> & links);
    virtual void clearExternalLinks();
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

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }
    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
        object->m_memSizeAndFlags = static_cast<hkUint16>(size);
        return object;
    }

    explicit hkMemoryResourceContainer(char const * name);
    virtual hkResourceHandle * createResource(char const * name, void * object, hkClass const * klass);
    virtual void destroyResource(hkResourceHandle * resource);
    virtual hkResourceHandle * findResourceByName(char const * name, hkClass const * klass, hkResourceHandle const * previous) const;
    virtual hkResourceContainer * createContainer(char const * name);
    virtual void destroyContainer(hkResourceContainer * container);
    virtual hkResourceContainer * findContainerByName(char const * name, hkResourceContainer const * previous) const;
    virtual hkResult parentTo(hkResourceContainer * parent);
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


class hkResourceMap
{
public:
    virtual void * findObjectByName(char const * name, hkClass const ** klass) const = 0;

protected:
    hkResourceMap() {}
    virtual ~hkResourceMap() {}
};

class hkContainerResourceMap : public hkResourceMap
{
public:
    explicit hkContainerResourceMap(hkResourceContainer * root);
    virtual void * findObjectByName(char const * name, hkClass const ** klass) const;

private:
    hkStringMap<hkResourceHandle *> m_resources;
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


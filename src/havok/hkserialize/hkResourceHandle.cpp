#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkserialize/hkResourceHandleClass.h"
#include "havok/hkbase/hkStringBuf.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\ResourceDatabase\\hkResourceHandle.cpp"

hkResourceBase::Type hkResourceHandle::getType() const
{
    return TYPE_RESOURCE;
}

hkResourceBase::Type hkResourceContainer::getType() const
{
    // Both implementations return zero in the debug executable.
    return TYPE_RESOURCE;
}

hkMemoryResourceHandle::hkMemoryResourceHandle()
{
}

hkMemoryResourceHandle::hkMemoryResourceHandle(hkFinishLoadedObjectFlag flag)
    : hkResourceHandle(flag), m_variant(flag), m_name(flag), m_references(flag)
{
}

hkMemoryResourceHandle::~hkMemoryResourceHandle()
{
}

void hkMemoryResourceHandle::clearExternalLinks()
{
    m_references.clear();
}

char const * hkMemoryResourceHandle::getName(hkStringBuf &) const
{
    if (m_name)
    {
        return m_name;
    }
    return "null";
}

void hkMemoryResourceHandle::setName(char const * name)
{
    m_name = name;
}

void * hkMemoryResourceHandle::getObject() const
{
    return m_variant.m_object.val();
}

hkClass const * hkMemoryResourceHandle::getClass() const
{
    return m_variant.getClass();
}

void hkMemoryResourceHandle::setObject(void * object, hkClass const * klass)
{
    m_variant.set(object, klass);
}

void hkMemoryResourceHandle::addExternalLink(char const * memberName, char const * externalId)
{
    ExternalLink & link = m_references.expandOne();
    link.m_memberName = memberName;
    link.m_externalId = externalId;
}

void hkMemoryResourceHandle::removeExternalLink(char const * memberName)
{
    for (int i = 0; i < m_references.getSize(); ++i)
    {
        if (hkString::strCmp(m_references[i].m_memberName, memberName) == 0)
        {
            m_references.removeAt(i);
            break;
        }
    }
}

void hkMemoryResourceHandle::getExternalLinks(hkArray<Link> & links)
{
    char buffer[512];
    links.clear();
    links.reserve(m_references.getSize());
    for (int i = 0; i < m_references.getSize(); ++i)
    {
        Link & link = *links.expandByUnchecked(1);
        char const * memberName = m_references[i].m_memberName;
        void * object = m_variant.m_object.val();
        hkClass const * klass = m_variant.getClass();
        hkClassMember const * member;
        for (;;)
        {
            char const * period = hkString::strChr(memberName, '.');
            if (!period)
            {
                member = klass->getMemberByName(memberName);
                break;
            }
            int length = static_cast<int>(period - memberName);
            hkString::memCpy(buffer, memberName, length);
            buffer[length] = 0;
            memberName += length + 1;
            member = klass->getMemberByName(buffer);
            if (!member)
            {
                break;
            }
            hkClassMember::Type kind = member->getType();
            if (kind != hkClassMember::TYPE_STRUCT)
            {
#line 129
                HK_WARN(0xf032edfe, "Member is not of type struct : " << buffer);
                member = HK_NULL;
                break;
            }
            klass = member->getClass();
            object = hkAddByteOffset(object, member->getOffset());
        }
        if (member)
        {
            link.m_memberName = memberName;
            link.m_member = hkClassMemberAccessor(object, member);
            link.m_externalId = m_references[i].m_externalId;
        }
        else
        {
            links.popBack();
#line 147
            HK_WARN(0xf032edf1, "Cannot find member : " << memberName);
        }
    }
}

void hkResourceHandle::tryToResolveLinks(hkResourceMap & map)
{
    hkArray<Link> links;
    getExternalLinks(links);
    for (int i = links.getSize() - 1; i >= 0; --i)
    {
        Link & link = links[i];
        hkClass const * linkClass;
        void * externalObject = map.findObjectByName(link.m_externalId, &linkClass);
        if (!externalObject)
        {
            continue;
        }
        hkClassMember const & member = link.m_member.getClassMember();
        hkClass const * klass = member.getClass();
        if (!klass->isSuperClass(*linkClass) && linkClass != klass)
        {
#line 179
            HK_WARN(0xf034ed21, "Class mismatch, cannot resolve link: " << linkClass->getName() << " != " << klass->getName());
            continue;
        }
        void * source = getObject();
        void * object = externalObject;
        if (object == source)
        {
#line 187
            HK_WARN(0xaf12e113, "Circular dependency in linked object!");
            return;
        }
        link.m_member.asPointer() = object;
        removeExternalLink(member.getName());
    }
}

void hkResourceContainer::tryToResolveLinks(hkResourceMap & map)
{
    hkArray<hkResourceHandle *> resources;
    findAllResourceRecursively(resources);
    for (int i = 0; i < resources.getSize(); ++i)
    {
        hkResourceHandle * resource = resources[i];
        resource->tryToResolveLinks(map);
    }
}

void hkResourceContainer::getPath(hkStringBuf & path)
{
    hkResourceContainer * parent = getParent();
    if (parent)
    {
        parent->getPath(path);
    }
    hkStringBuf buffer;
    char const * name = getName(buffer);
    path += "/";
    path += name;
}

void hkResourceContainer::findAllResourceRecursively(hkArray<hkResourceHandle *> & resources)
{
    for (hkResourceContainer * child = findContainerByName(HK_NULL, HK_NULL); child; child = findContainerByName(HK_NULL, child))
    {
        child->findAllResourceRecursively(resources);
    }
    for (hkResourceHandle * resource = findResourceByName(HK_NULL, HK_NULL, HK_NULL); resource; resource = findResourceByName(HK_NULL, HK_NULL, resource))
    {
        resources.pushBack(resource);
    }
}

void hkResourceContainer::findAllContainersRecursively(hkArray<hkResourceContainer *> & containers)
{
    containers.pushBack(this);
    for (hkResourceContainer * child = findContainerByName(HK_NULL, HK_NULL); child; child = findContainerByName(HK_NULL, child))
    {
        child->findAllContainersRecursively(containers);
    }
}

hkMemoryResourceContainer::hkMemoryResourceContainer(char const * name)
    : m_name(name), m_parent(HK_NULL)
{
}

hkMemoryResourceContainer::hkMemoryResourceContainer(hkFinishLoadedObjectFlag flag)
    : hkResourceContainer(flag), m_name(flag), m_resourceHandles(flag), m_children(flag)
{
    if (flag.m_finishing)
    {
        for (int i = 0; i < m_children.getSize(); ++i)
        {
            m_children[i]->m_parent = this;
        }
    }
}

hkMemoryResourceContainer::~hkMemoryResourceContainer()
{
}

hkResourceHandle * hkMemoryResourceContainer::createResource(char const * name, void * object, hkClass const * klass)
{
    hkMemoryResourceHandle * resource = new hkMemoryResourceHandle;
    resource->setName(name);
    resource->setObject(object, klass);
    m_resourceHandles.pushBack(resource);
    resource->removeReference();
    return resource;
}

hkResourceHandle * hkMemoryResourceContainer::findResourceByName(char const * name, hkClass const * klass, hkResourceHandle const * previous) const
{
    int start = 0;
    while (previous && start < m_resourceHandles.getSize() && m_resourceHandles[start++] != previous)
    {
    }
    for (int i = start; i < m_resourceHandles.getSize(); ++i)
    {
        hkResourceHandle * resource = m_resourceHandles[i];
        if (name)
        {
            hkStringBuf buffer;
            if (hkString::strCmp(name, resource->getName(buffer)) != 0)
            {
                continue;
            }
        }
        if (klass)
        {
            hkClass const * resourceClass = resource->getClass();
            if (klass != resourceClass && !klass->isSuperClass(*resourceClass))
            {
                if (name)
                {
#line 313
                    HK_WARN(0xf034ed22, "Class mismatch, cannot resolve link: " << klass->getName() << " != " << resourceClass->getName());
                    return HK_NULL;
                }
                continue;
            }
        }
        return resource;
    }
    return HK_NULL;
}

void hkMemoryResourceContainer::destroyResource(hkResourceHandle * resource)
{
    hkMemoryResourceHandle * handle = static_cast<hkMemoryResourceHandle *>(resource);
    int index = m_resourceHandles.indexOf(handle);
    if (index > -1)
    {
        m_resourceHandles.removeAtAndCopy(index);
    }
}

char const * hkMemoryResourceContainer::getName(hkStringBuf &) const
{
    return m_name;
}

hkResourceContainer * hkMemoryResourceContainer::createContainer(char const * name)
{
    hkResourceContainer * existing = findContainerByName(name, HK_NULL);
    if (existing)
    {
        return existing;
    }
    hkMemoryResourceContainer * child = new hkMemoryResourceContainer(name);
    m_children.pushBack(child);
    child->m_parent = this;
    child->removeReference();
    return child;
}

void hkMemoryResourceContainer::destroyContainer(hkResourceContainer * container)
{
    hkMemoryResourceContainer * handle = static_cast<hkMemoryResourceContainer *>(container);
    int index = m_children.indexOf(handle);
    if (index > -1)
    {
        m_children.removeAt(index);
    }
}

int hkMemoryResourceContainer::getNumContainers()
{
    return m_children.getSize();
}

int hkMemoryResourceContainer::getNumResources()
{
    return m_resourceHandles.getSize();
}

hkResourceContainer * hkMemoryResourceContainer::getParent()
{
    return m_parent;
}

hkResourceContainer * hkMemoryResourceContainer::findContainerByName(char const * name, hkResourceContainer const * previous) const
{
    int start = 0;
    while (previous && start < m_children.getSize() && m_children[start++] != previous)
    {
    }
    for (int i = start; i < m_children.getSize(); ++i)
    {
        hkResourceContainer * child = m_children[i];
        if (name && hkString::strCmp(name, m_children[i]->m_name) != 0)
        {
            continue;
        }
        return child;
    }
    return HK_NULL;
}

hkResult hkMemoryResourceContainer::parentTo(hkResourceContainer * parent)
{
    hkMemoryResourceContainer * newParent = static_cast<hkMemoryResourceContainer *>(parent);
    for (hkResourceContainer * current = parent; current; current = current->getParent())
    {
        if (current == this)
        {
#line 409
            HK_WARN(0xabba4554, "Cannot parent '" << m_name << "' to '" << newParent->m_name << "' as this would create a circular dependency ");
            return HK_FAILURE;
        }
    }

    addReference();
    {
        int index = m_parent->m_children.indexOf(this);
        m_parent->m_children.removeAtAndCopy(index);
    }
    newParent->m_children.pushBack(this);
    m_parent = newParent;
    removeReference();
    return HK_SUCCESS;
}

hkContainerResourceMap::hkContainerResourceMap(hkResourceContainer * root)
{
    hkArray<hkResourceHandle *> resources;
    root->findAllResourceRecursively(resources);
    for (int i = 0; i < resources.getSize(); ++i)
    {
        hkResourceHandle * handle = resources[i];
        hkStringBuf buffer;
        char const * name = handle->getName(buffer);
#line 440
        HK_ASSERT(0xf032f612, name != buffer);
        m_resources.insert(name, handle);
    }
}

void * hkContainerResourceMap::findObjectByName(char const * name, hkClass const ** klass) const
{
    if (klass)
    {
        *klass = HK_NULL;
    }
    hkResourceHandle * handle = m_resources.getWithDefault(name, HK_NULL);
    if (!handle)
    {
        return HK_NULL;
    }
    if (klass)
    {
        *klass = handle->getClass();
    }
    return handle->getObject();
}

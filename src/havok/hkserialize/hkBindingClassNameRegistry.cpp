/* ---------- headers */

#include "havok\hkserialize\hkBindingClassNameRegistry.h"

#include "havok/hkserialize/hkStructureLayout.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Util\\hkBindingClassNameRegistry.cpp"

/* ---------- definitions */

/* ---------- prototypes */

void computeMemberOffsetsInplace(hkStringMap<hkClass *> const & classes);

/* ---------- globals */

/* ---------- public code */

hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::UnresolvedClassPointerTracker()
{
}

hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::~UnresolvedClassPointerTracker()
{
#line 36
    HK_ASSERT(0x15a09060, m_pointers.getNumKeys() == 0);
}

void hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::classPointedBy(hkClass const * klass, hkClass const ** address)
{
    hkClass const * old = *address;
    if (old)
    {
        for (int i = m_pointers.getFirstIndex(const_cast<hkClass *>(old)); i != -1; i = m_pointers.getNextIndex(i))
        {
            if (m_pointers.getValue(i) == address)
            {
                if (klass == old)
                {
                    return;
                }
                m_pointers.removeByIndex(const_cast<hkClass *>(old), i);
                break;
            }
        }
    }
    if (klass)
    {
        m_pointers.insert(const_cast<hkClass *>(klass), address);
    }
    *address = klass;
}

void hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::replaceClassAndRemove(hkClass const * oldClass, hkClass const * newClass)
{
    int index = m_pointers.getFirstIndex(const_cast<hkClass *>(oldClass));
    while (index != -1)
    {
        hkClass const ** ptrOldClass = m_pointers.getValue(index);
#line 76
        HK_ASSERT(0x15a09066, *ptrOldClass == oldClass);
        *ptrOldClass = newClass;
        index = m_pointers.getNextIndex(index);
    }
    m_pointers.removeKey(const_cast<hkClass *>(oldClass));
}

void hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::resolveClasses(ClassMap & classes)
{
    ClassMap::Iterator it = classes.getIterator();
    while (classes.isValid(it))
    {
        replaceClassAndRemove(classes.getKey(it), classes.getValue(it));
        it = classes.getNext(it);
    }
}

int hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::getSize() const
{
    return m_pointers.getNumKeys();
}

hkBindingClassNameRegistry::ClassAllocationsTracker::ClassAllocationsTracker()
{
}

hkBindingClassNameRegistry::ClassAllocationsTracker::~ClassAllocationsTracker()
{
    for (int i = 0; i < m_classes.getSize(); ++i)
    {
        deallocateClass(m_classes[i].allocatedClass, m_classes[i].enums);
    }
}

hkClass * hkBindingClassNameRegistry::ClassAllocationsTracker::restoreClassHierarchy(hkClass const & klass,
    hkBindingClassNameRegistry const * registry, hkStringMap<char const *> const & names, hkStringMap<hkClass *> & restored)
{
    UnresolvedClassPointerTracker unresolved;
    hkClass * allocatedClass = allocateClass(klass, names.getWithDefault(klass.getName(), klass.getName()), unresolved);
    restored.insert(allocatedClass->getName(), allocatedClass);
    if (unresolved.getSize() > 0)
    {
        ClassMap classMap;
        {
            Dummy * it = unresolved.m_pointers.m_indexMap.getIterator();
            while (unresolved.m_pointers.m_indexMap.isValid(it))
            {
                hkClass const * unresolvedClass = static_cast<hkClass const *>(unresolved.m_pointers.m_indexMap.getKey(it));
                char const * className = names.getWithDefault(unresolvedClass->getName(), unresolvedClass->getName());
                hkClass const * resolvedClass = registry->getClassByNameNoRecurse(className);
                if (!resolvedClass)
                {
                    resolvedClass = restored.getWithDefault(className, HK_NULL);
                }
                if (resolvedClass)
                {
                    classMap.insert(unresolvedClass, resolvedClass);
                }
                it = unresolved.m_pointers.m_indexMap.getNext(it);
            }
        }
        unresolved.resolveClasses(classMap);
    }
    if (unresolved.getSize() > 0)
    {
        ClassMap classMap;
        {
            Dummy * it = unresolved.m_pointers.m_indexMap.getIterator();
            while (unresolved.m_pointers.m_indexMap.isValid(it))
            {
                hkClass const * unresolvedClass = static_cast<hkClass const *>(unresolved.m_pointers.m_indexMap.getKey(it));
                hkClass * resolvedClass = restoreClassHierarchy(*unresolvedClass, registry, names, restored);
                classMap.insert(unresolvedClass, resolvedClass);
                it = unresolved.m_pointers.m_indexMap.getNext(it);
            }
        }
        unresolved.resolveClasses(classMap);
    }
    return allocatedClass;
}

hkInternalClassEnum * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateEnums(hkInternalClassEnum const * enums, int count)
{
    if (!enums)
    {
        return HK_NULL;
    }
    hkInternalClassEnum * result = hkAllocate<hkInternalClassEnum>(count, 6);
    hkString::memCpy(result, enums, count * sizeof(hkInternalClassEnum));
    for (int i = 0; i < count; ++i)
    {
        result[i].name = hkString::strDup(result[i].name);
        result[i].attributes = HK_NULL;
        result[i].items = hkAllocate<hkInternalClassEnumItem>(result[i].numItems, 6);
        hkString::memCpy(const_cast<hkInternalClassEnumItem *>(result[i].items), enums[i].items, result[i].numItems * sizeof(hkInternalClassEnumItem));
        for (int j = 0; j < result[i].numItems; ++j)
        {
            const_cast<hkInternalClassEnumItem *>(result[i].items)[j].name = hkString::strDup(result[i].items[j].name);
        }
    }
    return result;
}

hkInternalClassMember * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateMembers(
    hkInternalClassMember const * members, int count, hkInternalClassEnum const * enums,
    hkInternalClassEnum const * newEnums, int numEnums, EnumMap & enumMap, UnresolvedClassPointerTracker & unresolved)
{
    if (!members)
    {
        return HK_NULL;
    }
    hkInternalClassMember * result = hkAllocate<hkInternalClassMember>(count, 6);
    hkString::memCpy(result, members, count * sizeof(hkInternalClassMember));
    hkPointerMap<hkClassEnum const *, hkInternalClassEnum *> copies;
    for (int i = 0; i < count; ++i)
    {
        result[i].name = hkString::strDup(result[i].name);
        result[i].attributes = HK_NULL;
        if (result[i].klass)
        {
            if (result[i].klass->getFlags().allAreSet(hkClass::FLAGS_NOT_SERIALIZABLE))
            {
                result[i].klass = HK_NULL;
            }
            else
            {
                unresolved.classPointedBy(result[i].klass, &result[i].klass);
            }
        }
        else if (result[i].enumeration)
        {
            for (int j = 0; j < numEnums; ++j)
            {
                if (result[i].enumeration == reinterpret_cast<hkClassEnum const *>(enums + j))
                {
                    result[i].enumeration = reinterpret_cast<hkClassEnum const *>(newEnums + j);
                    enumMap.insert(reinterpret_cast<hkInternalClassEnum *>(const_cast<hkClassEnum *>(result[i].enumeration)), 0);
                    break;
                }
            }
            if (!enumMap.hasKey(reinterpret_cast<hkInternalClassEnum *>(const_cast<hkClassEnum *>(result[i].enumeration))))
            {
                hkInternalClassEnum * copy = HK_NULL;
                if (copies.hasKey(result[i].enumeration))
                {
                    copies.get(result[i].enumeration, &copy);
                }
                else
                {
                    copy = allocateEnums(reinterpret_cast<hkInternalClassEnum const *>(result[i].enumeration), 1);
                    enumMap.insert(copy, 1);
                    copies.insert(result[i].enumeration, copy);
                }
                result[i].enumeration = reinterpret_cast<hkClassEnum const *>(copy);
            }
        }
    }
    return result;
}


void * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateDefaults(hkClass const & klass, void * defaults)
{
    if (!defaults)
    {
        return HK_NULL;
    }
    int defaultsSize = 0;
    int * offsets = static_cast<int *>(defaults);
    for (int i = klass.getNumDeclaredMembers() - 1; i >= 0; --i)
    {
        if (offsets[i] != -1)
        {
            hkClassMember const & member = klass.getDeclaredMember(i);
            defaultsSize = offsets[i] + member.getSizeInBytes();
            break;
        }
    }
#line 255
    HK_ASSERT(0x15a09061, defaultsSize > 0);
    char * newDefaults = hkAllocate<char>(defaultsSize, 6);
    hkString::memCpy(newDefaults, defaults, defaultsSize);
    return newDefaults;
}

hkClass * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateClass(hkClass const & klass, char const * name, UnresolvedClassPointerTracker & unresolved)
{
    ClassData * classData = m_classes.expandBy(1);
    classData->allocatedClass = hkAllocate<hkClass>(1, 6);
#line 265
    HK_ASSERT(0x15a09062, classData->allocatedClass);
    if (klass.getParent())
    {
        hkClassAccessor copy(classData->allocatedClass, &hkClassClass);
        unresolved.classPointedBy(klass.getParent(), static_cast<hkClass const **>(copy.member("parent").getAddress()));
    }

    hkClassAccessor accessor(const_cast<hkClass *>(&klass), &hkClassClass);
    char * copiedName = name ? hkString::strDup(name) : hkString::strDup(klass.getName());
    hkClassMemberAccessor::SimpleArray & declaredEnums = accessor.member("declaredEnums").asSimpleArray();
    hkInternalClassEnum * newEnums = allocateEnums(static_cast<hkInternalClassEnum const *>(declaredEnums.m_data), declaredEnums.m_size);
    hkClassMemberAccessor::SimpleArray & memberArray = accessor.member("declaredMembers").asSimpleArray();
    hkInternalClassMember * classMembers = allocateMembers(static_cast<hkInternalClassMember const *>(memberArray.m_data), memberArray.m_size,
        static_cast<hkInternalClassEnum const *>(declaredEnums.m_data), newEnums, declaredEnums.m_size, classData->enums, unresolved);
    void * defaults = allocateDefaults(klass, accessor.member("defaults").asPointer());
    new (classData->allocatedClass) hkClass(copiedName, klass.getParent(), 0, HK_NULL, accessor.member("numImplementedInterfaces").asInt32(),
        reinterpret_cast<hkClassEnum const *>(newEnums), declaredEnums.m_size, reinterpret_cast<hkClassMember const *>(classMembers), memberArray.m_size,
        defaults, HK_NULL, accessor.member("flags").asUint32(), 0);
    return classData->allocatedClass;
}

void hkBindingClassNameRegistry::ClassAllocationsTracker::deallocateEnums(hkInternalClassEnum * enums, int count)
{
    if (count > 0)
    {
#line 298
        HK_ASSERT(0x15a09063, enums);
    }
    for (int i = 0; i < count; ++i)
    {
        hkInternalClassEnum & classEnum = enums[i];
        hkInternalClassEnumItem * classEnumItems = const_cast<hkInternalClassEnumItem *>(classEnum.items);
#line 306
        HK_ASSERT(0x15a09064, classEnumItems);
        for (int j = 0; j < classEnum.numItems; ++j)
        {
            hkDeallocate(const_cast<char *>(classEnumItems[j].name));
        }
        hkDeallocate(classEnumItems);
        hkDeallocate(const_cast<char *>(classEnum.name));
    }
    hkDeallocate(enums);
}

void hkBindingClassNameRegistry::ClassAllocationsTracker::deallocateMembers(hkInternalClassMember * members, int count, EnumMap & enumMap)
{
    if (count > 0)
    {
#line 323
        HK_ASSERT(0x15a09065, members);
    }
    for (int i = 0; i < count; ++i)
    {
        hkInternalClassMember & member = members[i];
        if (member.enumeration)
        {
            hkInternalClassEnum * classEnum = reinterpret_cast<hkInternalClassEnum *>(const_cast<hkClassEnum *>(member.enumeration));
            if (enumMap.hasKey(classEnum) && enumMap.getWithDefault(classEnum, 0))
            {
                deallocateEnums(classEnum, 1);
                enumMap.insert(classEnum, 0);
            }
        }
        hkDeallocate(const_cast<char *>(member.name));
    }
    hkDeallocate(members);
}

void hkBindingClassNameRegistry::ClassAllocationsTracker::deallocateClass(hkClass * klass, EnumMap & enumMap)
{
    hkClassAccessor accessor(klass, &hkClassClass);
    hkClassMemberAccessor::SimpleArray & enums = accessor.member("declaredEnums").asSimpleArray();
    deallocateEnums(static_cast<hkInternalClassEnum *>(enums.m_data), enums.m_size);
    hkClassMemberAccessor::SimpleArray & members = accessor.member("declaredMembers").asSimpleArray();
    deallocateMembers(static_cast<hkInternalClassMember *>(members.m_data), members.m_size, enumMap);
    hkDeallocate(static_cast<char *>(accessor.member("defaults").asPointer()));
    hkDeallocate(accessor.member("name").asCstring());
    hkDeallocate(klass);
}

hkBindingClassNameRegistry::hkBindingClassNameRegistry(hkVersionRegistry::ClassRename const * renames, hkClassNameRegistry const * nextRegistry)
    : hkChainedClassNameRegistry(nextRegistry)
{
    if (renames)
    {
        for (int i = 0; renames[i].oldName; ++i)
        {
            m_newNames.insert(renames[i].oldName, renames[i].newName);
            m_oldNames.insert(renames[i].newName, renames[i].oldName);
        }
    }
}

hkBindingClassNameRegistry::~hkBindingClassNameRegistry()
{
}

hkClass const * hkBindingClassNameRegistry::getClassByNameNoRecurse(char const * name) const
{
    hkClassNameRegistry const * next = m_nextRegistry;
    const_cast<hkBindingClassNameRegistry *>(this)->m_nextRegistry = HK_NULL;
    hkClass const * result = hkChainedClassNameRegistry::getClassByName(name);
    const_cast<hkBindingClassNameRegistry *>(this)->m_nextRegistry = next;
    return result;
}

hkClass const * hkBindingClassNameRegistry::getClassByName(char const * name) const
{
    hkClass const * classFound = getClassByNameNoRecurse(name);
    if (classFound || !m_nextRegistry)
    {
        return classFound;
    }
    char const * newName = getNewName(name);
    classFound = hkChainedClassNameRegistry::getClassByName(newName);
    if (classFound && !classFound->getFlags().allAreSet(hkClass::FLAGS_NOT_SERIALIZABLE))
    {
        hkStringMap<hkClass *> restored;
        m_tracker.restoreClassHierarchy(*classFound, this, m_oldNames, restored);
        computeMemberOffsetsInplace(restored);
        const_cast<hkBindingClassNameRegistry *>(this)->merge(reinterpret_cast<hkStringMap<hkClass const *> const &>(restored));
        return classFound;
    }
    return HK_NULL;
}

void computeMemberOffsetsInplace(hkStringMap<hkClass *> const & classes)
{
    hkStructureLayout layout;
    hkPointerMap<hkClass const *, int> processed;
    hkStringMap<hkClass *>::Iterator it = classes.getIterator();
    while (classes.isValid(it))
    {
        hkClass * klass = classes.getValue(it);
        layout.computeMemberOffsetsInplace(*klass, processed, 1);
        it = classes.getNext(it);
    }
}

char const * hkBindingClassNameRegistry::getNewName(char const * name) const
{
    return m_newNames.getWithDefault(name, name);
}

void hkBindingClassNameRegistry::registerRenames(hkVersionRegistry::ClassRename const * renames)
{
    if (renames)
    {
        for (int i = 0; renames[i].oldName; ++i)
        {
            m_newNames.insert(renames[i].oldName, renames[i].newName);
            m_oldNames.insert(renames[i].newName, renames[i].oldName);
        }
    }
}

void hkBindingClassNameRegistry::registerRenames(hkStringMap<char const *> const & renames)
{
    hkStringMap<char const *>::Iterator it = renames.getIterator();
    // The original map overload never advances the iterator for a nonempty map.
    while (renames.isValid(it))
    {
        char const * oldName = renames.getKey(it);
        char const * newName = renames.getValue(it);
        m_newNames.insert(oldName, newName);
        m_oldNames.insert(newName, oldName);
    }
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Reflection/hkClass.h"

inline void * hkClass::operator new(unsigned int n, void * storage)
{
#line 32
    HK_ASSERT(0x77bb90a1, n == sizeof(hkClass));
    return storage;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkBindingClassNameRegistry::`RTTI Complete Object Locator'; // "??_R4hkBindingClassNameRegistry@@6B@"
// hkBindingClassNameRegistry::`RTTI Class Hierarchy Descriptor'; // "??_R3hkBindingClassNameRegistry@@8"
// hkBindingClassNameRegistry::`RTTI Base Class Array'; // "??_R2hkBindingClassNameRegistry@@8"
// hkBindingClassNameRegistry::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkBindingClassNameRegistry@@8"
// hkChainedClassNameRegistry::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkChainedClassNameRegistry@@8"
// hkChainedClassNameRegistry::`RTTI Class Hierarchy Descriptor'; // "??_R3hkChainedClassNameRegistry@@8"
// hkChainedClassNameRegistry::`RTTI Base Class Array'; // "??_R2hkChainedClassNameRegistry@@8"
// class hkBindingClassNameRegistry::`RTTI Type Descriptor'; // "??_R0?AVhkBindingClassNameRegistry@@@8"
// class hkChainedClassNameRegistry::`RTTI Type Descriptor'; // "??_R0?AVhkChainedClassNameRegistry@@@8"

// public: hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::UnresolvedClassPointerTracker(void);
// public: hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::~UnresolvedClassPointerTracker(void);
// public: void hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::classPointedBy(class hkClass const *, class hkClass const **);
// public: void hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::replaceClassAndRemove(class hkClass const *, class hkClass const *);
// public: void hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::resolveClasses(class hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator> &);
// public: int hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::getSize(void) const;
// public: hkBindingClassNameRegistry::ClassAllocationsTracker::ClassAllocationsTracker(void);
// public: hkBindingClassNameRegistry::ClassAllocationsTracker::~ClassAllocationsTracker(void);
// public: class hkClass * hkBindingClassNameRegistry::ClassAllocationsTracker::restoreClassHierarchy(class hkClass const &, class hkBindingClassNameRegistry const *, class hkStringMap<char const *> const &, class hkStringMap<class hkClass *> &);
// private: struct hkInternalClassEnum * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateEnums(struct hkInternalClassEnum const *, int);
// private: struct hkInternalClassMember * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateMembers(struct hkInternalClassMember const *, int, struct hkInternalClassEnum const *, struct hkInternalClassEnum const *, int, class hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator> &, struct hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker &);
// private: void * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateDefaults(class hkClass const &, void *);
// private: class hkClass * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateClass(class hkClass const &, char const *, struct hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker &);
// private: void hkBindingClassNameRegistry::ClassAllocationsTracker::deallocateEnums(struct hkInternalClassEnum *, int);
// private: void hkBindingClassNameRegistry::ClassAllocationsTracker::deallocateMembers(struct hkInternalClassMember *, int, class hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator> &);
// private: void hkBindingClassNameRegistry::ClassAllocationsTracker::deallocateClass(class hkClass *, class hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator> &);
// public: hkBindingClassNameRegistry::hkBindingClassNameRegistry(struct hkVersionRegistry::ClassRename const *, class hkClassNameRegistry const *);
// public: virtual hkBindingClassNameRegistry::~hkBindingClassNameRegistry(void);
// public: virtual class hkClass const * hkBindingClassNameRegistry::getClassByNameNoRecurse(char const *) const;
// public: virtual class hkClass const * hkBindingClassNameRegistry::getClassByName(char const *) const;
// void computeMemberOffsetsInplace(class hkStringMap<class hkClass *> const &);
// protected: char const * hkBindingClassNameRegistry::getNewName(char const *) const;
// public: virtual void hkBindingClassNameRegistry::registerRenames(struct hkVersionRegistry::ClassRename const *);
// public: virtual void hkBindingClassNameRegistry::registerRenames(class hkStringMap<char const *> const &);
// public: hkSerializeMultiMap<void *, class hkClass const **>::~hkSerializeMultiMap<void *, class hkClass const **>(void);
// public: hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>::~hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>(void);
// merged_84756EE0;
// public: int hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>::insert(struct hkInternalClassEnum *, int);
// public: class hkBool hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>::hasKey(struct hkInternalClassEnum *) const;
// public: int hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>::getWithDefault(struct hkInternalClassEnum *, int) const;
// public: hkSerializeMultiMap<void *, class hkClass const **>::hkSerializeMultiMap<void *, class hkClass const **>(void);
// public: class hkClass const **const & hkSerializeMultiMap<void *, class hkClass const **>::getValue(int) const;
// public: int hkSerializeMultiMap<void *, class hkClass const **>::getNextIndex(int) const;
// public: class Dummy * hkPointerMap<void *, int, struct hkContainerHeapAllocator>::getIterator(void) const;
// public: void * hkPointerMap<void *, int, struct hkContainerHeapAllocator>::getKey(class Dummy *) const;
// public: class Dummy * hkPointerMap<void *, int, struct hkContainerHeapAllocator>::getNext(class Dummy *) const;
// public: class hkBool hkPointerMap<void *, int, struct hkContainerHeapAllocator>::isValid(class Dummy *) const;
// public: hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>::hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>(void);
// public: struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData * hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>::expandBy(int);
// public: class Dummy * hkStringMap<char const *>::getIterator(void) const;
// public: char const * hkStringMap<char const *>::getKey(class Dummy *) const;
// public: char const * hkStringMap<char const *>::getValue(class Dummy *) const;
// public: class hkBool hkStringMap<char const *>::isValid(class Dummy *) const;
// public: class hkClass * hkStringMap<class hkClass *>::getWithDefault(char const *, class hkClass *) const;
// public: class Dummy * hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator>::getIterator(void) const;
// public: class hkClass const * hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator>::getKey(class Dummy *) const;
// public: class hkClass const * hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator>::getValue(class Dummy *) const;
// public: class Dummy * hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator>::getNext(class Dummy *) const;
// public: class hkBool hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator>::isValid(class Dummy *) const;
// public: hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>::hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>(void);
// public: int hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>::insert(class hkClassEnum const *, struct hkInternalClassEnum *);
// public: class hkBool hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>::hasKey(class hkClassEnum const *) const;
// public: enum hkResult hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>::get(class hkClassEnum const *, struct hkInternalClassEnum **) const;
// public: hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>::hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>(void);
// public: struct hkSerializeMultiMap<void *, class hkClass const **>::Value const & hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::operator[](int) const;
// public: hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>::~hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::~hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>(void);
// public: int hkSerializeMultiMap<void *, class hkClass const **>::getFirstIndex(void *) const;
// public: int hkSerializeMultiMap<void *, class hkClass const **>::insert(void *, class hkClass const **const &);
// public: int hkSerializeMultiMap<void *, class hkClass const **>::getNumKeys(void) const;
// public: int hkSerializeMultiMap<void *, class hkClass const **>::removeByIndex(void *, int);
// public: void hkSerializeMultiMap<void *, class hkClass const **>::removeKey(void *);
// public: hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>(void);
// public: struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData & hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::operator[](int);
// public: int hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::getSize(void) const;
// public: struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData * hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::_expandBy(class hkMemoryAllocator &, int);
// public: hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>::~hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::~hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>(void);
// struct hkInternalClassEnum * hkAllocate<struct hkInternalClassEnum>(int, int);
// struct hkInternalClassEnumItem * hkAllocate<struct hkInternalClassEnumItem>(int, int);
// struct hkInternalClassMember * hkAllocate<struct hkInternalClassMember>(int, int);
// class hkClass * hkAllocate<class hkClass>(int, int);
// void hkDeallocate<struct hkInternalClassEnumItem>(struct hkInternalClassEnumItem *);
// void hkDeallocate<struct hkInternalClassEnum>(struct hkInternalClassEnum *);
// void hkDeallocate<struct hkInternalClassMember>(struct hkInternalClassMember *);
// void hkDeallocate<class hkClass>(class hkClass *);
// public: void hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkPointerMap<void *, int, struct hkContainerHeapAllocator>::remove(class Dummy *);
// public: int hkPointerMap<void *, int, struct hkContainerHeapAllocator>::getSize(void) const;
// public: void hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: struct hkSerializeMultiMap<void *, class hkClass const **>::Value & hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::operator[](int);
// public: void hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::_clearAndDeallocate(class hkMemoryAllocator &);
// protected: int hkSerializeMultiMap<void *, class hkClass const **>::getFreeIndex(void);
// public: void hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::construct<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>(struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData *, int, struct hkTraitBool<0>);
// public: hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData::ClassData(void);
// public: hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>::hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>(void);
// public: struct hkSerializeMultiMap<void *, class hkClass const **>::Value & hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>::expandOne(void);
// public: int hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::getSize(void) const;
// public: int hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::getCapacity(void) const;
// public: void hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::clear(void);
// public: struct hkSerializeMultiMap<void *, class hkClass const **>::Value & hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::_expandOne(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::getCapacity(void) const;
// public: void hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>(struct hkSerializeMultiMap<void *, class hkClass const **>::Value *, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::construct<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>(struct hkSerializeMultiMap<void *, class hkClass const **>::Value *, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::destruct<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>(struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData *, int, struct hkTraitBool<0>);
// public: void * hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData::`scalar deleting destructor'(unsigned int);
// public: hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData::~ClassData(void);
// public: hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>::~hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>(void);
// public: static void * hkClass::operator new(unsigned int, void *);

//public: hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::UnresolvedClassPointerTracker(void)
//{
//    mangled_ppc("??0UnresolvedClassPointerTracker@ClassAllocationsTracker@hkBindingClassNameRegistry@@QAA@XZ");
//};

//public: hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::~UnresolvedClassPointerTracker(void)
//{
//    mangled_ppc("??1UnresolvedClassPointerTracker@ClassAllocationsTracker@hkBindingClassNameRegistry@@QAA@XZ");
//};

//public: void hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::classPointedBy(class hkClass const *, class hkClass const **)
//{
//    mangled_ppc("?classPointedBy@UnresolvedClassPointerTracker@ClassAllocationsTracker@hkBindingClassNameRegistry@@QAAXPBVhkClass@@PAPBV4@@Z");
//};

//public: void hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::replaceClassAndRemove(class hkClass const *, class hkClass const *)
//{
//    mangled_ppc("?replaceClassAndRemove@UnresolvedClassPointerTracker@ClassAllocationsTracker@hkBindingClassNameRegistry@@QAAXPBVhkClass@@0@Z");
//};

//public: void hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::resolveClasses(class hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?resolveClasses@UnresolvedClassPointerTracker@ClassAllocationsTracker@hkBindingClassNameRegistry@@QAAXAAV?$hkPointerMap@PBVhkClass@@PBV1@UhkContainerHeapAllocator@@@@@Z");
//};

//public: int hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker::getSize(void) const
//{
//    mangled_ppc("?getSize@UnresolvedClassPointerTracker@ClassAllocationsTracker@hkBindingClassNameRegistry@@QBAHXZ");
//};

//public: hkBindingClassNameRegistry::ClassAllocationsTracker::ClassAllocationsTracker(void)
//{
//    mangled_ppc("??0ClassAllocationsTracker@hkBindingClassNameRegistry@@QAA@XZ");
//};

//public: hkBindingClassNameRegistry::ClassAllocationsTracker::~ClassAllocationsTracker(void)
//{
//    mangled_ppc("??1ClassAllocationsTracker@hkBindingClassNameRegistry@@QAA@XZ");
//};

//public: class hkClass * hkBindingClassNameRegistry::ClassAllocationsTracker::restoreClassHierarchy(class hkClass const &, class hkBindingClassNameRegistry const *, class hkStringMap<char const *> const &, class hkStringMap<class hkClass *> &)
//{
//    mangled_ppc("?restoreClassHierarchy@ClassAllocationsTracker@hkBindingClassNameRegistry@@QAAPAVhkClass@@ABV3@PBV2@ABV?$hkStringMap@PBD@@AAV?$hkStringMap@PAVhkClass@@@@@Z");
//};

//private: struct hkInternalClassEnum * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateEnums(struct hkInternalClassEnum const *, int)
//{
//    mangled_ppc("?allocateEnums@ClassAllocationsTracker@hkBindingClassNameRegistry@@AAAPAUhkInternalClassEnum@@PBU3@H@Z");
//};

//private: struct hkInternalClassMember * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateMembers(struct hkInternalClassMember const *, int, struct hkInternalClassEnum const *, struct hkInternalClassEnum const *, int, class hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator> &, struct hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker &)
//{
//    mangled_ppc("?allocateMembers@ClassAllocationsTracker@hkBindingClassNameRegistry@@AAAPAUhkInternalClassMember@@PBU3@HPBUhkInternalClassEnum@@1HAAV?$hkPointerMap@PAUhkInternalClassEnum@@HUhkContainerHeapAllocator@@@@AAUUnresolvedClassPointerTracker@12@@Z");
//};

//private: void * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateDefaults(class hkClass const &, void *)
//{
//    mangled_ppc("?allocateDefaults@ClassAllocationsTracker@hkBindingClassNameRegistry@@AAAPAXABVhkClass@@PAX@Z");
//};

//private: class hkClass * hkBindingClassNameRegistry::ClassAllocationsTracker::allocateClass(class hkClass const &, char const *, struct hkBindingClassNameRegistry::ClassAllocationsTracker::UnresolvedClassPointerTracker &)
//{
//    mangled_ppc("?allocateClass@ClassAllocationsTracker@hkBindingClassNameRegistry@@AAAPAVhkClass@@ABV3@PBDAAUUnresolvedClassPointerTracker@12@@Z");
//};

//private: void hkBindingClassNameRegistry::ClassAllocationsTracker::deallocateEnums(struct hkInternalClassEnum *, int)
//{
//    mangled_ppc("?deallocateEnums@ClassAllocationsTracker@hkBindingClassNameRegistry@@AAAXPAUhkInternalClassEnum@@H@Z");
//};

//private: void hkBindingClassNameRegistry::ClassAllocationsTracker::deallocateMembers(struct hkInternalClassMember *, int, class hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?deallocateMembers@ClassAllocationsTracker@hkBindingClassNameRegistry@@AAAXPAUhkInternalClassMember@@HAAV?$hkPointerMap@PAUhkInternalClassEnum@@HUhkContainerHeapAllocator@@@@@Z");
//};

//private: void hkBindingClassNameRegistry::ClassAllocationsTracker::deallocateClass(class hkClass *, class hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?deallocateClass@ClassAllocationsTracker@hkBindingClassNameRegistry@@AAAXPAVhkClass@@AAV?$hkPointerMap@PAUhkInternalClassEnum@@HUhkContainerHeapAllocator@@@@@Z");
//};

//public: hkBindingClassNameRegistry::hkBindingClassNameRegistry(struct hkVersionRegistry::ClassRename const *, class hkClassNameRegistry const *)
//{
//    mangled_ppc("??0hkBindingClassNameRegistry@@QAA@PBUClassRename@hkVersionRegistry@@PBVhkClassNameRegistry@@@Z");
//};

//public: virtual hkBindingClassNameRegistry::~hkBindingClassNameRegistry(void)
//{
//    mangled_ppc("??1hkBindingClassNameRegistry@@UAA@XZ");
//};

//public: virtual class hkClass const * hkBindingClassNameRegistry::getClassByNameNoRecurse(char const *) const
//{
//    mangled_ppc("?getClassByNameNoRecurse@hkBindingClassNameRegistry@@UBAPBVhkClass@@PBD@Z");
//};

//public: virtual class hkClass const * hkBindingClassNameRegistry::getClassByName(char const *) const
//{
//    mangled_ppc("?getClassByName@hkBindingClassNameRegistry@@UBAPBVhkClass@@PBD@Z");
//};

//void computeMemberOffsetsInplace(class hkStringMap<class hkClass *> const &)
//{
//    mangled_ppc("?computeMemberOffsetsInplace@@YAXABV?$hkStringMap@PAVhkClass@@@@@Z");
//};

//protected: char const * hkBindingClassNameRegistry::getNewName(char const *) const
//{
//    mangled_ppc("?getNewName@hkBindingClassNameRegistry@@IBAPBDPBD@Z");
//};

//public: virtual void hkBindingClassNameRegistry::registerRenames(struct hkVersionRegistry::ClassRename const *)
//{
//    mangled_ppc("?registerRenames@hkBindingClassNameRegistry@@UAAXPBUClassRename@hkVersionRegistry@@@Z");
//};

//public: virtual void hkBindingClassNameRegistry::registerRenames(class hkStringMap<char const *> const &)
//{
//    mangled_ppc("?registerRenames@hkBindingClassNameRegistry@@UAAXABV?$hkStringMap@PBD@@@Z");
//};

//public: hkSerializeMultiMap<void *, class hkClass const **>::~hkSerializeMultiMap<void *, class hkClass const **>(void)
//{
//    mangled_ppc("??1?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@QAA@XZ");
//};

//public: hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>::~hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkPointerMap@PBVhkClassEnum@@PAUhkInternalClassEnum@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//merged_84756EE0
//{
//    mangled_ppc("merged_84756EE0");
//};

//public: int hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>::insert(struct hkInternalClassEnum *, int)
//{
//    mangled_ppc("?insert@?$hkPointerMap@PAUhkInternalClassEnum@@HUhkContainerHeapAllocator@@@@QAAHPAUhkInternalClassEnum@@H@Z");
//};

//public: class hkBool hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>::hasKey(struct hkInternalClassEnum *) const
//{
//    mangled_ppc("?hasKey@?$hkPointerMap@PAUhkInternalClassEnum@@HUhkContainerHeapAllocator@@@@QBA?AVhkBool@@PAUhkInternalClassEnum@@@Z");
//};

//public: int hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>::getWithDefault(struct hkInternalClassEnum *, int) const
//{
//    mangled_ppc("?getWithDefault@?$hkPointerMap@PAUhkInternalClassEnum@@HUhkContainerHeapAllocator@@@@QBAHPAUhkInternalClassEnum@@H@Z");
//};

//public: hkSerializeMultiMap<void *, class hkClass const **>::hkSerializeMultiMap<void *, class hkClass const **>(void)
//{
//    mangled_ppc("??0?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@QAA@XZ");
//};

//public: class hkClass const **const & hkSerializeMultiMap<void *, class hkClass const **>::getValue(int) const
//{
//    mangled_ppc("?getValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@QBAABQAPBVhkClass@@H@Z");
//};

//public: int hkSerializeMultiMap<void *, class hkClass const **>::getNextIndex(int) const
//{
//    mangled_ppc("?getNextIndex@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@QBAHH@Z");
//};

//public: class Dummy * hkPointerMap<void *, int, struct hkContainerHeapAllocator>::getIterator(void) const
//{
//    mangled_ppc("?getIterator@?$hkPointerMap@PAXHUhkContainerHeapAllocator@@@@QBAPAVDummy@@XZ");
//};

//public: void * hkPointerMap<void *, int, struct hkContainerHeapAllocator>::getKey(class Dummy *) const
//{
//    mangled_ppc("?getKey@?$hkPointerMap@PAXHUhkContainerHeapAllocator@@@@QBAPAXPAVDummy@@@Z");
//};

//public: class Dummy * hkPointerMap<void *, int, struct hkContainerHeapAllocator>::getNext(class Dummy *) const
//{
//    mangled_ppc("?getNext@?$hkPointerMap@PAXHUhkContainerHeapAllocator@@@@QBAPAVDummy@@PAV2@@Z");
//};

//public: class hkBool hkPointerMap<void *, int, struct hkContainerHeapAllocator>::isValid(class Dummy *) const
//{
//    mangled_ppc("?isValid@?$hkPointerMap@PAXHUhkContainerHeapAllocator@@@@QBA?AVhkBool@@PAVDummy@@@Z");
//};

//public: hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>::hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData * hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>::expandBy(int)
//{
//    mangled_ppc("?expandBy@?$hkArray@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@UhkContainerHeapAllocator@@@@QAAPAUClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@H@Z");
//};

//public: class Dummy * hkStringMap<char const *>::getIterator(void) const
//{
//    mangled_ppc("?getIterator@?$hkStringMap@PBD@@QBAPAVDummy@@XZ");
//};

//public: char const * hkStringMap<char const *>::getKey(class Dummy *) const
//{
//    mangled_ppc("?getKey@?$hkStringMap@PBD@@QBAPBDPAVDummy@@@Z");
//};

//public: char const * hkStringMap<char const *>::getValue(class Dummy *) const
//{
//    mangled_ppc("?getValue@?$hkStringMap@PBD@@QBAPBDPAVDummy@@@Z");
//};

//public: class hkBool hkStringMap<char const *>::isValid(class Dummy *) const
//{
//    mangled_ppc("?isValid@?$hkStringMap@PBD@@QBA?AVhkBool@@PAVDummy@@@Z");
//};

//public: class hkClass * hkStringMap<class hkClass *>::getWithDefault(char const *, class hkClass *) const
//{
//    mangled_ppc("?getWithDefault@?$hkStringMap@PAVhkClass@@@@QBAPAVhkClass@@PBDPAV2@@Z");
//};

//public: class Dummy * hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator>::getIterator(void) const
//{
//    mangled_ppc("?getIterator@?$hkPointerMap@PBVhkClass@@PBV1@UhkContainerHeapAllocator@@@@QBAPAVDummy@@XZ");
//};

//public: class hkClass const * hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator>::getKey(class Dummy *) const
//{
//    mangled_ppc("?getKey@?$hkPointerMap@PBVhkClass@@PBV1@UhkContainerHeapAllocator@@@@QBAPBVhkClass@@PAVDummy@@@Z");
//};

//public: class hkClass const * hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator>::getValue(class Dummy *) const
//{
//    mangled_ppc("?getValue@?$hkPointerMap@PBVhkClass@@PBV1@UhkContainerHeapAllocator@@@@QBAPBVhkClass@@PAVDummy@@@Z");
//};

//public: class Dummy * hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator>::getNext(class Dummy *) const
//{
//    mangled_ppc("?getNext@?$hkPointerMap@PBVhkClass@@PBV1@UhkContainerHeapAllocator@@@@QBAPAVDummy@@PAV2@@Z");
//};

//public: class hkBool hkPointerMap<class hkClass const *, class hkClass const *, struct hkContainerHeapAllocator>::isValid(class Dummy *) const
//{
//    mangled_ppc("?isValid@?$hkPointerMap@PBVhkClass@@PBV1@UhkContainerHeapAllocator@@@@QBA?AVhkBool@@PAVDummy@@@Z");
//};

//public: hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>::hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkPointerMap@PBVhkClassEnum@@PAUhkInternalClassEnum@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: int hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>::insert(class hkClassEnum const *, struct hkInternalClassEnum *)
//{
//    mangled_ppc("?insert@?$hkPointerMap@PBVhkClassEnum@@PAUhkInternalClassEnum@@UhkContainerHeapAllocator@@@@QAAHPBVhkClassEnum@@PAUhkInternalClassEnum@@@Z");
//};

//public: class hkBool hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>::hasKey(class hkClassEnum const *) const
//{
//    mangled_ppc("?hasKey@?$hkPointerMap@PBVhkClassEnum@@PAUhkInternalClassEnum@@UhkContainerHeapAllocator@@@@QBA?AVhkBool@@PBVhkClassEnum@@@Z");
//};

//public: enum hkResult hkPointerMap<class hkClassEnum const *, struct hkInternalClassEnum *, struct hkContainerHeapAllocator>::get(class hkClassEnum const *, struct hkInternalClassEnum **) const
//{
//    mangled_ppc("?get@?$hkPointerMap@PBVhkClassEnum@@PAUhkInternalClassEnum@@UhkContainerHeapAllocator@@@@QBA?AW4hkResult@@PBVhkClassEnum@@PAPAUhkInternalClassEnum@@@Z");
//};

//public: hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>::hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@@@QAA@XZ");
//};

//public: struct hkSerializeMultiMap<void *, class hkClass const **>::Value const & hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@@@QBAABUValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@H@Z");
//};

//public: hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>::~hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::~hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@@@QAA@XZ");
//};

//public: int hkSerializeMultiMap<void *, class hkClass const **>::getFirstIndex(void *) const
//{
//    mangled_ppc("?getFirstIndex@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@QBAHPAX@Z");
//};

//public: int hkSerializeMultiMap<void *, class hkClass const **>::insert(void *, class hkClass const **const &)
//{
//    mangled_ppc("?insert@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@QAAHPAXABQAPBVhkClass@@@Z");
//};

//public: int hkSerializeMultiMap<void *, class hkClass const **>::getNumKeys(void) const
//{
//    mangled_ppc("?getNumKeys@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@QBAHXZ");
//};

//public: int hkSerializeMultiMap<void *, class hkClass const **>::removeByIndex(void *, int)
//{
//    mangled_ppc("?removeByIndex@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@QAAHPAXH@Z");
//};

//public: void hkSerializeMultiMap<void *, class hkClass const **>::removeKey(void *)
//{
//    mangled_ppc("?removeKey@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@QAAXPAX@Z");
//};

//public: hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@@@QAA@XZ");
//};

//public: struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData & hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@@@QAAAAUClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@H@Z");
//};

//public: int hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@@@QBAHXZ");
//};

//public: struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData * hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::_expandBy(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_expandBy@?$hkArrayBase@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@@@QAAPAUClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@AAVhkMemoryAllocator@@H@Z");
//};

//public: hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>::~hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::~hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@@@QAA@XZ");
//};

//struct hkInternalClassEnum * hkAllocate<struct hkInternalClassEnum>(int, int)
//{
//    mangled_ppc("??$hkAllocate@UhkInternalClassEnum@@@@YAPAUhkInternalClassEnum@@HH@Z");
//};

//struct hkInternalClassEnumItem * hkAllocate<struct hkInternalClassEnumItem>(int, int)
//{
//    mangled_ppc("??$hkAllocate@UhkInternalClassEnumItem@@@@YAPAUhkInternalClassEnumItem@@HH@Z");
//};

//struct hkInternalClassMember * hkAllocate<struct hkInternalClassMember>(int, int)
//{
//    mangled_ppc("??$hkAllocate@UhkInternalClassMember@@@@YAPAUhkInternalClassMember@@HH@Z");
//};

//class hkClass * hkAllocate<class hkClass>(int, int)
//{
//    mangled_ppc("??$hkAllocate@VhkClass@@@@YAPAVhkClass@@HH@Z");
//};

//void hkDeallocate<struct hkInternalClassEnumItem>(struct hkInternalClassEnumItem *)
//{
//    mangled_ppc("??$hkDeallocate@UhkInternalClassEnumItem@@@@YAXPAUhkInternalClassEnumItem@@@Z");
//};

//void hkDeallocate<struct hkInternalClassEnum>(struct hkInternalClassEnum *)
//{
//    mangled_ppc("??$hkDeallocate@UhkInternalClassEnum@@@@YAXPAUhkInternalClassEnum@@@Z");
//};

//void hkDeallocate<struct hkInternalClassMember>(struct hkInternalClassMember *)
//{
//    mangled_ppc("??$hkDeallocate@UhkInternalClassMember@@@@YAXPAUhkInternalClassMember@@@Z");
//};

//void hkDeallocate<class hkClass>(class hkClass *)
//{
//    mangled_ppc("??$hkDeallocate@VhkClass@@@@YAXPAVhkClass@@@Z");
//};

//public: void hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkPointerMap<void *, int, struct hkContainerHeapAllocator>::remove(class Dummy *)
//{
//    mangled_ppc("?remove@?$hkPointerMap@PAXHUhkContainerHeapAllocator@@@@QAAXPAVDummy@@@Z");
//};

//public: int hkPointerMap<void *, int, struct hkContainerHeapAllocator>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkPointerMap@PAXHUhkContainerHeapAllocator@@@@QBAHXZ");
//};

//public: void hkArray<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: struct hkSerializeMultiMap<void *, class hkClass const **>::Value & hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@@@QAAAAUValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@H@Z");
//};

//public: void hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//protected: int hkSerializeMultiMap<void *, class hkClass const **>::getFreeIndex(void)
//{
//    mangled_ppc("?getFreeIndex@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@IAAHXZ");
//};

//public: void hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::construct<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>(struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@@hkArrayUtil@@SAXPAUClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData::ClassData(void)
//{
//    mangled_ppc("??0ClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@QAA@XZ");
//};

//public: hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>::hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkPointerMap@PAUhkInternalClassEnum@@HUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: struct hkSerializeMultiMap<void *, class hkClass const **>::Value & hkArray<struct hkSerializeMultiMap<void *, class hkClass const **>::Value, struct hkContainerHeapAllocator>::expandOne(void)
//{
//    mangled_ppc("?expandOne@?$hkArray@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@UhkContainerHeapAllocator@@@@QAAAAUValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@XZ");
//};

//public: int hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@@@QBAHXZ");
//};

//public: int hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@@@QAAXXZ");
//};

//public: struct hkSerializeMultiMap<void *, class hkClass const **>::Value & hkArrayBase<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@@@QAAAAUValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@AAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>(struct hkSerializeMultiMap<void *, class hkClass const **>::Value *, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@@hkArrayUtil@@SAXPAUValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkSerializeMultiMap<void *, class hkClass const **>::Value>(struct hkSerializeMultiMap<void *, class hkClass const **>::Value *, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$construct@UValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@@hkArrayUtil@@SAXPAUValue@?$hkSerializeMultiMap@PAXPAPBVhkClass@@@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData>(struct hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@@hkArrayUtil@@SAXPAUClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void * hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@QAAPAXI@Z");
//};

//public: hkBindingClassNameRegistry::ClassAllocationsTracker::ClassData::~ClassData(void)
//{
//    mangled_ppc("??1ClassData@ClassAllocationsTracker@hkBindingClassNameRegistry@@QAA@XZ");
//};

//public: hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>::~hkPointerMap<struct hkInternalClassEnum *, int, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkPointerMap@PAUhkInternalClassEnum@@HUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: static void * hkClass::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkClass@@SAPAXIPAX@Z");
//};


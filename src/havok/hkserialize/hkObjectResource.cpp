/* ---------- headers */

#include "havok\hkserialize\hkObjectResource.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Resource\\hkObjectResource.cpp"

static bool baseOrSameClass(char const * typeName, char const * topLevelClassName, hkClassNameRegistry const * classReg)
{
#line 15
    HK_ASSERT(0x53ad1bc5, typeName && topLevelClassName);
    HK_ASSERT(0x58b56f4e, classReg);
    hkClass const * topLevelClass = classReg->getClassByName(topLevelClassName);
    HK_ASSERT2(0x720938bc, topLevelClass, "The class " << topLevelClassName << " is not registered.");
    hkClass const * baseClass = classReg->getClassByName(typeName);
    HK_ASSERT(0x11efc014, baseClass);
    return baseClass->isSuperClass(*topLevelClass);
}

hkObjectResource::hkObjectResource(hkVariant const & v)
    : m_contents(v)
    , m_classRegistry(hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry())
    , m_typeRegistry(hkSingleton<hkBuiltinTypeRegistry>::getInstance().getLoadedObjectRegistry())
{
#line 29
    HK_ASSERT(0x36e7deb0, v.m_class && v.m_object);
}

hkObjectResource::~hkObjectResource()
{
    if (hkReferencedObjectClass.isSuperClass(*m_contents.m_class))
    {
        static_cast<hkReferencedObject *>(m_contents.m_object)->removeReference();
    }
    else
    {
        if (m_typeRegistry)
        {
            m_typeRegistry->cleanupLoadedObject(m_contents.m_object, m_contents.m_class->getName());
        }
        hkMemHeapBlockFree(m_contents.m_object, m_contents.m_class->getObjectSize());
    }
}

void hkObjectResource::setClassNameRegistry(hkClassNameRegistry const * registry)
{
    m_classRegistry = registry;
}

void hkObjectResource::setTypeInfoRegistry(hkTypeInfoRegistry const * registry)
{
    m_typeRegistry = registry;
}

char const * hkObjectResource::getName() const
{
    // A standalone object has no packfile name.
    return HK_NULL;
}

void hkObjectResource::getImportsExports(hkArray<Import> &, hkArray<Export> &) const
{
    // The standalone object contributes no external links to either list.
}

void * hkObjectResource::getContentsPointer(char const * typeName, hkTypeInfoRegistry const *) const
{
    if (!typeName || baseOrSameClass(typeName, m_contents.m_class->getName(), m_classRegistry))
    {
        return m_contents.m_object;
    }
    else
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "Requested '" << typeName << "', but packfile data contains '" << m_contents.m_class->getName() << "'.";
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0x599a0b9c, buf, __FILE_HAVOK__, 77);
    }
    return HK_NULL;
}

char const * hkObjectResource::getContentsTypeName() const
{
    return m_contents.m_class->getName();
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkObjectResource::`RTTI Complete Object Locator'; // "??_R4hkObjectResource@@6B@"
// hkObjectResource::`RTTI Class Hierarchy Descriptor'; // "??_R3hkObjectResource@@8"
// hkObjectResource::`RTTI Base Class Array'; // "??_R2hkObjectResource@@8"
// hkObjectResource::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkObjectResource@@8"
// class hkObjectResource::`RTTI Type Descriptor'; // "??_R0?AVhkObjectResource@@@8"

// public: hkObjectResource::hkObjectResource(struct hkVariant const &);
// public: virtual hkObjectResource::~hkObjectResource(void);
// public: void hkObjectResource::setClassNameRegistry(class hkClassNameRegistry const *);
// public: void hkObjectResource::setTypeInfoRegistry(class hkTypeInfoRegistry const *);
// public: virtual char const * hkObjectResource::getName(void) const;
// public: virtual void hkObjectResource::getImportsExports(class hkArray<struct hkResource::Import, struct hkContainerHeapAllocator> &, class hkArray<struct hkResource::Export, struct hkContainerHeapAllocator> &) const;
// public: virtual void * hkObjectResource::getContentsPointer(char const *, class hkTypeInfoRegistry const *) const;
// bool baseOrSameClass(char const *, char const *, class hkClassNameRegistry const *);
// public: virtual char const * hkObjectResource::getContentsTypeName(void) const;
// merged_84765D68;
// public: hkRefPtr<class hkTypeInfoRegistry const>::hkRefPtr<class hkTypeInfoRegistry const>(class hkTypeInfoRegistry const *);
// public: hkRefPtr<class hkTypeInfoRegistry const>::~hkRefPtr<class hkTypeInfoRegistry const>(void);
// public: void hkRefPtr<class hkTypeInfoRegistry const>::operator=(class hkTypeInfoRegistry const *);
// public: class hkTypeInfoRegistry const * hkRefPtr<class hkTypeInfoRegistry const>::operator->(void) const;
// public: class hkTypeInfoRegistry const * hkRefPtr<class hkTypeInfoRegistry const>::operator class hkTypeInfoRegistry const *(void) const;
// void hkMemHeapBlockFree<void>(void *, int);
// public: class hkTypeInfoRegistry const * hkRefPtr<class hkTypeInfoRegistry const>::val(void) const;

//public: hkObjectResource::hkObjectResource(struct hkVariant const &)
//{
//    mangled_ppc("??0hkObjectResource@@QAA@ABUhkVariant@@@Z");
//};

//public: virtual hkObjectResource::~hkObjectResource(void)
//{
//    mangled_ppc("??1hkObjectResource@@UAA@XZ");
//};

//public: void hkObjectResource::setClassNameRegistry(class hkClassNameRegistry const *)
//{
//    mangled_ppc("?setClassNameRegistry@hkObjectResource@@QAAXPBVhkClassNameRegistry@@@Z");
//};

//public: void hkObjectResource::setTypeInfoRegistry(class hkTypeInfoRegistry const *)
//{
//    mangled_ppc("?setTypeInfoRegistry@hkObjectResource@@QAAXPBVhkTypeInfoRegistry@@@Z");
//};

//public: virtual char const * hkObjectResource::getName(void) const
//{
//    mangled_ppc("?getName@hkObjectResource@@UBAPBDXZ");
//};

//public: virtual void hkObjectResource::getImportsExports(class hkArray<struct hkResource::Import, struct hkContainerHeapAllocator> &, class hkArray<struct hkResource::Export, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?getImportsExports@hkObjectResource@@UBAXAAV?$hkArray@UImport@hkResource@@UhkContainerHeapAllocator@@@@AAV?$hkArray@UExport@hkResource@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void * hkObjectResource::getContentsPointer(char const *, class hkTypeInfoRegistry const *) const
//{
//    mangled_ppc("?getContentsPointer@hkObjectResource@@UBAPAXPBDPBVhkTypeInfoRegistry@@@Z");
//};

//bool baseOrSameClass(char const *, char const *, class hkClassNameRegistry const *)
//{
//    mangled_ppc("?baseOrSameClass@@YA_NPBD0PBVhkClassNameRegistry@@@Z");
//};

//public: virtual char const * hkObjectResource::getContentsTypeName(void) const
//{
//    mangled_ppc("?getContentsTypeName@hkObjectResource@@UBAPBDXZ");
//};

//merged_84765D68
//{
//    mangled_ppc("merged_84765D68");
//};

//public: hkRefPtr<class hkTypeInfoRegistry const>::hkRefPtr<class hkTypeInfoRegistry const>(class hkTypeInfoRegistry const *)
//{
//    mangled_ppc("??0?$hkRefPtr@$$CBVhkTypeInfoRegistry@@@@QAA@PBVhkTypeInfoRegistry@@@Z");
//};

//public: hkRefPtr<class hkTypeInfoRegistry const>::~hkRefPtr<class hkTypeInfoRegistry const>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@$$CBVhkTypeInfoRegistry@@@@QAA@XZ");
//};

//public: void hkRefPtr<class hkTypeInfoRegistry const>::operator=(class hkTypeInfoRegistry const *)
//{
//    mangled_ppc("??4?$hkRefPtr@$$CBVhkTypeInfoRegistry@@@@QAAXPBVhkTypeInfoRegistry@@@Z");
//};

//public: class hkTypeInfoRegistry const * hkRefPtr<class hkTypeInfoRegistry const>::operator->(void) const
//{
//    mangled_ppc("??C?$hkRefPtr@$$CBVhkTypeInfoRegistry@@@@QBAPBVhkTypeInfoRegistry@@XZ");
//};

//public: class hkTypeInfoRegistry const * hkRefPtr<class hkTypeInfoRegistry const>::operator class hkTypeInfoRegistry const *(void) const
//{
//    mangled_ppc("??B?$hkRefPtr@$$CBVhkTypeInfoRegistry@@@@QBAPBVhkTypeInfoRegistry@@XZ");
//};

//void hkMemHeapBlockFree<void>(void *, int)
//{
//    mangled_ppc("??$hkMemHeapBlockFree@X@@YAXPAXH@Z");
//};

//public: class hkTypeInfoRegistry const * hkRefPtr<class hkTypeInfoRegistry const>::val(void) const
//{
//    mangled_ppc("?val@?$hkRefPtr@$$CBVhkTypeInfoRegistry@@@@QBAPBVhkTypeInfoRegistry@@XZ");
//};


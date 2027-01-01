/* ---------- headers */

#include "havok\hkserialize\hkChainedClassNameRegistry.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkChainedClassNameRegistry::hkChainedClassNameRegistry(hkClassNameRegistry const * nextRegistry)
    : m_nextRegistry(nextRegistry)
{
    if (m_nextRegistry)
    {
        m_nextRegistry->addReference();
    }
}

hkChainedClassNameRegistry::~hkChainedClassNameRegistry()
{
    if (m_nextRegistry)
    {
        m_nextRegistry->removeReferenceLockUnchecked();
    }
}

void hkChainedClassNameRegistry::setNextRegistry(hkClassNameRegistry const * nextRegistry)
{
    if (nextRegistry)
    {
        nextRegistry->addReference();
    }
    if (m_nextRegistry)
    {
        m_nextRegistry->removeReference();
    }
    m_nextRegistry = nextRegistry;
}

hkClass const * hkChainedClassNameRegistry::getClassByName(char const * name) const
{
    hkClass const * klass = hkDynamicClassNameRegistry::getClassByName(name);
    if (klass)
    {
        return klass;
    }
    return m_nextRegistry ? m_nextRegistry->getClassByName(name) : HK_NULL;
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkChainedClassNameRegistry::`RTTI Complete Object Locator'; // "??_R4hkChainedClassNameRegistry@@6B@"

// public: hkChainedClassNameRegistry::hkChainedClassNameRegistry(class hkClassNameRegistry const *);
// public: virtual hkChainedClassNameRegistry::~hkChainedClassNameRegistry(void);
// public: void hkChainedClassNameRegistry::setNextRegistry(class hkClassNameRegistry const *);
// public: virtual class hkClass const * hkChainedClassNameRegistry::getClassByName(char const *) const;
// merged_8475F818;

//public: hkChainedClassNameRegistry::hkChainedClassNameRegistry(class hkClassNameRegistry const *)
//{
//    mangled_ppc("??0hkChainedClassNameRegistry@@QAA@PBVhkClassNameRegistry@@@Z");
//};

//public: virtual hkChainedClassNameRegistry::~hkChainedClassNameRegistry(void)
//{
//    mangled_ppc("??1hkChainedClassNameRegistry@@UAA@XZ");
//};

//public: void hkChainedClassNameRegistry::setNextRegistry(class hkClassNameRegistry const *)
//{
//    mangled_ppc("?setNextRegistry@hkChainedClassNameRegistry@@QAAXPBVhkClassNameRegistry@@@Z");
//};

//public: virtual class hkClass const * hkChainedClassNameRegistry::getClassByName(char const *) const
//{
//    mangled_ppc("?getClassByName@hkChainedClassNameRegistry@@UBAPBVhkClass@@PBD@Z");
//};

//merged_8475F818
//{
//    mangled_ppc("merged_8475F818");
//};


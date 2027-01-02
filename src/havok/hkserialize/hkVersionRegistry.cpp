/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkserialize\hkVersionRegistry.h"

#include "havok/hkbase/hkClassClass.h"
#include "havok/hkbase/hkClassEnumClass.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkSingletonInline.h"
#include "havok/hkserialize/hkBindingClassNameRegistry.h"
#include "havok/hkserialize/hkBuiltinTypeRegistry.h"
#include "havok/hkserialize/hkRenamedClassNameRegistry.h"
#include "havok/hkserialize/hkStaticClassNameRegistry.h"
#include "havok/hkserialize/hkVersionUtil.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Version\\hkVersionRegistry.cpp"

/* ---------- definitions */

/* ---------- prototypes */

hkReferencedObject * hkVersionRegistrycreate();
int strEqual(char const * s1, char const * s2);
hkStaticClassNameRegistry const * getStaticClassRegistry(char const * versionString, hkArray<hkStaticClassNameRegistry const *> & staticRegistries);

template<typename T>
int getNumElements(T ** elements)
{
    int count = 0;
    while (*elements != HK_NULL)
    {
        ++count;
        ++elements;
    }
    return count;
}

/* ---------- globals */

template<> hkVersionRegistry * hkSingleton<hkVersionRegistry>::s_instance = HK_NULL;

static hkSingletonInitNode hkSingletonRegisterhkVersionRegistry(
    "hkVersionRegistry", hkVersionRegistrycreate, reinterpret_cast<void **>(&hkSingleton<hkVersionRegistry>::s_instance));

/* ---------- public code */

hkResult ValidatedClassNameRegistry::processClass(hkDynamicClassNameRegistry & classRegistry, hkClass const & classToProcess, void * userData)
{
    if (strEqual(classToProcess.getName(), hkClassClass.getName()) ||
        strEqual(classToProcess.getName(), hkClassEnumClass.getName()))
    {
        return HK_SUCCESS;
    }

    if (classRegistry.getClassByName(classToProcess.getName()) == HK_NULL)
    {
        classRegistry.registerClass(&classToProcess, HK_NULL);
    }
    return HK_SUCCESS;
}

int strEqual(char const * s1, char const * s2)
{
    return hkString::strCmp(s1, s2) == 0;
}

ValidatedClassNameRegistry::ValidatedClassNameRegistry(hkClassNameRegistry const * classRegistry)
    : hkDynamicClassNameRegistry(HK_NULL)
{
    if (classRegistry)
    {
        merge(*classRegistry);
    }
}

void ValidatedClassNameRegistry::registerClass(hkClass const * klass, char const * name)
{
    hkDynamicClassNameRegistry::registerClass(klass, name);
    hkStringMap<int> visited;
    hkResult res = validateClassRegistry(*klass, visited, processClass, HK_NULL);
#line 77
    HK_ASSERT(0x6b9686b3, res == HK_SUCCESS);
}

hkResult ValidatedClassNameRegistry::validateClassRegistry(
    hkClass const & klass,
    hkStringMap<int> & doneClassesInOut,
    ClassRegistryCallbackFunc callbackFunc,
    void * userData)
{
    if (doneClassesInOut.hasKey(klass.getName()))
    {
        return HK_SUCCESS;
    }

    if (callbackFunc(*this, klass, userData) == HK_FAILURE)
    {
        return HK_FAILURE;
    }

    doneClassesInOut.insert(klass.getName(), 1);

    if (klass.getParent())
    {
        if (validateClassRegistry(*klass.getParent(), doneClassesInOut, callbackFunc, userData) == HK_FAILURE)
        {
            return HK_FAILURE;
        }
    }

    for (int i = 0; i < klass.getNumDeclaredMembers(); ++i)
    {
        hkClassMember const & member = klass.getDeclaredMember(i);
        if (member.hasClass())
        {
            if (validateClassRegistry(member.getStructClass(), doneClassesInOut, callbackFunc, userData) == HK_FAILURE)
            {
                return HK_FAILURE;
            }
        }
    }

    return HK_SUCCESS;
}

hkVersionRegistry::hkVersionRegistry()
    : m_updaters(const_cast<Updater const **>(StaticLinkedUpdaters), getNumElements(const_cast<Updater const **>(StaticLinkedUpdaters)), getNumElements(const_cast<Updater const **>(StaticLinkedUpdaters)))
{
}

hkVersionRegistry::~hkVersionRegistry()
{
    for (hkStringMap<hkDynamicClassNameRegistry *>::Iterator iter = m_registries.getIterator();
        m_registries.isValid(iter);
        iter = m_registries.getNext(iter))
    {
        hkDynamicClassNameRegistry * reg = m_registries.getValue(iter);
        reg->removeReferenceLockUnchecked();
    }
    m_registries.clear();
}

void hkVersionRegistry::registerUpdater(Updater const * updater)
{
    m_updaters.pushBack(updater);
}

hkResult hkVersionRegistry::getVersionPath(
    char const * fromVersion,
    char const * toVersion,
    hkArray<Updater const *, hkContainerTempAllocator> & pathOut) const
{
    if (strEqual(fromVersion, toVersion))
    {
        return HK_SUCCESS;
    }

    hkArray<int, hkContainerTempAllocator> prev;
    prev.setSize(m_updaters.getSize(), -1);
    hkArray<int, hkContainerTempAllocator> notUsed;
    hkArray<int, hkContainerTempAllocator> current;

    for (int i = 0; i < m_updaters.getSize(); ++i)
    {
        if (strEqual(toVersion, m_updaters[i]->toVersion))
        {
            if (strEqual(fromVersion, m_updaters[i]->fromVersion))
            {
                pathOut.pushBack(m_updaters[i]);
                return HK_SUCCESS;
            }
            current.pushBack(i);
        }
        else
        {
            notUsed.pushBack(i);
        }
    }

    while (current.getSize() != 0)
    {
        hkArray<int, hkContainerTempAllocator> nextWave;
        for (int u = notUsed.getSize() - 1; u >= 0; --u)
        {
            int uIdx = notUsed[u];
            for (int w = 0; w < current.getSize(); ++w)
            {
                int wIdx = current[w];
                if (strEqual(m_updaters[uIdx]->toVersion, m_updaters[wIdx]->fromVersion))
                {
                    prev[uIdx] = wIdx;
                    if (strEqual(m_updaters[uIdx]->fromVersion, fromVersion))
                    {
                        int p = uIdx;
                        while (p != -1)
                        {
                            pathOut.pushBack(m_updaters[p]);
                            p = prev[p];
                        }
                        return HK_SUCCESS;
                    }
                    nextWave.pushBack(uIdx);
                    notUsed.removeAt(u);
                }
            }
        }
        current.swap(nextWave);
    }

    return HK_FAILURE;
}

hkClassNameRegistry const * hkVersionRegistry::getClassNameRegistry(char const * versionString) const
{
    return getDynamicClassNameRegistry(versionString);
}

hkDynamicClassNameRegistry * hkVersionRegistry::getDynamicClassNameRegistry(char const * versionString) const
{
#line 221
    HK_ASSERT(0x5997db19, versionString != HK_NULL);

    hkDynamicClassNameRegistry * classRegistry;
    hkResult res = m_registries.get(versionString, &classRegistry);
    if (res == HK_SUCCESS)
    {
        return classRegistry;
    }

    if (!m_registries.hasKey(hkVersionUtil::getCurrentVersion()))
    {
        hkDynamicClassNameRegistry * defaultRegistry = static_cast<hkDynamicClassNameRegistry *>(hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry());
#line 232
        HK_ASSERT(0x5997db28, defaultRegistry);
        defaultRegistry->addReference();
        m_registries.insert(hkVersionUtil::getCurrentVersion(), defaultRegistry);
    }

    classRegistry = HK_NULL;
    if (strEqual(versionString, hkVersionUtil::getCurrentVersion()))
    {
        m_registries.get(versionString, &classRegistry);
        return classRegistry;
    }

    hkArray<Updater const *, hkContainerTempAllocator> updaterPath;
    res = getVersionPath(versionString, hkVersionUtil::getCurrentVersion(), updaterPath);
    if (res == HK_FAILURE)
    {
#line 246
        HK_WARN(0x623ef54e, "Can not find registry entry for version '" << versionString << "'.");
        return HK_NULL;
    }

    hkDynamicClassNameRegistry * nextClassRegistry = HK_NULL;
    hkArray<hkStaticClassNameRegistry const *> staticClassArray(
        const_cast<hkStaticClassNameRegistry const **>(StaticLinkedClassRegistries),
        getNumElements(const_cast<hkStaticClassNameRegistry const **>(StaticLinkedClassRegistries)),
        getNumElements(const_cast<hkStaticClassNameRegistry const **>(StaticLinkedClassRegistries)));

    for (int i = updaterPath.getSize() - 1; i >= 0; --i)
    {
        nextClassRegistry = m_registries.getWithDefault(updaterPath[i]->toVersion, HK_NULL);
#line 255
        HK_ASSERT(0x5997db28, nextClassRegistry);
        classRegistry = m_registries.getWithDefault(updaterPath[i]->fromVersion, HK_NULL);
        if (classRegistry == HK_NULL)
        {
            hkStaticClassNameRegistry const * staticReg = getStaticClassRegistry(updaterPath[i]->fromVersion, staticClassArray);
#line 261
            HK_ASSERT(0x5997db29, staticReg);
            hkBindingClassNameRegistry * newReg = new hkBindingClassNameRegistry(updaterPath[i]->desc->m_renames, nextClassRegistry);
            newReg->setName(staticReg->getName());
            newReg->merge(*staticReg);
            m_registries.insert(newReg->getName(), newReg);
            classRegistry = newReg;
        }

        if (strEqual(updaterPath[i]->fromVersion, versionString))
        {
            return classRegistry;
        }
    }

    return classRegistry;
}

hkStaticClassNameRegistry const * getStaticClassRegistry(char const * versionString, hkArray<hkStaticClassNameRegistry const *> & staticRegistries)
{
    for (int i = staticRegistries.getSize() - 1; i >= 0; --i)
    {
        if (strEqual(staticRegistries[i]->getName(), versionString))
        {
            return staticRegistries[i];
        }
    }
    return HK_NULL;
}

hkResult hkVersionRegistry::registerStaticClassRegistry(hkStaticClassNameRegistry const & staticReg)
{
    hkDynamicClassNameRegistry * classRegistry = getDynamicClassNameRegistry(staticReg.getName());
#line 281
    HK_ASSERT2(0x5997db23, classRegistry != HK_NULL, "Class name registry is not found for version '" << staticReg.getName() << "'.");
    classRegistry->merge(ValidatedClassNameRegistry(&staticReg));
    return HK_SUCCESS;
}

hkResult hkVersionRegistry::registerUpdateDescription(UpdateDescription & updateDescription, char const * fromVersion, char const * toVersion)
{
#line 290
    HK_ASSERT2(0x5997db20, fromVersion && toVersion && strEqual(fromVersion, toVersion) == false, "Invalid version strings. Make sure they are valid and are not equal.");
    hkArray<Updater const *, hkContainerTempAllocator> pathOut;
    hkResult res = getVersionPath(fromVersion, toVersion, pathOut);
#line 293
    HK_ASSERT2(0x5997db21, res == HK_SUCCESS, "Can not find description for version path, from " << fromVersion << " to " << toVersion << ".");
#line 294
    HK_ASSERT2(0x5997db22, strEqual(toVersion, pathOut[0]->toVersion), "Can not find single version path from " << fromVersion << " to " << toVersion << ".");

    hkStringMap<int> newDone;
    hkStringMap<int> processedOld;

    hkDynamicClassNameRegistry * classRegistry = getDynamicClassNameRegistry(fromVersion);
#line 298
    HK_ASSERT2(0x5997db23, classRegistry != HK_NULL, "Class name registry is not found for version '" << fromVersion << "'.");
    hkDynamicClassNameRegistry * classNextRegistry = getDynamicClassNameRegistry(toVersion);
#line 300
    HK_ASSERT(0x5997db24, classNextRegistry);

    hkRenamedClassNameRegistry renamed(HK_NULL, classNextRegistry);
    ValidatedClassNameRegistry validatedClassRegistry(HK_NULL);

    UpdateDescription * desc = &updateDescription;
    while (desc)
    {
        if (desc->m_newClassRegistry)
        {
            validatedClassRegistry.merge(*desc->m_newClassRegistry);
        }
        renamed.registerRenames(desc->m_renames);
        desc = desc->m_next;
    }

    static_cast<hkBindingClassNameRegistry *>(classRegistry)->registerRenames(renamed.m_renames);
    classNextRegistry->merge(validatedClassRegistry);

    desc = &updateDescription;
    while (desc)
    {
        if (desc->m_actions)
        {
            for (ClassAction * action = const_cast<ClassAction *>(desc->m_actions); action->oldClassName != HK_NULL; ++action)
            {
                if (action->oldSignature == AUTO_SIGNATURE)
                {
                    hkClass const * klass = classRegistry->getClassByName(action->oldClassName);
#line 333
                    HK_ASSERT2(0x5997db25, klass, "Failed to update signature for class " << action->oldClassName << ".\nCan not find class '" << action->oldClassName << "' of old version '" << fromVersion << "'.");
                    action->oldSignature = klass->getSignature();
                }
                if (action->newSignature == AUTO_SIGNATURE)
                {
                    hkClass const * klass = renamed.getClassByName(action->oldClassName);
#line 341
                    HK_ASSERT2(0x5997db26, klass, "Failed to update signature for class " << action->oldClassName << ".\nCan not find class '" << renamed.getRename(action->oldClassName) << "' of next version '" << toVersion << "'.");
                    action->newSignature = klass->getSignature();
                }
            }
        }
        desc = desc->m_next;
    }

    desc = pathOut[0]->desc;
    while (desc->m_next)
    {
        desc = desc->m_next;
    }
    desc->m_next = &updateDescription;

    return HK_SUCCESS;
}

hkReferencedObject * hkVersionRegistrycreate()
{
    return new hkVersionRegistry();
}

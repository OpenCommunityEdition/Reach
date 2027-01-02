#pragma once
#ifndef __HKVERSIONPATCHMANAGER_H__
#define __HKVERSIONPATCHMANAGER_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkSingleton.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkResult.h"

/* ---------- constants */

/* ---------- definitions */

class hkClassNameRegistry;
class hkDataWorldDict;

class hkVersionPatchManager : public hkReferencedObject, public hkSingleton<hkVersionPatchManager>
{
public:
    struct PatchInfo;

    hkVersionPatchManager();
    virtual ~hkVersionPatchManager();

    hkResult applyPatches(hkDataWorldDict & world, hkClassNameRegistry const * finalClassesReg = HK_NULL) const;
    hkResult recomputePatchDependencies() const;
    unsigned __int64 getUid(char const * name, int ver) const;
    int getPatchIndex(unsigned __int64 uid) const;

private:
    class UidFromClassVersion;
    UidFromClassVersion * m_uidFromClassVersion;
    mutable hkArray<PatchInfo const *> m_patchInfos;
    mutable hkPointerMap<unsigned __int64, int> m_patchIndexFromUid;
};

inline int hkVersionPatchManager::getPatchIndex(unsigned __int64 uid) const
{
    return m_patchIndexFromUid.getWithDefault(uid, -1);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVERSIONPATCHMANAGER_H__

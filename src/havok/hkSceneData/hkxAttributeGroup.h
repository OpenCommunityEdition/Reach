#pragma once
#ifndef __HKXATTRIBUTEGROUP_H__
#define __HKXATTRIBUTEGROUP_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkSceneData/hkxAttribute.h"

#include "havok/hkbase/hkResult.h"

class hkVector4;
class hkQuaternion;
class hkMatrix4;
class hkxSparselyAnimatedBool;
class hkxSparselyAnimatedInt;
class hkxSparselyAnimatedEnum;
class hkxSparselyAnimatedString;
class hkxAnimatedFloat;
class hkxAnimatedVector;
class hkxAnimatedQuaternion;
class hkxAnimatedMatrix;

struct hkxAttributeGroup
{
    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkxAttributeGroup))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                "n == sizeof(hkxAttributeGroup)", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/SceneData/Attributes/hkxAttributeGroup.h", 30))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkxAttributeGroup));
        }
    }

    explicit hkxAttributeGroup(hkFinishLoadedObjectFlag flag)
        : m_name(flag), m_attributes(flag)
    {
    }

    hkxAttributeGroup(hkxAttributeGroup const & other);
    hkxAttributeGroup & operator=(hkxAttributeGroup const & other);
    hkRefVariant findAttributeVariantByName(char const * name) const;
    int findAttributeIndexByName(char const * name) const;
    hkReferencedObject * findAttributeObjectByName(char const * name, hkClass const * klass) const;
    hkxSparselyAnimatedBool * findBoolAttributeByName(char const * name) const;
    hkxSparselyAnimatedInt * findIntAttributeByName(char const * name) const;
    hkxSparselyAnimatedEnum * findEnumAttributeByName(char const * name) const;
    hkxSparselyAnimatedString * findStringAttributeByName(char const * name) const;
    hkxAnimatedFloat * findFloatAttributeByName(char const * name) const;
    hkxAnimatedVector * findVectorAttributeByName(char const * name) const;
    hkxAnimatedQuaternion * findQuaternionAttributeByName(char const * name) const;
    hkxAnimatedMatrix * findMatrixAttributeByName(char const * name) const;
    hkResult getBoolValue(char const * name, bool warn, hkBool & value) const;
    hkResult getIntValue(char const * name, bool warn, int & value) const;
    hkResult getIntValue(char const * name, bool warn, unsigned int & value) const;
    hkResult getStringValue(char const * name, bool warn, char const * & value) const;
    hkResult getFloatValue(char const * name, bool warn, float & value) const;
    hkResult getVectorValue(char const * name, bool warn, hkVector4 & value) const;
    hkResult getQuaternionValue(char const * name, bool warn, hkQuaternion & value) const;
    hkResult getMatrixValue(char const * name, bool warn, hkMatrix4 & value) const;

    hkStringPtr m_name;
    hkArray<hkxAttribute> m_attributes;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXATTRIBUTEGROUP_H__


#pragma once
#ifndef __HKPPOWEREDCHAINMAPPER_H__
#define __HKPPOWEREDCHAINMAPPER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkpConstraintChainInstance;
class hkpConstraintInstance;
class hkpConstraintMotor;
class hkpEntity;
class hkpPoweredChainData;
class hkQuaternion;

class hkpPoweredChainMapper : public hkReferencedObject
{
public:
    struct Config
    {
        hkBool m_createLimitConstraints;
        hkBool m_cloneMotors;

        Config()
        {
            m_createLimitConstraints = false;
            m_cloneMotors = false;
        }
    };

    struct ChainEndpoints
    {
        hkpEntity * m_start;
        hkpEntity * m_end;
    };

    struct Target
    {
        static hkClass const & staticClass();

        hkpPoweredChainData * m_chain;
        int m_infoIndex;
    };

    struct LinkInfo
    {
        static hkClass const & staticClass();

        int m_firstTargetIdx;
        int m_numTargets;
        hkpConstraintInstance * m_limitConstraint;

        LinkInfo() : m_firstTargetIdx(-1), m_numTargets(0), m_limitConstraint(HK_NULL) {}
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
        object->m_memSizeAndFlags = static_cast<hkUint16>(size);
        return object;
    }

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * object)
    {
        hkReferencedObject * referenced = static_cast<hkReferencedObject *>(object);
        hkMemoryRouter::getInstance().heap().blockFree(object, referenced->m_memSizeAndFlags);
    }

private:
    hkpPoweredChainMapper() {}

public:
    explicit hkpPoweredChainMapper(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_links(flag), m_targets(flag), m_chains(flag)
    {
    }

    virtual ~hkpPoweredChainMapper();

    static hkpPoweredChainMapper * buildChainMapper(
        Config config,
        hkArray<hkpConstraintInstance *> const & allConstraints,
        hkArray<ChainEndpoints> const & pairs,
        hkArray<hkpConstraintInstance *> * unusedConstraints = HK_NULL);

    void setForceLimits(int linkIndex, int coordinateIndex, float minForce, float maxForce);
    void getMotors(int linkIndex, int coordinateIndex, hkArray<hkpConstraintMotor *> & motorsOut);
    void setMotors(int linkIndex, int coordinateIndex, hkpConstraintMotor * newMotor);
    void setTargetOrientation(int linkIndex, hkQuaternion const & newTarget);

    hkArray<LinkInfo> m_links;
    hkArray<Target> m_targets;
    hkArray<hkpConstraintChainInstance *> m_chains;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPOWEREDCHAINMAPPER_H__


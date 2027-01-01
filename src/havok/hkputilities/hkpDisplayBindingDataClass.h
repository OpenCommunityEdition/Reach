#pragma once
#ifndef __HKPDISPLAYBINDINGDATACLASS_H__
#define __HKPDISPLAYBINDINGDATACLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMatrix4.h"
#include "havok/hkbase/hkRefPtr.h"

/* ---------- constants */

/* ---------- definitions */

class hkpPhysicsSystem;
class hkpRigidBody;
class hkxMesh;

struct hkpDisplayBindingData : public hkReferencedObject
{
    struct RigidBody : public hkReferencedObject
    {
        static hkClass const & staticClass();

        explicit RigidBody(hkFinishLoadedObjectFlag flag)
            : hkReferencedObject(flag), m_rigidBody(flag), m_displayObject(flag)
        {
        }

        hkRefPtr<hkpRigidBody> m_rigidBody;
        hkRefPtr<hkxMesh> m_displayObject;
        hkMatrix4 m_rigidBodyFromDisplayObjectTransform;
    };

    struct PhysicsSystem : public hkReferencedObject
    {
        static hkClass const & staticClass();

        explicit PhysicsSystem(hkFinishLoadedObjectFlag flag)
            : hkReferencedObject(flag), m_bindings(flag), m_system(flag)
        {
        }

        hkArray<hkRefPtr<RigidBody> > m_bindings;
        hkRefPtr<hkpPhysicsSystem> m_system;
    };

    static hkClass const & staticClass();

    explicit hkpDisplayBindingData(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_rigidBodyBindings(flag), m_physicsSystemBindings(flag)
    {
    }

    hkArray<hkRefPtr<RigidBody> > m_rigidBodyBindings;
    hkArray<hkRefPtr<PhysicsSystem> > m_physicsSystemBindings;
};


/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpRigidBodyClass;
extern hkClass const hkxMeshClass;
extern hkClass const hkpPhysicsSystemClass;
extern hkClass const hkpDisplayBindingDataRigidBodyClass;
extern hkTypeInfo const hkpDisplayBindingDataRigidBodyTypeInfo;
extern hkClass const hkpDisplayBindingDataPhysicsSystemClass;
extern hkTypeInfo const hkpDisplayBindingDataPhysicsSystemTypeInfo;
extern hkClass const hkpDisplayBindingDataClass;
extern hkTypeInfo const hkpDisplayBindingDataTypeInfo;

/* ---------- public code */

#endif // __HKPDISPLAYBINDINGDATACLASS_H__


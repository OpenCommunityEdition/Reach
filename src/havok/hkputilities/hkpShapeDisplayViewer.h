#pragma once
#ifndef __HKPSHAPEDISPLAYVIEWER_H__
#define __HKPSHAPEDISPLAYVIEWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpContactPointViewer.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkbase/hkPointerMap.h"

class hkpShapeDisplayViewerOptions : public hkReferencedObject, public hkProcessContext
{
public:
    virtual char const * getType();
    hkBool m_updateTransforms;
};

class hkpRigidBody;

class hkpShapeDisplayViewer : public hkpWorldViewerBase, public hkpEntityListener, public hkpWorldPostSimulationListener
{
public:
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();
    virtual void init();

protected:
    explicit hkpShapeDisplayViewer(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpShapeDisplayViewer();

public:
    virtual void worldAddedCallback(hkpWorld * world);
    virtual void worldRemovedCallback(hkpWorld * world);
    virtual void entityAddedCallback(hkpEntity * entity);
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual void postSimulationCallback(hkpWorld * world);
    void addWorld(hkpWorld * world);
    void removeWorld(int index);
    int findWorld(hkpWorld * world);
    void removeAllGeometries(int index);
    virtual void inactiveEntityMovedCallback(hkpEntity * entity);

    struct WorldToEntityData
    {
        static void * operator new(unsigned int nbytes)
        {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Utilities/VisualDebugger/Viewer/Collide/hkpShapeDisplayViewer.h"
#line 113
            HK_ASSERT(0x6c787b7f, nbytes == sizeof(WorldToEntityData));
#pragma pop_macro("__FILE_HAVOK__")
            void * object = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
            return object;
        }

        static void operator delete(void * p)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(WorldToEntityData));
            }
        }

        hkpWorld * m_world;
        hkArray<unsigned long> m_ids;
    };

    static int m_tag;
    static unsigned long getId(hkpEntity * entity);
    virtual void synchronizeTransforms(hkDebugDisplayHandler * handler, hkpWorld * world);
    virtual void synchronizeTransforms(hkpWorld * world);
    void setInstancingEnabled(bool enabled);
    void setAutoColorMode(bool enabled);
    void setDisplayBodyCachingEnabled(bool enabled);
    void setDisplayBodyCreateEnabled(bool enabled);
    void setAutoGeometryCreation(bool enabled);
    void clearCache();

protected:
    hkArray<WorldToEntityData *> m_data;
    hkPointerMap<hkpShape const *, unsigned long> m_instances;
    hkPointerMap<hkpShape const *, unsigned long> m_counts;
    hkPointerMap<hkpShape const *, unsigned long> m_cache;
    hkBool m_updateTransforms;
    hkBool m_instancing;
    hkBool m_cacheBodies;
    hkBool m_createBodies;
    hkBool m_autoGeometry;
    hkBool m_autoColor;
    hkBool m_overrideColor;
    float m_time;
    int m_fixedObjectColor;
    int m_objectColor;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPEDISPLAYVIEWER_H__


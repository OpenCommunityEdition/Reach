#pragma once
#ifndef __HKPSWEPTTRANSFORMDISPLAYVIEWER_H__
#define __HKPSWEPTTRANSFORMDISPLAYVIEWER_H__

/* ---------- headers */

#include "havok/hkputilities/hkpContactPointViewer.h"
#include "havok/hkpdynamics/hkpEntity.h"

/* ---------- constants */

/* ---------- definitions */

class hkpRigidBody;

class hkpSweptTransformDisplayViewer : public hkpWorldViewerBase, public hkpEntityListener, public hkpWorldPostSimulationListener
{
public:
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();
    virtual void init();

protected:
    explicit hkpSweptTransformDisplayViewer(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpSweptTransformDisplayViewer();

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
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Utilities/VisualDebugger/Viewer/Dynamics/hkpSweptTransformDisplayViewer.h"
#line 61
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
    hkArray<WorldToEntityData *> m_data;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSWEPTTRANSFORMDISPLAYVIEWER_H__


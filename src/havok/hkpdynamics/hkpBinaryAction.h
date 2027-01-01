#pragma once
#ifndef __HKPBINARYACTION_H__
#define __HKPBINARYACTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpActionClass.h"

extern hkClass const hkpBinaryActionClass;

class hkpBinaryAction : public hkpAction
{
public:
    static hkInternalClassMember const Members[];

    virtual hkClass const * getClassType() const
    {
        return &hkpBinaryActionClass;
    }
    explicit hkpBinaryAction(hkFinishLoadedObjectFlag flag);
    hkpBinaryAction(hkpEntity * entityA, hkpEntity * entityB, unsigned long userData);
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual void getEntities(hkArray<hkpEntity *> & entities);
    void setEntityA(hkpEntity * entityA);
    void setEntityB(hkpEntity * entityB);

protected:
    virtual ~hkpBinaryAction();
    void _referenceBodies();

    hkpEntity * m_entityA;
    hkpEntity * m_entityB;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBINARYACTION_H__


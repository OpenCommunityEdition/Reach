#pragma once
#ifndef __HKPCONSTRAINTDATA_H__
#define __HKPCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkpConstraintData : public hkReferencedObject
{
public:
    explicit hkpConstraintData(hkFinishLoadedObjectFlag flag);
    virtual ~hkpConstraintData();

    static void * operator new(unsigned int size, void * storage);
    static void operator delete(void * object);

    virtual void setMaxLinearImpulse(float impulse);
    virtual float getMaxLinearImpulse() const;
    virtual void setBodyToNotify(int body);
    virtual unsigned char getNotifiedBodyIndex() const;

    unsigned long m_userData;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTDATA_H__


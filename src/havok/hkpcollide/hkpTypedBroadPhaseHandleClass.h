#pragma once
#ifndef __HKPTYPEDBROADPHASEHANDLECLASS_H__
#define __HKPTYPEDBROADPHASEHANDLECLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpTypedBroadPhaseHandle
{
public:
    int getType() const;
    void * getOwner() const;
};

class hkpTypedBroadPhaseHandlePair
{
public:
    hkpTypedBroadPhaseHandle * getElementA() const;
    hkpTypedBroadPhaseHandle * getElementB() const;

    hkpTypedBroadPhaseHandle * m_a;
    hkpTypedBroadPhaseHandle * m_b;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPTYPEDBROADPHASEHANDLECLASS_H__


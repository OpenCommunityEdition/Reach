#pragma once
#ifndef __HKPBROADPHASELISTENER_H__
#define __HKPBROADPHASELISTENER_H__

class hkpTypedBroadPhaseHandlePair;

class hkpBroadPhaseListener
{
public:
    virtual ~hkpBroadPhaseListener() {}
    virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair & pair) = 0;
    virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair) = 0;
};

#endif // __HKPBROADPHASELISTENER_H__

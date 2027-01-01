#pragma once
#ifndef __HKPKDTREEWORLDMANAGER_H__
#define __HKPKDTREEWORLDMANAGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"

class hkJobQueue;
class hkJobThreadPool;

class hkpTreeWorldManager : public hkReferencedObject
{
public:
    virtual ~hkpTreeWorldManager();
    virtual void updateFromWorld(hkJobQueue * queue, hkJobThreadPool * threadPool) = 0;
    virtual bool isUpToDate() const = 0;
    virtual void setUpToDate(bool upToDate) = 0;
};

class hkpKdTreeWorldManager : public hkpTreeWorldManager, public hkpEntityListener, public hkpPhantomListener
{
public:
    virtual ~hkpKdTreeWorldManager();
    virtual void updateFromWorld(hkJobQueue * queue, hkJobThreadPool * threadPool);
    virtual bool isUpToDate() const;
    virtual void setUpToDate(bool upToDate);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPKDTREEWORLDMANAGER_H__


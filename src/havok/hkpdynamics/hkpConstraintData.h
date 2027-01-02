#pragma once
#ifndef __HKPCONSTRAINTDATA_H__
#define __HKPCONSTRAINTDATA_H__

/* ---------- headers */

#include "havok/hkpdynamics/hkpConstraintConstructionKit.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkpConstraintInstance;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
class hkpSolverResults;

class hkpConstraintData : public hkReferencedObject
{
public:
    static void * operator new(unsigned int size);
    explicit hkpConstraintData(hkFinishLoadedObjectFlag flag);
    unsigned long getUserData() const { return m_userData; }
    virtual ~hkpConstraintData();

    static void * operator new(unsigned int size, void * storage);
    static void operator delete(void * object);

    virtual void setMaxLinearImpulse(float impulse);
    virtual float getMaxLinearImpulse() const;
    virtual void setBodyToNotify(int body);
    virtual unsigned char getNotifiedBodyIndex() const;

    virtual hkBool isValid() const = 0;
    virtual int getType() const = 0;
    struct ConstraintInfo;
    struct RuntimeInfo;
    hkpConstraintData();
    static void getConstraintInfoUtil(struct hkpConstraintAtom const * atoms, int size, ConstraintInfo & info);


    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const = 0;
    virtual hkpSolverResults * getSolverResults(void * runtime);
    virtual void addInstance(hkpConstraintInstance * instance, void * runtime, int size) const;
    void removeInstance(hkpConstraintInstance * instance, void * runtime, int size) const;
    virtual void buildJacobian(hkpConstraintQueryIn const & input, hkpConstraintQueryOut & output);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(hkpConstraintQueryIn const & input);
    virtual void getConstraintInfo(ConstraintInfo & info) const = 0;

    enum ConstraintType { CONSTRAINT_TYPE_CONTACT = 11 };

    static int const CONSTRAINT_TYPE_BALL_AND_SOCKET = 0;
    static int const CONSTRAINT_TYPE_HINGE = 1;
    static int const CONSTRAINT_TYPE_LIMITED_HINGE = 2;
    static int const CONSTRAINT_TYPE_POINT_TO_PATH = 3;
    static int const CONSTRAINT_TYPE_PRISMATIC = 6;
    static int const CONSTRAINT_TYPE_RAGDOLL = 7;
    static int const CONSTRAINT_TYPE_STIFF_SPRING = 8;
    static int const CONSTRAINT_TYPE_WHEEL = 9;
    static int const CONSTRAINT_TYPE_POINT_TO_PLANE = 14;
    static int const CONSTRAINT_TYPE_PULLEY = 15;
    static int const CONSTRAINT_TYPE_BREAKABLE = 12;
    static int const CONSTRAINT_TYPE_MALLEABLE = 13;


    static int const CONSTRAINT_TYPE_HINGE_LIMITS = 18;
    static int const CONSTRAINT_TYPE_RAGDOLL_LIMITS = 19;
    static int const CONSTRAINT_TYPE_ROTATIONAL = 16;
    static int const BEGIN_CONSTRAINT_CHAIN_TYPES = 100;
    static int const CONSTRAINT_TYPE_STIFF_SPRING_CHAIN = 100;
    static int const CONSTRAINT_TYPE_BALL_SOCKET_CHAIN = 101;
    static int const CONSTRAINT_TYPE_POWERED_CHAIN = 102;

    unsigned long m_userData;
};

struct hkpConstraintData::ConstraintInfo : public hkpConstraintInfo
{
    hkpConstraintAtom const * m_atoms;
    int m_sizeOfAllAtoms;
};

struct hkpConstraintData::RuntimeInfo
{
    int m_sizeOfExternalRuntime;
    int m_numSolverResults;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTDATA_H__


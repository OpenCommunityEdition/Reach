#pragma once
#ifndef __HKPSIMPLECONTACTCONSTRAINTDATA_H__
#define __HKPSIMPLECONTACTCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkpdynamics/hkpConstraintData.h"

class hkContactPoint;
class hkpConstraintOwner;
class hkpContactPointProperties;
class hkpRigidBody;
struct hkpSimpleConstraintInfoInitInput;
struct hkpBodyVelocity;
struct hkpSimpleContactConstraintAtom;

class hkpDynamicsCpIdMgr
{
public:
    enum
    {
        FREE_VALUE = 0xff
    };

    hkpDynamicsCpIdMgr();
    ~hkpDynamicsCpIdMgr();
    int newId(int value);
    void freeId(int id);
    void decrementValuesGreater(int value);
    unsigned char getValueAt(int id) const;
    void getAllUsedIds(hkArray<unsigned short> & ids) const;

    hkInplaceArray<unsigned char, 8> m_values;
};

class hkpSimpleContactConstraintData : public hkpConstraintData
{
public:
    virtual ~hkpSimpleContactConstraintData();
    class hkpSimpleConstraintContactMgr * getSimpleConstraintContactMgr() const;
    unsigned short allocateContactPoint(hkpConstraintOwner & constraintOwner, hkContactPoint * * cpOut, hkpContactPointProperties * * cpPropsOut);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual hkpSolverResults * getSolverResults(void * runtime);
    virtual void getConstraintInfo(ConstraintInfo & info) const;
    virtual void collisionResponseBeginCallback(hkContactPoint const & point, hkpSimpleConstraintInfoInitInput & a, hkpBodyVelocity & va,
                                                hkpSimpleConstraintInfoInitInput & b, hkpBodyVelocity & vb);
    virtual void collisionResponseEndCallback(hkContactPoint const & point, float impulse, hkpSimpleConstraintInfoInitInput & a,
                                              hkpBodyVelocity & va, hkpSimpleConstraintInfoInitInput & b, hkpBodyVelocity & vb);
    class hkpContactPointProperties * getContactPointProperties(int id);
    hkContactPoint & getContactPoint(int id);
    int freeContactPoint(class hkpConstraintOwner & owner, unsigned short id);

private:
    hkpSimpleContactConstraintData(hkpConstraintInstance * constraint, hkpRigidBody * bodyA, hkpRigidBody * bodyB);
    friend class hkpSimpleConstraintContactMgr;

public:
    hkpDynamicsCpIdMgr m_idMgrA;
    void * m_clientData;
    hkpConstraintInstance * m_constraint;
    hkpSimpleContactConstraintAtom * m_atom;
    int m_atomSize;
};

#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkpconstraintsolver/hkpSimpleContactConstraintInfo.h"
#ifdef HK_LIBRARY_BUILD
#include "havok/hkpdynamics/hkpCollisionListener.h"
#endif

class hkClass;
class hkpContactPointPropertiesStream;

struct hkpSimpleContactConstraintAtom : public hkpConstraintAtom
{
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpSimpleContactConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpSimpleContactConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 188))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    hkpSimpleContactConstraintAtom();
    explicit hkpSimpleContactConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkContactPoint * getContactPoints() const;
    hkpContactPointPropertiesStream * getContactPointPropertiesStream() const;
    hkpContactPointPropertiesStream * getContactPointPropertiesStream(int index) const;
    int getContactPointPropertiesStriding() const;
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    unsigned short m_sizeOfAllAtoms;
    unsigned short m_numContactPoints;
    unsigned short m_numReservedContactPoints;
    unsigned char m_numUserDatasForBodyA;
    unsigned char m_numUserDatasForBodyB;
    unsigned char m_contactPointPropertiesStriding;
    unsigned short m_maxNumContactPoints;
    __declspec(align(16)) hkpSimpleContactConstraintDataInfo m_info;
};

/* ---------- prototypes */

#ifdef HK_LIBRARY_BUILD
void hkSimpleContactConstraintData_fireCallbacks(
    hkpSimpleContactConstraintData * data,
    hkpConstraintQueryIn const * in,
    hkpSimpleContactConstraintAtom * contactAtom,
    hkpContactPointEvent::Type type);
#endif

/* ---------- globals */

/* ---------- public code */

#ifdef HK_CONTINUOUS_SIMULATION_INTERNAL
inline hkpContactPointPropertiesStream * hkpSimpleContactConstraintAtom::getContactPointPropertiesStream(int index) const
{
    hkContactPoint const * endContactPoint = hkAddByteOffsetConst(getContactPoints(), m_numReservedContactPoints * sizeof(hkContactPoint));
    hkpContactPointPropertiesStream const * beginningOfProperties = reinterpret_cast<hkpContactPointPropertiesStream const *>(endContactPoint);
    return const_cast<hkpContactPointPropertiesStream *>(
        hkAddByteOffsetConst(beginningOfProperties, short(short(index)) * short(short(getContactPointPropertiesStriding()))));
}
#endif

#endif // __HKPSIMPLECONTACTCONSTRAINTDATA_H__


#pragma once
#ifndef __HKPCONSTRAINTMOTOR_H__
#define __HKPCONSTRAINTMOTOR_H__
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"


#include "havok\hkbase\hkReferencedObject.h"

class hkpConstraintMotor : public hkReferencedObject
{
public:
    enum MotorType
    {
        TYPE_INVALID,
        TYPE_POSITION,
        TYPE_VELOCITY,
        TYPE_SPRING_DAMPER,
        TYPE_CALLBACK,
        TYPE_MAX
    };

    hkpConstraintMotor() : m_type(TYPE_INVALID) {}
    explicit hkpConstraintMotor(hkFinishLoadedObjectFlag flag);
    static void operator delete(void * p);
    virtual hkpConstraintMotor * clone() const = 0;
    inline MotorType getType() const { return m_type; }

    hkEnum<MotorType, hkInt8> m_type;
};

class hkpLimitedForceConstraintMotor : public hkpConstraintMotor
{
public:
    explicit hkpLimitedForceConstraintMotor(hkFinishLoadedObjectFlag flag);
    static void * operator new(unsigned int size, void * storage);

    hkpLimitedForceConstraintMotor()
        : m_minForce(-1000000.0f), m_maxForce(1000000.0f) {}


    static void * operator new(unsigned int size);
    static void operator delete(void * p);

    void setMaxForce(float force);

    float m_minForce;
    float m_maxForce;
};

#endif // __HKPCONSTRAINTMOTOR_H__

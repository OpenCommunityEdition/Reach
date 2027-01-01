#pragma once
#ifndef __HKPCALLBACKCONSTRAINTMOTOR_H__
#define __HKPCALLBACKCONSTRAINTMOTOR_H__

/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintMotor.h"

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConstraintMotorInput;
class hkpConstraintMotorOutput;

class hkpCallbackConstraintMotor : public hkpLimitedForceConstraintMotor
{
public:
    enum CallbackType
    {
        CALLBACK_MOTOR_TYPE_HAVOK_DEMO_SPRING_DAMPER,
        CALLBACK_MOTOR_TYPE_USER_0,
        CALLBACK_MOTOR_TYPE_USER_1,
        CALLBACK_MOTOR_TYPE_USER_2,
        CALLBACK_MOTOR_TYPE_USER_3
    };

    typedef void (*CallbackFunc)(hkpCallbackConstraintMotor const &, hkpConstraintMotorInput const *, hkpConstraintMotorOutput *);

    hkpCallbackConstraintMotor(CallbackType type, CallbackFunc callback);
    static hkClass const & staticClass();

    explicit hkpCallbackConstraintMotor(hkFinishLoadedObjectFlag flag)
        : hkpLimitedForceConstraintMotor(flag)
    {
    }

    virtual hkpConstraintMotor * clone() const;

    CallbackFunc m_callbackFunc;
    hkEnum<CallbackType, unsigned int> m_callbackType;
    unsigned int m_userData0;
    unsigned int m_userData1;
    unsigned int m_userData2;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCALLBACKCONSTRAINTMOTOR_H__


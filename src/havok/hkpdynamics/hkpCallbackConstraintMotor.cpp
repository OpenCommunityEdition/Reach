/* ---------- headers */

#include "havok\hkpdynamics\hkpCallbackConstraintMotor.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpCallbackConstraintMotor::hkpCallbackConstraintMotor(CallbackType type, CallbackFunc callback)
    : m_callbackType(type)
{
    m_type = TYPE_CALLBACK;
    setMaxForce(1000000.0f);
    m_callbackFunc = callback;
}

hkpConstraintMotor * hkpCallbackConstraintMotor::clone() const
{
    hkpCallbackConstraintMotor * result = new hkpCallbackConstraintMotor(*this);
    return result;
}

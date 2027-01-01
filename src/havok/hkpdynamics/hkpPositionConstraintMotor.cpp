/* ---------- headers */

#include "havok\hkpdynamics\hkpPositionConstraintMotor.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpPositionConstraintMotor::hkpPositionConstraintMotor(float)
{
    m_type = TYPE_POSITION;
    setMaxForce(1000000.0f);
    m_tau = 0.8f;
    m_damping = 1.0f;
    m_constantRecoveryVelocity = 1.0f;
    m_proportionalRecoveryVelocity = 2.0f;
}

hkpConstraintMotor * hkpPositionConstraintMotor::clone() const
{
    hkpPositionConstraintMotor * result = new hkpPositionConstraintMotor(*this);
    return result;
}

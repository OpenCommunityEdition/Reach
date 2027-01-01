/* ---------- headers */

#include "havok\hkpdynamics\hkpSpringDamperConstraintMotor.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpSpringDamperConstraintMotor::hkpSpringDamperConstraintMotor()
{
    m_type = TYPE_SPRING_DAMPER;
    setMaxForce(1000000.0f);
    m_springConstant = 0.0f;
    m_springDamping = 0.0f;
}

hkpSpringDamperConstraintMotor::hkpSpringDamperConstraintMotor(float springConstant, float springDamping, float maxForce)
{
    m_type = TYPE_SPRING_DAMPER;
    setMaxForce(maxForce);
    m_springConstant = springConstant;
    m_springDamping = springDamping;
}

hkpConstraintMotor * hkpSpringDamperConstraintMotor::clone() const
{
    hkpSpringDamperConstraintMotor * result = new hkpSpringDamperConstraintMotor(*this);
    return result;
}

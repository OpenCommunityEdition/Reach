/* ---------- headers */

#include "havok\hkpdynamics\hkpVelocityConstraintMotor.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpConstraintMotor * hkpVelocityConstraintMotor::clone() const
{
    hkpVelocityConstraintMotor * result = new hkpVelocityConstraintMotor(*this);
    return result;
}

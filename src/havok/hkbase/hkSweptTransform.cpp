#include "havok/hkbase/hkSweptTransform.h"

void hkSweptTransform::approxTransformAt(float time, hkTransform & result) const
{
    _approxTransformAt(time, result);
}

void hkSweptTransform::initSweptTransform(hkVector4 const & position, hkQuaternion const & rotation)
{
    m_centerOfMass0.setXYZ0(position);
    m_centerOfMass1.setXYZ0(position);
    m_rotation0 = rotation;
    m_rotation1 = rotation;
    m_centerOfMassLocal.setZero4();
}

#pragma once
#ifndef __HKROTATION_H__
#define __HKROTATION_H__

/* ---------- headers */
#include "havok/hkbase/hkBaseTypes.h"


#include "havok/hkbase/hkMatrix3.h"

/* ---------- constants */

/* ---------- definitions */

class hkRotation : public hkMatrix3
{
public:
    hkRotation & operator=(hkRotation const & other);
    void set(class hkQuaternion const & rotation);
    void setAxisAngle(hkVector4 const & axis, float angle);
    hkRotation(hkRotation const & other);
    hkBool isOk() const;
    hkRotation();
    hkBool isOrthonormal(float epsilon = 0.001f) const;
    void renormalize();

};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKROTATION_H__


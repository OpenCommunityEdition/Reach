#pragma once
#ifndef __HKPSAMPLEDHEIGHTFIELDSHAPE_H__
#define __HKPSAMPLEDHEIGHTFIELDSHAPE_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpSampledHeightFieldShapeClass.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkMathTypes.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename HeightField>
void hkSampledHeightFieldShape_collideSpheres(HeightField const & field,
    hkpHeightFieldShape::CollideSpheresInput const & input, hkVector4 * output)
{
    hkSphere const * s = input.m_spheres;
    hkVector4 * result = output;
    hkVector4 noHit;
    noHit.set(0.0f, 1.0f, 0.0f, 3.40282e+38f);
    for (int i = input.m_numSpheres - 1; i >= 0; ++result, ++s, --i)
    {
        *result = noHit;
        float distance;
        {
            hkVector4 pos;
            pos.setMul4(s->getPosition(), field.m_floatToIntScale);
            hkIntUnion64 cell;
            hkVector4Util::convertToUint16(s->getPosition(), field.m_floatToIntOffsetFloorCorrected,
                field.m_floatToIntScale, cell);
            int x = cell.m_uint16[0];
            int z = cell.m_uint16[2];
            if (x >= field.m_xRes - 1 || z >= field.m_zRes - 1)
            {
                continue;
            }
            float subX = pos(0) - x;
            float subZ = pos(2) - z;
            float height;
            float startHeight;
            int referenceX;
            if (field.getTriangleFlip())
            {
                float h00 = field.getHeightAt(x, z);
                startHeight = h00;
                referenceX = x;
                float h11 = field.getHeightAt(x + 1, z + 1);
                if (subX > subZ)
                {
                    float h10 = field.getHeightAt(x + 1, z);
                    float dx = h10 - h00;
                    float dz = h11 - h10;
                    height = h00 + subZ * dz + subX * dx;
                    (*result)(0) = -dx;
                    (*result)(2) = -dz;
                }
                else
                {
                    float h01 = field.getHeightAt(x, z + 1);
                    float dx = h11 - h01;
                    float dz = h01 - h00;
                    height = h00 + subZ * dz + subX * dx;
                    (*result)(0) = -dx;
                    (*result)(2) = -dz;
                }
            }
            else
            {
                float h10 = field.getHeightAt(x + 1, z);
                startHeight = h10;
                referenceX = x + 1;
                float h01 = field.getHeightAt(x, z + 1);
                if (subX + subZ > 1.0f)
                {
                    float h11 = field.getHeightAt(x + 1, z + 1);
                    float dx = h11 - h01;
                    float dz = h11 - h10;
                    height = h10 + subZ * dz + (subX - 1.0f) * dx;
                    (*result)(0) = -dx;
                    (*result)(2) = -dz;
                }
                else
                {
                    float h00 = field.getHeightAt(x, z);
                    float dx = h10 - h00;
                    float dz = h01 - h00;
                    height = h00 + subZ * dz + subX * dx;
                    (*result)(0) = -dx;
                    (*result)(2) = -dz;
                }
            }
            result->mul4(field.m_floatToIntScale);
            result->normalize3();
            if (!field.m_useProjectionBasedHeight)
            {
                distance = (pos(1) - height) * field.m_intToFloatScale(1) - s->getRadius();
            }
            else
            {
                hkVector4 base;
                base.set(float(referenceX), startHeight, float(z), 0.0f);
                hkVector4 diff;
                diff.setSub4(pos, base);
                diff.mul4(field.m_intToFloatScale);
                float projectedDistance = result->dot3(diff);
                distance = projectedDistance - s->getRadius();
            }
        }
        (*result)(3) = distance;
    }
}

#endif // __HKPSAMPLEDHEIGHTFIELDSHAPE_H__


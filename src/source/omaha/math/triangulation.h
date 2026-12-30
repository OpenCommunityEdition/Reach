#ifndef __TRIANGULATION_H__
#define __TRIANGULATION_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

template <long k_maximum_points>
class c_triangulation
{
public:
    c_triangulation(void);
    ~c_triangulation(void);
    bool calculate(real_point2d const * point_list, long point_count);
private:
    virtual bool internal_calculate(real_point2d const * point_list, long point_count) = 0;
public:
    bool calculate(real_point3d const * points, long count, vector3d const * normal);

protected:
    unsigned char m_storage[364];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template <long k_maximum_points>
inline c_triangulation<k_maximum_points>::c_triangulation(void) {}

template <long k_maximum_points>
inline c_triangulation<k_maximum_points>::~c_triangulation(void) {}

template <long k_maximum_points>
inline bool c_triangulation<k_maximum_points>::calculate(real_point3d const * points, long count, vector3d const * normal)
{
    bool success = false;
    if (count > 2)
    {
        if (!(points) && !assert_handle("point_list", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\triangulation.h", 88)) { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } }
        if (!(static_cast<unsigned long>(count)<=static_cast<unsigned long>(k_maximum_points)) && !assert_handle("point_count<=t_max_points", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\triangulation.h", 89)) { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } }
        real_matrix4x3 rotation;
        matrix4x3_rotation_between_vectors(&rotation, normal, global_up3d);
        real_point2d points2d[k_maximum_points];
        for (long i = 0; i < count; i++)
        {
            real_point3d transformed;
            matrix4x3_transform_point(&rotation, &points[i], &transformed);
            points2d[i].x = transformed.x;
            points2d[i].y = transformed.y;
        }
        success = calculate(points2d, count);
    }
    return success;
}

template <long k_maximum_points>
inline bool c_triangulation<k_maximum_points>::calculate(real_point2d const * point_list, long point_count)
{
    bool success = false;
    if (!(point_list) && !assert_handle("point_list", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\triangulation.h", 114)) { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } }
    if (!(point_count>2) && !assert_handle("point_count>2", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\triangulation.h", 115)) { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } }
    if (!(static_cast<unsigned long>(point_count)<=static_cast<unsigned long>(k_maximum_points)) && !assert_handle("point_count<=t_max_points", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\triangulation.h", 116)) { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } }
    success = internal_calculate(point_list, point_count);
    return success;
}

#endif // __TRIANGULATION_H__


#ifdef __TRIANGULATION_H__
#ifndef __TRIANGULATION_256_SPECIALIZATION_INCLUDED__
#define __TRIANGULATION_256_SPECIALIZATION_INCLUDED__

#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\triangulation.h"

template <>
class c_triangulation<256>
{
public:
    c_triangulation(void)
    {
    }

    ~c_triangulation(void)
    {
    }

    bool calculate(real_point2d const * point_list, long point_count)
    {
        bool result = false;

        vassert_tag_debug_untracked_jul_11_2011(114, point_list, "point_list");
        vassert_tag_debug_untracked_jul_11_2011(115, point_count>2, "point_count>2");
        vassert_tag_debug_untracked_jul_11_2011(116, static_cast<unsigned long>(point_count)<=256, "point_count<=t_max_points");
        result = internal_calculate(point_list, point_count);

        return result;
    }

protected:
    virtual bool internal_calculate(real_point2d const * point_list, long point_count) = 0;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __TRIANGULATION_256_SPECIALIZATION_INCLUDED__
#endif

#ifndef __EAR_TRIANGULATION_H__
#define __EAR_TRIANGULATION_H__
#pragma once

/* ---------- headers */

#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\math\polygon_math.h"
#include "omaha\math\triangulation.h"

/* ---------- constants */

/* ---------- definitions */

struct s_ear_triangle
{
    long i0;
    long i1;
    long i2;
};

template <long k_maximum_points>
class c_ear_triangulation : public c_triangulation<k_maximum_points>
{
public:
    c_ear_triangulation(void);
    ~c_ear_triangulation(void);
    long get_data(s_ear_triangle * triangles, long max_triangles);
private:
    virtual bool internal_calculate(real_point2d const * point_list, long point_count);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template <long k_maximum_points>
inline c_ear_triangulation<k_maximum_points>::c_ear_triangulation(void)
{
    *reinterpret_cast<short *>(this->m_storage) = 0;
}

template <long k_maximum_points>
inline c_ear_triangulation<k_maximum_points>::~c_ear_triangulation(void) {}

template <long k_maximum_points>
inline long c_ear_triangulation<k_maximum_points>::get_data(s_ear_triangle * triangles, long max_triangles)
{
    if (!(*reinterpret_cast<short const *>(this->m_storage)<=max_triangles) && !assert_handle("m_ear_count<=max_triangles", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\ear_triangulation.h", 45)) { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } }
    memcpy(triangles, reinterpret_cast<s_ear_triangle const *>(this->m_storage + 4), (*reinterpret_cast<short const *>(this->m_storage)) * sizeof(s_ear_triangle));
    return *reinterpret_cast<short const *>(this->m_storage);
}

template <long k_maximum_points>
inline bool c_ear_triangulation<k_maximum_points>::internal_calculate(real_point2d const * point_list, long point_count)
{
    bool success = false;
    if (!(static_cast<unsigned long>(point_count)<=static_cast<unsigned long>(k_maximum_points)) && !assert_handle("point_count<=t_max_points", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\ear_triangulation.h", 57)) { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } }
    if (static_cast<unsigned long>(point_count) <= static_cast<unsigned long>(k_maximum_points) && point_count > 2)
    {
        short ear_count = static_cast<short>(point_count - 2);
        short vertex_count = static_cast<short>(point_count);
        short indices[k_maximum_points];
        for (short i = 0; i < point_count; i++)
        {
            indices[i] = i;
        }
        success = true;
        for (long ears_left = ear_count; ears_left > 0; ears_left--)
        {
            long ear_index = find_ear(point_list, static_cast<short>(point_count), indices, vertex_count, false);
            if (ear_index != NONE)
            {
                s_ear_triangle * triangle = &reinterpret_cast<s_ear_triangle *>(this->m_storage + 4)[ear_count - ears_left];
                long prev_idx = (ear_index > 0) ? (ear_index - 1) : (vertex_count - 1);
                long idx_next = (ear_index + 1 < vertex_count) ? (ear_index + 1) : 0;
                triangle->i0 = indices[prev_idx];
                triangle->i1 = indices[ear_index];
                triangle->i2 = indices[idx_next];
                (*reinterpret_cast<short *>(this->m_storage))++;
                for (short * p = &indices[ear_index]; p < &indices[vertex_count]; p++)
                {
                    p[0] = p[1];
                }
                vertex_count--;
            }
            else
            {
                success = false;
                break;
            }
        }
    }
    return success;
}



#endif // __EAR_TRIANGULATION_H__


/* ---------- headers */

#include "omaha\geometry\triangle_strip_utilities.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"

/* ---------- public code */

void count_strip_triangles(unsigned short const * indices, long index_count, long * valid_triangles, long * degenerate_triangles)
{
    assert_decomp(valid_triangles && degenerate_triangles, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\geometry\\triangle_strip_utilities.cpp", 18);

    *valid_triangles = 0;
    *degenerate_triangles = 0;
    if (index_count < 3)
        goto done;

    long current_index = indices[0];
    long next_index = indices[1];
    long i = 2;
    while (i < index_count)
    {
        long last_index = indices[i];
        if (current_index == next_index || current_index == last_index || next_index == last_index)
            ++*degenerate_triangles;
        else
            ++*valid_triangles;

        current_index = next_index;
        next_index = last_index;
        ++i;
    }
done:
    return;
}

long find_next_valid_strip_triangle(unsigned short const * indices, long index_count, long previous_triangle_index)
{
    long triangle_index = NONE;
    long index = previous_triangle_index + 3;
    while (index < index_count)
    {
        long v0 = indices[index - 2];
        long v1 = indices[index - 1];
        long v2 = indices[index];
        if ((index & 1) == 1)
        {
            long temp = v0;
            v0 = v1;
            v1 = temp;
        }

        if (v0 == v1 || v0 == v2 || v1 == v2)
        {
            // Skip degenerate triangles.
        }
        else
        {
            triangle_index = index - 2;
            goto done;
        }
        ++index;
    }
done:
    return triangle_index;
}

long find_triangle(unsigned short a, unsigned short b, unsigned short c, unsigned short const * indices, long index_count, bool triangle_strip, long * rotation)
{
    long index = 2;
    long triangle_index = NONE;
    while (index < index_count)
    {
        long v2 = indices[index - 2];
        long v0 = indices[index - 1];
        long v1 = indices[index];
        triangle_index = index - 2;

        if (triangle_strip)
        {
            if ((index & 1) == 1)
            {
                long temp = v2;
                v2 = v0;
                v0 = temp;
            }
            ++index;
        }
        else
        {
            index += 3;
        }

        if (v2 == a && v0 == b && v1 == c)
        {
            *rotation = 0;
            goto found;
        }
        else if (v2 == b && v0 == c && v1 == a)
        {
            *rotation = 1;
            goto found;
        }
        else if (v2 == c && v0 == a && v1 == b)
        {
            *rotation = 2;
            goto found;
        }
    }
    triangle_index = NONE;
found:
    return triangle_index;
}

long find_triangle_long(long a, long b, long c, long const * indices, long index_count, bool triangle_strip, long * rotation)
{
    long index = 2;
    long triangle_index = NONE;
    while (index < index_count)
    {
        long v2 = indices[index - 2];
        long v0 = indices[index - 1];
        long v1 = indices[index];
        triangle_index = index - 2;

        if (triangle_strip)
        {
            if ((index & 1) == 1)
            {
                long temp = v2;
                v2 = v0;
                v0 = temp;
            }
            ++index;
        }
        else
        {
            index += 3;
        }

        if (v2 == a && v0 == b && v1 == c)
        {
            *rotation = 0;
            goto found;
        }
        else if (v2 == b && v0 == c && v1 == a)
        {
            *rotation = 1;
            goto found;
        }
        else if (v2 == c && v0 == a && v1 == b)
        {
            *rotation = 2;
            goto found;
        }
    }
    triangle_index = NONE;
found:
    return triangle_index;
}

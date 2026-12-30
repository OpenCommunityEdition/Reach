#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\collision_bsp.cpp"

/* ---------- headers */

#include "omaha\physics\collision_bsp_internal.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\physics\breakable_surfaces.h"
#include "omaha\physics\bsp2d.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structures.h"

#include <string.h>

/* ---------- constants */

#define MASK(count) static_cast<dword>((1i64 << (count)) - 1)

float const k_bsp3d_test_pill_epsilon = 1.0f / 4096.0f;
float const k_bsp2d_test_pill_epsilon = 1.0f / 8192.0f;

/* ---------- definitions */

typedef unsigned long dword;

/* ---------- prototypes */

template<typename t_bsp_types>
bool collision_surface_test_point2d_internal(typename t_bsp_types::t_bsp const * bsp, long surface_index, short projection_axis, bool projection_sign, real_point2d const * point);

template<typename t_bsp_types>
bool collision_bsp_test_sphere_internal(typename t_bsp_types::t_bsp const * bsp, c_collision_bsp_test_sphere_flags flags, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * center, float radius, collision_bsp_test_sphere_result * result);

template<typename t_bsp_types>
bool collision_bsp_find_leaf_for_sphere_internal(typename t_bsp_types::t_bsp const * bsp, real_point3d const * center, float radius, long * out_first_leaf_index);

template<typename t_bsp_types>
bool collision_bsp_test_vector_internal(unsigned long flags, typename t_bsp_types::t_bsp const * bsp, s_collision_materials_extant_flags const * collision_materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, float maximum_t, typename t_bsp_types::t_test_vector_result * result);

template<typename t_bsp_types>
bool collision_bsp_test_super_node_internal(unsigned long flags, typename t_bsp_types::t_bsp const * bsp, long super_node_index, long super_node_internal_index, s_collision_materials_extant_flags const * collision_materials_extant_flags, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, float maximum_t, typename t_bsp_types::t_test_vector_result * result);

template<typename t_bsp_types>
bool collision_bsp_test_pill_internal(typename t_bsp_types::t_bsp const * bsp, real_point3d const * point, vector3d const * vector, float radius, float maximum_t, collision_bsp_test_pill_result * result);

template<typename t_bsp_types>
long collision_surface_polygon_internal(typename t_bsp_types::t_bsp const * bsp, long surface_index, real_point3d * points);

template<typename t_bsp_types>
void bsp3d_test_sphere_recursive_internal(test_sphere_data<typename t_bsp_types::t_bsp> * data, long child_index);

template<typename t_bsp_types>
void bsp3d_super_nodes_test_sphere_recursive_internal(test_sphere_data<typename t_bsp_types::t_bsp> * data, long super_node_index, long super_node_internal_index, long depth);

template<typename t_bsp_types>
XMVECTOR collision_bsp_test_vector_initialize_data_and_result(test_vector_data<typename t_bsp_types::t_bsp, typename t_bsp_types::t_test_vector_result> * data, unsigned long flags, typename t_bsp_types::t_bsp const * bsp, s_collision_materials_extant_flags const * collision_materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, float maximum_t, typename t_bsp_types::t_test_vector_result * result);

template<typename t_bsp_types>
bool collision_bsp_super_node_test_vector_recursive_simd(test_vector_data<typename t_bsp_types::t_bsp, typename t_bsp_types::t_test_vector_result> * data, long super_node_index, long super_node_internal_index, long depth, long parent_reference_index, XMVECTOR t_range);

template<typename t_bsp_types>
bool collision_bsp_test_vector_recursive_simd(test_vector_data<typename t_bsp_types::t_bsp, typename t_bsp_types::t_test_vector_result> * data, long child_index, XMVECTOR t_range);

template<typename t_bsp_types>
bool bsp3d_test_pill_recursive(test_pill_data<typename t_bsp_types::t_bsp> * data, long child_index);

template<typename t_bsp_types>
bool bsp3d_super_node_test_pill_recursive(test_pill_data<typename t_bsp_types::t_bsp> * data, long super_node_index, long super_node_internal_index, long depth);

template<typename t_bsp_types>
void prefetch_node(typename t_bsp_types::t_bsp const * bsp, long child_index);

template<typename t_bsp_types>
void bsp2d_test_sphere_recursive(test_sphere_data<typename t_bsp_types::t_bsp> * data, long child_index, long bsp3d_leaf_index);

template<typename t_bsp_types>
long collision_leaf_test_vector(typename t_bsp_types::t_bsp const * bsp, s_collision_materials_extant_flags const * collision_materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, long leaf_index, long plane_index, float t, bool test_surface_flag);

template<typename t_bsp_types>
bool collision_surface_test_point(typename t_bsp_types::t_bsp const * bsp, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, long surface_index, short projection_axis, bool projection_sign, real_point2d const * point);

template<typename t_bsp_types>
bool bsp2d_test_pill_recursive(test_pill_data<typename t_bsp_types::t_bsp> * data, long child_index);

template<typename t_bsp_types>
void collision_surface_test_sphere(test_sphere_data<typename t_bsp_types::t_bsp> * data, long surface_index, long bsp3d_leaf_index);

template<typename t_bsp_types>
bool collision_surface_test_material_extant(typename t_bsp_types::t_bsp const * bsp, s_collision_materials_extant_flags const * collision_materials_extant_flags, long surface_index);

template<typename t_bsp_types>
bool collision_surface_test_pill(test_pill_data<typename t_bsp_types::t_bsp> * data, long surface_index);

extern void add_feature(long * count, long * indices, long * bsp3d_leaf_indices, long index, long bsp3d_leaf_index);
extern bool pill_test_vector(real_point3d const * base, vector3d const * height, float width, real_point3d const * point, vector3d const * vector, float * t_reference, float * u_reference);
extern bool sphere_test_vector(real_point3d const * center, float radius, real_point3d const * point, vector3d const * vector, float * t_reference);

/* ---------- globals */

/* ---------- public code */

float collision_edge_length(c_collision_bsp_reference bsp, long edge_index)
{
    c_collision_edge_reference edge(bsp, edge_index);
    real_point3d const * point0 = c_collision_vertex_reference(bsp, edge.get_vertex_index(0)).get_position();
    real_point3d const * point1 = c_collision_vertex_reference(bsp, edge.get_vertex_index(1)).get_position();

    return distance3d(point0, point1);
}

long collision_surface_edge_count(c_collision_bsp_reference bsp, long surface_index)
{
    long first_edge_index = c_collision_surface_reference(bsp, surface_index).get_first_edge_index();
    long edge_index = first_edge_index;
    long count = 0;

    do
    {
        c_collision_edge_reference edge(bsp, edge_index);
        bool edge_reversed = edge.get_surface_index(1) == surface_index;

        count++;
        edge_index = edge.get_edge_index(edge_reversed);
    }
    while (edge_index != first_edge_index);

    return count;
}

float collision_surface_perimeter(c_collision_bsp_reference bsp, long surface_index)
{
    float perimeter = 0.0f;
    long first_edge_index = c_collision_surface_reference(bsp, surface_index).get_first_edge_index();
    long edge_index = first_edge_index;

    do
    {
        c_collision_edge_reference edge(bsp, edge_index);
        bool edge_reversed = edge.get_surface_index(1) == surface_index;
        real_point3d const * point0 = c_collision_vertex_reference(bsp, edge.get_vertex_index(edge_reversed)).get_position();
        real_point3d const * point1 = c_collision_vertex_reference(bsp, edge.get_vertex_index(!edge_reversed)).get_position();

        perimeter += distance3d(point0, point1);
        edge_index = edge.get_edge_index(edge_reversed);
    }
    while (edge_index != first_edge_index);

    return perimeter;
}

float collision_surface_area(c_collision_bsp_reference bsp, long surface_index)
{
    plane3d plane;
    float area = 0.0f;
    c_collision_surface_reference surface(bsp, surface_index);
    c_collision_edge_reference edge(bsp, surface.get_first_edge_index());
    bool edge_reversed = edge.get_surface_index(1) == surface_index;
    real_point3d const * point0 = c_collision_vertex_reference(bsp, edge.get_vertex_index(edge_reversed)).get_position();

    surface.get_plane(&plane);
    edge = c_collision_edge_reference(bsp, edge.get_edge_index(edge_reversed));
    edge_reversed = edge.get_surface_index(1) == surface_index;

    while (edge.get_edge_index(edge_reversed) != surface.get_first_edge_index())
    {
        real_point3d const * point1 = c_collision_vertex_reference(bsp, edge.get_vertex_index(edge_reversed)).get_position();
        real_point3d const * point2 = c_collision_vertex_reference(bsp, edge.get_vertex_index(!edge_reversed)).get_position();
        vector3d v0;
        vector3d v1;

        vector_from_points3d(point0, point1, &v0);
        vector_from_points3d(point0, point2, &v1);
        area += 0.5f * triple_product3d(&v0, &v1, &plane.n);
        edge = c_collision_edge_reference(bsp, edge.get_edge_index(edge_reversed));
        edge_reversed = edge.get_surface_index(1) == surface_index;
    }

    return MAX(area, 0.0f);
}

real_point3d * collision_surface_project_point2d(c_collision_bsp_reference bsp, long surface_index, short projection_axis, bool projection_sign, real_point2d const * p2d, real_point3d * p3d)
{
    c_collision_surface_reference surface(bsp, surface_index);
    bool negated;
    plane3d const * plane = surface.get_plane(&negated);

    project_point2d(p2d, plane, projection_axis, projection_sign, p3d);

    return p3d;
}

bool collision_surface_find_closest_point2d(c_collision_bsp_reference bsp, long surface_index, long projection_axis, bool projection_sign, real_point2d const * point, real_point2d * result)
{
    bool beyond_last_edge;
    bool before_last_edge;
    bool before_first_edge;
    bool beyond_first_edge;
    long first_edge_index = c_collision_surface_reference(bsp, surface_index).get_first_edge_index();
    long edge_index = first_edge_index;

    do
    {
        c_collision_edge_reference edge(bsp, edge_index);
        bool edge_reversed = edge.get_surface_index(1) == surface_index;
        real_point3d const * p0 = c_collision_vertex_reference(bsp, edge.get_vertex_index(edge_reversed)).get_position();
        real_point3d const * p1 = c_collision_vertex_reference(bsp, edge.get_vertex_index(!edge_reversed)).get_position();
        bool before_this_edge = false;
        bool beyond_this_edge = false;
        real_point2d q0;
        real_point2d q1;
        vector2d v;
        vector2d w;

        project_point3d(p0, static_cast<short>(projection_axis), projection_sign, &q0);
        project_point3d(p1, static_cast<short>(projection_axis), projection_sign, &q1);
        vector_from_points2d(&q0, point, &v);
        vector_from_points2d(&q0, &q1, &w);

        if (cross_product2d(&v, &w) > 0.0f)
        {
            float vw = dot_product2d(&v, &w);

            if (vw < 0.0f)
            {
                before_this_edge = true;
            }
            else
            {
                float ww = magnitude_squared2d(&w);

                if (vw > ww)
                {
                    beyond_this_edge = true;
                }
                else
                {
                    float t = vw / ww;

                    point_from_line2d(&q0, &w, t, result);
                    return false;
                }
            }
        }

        if (edge_index != first_edge_index)
        {
            if ((beyond_last_edge && (before_this_edge || !beyond_this_edge)) || (before_this_edge && (beyond_last_edge || !before_last_edge)))
            {
                *result = q0;
                return false;
            }
        }
        else
        {
            before_first_edge = before_this_edge;
            beyond_first_edge = beyond_this_edge;
        }

        before_last_edge = before_this_edge;
        beyond_last_edge = beyond_this_edge;
        edge_index = edge.get_edge_index(edge_reversed);
    }
    while (edge_index != first_edge_index);

    if ((beyond_last_edge && (before_first_edge || !beyond_first_edge)) || (before_first_edge && (beyond_last_edge || !before_last_edge)))
    {
        c_collision_edge_reference edge(bsp, edge_index);
        bool edge_reversed = edge.get_surface_index(1) == surface_index;
        real_point3d const * p = c_collision_vertex_reference(bsp, edge.get_vertex_index(edge_reversed)).get_position();

        project_point3d(p, static_cast<short>(projection_axis), projection_sign, result);
        return false;
    }

    *result = *point;

    return true;
}

bool collision_surface_test_line2d(c_collision_bsp_reference bsp, long surface_index, long projection_axis, bool projection_sign, real_point2d const * point, vector2d const * vector, collision_surface_test_line2d_result * result)
{
    long first_edge_index = c_collision_surface_reference(bsp, surface_index).get_first_edge_index();
    long edge_index = first_edge_index;

    result->enter_t = k_real_min;
    result->enter_edge_index = NONE;
    result->enter_surface_index = NONE;
    result->exit_t = k_real_max;
    result->exit_edge_index = NONE;
    result->exit_surface_index = NONE;

    do
    {
        c_collision_edge_reference edge(bsp, edge_index);
        bool edge_reversed = edge.get_surface_index(1) == surface_index;
        real_point2d const * q0 = reinterpret_cast<real_point2d const *>(c_collision_vertex_reference(bsp, edge.get_vertex_index(0)).get_position());
        real_point2d const * q1 = reinterpret_cast<real_point2d const *>(c_collision_vertex_reference(bsp, edge.get_vertex_index(1)).get_position());
        vector2d w;
        vector2d x;
        float vw;
        float wx;

        vector_from_points2d(q0, q1, &w);
        vector_from_points2d(q0, point, &x);
        vw = cross_product2d(vector, &w);
        wx = cross_product2d(&w, &x);

        if (vw != 0.0f)
        {
            float t = wx / vw;

            if ((vw < 0.0f) != edge_reversed)
            {
                if (result->enter_t < t)
                {
                    result->enter_t = t;
                    result->enter_edge_index = edge_index;
                    result->enter_surface_index = edge.get_surface_index(!edge_reversed);
                }
            }
            else
            {
                if (result->exit_t > t)
                {
                    result->exit_t = t;
                    result->exit_edge_index = edge_index;
                    result->exit_surface_index = edge.get_surface_index(!edge_reversed);
                }
            }
        }
        else
        {
            if ((wx < 0.0f) != edge_reversed)
            {
                result->enter_t = k_real_max;
                result->enter_edge_index = edge_index;
                result->enter_surface_index = edge.get_surface_index(!edge_reversed);
                result->exit_t = k_real_min;
                result->exit_edge_index = edge_index;
                result->exit_surface_index = edge.get_surface_index(!edge_reversed);
            }
        }

        edge_index = edge.get_edge_index(edge_reversed);
    }
    while (edge_index != first_edge_index);

    return result->enter_t > result->exit_t;
}

bool collision_bsp_test_sphere(c_collision_bsp_reference bsp, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * center, float radius, collision_bsp_test_sphere_result * result)
{
    c_collision_bsp_test_sphere_flags flags;

    flags.clear();
    flags.set(_collision_bsp_test_sphere_test_leaves_bit, true);
    flags.set(_collision_bsp_test_sphere_test_geometry_bit, true);

    return collision_bsp_test_sphere(bsp, flags, breakable_surface_set_count, breakable_surface_sets, center, radius, result);
}

void c_collision_bsp_test_vector_full_result::init(float maximum_t)
{
    c_collision_bsp_test_vector_result::init(maximum_t);
    memset(&leaf_cluster_indices, NONE, sizeof(leaf_cluster_indices));
    super_node_count = 0;
    leaf_count = 0;
    last_leaf_index = NONE;
}

void c_collision_bsp_test_vector_result::init(float maximum_t)
{
    t = maximum_t;
}

long c_collision_bsp_test_vector_full_result::get_last_leaf_index(void) const
{
    return leaf_count != 0 ? leaf_indices[leaf_count - 1] : NONE;
}

long c_collision_bsp_test_vector_full_result::get_first_leaf_index(void) const
{
    return leaf_count != 0 ? leaf_indices[0] : NONE;
}

void render_debug_collision_vertex(c_collision_bsp_reference bsp, long vertex_index, real_matrix4x3 const * matrix, float size, argb_color const * color)
{
    real_point3d transformed_point;
    real_point3d const * point = c_collision_vertex_reference(bsp, vertex_index).get_position();

    if (matrix != NULL)
    {
        point = matrix4x3_transform_point(matrix, point, &transformed_point);
    }

    render_debug_point(true, point, size, color);
}

void render_debug_collision_edge(c_collision_bsp_reference bsp, long edge_index, real_matrix4x3 const * matrix, argb_color const * color)
{
    real_point3d transformed_point0;
    real_point3d transformed_point1;
    c_collision_edge_reference edge(bsp, edge_index);
    real_point3d const * p0 = c_collision_vertex_reference(bsp, edge.get_vertex_index(0)).get_position();
    real_point3d const * point1 = c_collision_vertex_reference(bsp, edge.get_vertex_index(1)).get_position();

    if (matrix != NULL)
    {
        p0 = matrix4x3_transform_point(matrix, p0, &transformed_point0);
        point1 = matrix4x3_transform_point(matrix, point1, &transformed_point1);
    }

    render_debug_line(true, p0, point1, color);
}

void render_debug_collision_surface(c_collision_bsp_reference bsp, long surface_index, real_matrix4x3 const * matrix, argb_color const * line_color, argb_color const * fill_color, bool fill, bool draw_edges)
{
    c_collision_surface_reference surface(bsp, surface_index);
    c_render_debug_line_drawer line_drawer;
    long edge_index = surface.get_first_edge_index();
    short point_count = 0;
    real_point3d points[MAXIMUM_VERTICES_PER_COLLISION_SURFACE];

    assert_tag_debug_untracked_jul_11_2011(2194, !TEST_BIT(surface.get_flags(), _collision_surface_invalid_bit));
    assert_tag_debug_untracked_jul_11_2011(2195, line_color);
    line_drawer.set_color(line_color);

    do
    {
        c_collision_edge_reference collision_edge(bsp, edge_index);
        bool edge_reversed = collision_edge.get_surface_index(1) == surface_index;
        c_collision_vertex_reference vertex0(bsp, collision_edge.get_vertex_index(edge_reversed));
        real_point3d point0 = *vertex0.get_position();

        assert_tag_debug_untracked_jul_11_2011(2206, point_count<NUMBEROF(points));

        if (matrix != NULL)
        {
            matrix4x3_transform_point(matrix, &point0, &point0);
        }

        points[point_count] = point0;
        point_count++;

        if (draw_edges)
        {
            c_collision_vertex_reference vertex1(bsp, collision_edge.get_vertex_index(!edge_reversed));
            real_point3d point1 = *vertex1.get_position();

            if (matrix != NULL)
            {
                matrix4x3_transform_point(matrix, &point1, &point1);
            }

            line_drawer.add_line_3d_unclipped(&point0, &point1);
        }

        edge_index = collision_edge.get_edge_index(edge_reversed);
    }
    while (edge_index != surface.get_first_edge_index());

    if (fill)
    {
        plane3d plane;

        surface.get_plane(&plane);
        assert_tag_debug_untracked_jul_11_2011(2237, fill_color);
        render_debug_concave_polygon(points, point_count, fill_color, &plane.n);
    }

    if (!draw_edges)
    {
        render_debug_polygon_edges(points, point_count, line_color);
    }
}

void render_debug_collision_bsp(c_collision_bsp_reference bsp, real_matrix4x3 const * matrix, argb_color const * line_color, argb_color const * fill_color, bool fill, bool color_edges_by_length)
{
    assert_tag_debug_untracked_jul_11_2011(2262, line_color);

    if (fill)
    {
        for (long surface_index = 0; surface_index < bsp.get_surface_count(); surface_index++)
        {
            c_collision_surface_reference surface(bsp, surface_index);

            if (!TEST_BIT(surface.get_flags(), _collision_surface_invalid_bit))
            {
                render_debug_collision_surface(bsp, surface_index, matrix, line_color, fill_color, true, false);
            }
        }
    }
    else
    {
        c_render_debug_line_drawer line_drawer;

        line_drawer.set_color(line_color);

        for (long edge_index = 0; edge_index < bsp.get_edge_count(); edge_index++)
        {
            c_collision_edge_reference edge(bsp, edge_index);
            c_collision_vertex_reference vertex_a(bsp, edge.get_vertex_index(0));
            c_collision_vertex_reference vertex_b(bsp, edge.get_vertex_index(1));
            real_point3d start_point;
            real_point3d point1;

            if (matrix != NULL)
            {
                matrix4x3_transform_point(matrix, vertex_a.get_position(), &start_point);
                matrix4x3_transform_point(matrix, vertex_b.get_position(), &point1);
            }

            if (color_edges_by_length)
            {
                float log_length = 0.5f * log10(distance_squared3d(&start_point, &point1));

                if (log_length < k_log_complex_geometry_edge_length_cutoff)
                {
                    float length_fraction = (real_pin(log_length, k_log_complex_geometry_edge_length_min, k_log_complex_geometry_edge_length_max) - k_log_complex_geometry_edge_length_min) / (k_log_complex_geometry_edge_length_max - k_log_complex_geometry_edge_length_min);
                    float inverse_fraction = 1.0f - length_fraction;
                    argb_color edge_color;

                    line_drawer.set_color(set_real_argb_color(&edge_color, 1.0f, inverse_fraction, 0.0f, length_fraction));
                    line_drawer.add_line_3d_unclipped(&start_point, &point1);
                }
            }
            else
            {
                line_drawer.add_line_3d_unclipped(&start_point, &point1);
            }
        }
    }
}

bool collision_surface_test_point2d(c_collision_bsp_reference bsp, long surface_index, short projection_axis, bool projection_sign, real_point2d const * point)
{
    if (bsp.get_small_bsp() != NULL)
    {
        return collision_surface_test_point2d_internal<s_small_lite_results_collision_bsp_types>(bsp.get_small_bsp(), surface_index, projection_axis, projection_sign, point);
    }
    else
    {
        return collision_surface_test_point2d_internal<s_large_lite_results_collision_bsp_types>(bsp.get_large_bsp(), surface_index, projection_axis, projection_sign, point);
    }
}

bool collision_bsp_test_sphere(c_collision_bsp_reference bsp, c_collision_bsp_test_sphere_flags flags, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * center, float radius, collision_bsp_test_sphere_result * result)
{
    if (bsp.get_small_bsp() != NULL)
    {
        return collision_bsp_test_sphere_internal<s_small_lite_results_collision_bsp_types>(bsp.get_small_bsp(), flags, breakable_surface_set_count, breakable_surface_sets, center, radius, result);
    }
    else
    {
        return collision_bsp_test_sphere_internal<s_large_lite_results_collision_bsp_types>(bsp.get_large_bsp(), flags, breakable_surface_set_count, breakable_surface_sets, center, radius, result);
    }
}

bool collision_bsp_find_leaf_for_sphere(c_collision_bsp_reference bsp, real_point3d const * center, float radius, long * out_first_leaf_index)
{
    if (bsp.get_small_bsp() != NULL)
    {
        return collision_bsp_find_leaf_for_sphere_internal<s_small_lite_results_collision_bsp_types>(bsp.get_small_bsp(), center, radius, out_first_leaf_index);
    }
    else
    {
        return collision_bsp_find_leaf_for_sphere_internal<s_large_lite_results_collision_bsp_types>(bsp.get_large_bsp(), center, radius, out_first_leaf_index);
    }
}

bool collision_bsp_test_vector(unsigned long flags, c_collision_bsp_reference bsp, s_collision_materials_extant_flags const * collision_materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, float maximum_t, c_collision_bsp_test_vector_result * result)
{
    if (bsp.get_small_bsp() != NULL)
    {
        return collision_bsp_test_vector_internal<s_small_lite_results_collision_bsp_types>(flags, bsp.get_small_bsp(), collision_materials_extant_flags, breakable_surface_set_count, breakable_surface_sets, point, vector, maximum_t, result);
    }
    else
    {
        return collision_bsp_test_vector_internal<s_large_lite_results_collision_bsp_types>(flags, bsp.get_large_bsp(), collision_materials_extant_flags, breakable_surface_set_count, breakable_surface_sets, point, vector, maximum_t, result);
    }
}

bool collision_bsp_test_vector(unsigned long flags, c_collision_bsp_reference bsp, s_collision_materials_extant_flags const * collision_materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, float maximum_t, c_collision_bsp_test_vector_full_result * result)
{
    if (bsp.get_small_bsp() != NULL)
    {
        return collision_bsp_test_vector_internal<s_small_full_results_collision_bsp_types>(flags, bsp.get_small_bsp(), collision_materials_extant_flags, breakable_surface_set_count, breakable_surface_sets, point, vector, maximum_t, result);
    }
    else
    {
        return collision_bsp_test_vector_internal<s_large_full_results_collision_bsp_types>(flags, bsp.get_large_bsp(), collision_materials_extant_flags, breakable_surface_set_count, breakable_surface_sets, point, vector, maximum_t, result);
    }
}

bool collision_bsp_test_super_node(unsigned long flags, c_collision_bsp_reference bsp, long super_node_index, long super_node_internal_index, s_collision_materials_extant_flags const * collision_materials_extant_flags, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, float maximum_t, c_collision_bsp_test_vector_full_attached_result * result)
{
    if (bsp.get_small_bsp() != NULL)
    {
        return collision_bsp_test_super_node_internal<s_small_full_attached_results_collision_bsp_types>(flags, bsp.get_small_bsp(), super_node_index, super_node_internal_index, collision_materials_extant_flags, breakable_surface_set_count, breakable_surface_sets, point, vector, k_real_max, result);
    }
    else
    {
        return collision_bsp_test_super_node_internal<s_large_full_attached_results_collision_bsp_types>(flags, bsp.get_large_bsp(), super_node_index, super_node_internal_index, collision_materials_extant_flags, breakable_surface_set_count, breakable_surface_sets, point, vector, k_real_max, result);
    }
}

bool collision_bsp_test_pill(c_collision_bsp_reference bsp, real_point3d const * point, vector3d const * vector, float radius, float maximum_t, collision_bsp_test_pill_result * result)
{
    if (bsp.get_small_bsp() != NULL)
    {
        return collision_bsp_test_pill_internal<s_small_lite_results_collision_bsp_types>(bsp.get_small_bsp(), point, vector, radius, maximum_t, result);
    }
    else
    {
        return collision_bsp_test_pill_internal<s_large_lite_results_collision_bsp_types>(bsp.get_large_bsp(), point, vector, radius, maximum_t, result);
    }
}

long collision_surface_polygon(c_collision_bsp_reference bsp, long surface_index, real_point3d * points)
{
    if (bsp.get_small_bsp() != NULL)
    {
        return collision_surface_polygon_internal<s_small_lite_results_collision_bsp_types>(bsp.get_small_bsp(), surface_index, points);
    }
    else
    {
        return collision_surface_polygon_internal<s_large_lite_results_collision_bsp_types>(bsp.get_large_bsp(), surface_index, points);
    }
}

long collision_surface_polygon(collision_bsp const * bsp, long surface_index, real_point3d * points)
{
    return collision_surface_polygon_internal<s_small_lite_results_collision_bsp_types>(bsp, surface_index, points);
}

long collision_surface_polygon(large_collision_bsp const * bsp, long surface_index, real_point3d * points)
{
    return collision_surface_polygon_internal<s_large_lite_results_collision_bsp_types>(bsp, surface_index, points);
}

/* ---------- private code */

inline long s_small_bsp3d_types::bsp3d_child_index_from_node_index(long node_index)
{
    return node_index;
}

inline long s_small_bsp3d_types::bsp3d_plane_designator(long plane_index, bool negated)
{
    return static_cast<short>((plane_index & 0x7FFF) | (negated ? 0x8000 : 0));
}

inline long s_small_bsp3d_types::bsp3d_plane_index(long plane_designator)
{
    return plane_designator & 0x7FFF;
}

inline bool s_small_bsp3d_types::bsp3d_plane_is_negated(long plane_designator)
{
    return (plane_designator & 0x8000) != 0;
}

inline bsp3d_node * s_small_bsp3d_types::bsp3d_get_node(bsp3d const * bsp, long node_index)
{
    return static_cast<bsp3d_node *>(tag_block_get_element_with_size(&bsp->nodes, node_index, sizeof(bsp3d_node)));
}

inline plane3d const * s_small_bsp3d_types::bsp3d_get_plane(bsp3d const * bsp, long plane_index)
{
    return static_cast<plane3d const *>(tag_block_get_element_with_size(&bsp->planes, plane_index, sizeof(plane3d)));
}

inline large_bsp3d_node * s_large_bsp3d_types::bsp3d_get_node(large_bsp3d const * bsp, long node_index)
{
    return static_cast<large_bsp3d_node *>(tag_block_get_element_with_size(&bsp->nodes, node_index, sizeof(large_bsp3d_node)));
}

inline plane3d const * s_large_bsp3d_types::bsp3d_get_plane(large_bsp3d const * bsp, long plane_index)
{
    return static_cast<plane3d const *>(tag_block_get_element_with_size(&bsp->planes, plane_index, sizeof(plane3d)));
}

inline bool s_small_bsp2d_types::bsp2d_child_index_is_node(long child_index)
{
    return (child_index & 0x8000) == 0;
}

inline long s_small_bsp2d_types::bsp2d_node_index_from_child_index(long child_index)
{
    return child_index & 0x7FFF;
}

inline long s_small_bsp2d_types::bsp2d_leaf_index_from_child_index(long child_index)
{
    return child_index & 0x7FFF;
}

inline bsp2d_node const * s_small_bsp2d_types::bsp2d_get_node(bsp2d const * bsp, long node_index)
{
    return static_cast<bsp2d_node const *>(tag_block_get_element_with_size(&bsp->nodes, node_index, sizeof(bsp2d_node)));
}

inline bool s_large_bsp2d_types::bsp2d_child_index_is_node(long child_index)
{
    return (child_index & 0x80000000) == 0;
}

inline long s_large_bsp2d_types::bsp2d_node_index_from_child_index(long child_index)
{
    return child_index;
}

inline long s_large_bsp2d_types::bsp2d_leaf_index_from_child_index(long child_index)
{
    return child_index & 0x7FFFFFFF;
}

inline large_bsp2d_node const * s_large_bsp2d_types::bsp2d_get_node(large_bsp2d const * bsp, long node_index)
{
    return static_cast<large_bsp2d_node const *>(tag_block_get_element_with_size(&bsp->nodes, node_index, sizeof(large_bsp2d_node)));
}

inline collision_surface const * s_small_bsp_types::collision_bsp_get_surface(collision_bsp const * bsp, long surface_index)
{
    return static_cast<collision_surface const *>(tag_block_get_element_with_size(&bsp->surfaces, surface_index, sizeof(collision_surface)));
}

inline collision_edge const * s_small_bsp_types::collision_bsp_get_edge(collision_bsp const * bsp, long edge_index)
{
    return static_cast<collision_edge const *>(tag_block_get_element_with_size(&bsp->edges, edge_index, sizeof(collision_edge)));
}

inline collision_vertex const * s_small_bsp_types::collision_bsp_get_vertex(collision_bsp const * bsp, long vertex_index)
{
    return static_cast<collision_vertex const *>(tag_block_get_element_with_size(&bsp->vertices, vertex_index, sizeof(collision_vertex)));
}

inline bsp3d_node const * s_small_bsp_types::collision_bsp_get_bsp3d_node(collision_bsp const * bsp, long node_index)
{
    return s_small_bsp3d_types::bsp3d_get_node(bsp, node_index);
}

inline collision_leaf const * s_small_bsp_types::collision_bsp_get_leaf(collision_bsp const * bsp, long leaf_index)
{
    return static_cast<collision_leaf const *>(tag_block_get_element_with_size(&bsp->leaves, leaf_index, sizeof(collision_leaf)));
}

inline plane3d const * s_small_bsp_types::collision_bsp_get_plane(collision_bsp const * bsp, long plane_index)
{
    return s_small_bsp3d_types::bsp3d_get_plane(bsp, plane_index);
}

inline bsp2d_reference const * s_small_bsp_types::collision_bsp_get_bsp2d_reference(collision_bsp const * bsp, long reference_index)
{
    return static_cast<bsp2d_reference const *>(tag_block_get_element_with_size(&bsp->bsp2d_references, reference_index, sizeof(bsp2d_reference)));
}

inline bsp2d_node const * s_small_bsp_types::collision_bsp_get_bsp2d_node(collision_bsp const * bsp, long node_index)
{
    return s_small_bsp2d_types::bsp2d_get_node(reinterpret_cast<bsp2d const *>(&bsp->bsp2d_nodes), node_index);
}

inline large_collision_surface const * s_large_bsp_types::collision_bsp_get_surface(large_collision_bsp const * bsp, long surface_index)
{
    return static_cast<large_collision_surface const *>(tag_block_get_element_with_size(&bsp->surfaces, surface_index, sizeof(large_collision_surface)));
}

inline large_collision_edge const * s_large_bsp_types::collision_bsp_get_edge(large_collision_bsp const * bsp, long edge_index)
{
    return static_cast<large_collision_edge const *>(tag_block_get_element_with_size(&bsp->edges, edge_index, sizeof(large_collision_edge)));
}

inline large_collision_vertex const * s_large_bsp_types::collision_bsp_get_vertex(large_collision_bsp const * bsp, long vertex_index)
{
    return static_cast<large_collision_vertex const *>(tag_block_get_element_with_size(&bsp->vertices, vertex_index, sizeof(large_collision_vertex)));
}

inline large_bsp3d_node const * s_large_bsp_types::collision_bsp_get_bsp3d_node(large_collision_bsp const * bsp, long node_index)
{
    return s_large_bsp3d_types::bsp3d_get_node(bsp, node_index);
}

inline large_collision_leaf const * s_large_bsp_types::collision_bsp_get_leaf(large_collision_bsp const * bsp, long leaf_index)
{
    return static_cast<large_collision_leaf const *>(tag_block_get_element_with_size(&bsp->leaves, leaf_index, sizeof(large_collision_leaf)));
}

inline plane3d const * s_large_bsp_types::collision_bsp_get_plane(large_collision_bsp const * bsp, long plane_index)
{
    return s_large_bsp3d_types::bsp3d_get_plane(bsp, plane_index);
}

inline large_bsp2d_reference const * s_large_bsp_types::collision_bsp_get_bsp2d_reference(large_collision_bsp const * bsp, long reference_index)
{
    return static_cast<large_bsp2d_reference const *>(tag_block_get_element_with_size(&bsp->bsp2d_references, reference_index, sizeof(large_bsp2d_reference)));
}

inline large_bsp2d_node const * s_large_bsp_types::collision_bsp_get_bsp2d_node(large_collision_bsp const * bsp, long node_index)
{
    return s_large_bsp2d_types::bsp2d_get_node(reinterpret_cast<large_bsp2d const *>(&bsp->bsp2d_nodes), node_index);
}

inline float plane3d_distance_to_point_safe(XMVECTOR plane, XMVECTOR point)
{
    return XMVectorGetX(XMVector3Dot(plane, point)) - XMVectorGetW(plane);
}

inline void sse_prefetch_L1(void const * address)
{
}

inline bool c_collision_bsp_test_vector_result::test_point(real_point3d const * point, vector3d const * vector, XMVECTOR t_vector) const
{
    return true;
}

inline long c_collision_bsp_test_vector_full_result::write_super_node(long super_node_index, long super_node_internal_index, long parent_reference_index, bool terminal)
{
    assert_tag_debug_untracked_jul_11_2011(1098, super_node_index==NONE || VALID_INDEX(super_node_internal_index, k_super_node_node_count+k_super_node_child_indices_count));

    long reference_index = NONE;

    if (super_node_count < k_maximum_super_nodes_per_test)
    {
        reference_index = super_node_count;

        s_super_node_reference * reference = &super_nodes[reference_index];

        reference->next_reference_index = static_cast<short>(parent_reference_index);
        reference->super_node_index = static_cast<short>(super_node_index);
        reference->node_index = static_cast<short>(super_node_internal_index);
        reference->starting_leaf_index_index = static_cast<short>(leaf_count);
        reference->leaf_count = 0;
        reference->terminal = terminal;

        assert_tag_debug_untracked_jul_11_2011(1115, (super_node_count&MASK(k_int32_bits_bits))==static_cast<dword>(super_node_count%k_int32_bits));

        super_node_count++;
    }

    return reference_index;
}

inline void c_collision_bsp_test_vector_full_result::write_leaf(long new_leaf_index)
{
    leaf_count = write_leaf(new_leaf_index, leaf_count);
}

inline long c_collision_bsp_test_vector_full_result::write_leaf(long new_leaf_index, long input_leaf_count)
{
    long added_count = input_leaf_count < k_maximum_leaves_per_test ? 1 : 0;

    input_leaf_count += added_count;
    leaf_indices[input_leaf_count - 1] = new_leaf_index;
    super_nodes[super_node_count - 1].leaf_count += added_count;

    assert_tag_debug_untracked_jul_11_2011(1142, super_nodes[super_node_count-1].starting_leaf_index_index+super_nodes[super_node_count-1].leaf_count == input_leaf_count);

    last_leaf_index = new_leaf_index != NONE ? new_leaf_index : last_leaf_index;

    return input_leaf_count;
}

inline bool c_collision_bsp_test_vector_full_attached_result::test_point(real_point3d const * point, vector3d const * vector, XMVECTOR t_vector) const
{
    float t = XMVectorGetX(t_vector);
    s_super_node_reference const & super_node_reference = super_nodes[super_node_count - 1];
    s_static_array<long, k_structure_context_storage_count> structure_storage;
    structure_context const * context = structure_context_get(structure_bsp_index, &structure_storage);
    structure_bsp const * structure = context->bsp;
    s_structure_super_node_mapping const * super_node_mapping = static_cast<s_structure_super_node_mapping const *>(tag_block_get_element_with_size(&context->super_node_mappings, super_node_reference.super_node_index, sizeof(s_structure_super_node_mapping)));
    unsigned long aabb_mask = super_node_mapping->aabb_mask & MASK(super_node_reference.node_index);
    long aabb_index = count_bits(aabb_mask) + super_node_mapping->first_aabb_index;
    real_rectangle3d const * bounds = static_cast<real_rectangle3d const *>(tag_block_get_element_with_size(&structure->super_node_aabbs, aabb_index, sizeof(real_rectangle3d)));
    real_point3d hit_point;

    point_from_line3d(point, vector, t, &hit_point);

    return point_in_rectangle3d(&hit_point, bounds);
}

template<typename t_bsp_types>
bool collision_surface_test_point2d_internal(typename t_bsp_types::t_bsp const * bsp, long surface_index, short projection_axis, bool projection_sign, real_point2d const * point)
{
    long first_edge_index = COLLISION_SURFACE_VIEW(t_bsp_types::collision_bsp_get_surface(bsp, surface_index))->first_edge_index;
    long edge_index = first_edge_index;

    do
    {
        typename t_bsp_types::t_edge const * edge = t_bsp_types::collision_bsp_get_edge(bsp, edge_index);
        bool edge_reversed = edge->surface_indices[1] == surface_index;
        real_point3d const * p0 = &t_bsp_types::collision_bsp_get_vertex(bsp, edge->vertex_indices[edge_reversed])->point;
        real_point3d const * p1 = &t_bsp_types::collision_bsp_get_vertex(bsp, edge->vertex_indices[!edge_reversed])->point;
        real_point2d q0;
        real_point2d q1;
        vector2d x0;
        vector2d x1;

        project_point3d(p0, projection_axis, projection_sign, &q0);
        project_point3d(p1, projection_axis, projection_sign, &q1);
        vector_from_points2d(&q0, point, &x0);
        vector_from_points2d(&q1, point, &x1);

        if (cross_product2d(&x0, &x1) > 0.0f)
        {
            return false;
        }

        edge_index = edge->edge_indices[edge_reversed];
    }
    while (edge_index != first_edge_index);

    return true;
}

template<typename t_bsp_types>
bool collision_bsp_test_sphere_internal(typename t_bsp_types::t_bsp const * bsp, c_collision_bsp_test_sphere_flags flags, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * center, float radius, collision_bsp_test_sphere_result * result)
{
    test_sphere_data<typename t_bsp_types::t_bsp> data;

    data.flags = flags;
    data.bsp = bsp;
    data.breakable_surface_set_count = static_cast<short>(breakable_surface_set_count);
    data.breakable_surface_sets = breakable_surface_sets;
    data.center = center;
    data.radius = radius;
    data.result = result;
    data.stack_depth = 0;

    result->leaf_count = 0;
    result->surface_count = 0;
    result->edge_count = 0;
    result->vertex_count = 0;

    if (bsp->super_nodes.count == 0)
    {
        bsp3d_test_sphere_recursive_internal<t_bsp_types>(&data, 0);
    }
    else
    {
        bsp3d_super_nodes_test_sphere_recursive_internal<t_bsp_types>(&data, 0, 0, 0);
    }

    return result->surface_count > 0 || result->edge_count > 0 || result->vertex_count > 0;
}

template<typename t_bsp_types>
bool collision_bsp_find_leaf_for_sphere_internal(typename t_bsp_types::t_bsp const * bsp, real_point3d const * center, float radius, long * out_first_leaf_index)
{
    test_sphere_data<typename t_bsp_types::t_bsp> data;
    collision_bsp_test_sphere_result result;

    data.flags.clear();
    data.flags.set(_collision_bsp_test_sphere_early_out_bit, true);
    data.flags.set(_collision_bsp_test_sphere_test_geometry_bit, true);
    data.bsp = bsp;
    data.breakable_surface_set_count = 0;
    data.breakable_surface_sets = NULL;
    data.center = center;
    data.radius = radius;
    data.result = &result;
    data.stack_depth = 0;

    result.leaf_count = 0;
    result.surface_count = 0;
    result.edge_count = 0;
    result.vertex_count = 0;

    if (bsp->super_nodes.count == 0)
    {
        bsp3d_test_sphere_recursive_internal<t_bsp_types>(&data, 0);
    }
    else
    {
        bsp3d_super_nodes_test_sphere_recursive_internal<t_bsp_types>(&data, 0, 0, 0);
    }

    *out_first_leaf_index = result.surface_count > 0 ? result.surface_padding[0] : NONE;

    return *out_first_leaf_index != NONE;
}

template<typename t_bsp_types>
bool collision_bsp_test_vector_internal(unsigned long flags, typename t_bsp_types::t_bsp const * bsp, s_collision_materials_extant_flags const * collision_materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, float maximum_t, typename t_bsp_types::t_test_vector_result * result)
{
    test_vector_data<typename t_bsp_types::t_bsp, typename t_bsp_types::t_test_vector_result> data;
    XMVECTOR t_bounds = collision_bsp_test_vector_initialize_data_and_result<t_bsp_types>(&data, flags, bsp, collision_materials_extant_flags, breakable_surface_set_count, breakable_surface_sets, point, vector, maximum_t, result);
    bool hit = false;

    if (bsp->super_nodes.count != 0)
    {
        hit = collision_bsp_super_node_test_vector_recursive_simd<t_bsp_types>(&data, 0, 0, 0, NONE, t_bounds);
    }
    else
    {
        result->write_super_node(NONE, NONE, NONE, false);
        hit = collision_bsp_test_vector_recursive_simd<t_bsp_types>(&data, 0, t_bounds);
    }

    return hit;
}

template<typename t_bsp_types>
bool collision_bsp_test_super_node_internal(unsigned long flags, typename t_bsp_types::t_bsp const * bsp, long super_node_index, long super_node_internal_index, s_collision_materials_extant_flags const * collision_materials_extant_flags, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, float maximum_t, typename t_bsp_types::t_test_vector_result * result)
{
    test_vector_data<typename t_bsp_types::t_bsp, typename t_bsp_types::t_test_vector_result> data;
    XMVECTOR t_bounds = collision_bsp_test_vector_initialize_data_and_result<t_bsp_types>(&data, flags, bsp, collision_materials_extant_flags, static_cast<short>(breakable_surface_set_count), breakable_surface_sets, point, vector, maximum_t, result);
    long node_depth = highest_bit_set(super_node_internal_index + 1);

    vassert_tag_debug_untracked_jul_11_2011(1256, bsp->super_nodes.count!=0, "bsp->bsp3d.super_nodes.count!=0");

    return collision_bsp_super_node_test_vector_recursive_simd<t_bsp_types>(&data, super_node_index, super_node_internal_index, node_depth, NONE, t_bounds);
}

template<typename t_bsp_types>
bool collision_bsp_test_pill_internal(typename t_bsp_types::t_bsp const * bsp, real_point3d const * point, vector3d const * vector, float radius, float maximum_t, collision_bsp_test_pill_result * result)
{
    test_pill_data<typename t_bsp_types::t_bsp> data;

    data.bsp = bsp;
    data.point = point;
    data.vector = vector;
    data.radius = radius;
    data.result = result;
    data.stack_depth = 0;

    result->t = real_max(maximum_t, 0.0f);
    result->leaf_count = 0;

    if (bsp->super_nodes.count == 0)
    {
        return bsp3d_test_pill_recursive<t_bsp_types>(&data, 0);
    }
    else
    {
        return bsp3d_super_node_test_pill_recursive<t_bsp_types>(&data, 0, 0, 0);
    }
}

template<typename t_bsp_types>
long collision_surface_polygon_internal(typename t_bsp_types::t_bsp const * bsp, long surface_index, real_point3d * points)
{
    long point_count = 0;
    long first_edge_index = COLLISION_SURFACE_VIEW(t_bsp_types::collision_bsp_get_surface(bsp, surface_index))->first_edge_index;
    long edge_index = first_edge_index;

    do
    {
        typename t_bsp_types::t_edge const * edge = t_bsp_types::collision_bsp_get_edge(bsp, edge_index);
        bool edge_reversed = edge->surface_indices[1] == surface_index;
        typename t_bsp_types::t_vertex const * vertex = t_bsp_types::collision_bsp_get_vertex(bsp, edge->vertex_indices[edge_reversed]);

        assert_tag_debug_untracked_jul_11_2011(274, point_count<MAXIMUM_VERTICES_PER_COLLISION_SURFACE);

        points[point_count] = vertex->point;
        point_count++;
        edge_index = edge->edge_indices[edge_reversed];
    }
    while (edge_index != first_edge_index);

    return point_count;
}

template<typename t_bsp_types>
void bsp3d_test_sphere_recursive_internal(test_sphere_data<typename t_bsp_types::t_bsp> * data, long child_index)
{
    typedef typename t_bsp_types::t_bsp3d_types t_bsp3d_types;
    typename t_bsp_types::t_bsp const * bsp = data->bsp;

    if (t_bsp3d_types::bsp3d_child_index_is_node(child_index))
    {
        typename t_bsp3d_types::t_node const * node = t_bsp_types::collision_bsp_get_bsp3d_node(bsp, t_bsp3d_types::bsp3d_child_index_from_node_index(child_index));
        long below_index = node->get_child_index(false);
        long above_index = node->get_child_index(true);

        prefetch_node<t_bsp_types>(bsp, below_index);
        prefetch_node<t_bsp_types>(bsp, above_index);

        plane3d const * plane = t_bsp_types::collision_bsp_get_plane(bsp, static_cast<long>(node->plane_index));
        float d = plane3d_distance_to_point(plane, data->center);
        bool below = d < data->radius;
        bool above = d > -data->radius;

        if (above && below)
        {
            assert_tag_debug_untracked_jul_11_2011(565, data->stack_depth>=0 && data->stack_depth<MAXIMUM_BSP3D_DEPTH);
            data->plane_stack[data->stack_depth] = t_bsp3d_types::bsp3d_plane_designator(static_cast<long>(node->plane_index), true);
            data->stack_depth++;
            bsp3d_test_sphere_recursive_internal<t_bsp_types>(data, below_index);

            if (data->flags.test(_collision_bsp_test_sphere_early_out_bit) && (data->result->surface_count != 0 || data->result->edge_count != 0 || data->result->vertex_count != 0 || data->result->leaf_count != 0))
            {
                goto finish;
            }

            data->stack_depth--;
            assert_tag_debug_untracked_jul_11_2011(579, data->stack_depth>=0 && data->stack_depth<MAXIMUM_BSP3D_DEPTH);
            data->plane_stack[data->stack_depth] = t_bsp3d_types::bsp3d_plane_designator(static_cast<long>(node->plane_index), false);
            data->stack_depth++;
            bsp3d_test_sphere_recursive_internal<t_bsp_types>(data, above_index);

            if (data->flags.test(_collision_bsp_test_sphere_early_out_bit) && (data->result->surface_count != 0 || data->result->edge_count != 0 || data->result->vertex_count != 0 || data->result->leaf_count != 0))
            {
                goto finish;
            }

            data->stack_depth--;
        }
        else
        {
            bsp3d_test_sphere_recursive_internal<t_bsp_types>(data, node->get_child_index(above));

            if (data->flags.test(_collision_bsp_test_sphere_early_out_bit) && (data->result->surface_count != 0 || data->result->edge_count != 0 || data->result->vertex_count != 0 || data->result->leaf_count != 0))
            {
                goto finish;
            }
        }
    }
    else if (child_index != NONE)
    {
        long reference_index;
        long leaf_index = t_bsp3d_types::bsp3d_leaf_index_from_child_index(child_index);
        typename t_bsp_types::t_leaf const * leaf = t_bsp_types::collision_bsp_get_leaf(bsp, leaf_index);

        if (data->flags.test(_collision_bsp_test_sphere_test_leaves_bit) && data->result->leaf_count < k_maximum_leaves_per_test)
        {
            data->result->leaf_indices[data->result->leaf_count] = leaf_index;
            data->result->leaf_count++;
        }

        if (data->flags.test(_collision_bsp_test_sphere_test_geometry_bit))
        {
            assert_tag_debug_untracked_jul_11_2011(621, VALID_COUNT(data->stack_depth, NUMBEROF(data->plane_stack)));

            for (reference_index = leaf->first_bsp2d_reference_index; reference_index < leaf->first_bsp2d_reference_index + leaf->bsp2d_reference_count; reference_index++)
            {
                typename t_bsp_types::t_bsp2d_reference const * reference = t_bsp_types::collision_bsp_get_bsp2d_reference(data->bsp, reference_index);

                for (long stack_index = 0; stack_index < data->stack_depth; stack_index++)
                {
                    if (data->plane_stack[stack_index] == reference->plane_designator)
                    {
                        plane3d const * plane = t_bsp_types::collision_bsp_get_plane(data->bsp, t_bsp3d_types::bsp3d_plane_index(reference->plane_designator));
                        float d = plane3d_distance_to_point(plane, data->center);
                        real_point3d projected_center;

                        point_from_line3d(data->center, &plane->n, -d, &projected_center);
                        data->projection_axis = projection_from_vector3d(&plane->n);
                        data->projection_sign = projection_sign_from_vector3d(&plane->n, data->projection_axis) != t_bsp3d_types::bsp3d_plane_is_negated(reference->plane_designator);
                        project_point3d(&projected_center, data->projection_axis, data->projection_sign, &data->center2d);
                        bsp2d_test_sphere_recursive<t_bsp_types>(data, reference->root_index, leaf_index);
                        break;
                    }
                }
            }
        }
    }

finish:
    return;
}

template<typename t_bsp_types>
void bsp3d_super_nodes_test_sphere_recursive_internal(test_sphere_data<typename t_bsp_types::t_bsp> * data, long super_node_index, long super_node_internal_index, long depth)
{
    typedef typename t_bsp_types::t_bsp3d_types t_bsp3d_types;
    typename t_bsp_types::t_bsp const * bsp = data->bsp;
    s_bsp3d_kd_super_node const * super_node = t_bsp3d_types::collision_bsp_get_bsp3d_super_node(bsp, super_node_index);

    if (depth < k_super_node_internal_node_levels)
    {
        long plane_dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, super_node_internal_index);
        float d = data->center->n[plane_dimension_index] - super_node->planes[super_node_internal_index];
        bool below = d < data->radius ? true : false;
        bool above = d > -data->radius ? true : false;

        if (above && below)
        {
            assert_tag_debug_untracked_jul_11_2011(687, data->stack_depth>=0 && data->stack_depth<MAXIMUM_BSP3D_DEPTH);
            data->plane_stack[data->stack_depth] = NONE;
            data->stack_depth++;
            bsp3d_super_nodes_test_sphere_recursive_internal<t_bsp_types>(data, super_node_index, bsp3d_kd_super_node_child_index_get(super_node_internal_index, false), depth + 1);

            if (data->flags.test(_collision_bsp_test_sphere_early_out_bit) && (data->result->surface_count != 0 || data->result->edge_count != 0 || data->result->vertex_count != 0 || data->result->leaf_count != 0))
            {
                goto finish;
            }

            data->stack_depth--;
            assert_tag_debug_untracked_jul_11_2011(702, data->stack_depth>=0 && data->stack_depth<MAXIMUM_BSP3D_DEPTH);
            data->plane_stack[data->stack_depth] = NONE;
            data->stack_depth++;
            bsp3d_super_nodes_test_sphere_recursive_internal<t_bsp_types>(data, super_node_index, bsp3d_kd_super_node_child_index_get(super_node_internal_index, true), depth + 1);

            if (data->flags.test(_collision_bsp_test_sphere_early_out_bit) && (data->result->surface_count != 0 || data->result->edge_count != 0 || data->result->vertex_count != 0 || data->result->leaf_count != 0))
            {
                goto finish;
            }

            data->stack_depth--;
        }
        else
        {
            bsp3d_super_nodes_test_sphere_recursive_internal<t_bsp_types>(data, super_node_index, bsp3d_kd_super_node_child_index_get(super_node_internal_index, above), depth + 1);

            if (data->flags.test(_collision_bsp_test_sphere_early_out_bit) && (data->result->surface_count != 0 || data->result->edge_count != 0 || data->result->vertex_count != 0 || data->result->leaf_count != 0))
            {
                goto finish;
            }
        }
    }
    else
    {
        long child_index = super_node->child_indices[super_node_internal_index];

        if (!BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF_OR_BSP_NODE(child_index))
        {
            if (child_index != k_super_node_unused_super_node_child_index)
            {
                bsp3d_super_nodes_test_sphere_recursive_internal<t_bsp_types>(data, child_index, 0, 0);
            }
        }
        else if (BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF(child_index))
        {
            if (data->flags.test(_collision_bsp_test_sphere_test_leaves_bit))
            {
                long leaf_child_index = BSP3D_KD_SUPER_NODE_CHILD_INDEX_TO_LEAF_CHILD_INDEX(child_index);

                if (data->result->leaf_count < k_maximum_leaves_per_test && leaf_child_index != NONE)
                {
                    data->result->leaf_indices[data->result->leaf_count] = t_bsp3d_types::bsp3d_leaf_index_from_child_index(leaf_child_index);
                    data->result->leaf_count++;
                }
            }
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(756, BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_BSP_NODE(child_index));
            bsp3d_test_sphere_recursive_internal<t_bsp_types>(data, BSP3D_KD_SUPER_NODE_CHILD_INDEX_TO_BSP_NODE_INDEX(child_index));
        }
    }

finish:
    return;
}

template<typename t_bsp_types>
XMVECTOR collision_bsp_test_vector_initialize_data_and_result(test_vector_data<typename t_bsp_types::t_bsp, typename t_bsp_types::t_test_vector_result> * data, unsigned long flags, typename t_bsp_types::t_bsp const * bsp, s_collision_materials_extant_flags const * collision_materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, float maximum_t, typename t_bsp_types::t_test_vector_result * result)
{
    float result_t = real_max(maximum_t, 0.0f);

    data->flags = flags;
    data->bsp = bsp;
    data->breakable_surface_set_count = breakable_surface_set_count;
    data->breakable_surface_sets = breakable_surface_sets;
    data->point = point;
    data->vector = vector;

    data->point_vector = XMVectorSetW(XMLoadFloat3(reinterpret_cast<XMFLOAT3 const *>(point)), 0.0f);
    data->point_components[0] = XMVectorSwizzle(data->point_vector, 0, 0, 0, 0);
    data->point_components[1] = XMVectorSwizzle(data->point_vector, 1, 1, 1, 1);
    data->point_components[2] = XMVectorSwizzle(data->point_vector, 2, 2, 2, 2);

    data->vector_vector = XMVectorSetW(XMLoadFloat3(reinterpret_cast<XMFLOAT3 const *>(vector)), 0.0f);

    XMVECTOR inverse_vector = XMVectorReciprocal(data->vector_vector);

    data->vector_components[0] = XMVectorSwizzle(data->vector_vector, 0, 0, 0, 0);
    data->vector_components[1] = XMVectorSwizzle(data->vector_vector, 1, 1, 1, 1);
    data->vector_components[2] = XMVectorSwizzle(data->vector_vector, 2, 2, 2, 2);
    data->inverse_vector_components[0] = XMVectorSwizzle(inverse_vector, 0, 0, 0, 0);
    data->inverse_vector_components[1] = XMVectorSwizzle(inverse_vector, 1, 1, 1, 1);
    data->inverse_vector_components[2] = XMVectorSwizzle(inverse_vector, 2, 2, 2, 2);

    data->result = result;
    data->collision_materials_extant_flags = collision_materials_extant_flags;
    data->result_t = XMVectorReplicate(result_t);
    data->zero = XMVectorReplicate(0.0f);
    data->last_leaf_index = NONE;
    data->last_contents = _collision_leaf_contents_unknown;
    data->last_plane_index = NONE;

    result->init(result_t);

    return XMVectorSet(0.0f, real_pin(maximum_t, 0.0f, 1.0f), 0.0f, real_pin(maximum_t, 0.0f, 1.0f));
}

template<typename t_bsp_types>
bool collision_bsp_super_node_test_vector_recursive_simd(test_vector_data<typename t_bsp_types::t_bsp, typename t_bsp_types::t_test_vector_result> * data, long super_node_index, long super_node_internal_index, long depth, long parent_reference_index, XMVECTOR t_range)
{
    typedef typename t_bsp_types::t_bsp3d_types t_bsp3d_types;

test_super_node:
    s_bsp3d_kd_super_node const * super_node = t_bsp3d_types::collision_bsp_get_bsp3d_super_node(data->bsp, super_node_index);

    for (; depth < k_super_node_internal_node_levels; depth++)
    {
        long dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, super_node_internal_index);
        XMVECTOR plane_d = XMVectorReplicate(super_node->planes[super_node_internal_index]);
        XMVECTOR pn_d = XMVectorSubtract(data->point_components[dimension_index], plane_d);
        XMVECTOR vn = data->vector_components[dimension_index];
        XMVECTOR d_at_t = XMVectorMultiplyAdd(vn, t_range, pn_d);
        UINT side_test = XMVector4GreaterOrEqualR(d_at_t, data->zero);

        parent_reference_index = data->result->write_super_node(super_node_index, super_node_internal_index, parent_reference_index, false);

        if (!XMComparisonMixed(side_test))
        {
            super_node_internal_index = bsp3d_kd_super_node_child_index_get(super_node_internal_index, XMComparisonAllTrue(side_test));
        }
        else
        {
            bool const node_reversed = XMComparisonAllTrue(XMVector4GreaterR(vn, data->zero));
            XMVECTOR t = XMVectorNegate(XMVectorMultiply(pn_d, data->inverse_vector_components[dimension_index]));

            if (collision_bsp_super_node_test_vector_recursive_simd<t_bsp_types>(data, super_node_index, bsp3d_kd_super_node_child_index_get(super_node_internal_index, !node_reversed), depth + 1, parent_reference_index, XMVectorPermute(t_range, t, XMVectorPermuteControl(0, 4, 0, 4))))
            {
                return true;
            }

            if (XMComparisonAllFalse(XMVector4GreaterR(data->result_t, t)))
            {
                return false;
            }

            super_node_internal_index = bsp3d_kd_super_node_child_index_get(super_node_internal_index, node_reversed);
            t_range = XMVectorPermute(t, t_range, XMVectorPermuteControl(0, 5, 0, 5));
        }
    }

    long child_index = super_node->child_indices[super_node_internal_index];

    if (!BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF_OR_BSP_NODE(child_index))
    {
        if (child_index != k_super_node_unused_super_node_child_index)
        {
            super_node_index = child_index;
            super_node_internal_index = 0;
            depth = 0;
            goto test_super_node;
        }
        else
        {
            return false;
        }
    }
    else if (BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF(child_index))
    {
        long leaf_child_index = BSP3D_KD_SUPER_NODE_CHILD_INDEX_TO_LEAF_CHILD_INDEX(child_index);

        data->result->write_super_node(super_node_index, super_node_internal_index, parent_reference_index, true);
        data->result->write_leaf(leaf_child_index != NONE ? t_bsp3d_types::bsp3d_leaf_index_from_child_index(leaf_child_index) : NONE);

        return false;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(1340, BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_BSP_NODE(child_index));
        data->result->write_super_node(super_node_index, super_node_internal_index, parent_reference_index, true);

        return collision_bsp_test_vector_recursive_simd<t_bsp_types>(data, BSP3D_KD_SUPER_NODE_CHILD_INDEX_TO_BSP_NODE_INDEX(child_index), t_range);
    }
}

template<typename t_bsp_types>
bool collision_bsp_test_vector_recursive_simd(test_vector_data<typename t_bsp_types::t_bsp, typename t_bsp_types::t_test_vector_result> * data, long child_index, XMVECTOR t_range)
{
    typedef typename t_bsp_types::t_bsp3d_types t_bsp3d_types;

test_node:
    if (t_bsp3d_types::bsp3d_child_index_is_node(child_index))
    {
        typename t_bsp3d_types::t_node const * node = t_bsp_types::collision_bsp_get_bsp3d_node(data->bsp, t_bsp3d_types::bsp3d_node_index_from_child_index(child_index));
        plane3d const * plane = t_bsp_types::collision_bsp_get_plane(data->bsp, static_cast<long>(node->plane_index));
        XMVECTOR simd_plane = XMLoadFloat4(reinterpret_cast<XMFLOAT4 const *>(plane));
        XMVECTOR plane_d = XMVectorSplatW(simd_plane);
        XMVECTOR plane_dot_point = XMVector3Dot(simd_plane, data->point_vector);
        XMVECTOR pn_d = XMVectorSubtract(plane_dot_point, plane_d);
        XMVECTOR vn = XMVector3Dot(data->vector_vector, simd_plane);
        XMVECTOR d_values = XMVectorMultiplyAdd(vn, t_range, pn_d);
        UINT comparison_cr = XMVector4GreaterOrEqualR(d_values, data->zero);

        {
            float temp_distance = plane3d_distance_to_point_safe(simd_plane, data->point_vector);

            vassert_tag_debug_untracked_jul_11_2011(1370, valid_real_point3d(data->point), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "data->point", data->point->x, data->point->y, data->point->z));
            vassert_tag_debug_untracked_jul_11_2011(1371, valid_real_plane3d(plane), c_string_builder("%s: assert_valid_real_plane3d(%f, %f, %f / %f)", "plane", plane->n.i, plane->n.j, plane->n.k, plane->d));
            vassert_tag_debug_untracked_jul_11_2011(1374, XMVectorGetX(pn_d)==temp_distance, c_string_builder("\"pn_d==temp_distance\" - pn_d 0x%x %f, temp_distance 0x%x %f", *reinterpret_cast<dword const *>(&pn_d), XMVectorGetX(pn_d), *reinterpret_cast<dword const *>(&temp_distance), temp_distance));
        }

        if (XMComparisonMixed(comparison_cr))
        {
            XMVECTOR t = XMVectorNegate(XMVectorMultiply(XMVectorReciprocal(vn), pn_d));
            bool node_reversed = XMComparisonAllTrue(XMVector4GreaterOrEqualR(vn, data->zero));

            if (collision_bsp_test_vector_recursive_simd<t_bsp_types>(data, node->get_child_index(!node_reversed), XMVectorPermute(t_range, t, XMVectorPermuteControl(0, 4, 0, 4))))
            {
                return true;
            }

            if (!XMComparisonAllTrue(XMVector4GreaterOrEqualR(data->result_t, t)))
            {
                return false;
            }

            data->last_plane_index = static_cast<long>(node->plane_index);
            child_index = node->get_child_index(node_reversed);
            t_range = XMVectorPermute(t, t_range, XMVectorPermuteControl(0, 5, 0, 5));
            goto test_node;
        }
        else
        {
            child_index = node->get_child_index(XMComparisonAllTrue(comparison_cr));
            goto test_node;
        }
    }
    else
    {
        long leaf_index = NONE;
        e_collision_leaf_contents contents = _collision_leaf_contents_solid;
        long test_leaf_index = NONE;
        bool test_surface_flag = false;

        if (child_index != NONE)
        {
            leaf_index = t_bsp3d_types::bsp3d_leaf_index_from_child_index(child_index);
            contents = TEST_BIT(t_bsp_types::collision_bsp_get_leaf(data->bsp, leaf_index)->flags, _collision_leaf_contains_two_sided_bit) ? _collision_leaf_contents_two_sided : _collision_leaf_contents_empty;
        }

        if (TEST_BIT(data->flags, _collision_bsp_test_front_facing_surfaces_bit)
            && (data->last_contents == _collision_leaf_contents_empty || data->last_contents == _collision_leaf_contents_two_sided)
            && contents == _collision_leaf_contents_solid)
        {
            test_leaf_index = data->last_leaf_index;
        }
        else if (TEST_BIT(data->flags, _collision_bsp_test_back_facing_surfaces_bit)
            && data->last_contents == _collision_leaf_contents_solid
            && (contents == _collision_leaf_contents_empty || contents == _collision_leaf_contents_two_sided))
        {
            test_leaf_index = leaf_index;
        }
        else if (!TEST_BIT(data->flags, _collision_bsp_test_ignore_two_sided_surfaces_bit)
            && data->last_contents == _collision_leaf_contents_two_sided
            && contents == _collision_leaf_contents_two_sided)
        {
            test_leaf_index = TEST_BIT(data->flags, _collision_bsp_test_front_facing_surfaces_bit) ? data->last_leaf_index : leaf_index;
            test_surface_flag = true;
        }

        if (test_leaf_index != NONE)
        {
            long surface_index = collision_leaf_test_vector<t_bsp_types>(data->bsp, data->collision_materials_extant_flags, data->breakable_surface_set_count, data->breakable_surface_sets, data->point, data->vector, test_leaf_index, data->last_plane_index, XMVectorGetX(t_range), test_surface_flag);

            if (surface_index != NONE)
            {
                typename t_bsp_types::t_surface const * surface = t_bsp_types::collision_bsp_get_surface(data->bsp, surface_index);

                if ((!TEST_BIT(surface->flags, _collision_surface_invisible_bit) || !TEST_BIT(data->flags, _collision_bsp_test_ignore_invisible_surfaces_bit))
                    && (!TEST_BIT(surface->flags, _collision_surface_breakable_bit) || !TEST_BIT(data->flags, _collision_bsp_test_ignore_breakable_surfaces_bit))
                    && data->result->test_point(data->point, data->vector, t_range))
                {
                    data->result->t = XMVectorGetX(t_range);
                    data->result_t = XMVectorSwizzle(t_range, 0, 0, 0, 0);
                    data->result->set_plane(t_bsp_types::collision_bsp_get_plane(data->bsp, data->last_plane_index));
                    data->result->set_leaf_index(test_leaf_index);
                    data->result->set_surface_index(surface_index);
                    data->result->set_plane_index(surface->plane_index);
                    data->result->set_plane_negated(TEST_BIT(surface->flags, _collision_surface_plane_negated_bit) != 0);
                    data->result->set_flags(surface->flags);
                    data->result->set_breakable_surface_index(COLLISION_SURFACE_VIEW(surface)->breakable_surface_index);
                    data->result->set_breakable_surface_set_index(COLLISION_SURFACE_VIEW(surface)->breakable_surface_set_index);
                    data->result->set_material_index(surface->material_index);

                    return true;
                }
            }
        }

        data->result->write_leaf(leaf_index);
        data->last_leaf_index = leaf_index;
        data->last_contents = contents;
    }

    return false;
}

template<typename t_bsp_types>
bool bsp3d_test_pill_recursive(test_pill_data<typename t_bsp_types::t_bsp> * data, long child_index)
{
    typedef typename t_bsp_types::t_bsp3d_types t_bsp3d_types;
    bool hit = false;

    if (t_bsp3d_types::bsp3d_child_index_is_node(child_index))
    {
        typename t_bsp3d_types::t_node const * node = t_bsp_types::collision_bsp_get_bsp3d_node(data->bsp, t_bsp3d_types::bsp3d_node_index_from_child_index(child_index));
        plane3d const * plane = t_bsp_types::collision_bsp_get_plane(data->bsp, static_cast<long>(node->plane_index));
        float pn_d = plane3d_distance_to_point(plane, data->point);
        float vn = dot_product3d(data->vector, &plane->n);
        float d0 = pn_d;
        float d1 = pn_d + vn;
        bool below = d0 <= data->radius + k_bsp3d_test_pill_epsilon || d1 <= data->radius + k_bsp3d_test_pill_epsilon;
        bool above = d0 >= -data->radius - k_bsp3d_test_pill_epsilon || d1 >= -data->radius - k_bsp3d_test_pill_epsilon;

        if (below && above)
        {
            bool plane_negated = vn > 0.0f;

            assert_tag_debug_untracked_jul_11_2011(1636, data->stack_depth>=0 && data->stack_depth<MAXIMUM_BSP3D_DEPTH);
            data->plane_stack[data->stack_depth] = t_bsp3d_types::bsp3d_plane_designator(static_cast<long>(node->plane_index), plane_negated);
            data->stack_depth++;

            if (bsp3d_test_pill_recursive<t_bsp_types>(data, node->get_child_index(!plane_negated)))
            {
                hit = true;
            }

            data->stack_depth--;

            if (bsp3d_test_pill_recursive<t_bsp_types>(data, node->get_child_index(plane_negated)))
            {
                hit = true;
            }
        }
        else
        {
            if (bsp3d_test_pill_recursive<t_bsp_types>(data, node->get_child_index(above)))
            {
                hit = true;
            }
        }
    }
    else if (child_index != NONE)
    {
        long reference_index;
        long bsp_leaf_index = t_bsp3d_types::bsp3d_leaf_index_from_child_index(child_index);
        typename t_bsp_types::t_leaf const * leaf = t_bsp_types::collision_bsp_get_leaf(data->bsp, bsp_leaf_index);

        assert_tag_debug_untracked_jul_11_2011(1670, VALID_COUNT(data->stack_depth, NUMBEROF(data->plane_stack)));

        for (reference_index = leaf->first_bsp2d_reference_index; reference_index < leaf->first_bsp2d_reference_index + leaf->bsp2d_reference_count; reference_index++)
        {
            typename t_bsp_types::t_bsp2d_reference const * reference = t_bsp_types::collision_bsp_get_bsp2d_reference(data->bsp, reference_index);
            short stack_index;

            for (stack_index = 0; stack_index < data->stack_depth; stack_index++)
            {
                if (data->plane_stack[stack_index] == reference->plane_designator)
                {
                    plane3d const * plane = t_bsp_types::collision_bsp_get_plane(data->bsp, t_bsp3d_types::bsp3d_plane_index(reference->plane_designator));
                    float pn_d = plane3d_distance_to_point(plane, data->point);
                    float vn = dot_product3d(data->vector, &plane->n);
                    float t = 0.0f;

                    if (vn != 0.0f)
                    {
                        float oovn = 1.0f / vn;

                        t = -pn_d * oovn - data->radius * fabs(oovn);
                        t = real_pin(t, 0.0f, 1.0f);
                    }

                    if (data->result->t > t)
                    {
                        real_point3d p3d;
                        real_point2d p2d;
                        long surface_index;

                        data->projection_axis = projection_from_vector3d(&plane->n);
                        data->projection_sign = projection_sign_from_vector3d(&plane->n, data->projection_axis) != t_bsp3d_types::bsp3d_plane_is_negated(reference->plane_designator);
                        point_from_line3d(data->point, data->vector, t, &p3d);
                        point_from_line3d(&p3d, &plane->n, -plane3d_distance_to_point(plane, &p3d), &p3d);
                        project_point3d(&p3d, data->projection_axis, data->projection_sign, &p2d);
                        surface_index = bsp2d_test_point(COLLISION_BSP_GET_BSP2D(data->bsp), &p2d, reference->root_index);

                        if (collision_surface_test_point<t_bsp_types>(data->bsp, 0, NULL, surface_index, data->projection_axis, data->projection_sign, &p2d))
                        {
                            typename t_bsp_types::t_surface const * surface = t_bsp_types::collision_bsp_get_surface(data->bsp, surface_index);

                            data->result->t = t;

                            if (t_bsp3d_types::bsp3d_plane_is_negated(reference->plane_designator))
                            {
                                plane3d_negate(plane, &data->result->plane);
                            }
                            else
                            {
                                data->result->plane = *plane;
                            }

                            data->result->surface_index = surface_index;
                            data->result->material_index = surface->material_index;
                            hit = true;
                        }

                        {
                            vector3d v3d;
                            real_point3d p3d;

                            point_from_line3d(data->point, &plane->n, -pn_d, &p3d);
                            project_point3d(&p3d, data->projection_axis, data->projection_sign, &data->p2d);
                            point_from_line3d(reinterpret_cast<real_point3d const *>(data->vector), &plane->n, -vn, reinterpret_cast<real_point3d *>(&v3d));
                            project_vector3d(&v3d, data->projection_axis, data->projection_sign, &data->v2d);
                        }

                        if (bsp2d_test_pill_recursive<t_bsp_types>(data, reference->root_index))
                        {
                            hit = true;
                        }
                    }

                    break;
                }
            }
        }

        if (VALID_INDEX(data->result->leaf_count, k_maximum_leaves_per_test))
        {
            data->result->leaf_indices[data->result->leaf_count] = bsp_leaf_index;
            data->result->leaf_count++;
        }
        else
        {
            data->result->leaf_indices[k_maximum_leaves_per_test - 1] = bsp_leaf_index;
        }
    }

    return hit;
}

template<typename t_bsp_types>
bool bsp3d_super_node_test_pill_recursive(test_pill_data<typename t_bsp_types::t_bsp> * data, long super_node_index, long super_node_internal_index, long depth)
{
    typedef typename t_bsp_types::t_bsp3d_types t_bsp3d_types;
    typename t_bsp_types::t_bsp const * bsp = data->bsp;
    s_bsp3d_kd_super_node const * super_node = t_bsp3d_types::collision_bsp_get_bsp3d_super_node(bsp, super_node_index);
    bool hit = false;

    if (depth < k_super_node_internal_node_levels)
    {
        long dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, super_node_internal_index);
        float pn_d = data->point->n[dimension_index] - super_node->planes[super_node_internal_index];
        float vn = data->vector->n[dimension_index];
        float d0 = pn_d;
        float d1 = pn_d + vn;
        bool below = d0 <= data->radius + k_bsp3d_test_pill_epsilon || d1 <= data->radius + k_bsp3d_test_pill_epsilon;
        bool above = d0 >= -data->radius - k_bsp3d_test_pill_epsilon || d1 >= -data->radius - k_bsp3d_test_pill_epsilon;

        if (below && above)
        {
            bool plane_negated = vn > 0.0f;

            assert_tag_debug_untracked_jul_11_2011(1815, data->stack_depth>=0 && data->stack_depth<MAXIMUM_BSP3D_DEPTH);
            data->plane_stack[data->stack_depth] = NONE;
            data->stack_depth++;

            if (bsp3d_super_node_test_pill_recursive<t_bsp_types>(data, super_node_index, bsp3d_kd_super_node_child_index_get(super_node_internal_index, !plane_negated), depth + 1))
            {
                hit = true;
            }

            data->stack_depth--;

            if (bsp3d_super_node_test_pill_recursive<t_bsp_types>(data, super_node_index, bsp3d_kd_super_node_child_index_get(super_node_internal_index, plane_negated), depth + 1))
            {
                hit = true;
            }
        }
        else
        {
            if (bsp3d_super_node_test_pill_recursive<t_bsp_types>(data, super_node_index, bsp3d_kd_super_node_child_index_get(super_node_internal_index, above), depth + 1))
            {
                hit = true;
            }
        }

        return hit;
    }
    else
    {
        long child_index = super_node->child_indices[super_node_internal_index];

        if (!BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF_OR_BSP_NODE(child_index))
        {
            if (child_index != k_super_node_unused_super_node_child_index)
            {
                return bsp3d_super_node_test_pill_recursive<t_bsp_types>(data, child_index, 0, 0);
            }
            else
            {
                return false;
            }
        }
        else if (BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF(child_index))
        {
            return false;
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(1864, BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_BSP_NODE(child_index));

            return bsp3d_test_pill_recursive<t_bsp_types>(data, BSP3D_KD_SUPER_NODE_CHILD_INDEX_TO_BSP_NODE_INDEX(child_index));
        }
    }
}

template<typename t_bsp_types>
void prefetch_node(typename t_bsp_types::t_bsp const * bsp, long child_index)
{
    typedef typename t_bsp_types::t_bsp3d_types t_bsp3d_types;

    if (t_bsp3d_types::bsp3d_child_index_is_node(child_index))
    {
        typename t_bsp3d_types::t_node const * node = t_bsp_types::collision_bsp_get_bsp3d_node(bsp, t_bsp3d_types::bsp3d_child_index_from_node_index(child_index));

        sse_prefetch_L1(node);
    }
    else if (child_index != NONE)
    {
        long leaf_index = t_bsp3d_types::bsp3d_leaf_index_from_child_index(child_index);
        typename t_bsp_types::t_leaf const * leaf = t_bsp_types::collision_bsp_get_leaf(bsp, leaf_index);

        sse_prefetch_L1(leaf);
    }
}

template<typename t_bsp_types>
void bsp2d_test_sphere_recursive(test_sphere_data<typename t_bsp_types::t_bsp> * data, long child_index, long bsp3d_leaf_index)
{
    typedef typename t_bsp_types::t_bsp2d_types t_bsp2d_types;

    if (t_bsp2d_types::bsp2d_child_index_is_node(child_index))
    {
        typename t_bsp2d_types::t_node const * node = t_bsp_types::collision_bsp_get_bsp2d_node(data->bsp, t_bsp2d_types::bsp2d_node_index_from_child_index(child_index));
        float d = plane2d_distance_to_point(&node->plane, &data->center2d);
        bool below = d <= data->radius;
        bool above = d >= -data->radius;

        if (below)
        {
            bsp2d_test_sphere_recursive<t_bsp_types>(data, node->child_indices[0], bsp3d_leaf_index);
        }

        if (above)
        {
            bsp2d_test_sphere_recursive<t_bsp_types>(data, node->child_indices[1], bsp3d_leaf_index);
        }
    }
    else
    {
        collision_surface_test_sphere<t_bsp_types>(data, t_bsp2d_types::bsp2d_leaf_index_from_child_index(child_index), bsp3d_leaf_index);
    }
}

template<typename t_bsp_types>
long collision_leaf_test_vector(typename t_bsp_types::t_bsp const * bsp, s_collision_materials_extant_flags const * collision_materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, long leaf_index, long plane_index, float t, bool test_surface_flag)
{
    typedef typename t_bsp_types::t_bsp3d_types t_bsp3d_types;
    typename t_bsp_types::t_leaf const * leaf = t_bsp_types::collision_bsp_get_leaf(bsp, leaf_index);

    for (long reference_index = leaf->first_bsp2d_reference_index; reference_index < leaf->first_bsp2d_reference_index + leaf->bsp2d_reference_count; reference_index++)
    {
        typename t_bsp_types::t_bsp2d_reference const * reference = t_bsp_types::collision_bsp_get_bsp2d_reference(bsp, reference_index);

        if (t_bsp3d_types::bsp3d_plane_index(reference->plane_designator) == plane_index)
        {
            plane3d const * plane = t_bsp_types::collision_bsp_get_plane(bsp, plane_index);
            long projection_axis = projection_from_vector3d(&plane->n);
            bool plane_is_negated = t_bsp3d_types::bsp3d_plane_is_negated(reference->plane_designator);
            bool const projection_sign = projection_sign_from_vector3d(&plane->n, static_cast<short>(projection_axis)) != plane_is_negated;
            real_point3d p3d;
            real_point2d p2d;

            point_from_line3d(point, vector, t, &p3d);
            project_point3d(&p3d, static_cast<short>(projection_axis), projection_sign, &p2d);

            long surface_index = bsp2d_test_point(COLLISION_BSP_GET_BSP2D(bsp), &p2d, reference->root_index);

            if (collision_surface_test_material_extant<t_bsp_types>(bsp, collision_materials_extant_flags, surface_index)
                && (!test_surface_flag
                    || ((dot_product3d(&plane->n, vector) > 0.0f) == plane_is_negated
                        && collision_surface_test_point<t_bsp_types>(bsp, breakable_surface_set_count, breakable_surface_sets, surface_index, static_cast<short>(projection_axis), projection_sign, &p2d))))
            {
                return surface_index;
            }
        }
    }

    return NONE;
}

template<typename t_bsp_types>
bool collision_surface_test_point(typename t_bsp_types::t_bsp const * bsp, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, long surface_index, short projection_axis, bool projection_sign, real_point2d const * point)
{
    typename t_bsp_types::t_surface const * surface = t_bsp_types::collision_bsp_get_surface(bsp, surface_index);

    if (breakable_surface_sets != NULL
        && TEST_BIT(surface->flags, _collision_surface_breakable_bit)
        && VALID_INDEX(COLLISION_SURFACE_VIEW(surface)->breakable_surface_set_index, breakable_surface_set_count)
        && !breakable_surface_sets[COLLISION_SURFACE_VIEW(surface)->breakable_surface_set_index].extant_flags.test(COLLISION_SURFACE_VIEW(surface)->breakable_surface_index))
    {
        return false;
    }
    else
    {
        long edge_index = COLLISION_SURFACE_VIEW(surface)->first_edge_index;

        do
        {
            typename t_bsp_types::t_edge const * edge = t_bsp_types::collision_bsp_get_edge(bsp, edge_index);
            bool edge_reversed = edge->surface_indices[1] == surface_index;
            typename t_bsp_types::t_vertex const * vertex0 = t_bsp_types::collision_bsp_get_vertex(bsp, edge->vertex_indices[edge_reversed]);
            typename t_bsp_types::t_vertex const * vertex1 = t_bsp_types::collision_bsp_get_vertex(bsp, edge->vertex_indices[!edge_reversed]);
            real_point2d p0;
            real_point2d p1;
            vector2d v;
            vector2d e;

            project_point3d(&vertex0->point, projection_axis, projection_sign, &p0);
            project_point3d(&vertex1->point, projection_axis, projection_sign, &p1);
            vector_from_points2d(&p0, point, &v);
            vector_from_points2d(&p0, &p1, &e);

            if (cross_product2d(&v, &e) > 0.0f)
            {
                return false;
            }

            edge_index = edge->edge_indices[edge_reversed];
        }
        while (edge_index != COLLISION_SURFACE_VIEW(surface)->first_edge_index);
    }

    return true;
}

template<typename t_bsp_types>
bool bsp2d_test_pill_recursive(test_pill_data<typename t_bsp_types::t_bsp> * data, long child_index)
{
    typedef typename t_bsp_types::t_bsp2d_types t_bsp2d_types;
    bool hit = false;

    if (t_bsp2d_types::bsp2d_child_index_is_node(child_index))
    {
        typename t_bsp2d_types::t_node const * node = t_bsp_types::collision_bsp_get_bsp2d_node(data->bsp, t_bsp2d_types::bsp2d_node_index_from_child_index(child_index));
        float pn_d = plane2d_distance_to_point(&node->plane, &data->p2d);
        float vn = dot_product2d(&data->v2d, &node->plane.n);
        float d0 = pn_d;
        float d1 = pn_d + vn;
        bool below = d0 <= data->radius + k_bsp2d_test_pill_epsilon || d1 <= data->radius + k_bsp2d_test_pill_epsilon;
        bool above = d0 >= -data->radius - k_bsp2d_test_pill_epsilon || d1 >= -data->radius - k_bsp2d_test_pill_epsilon;

        if ((below && bsp2d_test_pill_recursive<t_bsp_types>(data, node->child_indices[0]))
            || (above && bsp2d_test_pill_recursive<t_bsp_types>(data, node->child_indices[1])))
        {
            hit = true;
        }
    }
    else
    {
        if (collision_surface_test_pill<t_bsp_types>(data, t_bsp2d_types::bsp2d_leaf_index_from_child_index(child_index)))
        {
            hit = true;
        }
    }

    return hit;
}

template<typename t_bsp_types>
void collision_surface_test_sphere(test_sphere_data<typename t_bsp_types::t_bsp> * data, long surface_index, long bsp3d_leaf_index)
{
    typename t_bsp_types::t_surface const * surface = t_bsp_types::collision_bsp_get_surface(data->bsp, surface_index);

    if (!TEST_BIT(surface->flags, _collision_surface_breakable_bit)
        || !VALID_INDEX(COLLISION_SURFACE_VIEW(surface)->breakable_surface_set_index, data->breakable_surface_set_count)
        || data->breakable_surface_sets == NULL
        || data->breakable_surface_sets[COLLISION_SURFACE_VIEW(surface)->breakable_surface_set_index].extant_flags.test(COLLISION_SURFACE_VIEW(surface)->breakable_surface_index))
    {
        bool vertex_or_edge_added = false;

        {
            long edge_index = COLLISION_SURFACE_VIEW(surface)->first_edge_index;

            do
            {
                typename t_bsp_types::t_edge const * edge = t_bsp_types::collision_bsp_get_edge(data->bsp, edge_index);
                bool edge_reversed = edge->surface_indices[1] == surface_index;
                long vertex_index = edge->vertex_indices[edge_reversed];
                real_point3d const * point = &t_bsp_types::collision_bsp_get_vertex(data->bsp, vertex_index)->point;

                if (point_in_sphere(point, data->center, data->radius))
                {
                    add_feature(&data->result->vertex_count, data->result->vertex_indices, data->result->vertex_padding, vertex_index, bsp3d_leaf_index);
                    vertex_or_edge_added = true;
                }

                edge_index = edge->edge_indices[edge_reversed];
            }
            while (edge_index != COLLISION_SURFACE_VIEW(surface)->first_edge_index);
        }

        {
            long edge_index = COLLISION_SURFACE_VIEW(surface)->first_edge_index;

            do
            {
                typename t_bsp_types::t_edge const * edge = t_bsp_types::collision_bsp_get_edge(data->bsp, edge_index);
                bool edge_reversed = edge->surface_indices[1] == surface_index;
                real_point3d const * p0 = &t_bsp_types::collision_bsp_get_vertex(data->bsp, edge->vertex_indices[edge_reversed])->point;
                real_point3d const * p1 = &t_bsp_types::collision_bsp_get_vertex(data->bsp, edge->vertex_indices[!edge_reversed])->point;
                vector3d v;

                vector_from_points3d(p0, p1, &v);

                if (fast_vector_intersects_sphere(p0, &v, data->center, data->radius))
                {
                    add_feature(&data->result->edge_count, data->result->edge_indices, data->result->edge_padding, edge_index, bsp3d_leaf_index);
                    vertex_or_edge_added = true;
                }

                edge_index = edge->edge_indices[edge_reversed];
            }
            while (edge_index != COLLISION_SURFACE_VIEW(surface)->first_edge_index);
        }

        {
            bool inside = true;

            if (!vertex_or_edge_added)
            {
                long edge_index = COLLISION_SURFACE_VIEW(surface)->first_edge_index;

                do
                {
                    typename t_bsp_types::t_edge const * edge = t_bsp_types::collision_bsp_get_edge(data->bsp, edge_index);
                    bool edge_reversed = edge->surface_indices[1] == surface_index;
                    real_point3d const * p0 = &t_bsp_types::collision_bsp_get_vertex(data->bsp, edge->vertex_indices[edge_reversed])->point;
                    real_point3d const * p1 = &t_bsp_types::collision_bsp_get_vertex(data->bsp, edge->vertex_indices[!edge_reversed])->point;
                    real_point2d q0;
                    real_point2d q1;
                    vector2d v0;
                    vector2d v1;

                    project_point3d(p0, data->projection_axis, data->projection_sign, &q0);
                    project_point3d(p1, data->projection_axis, data->projection_sign, &q1);
                    vector_from_points2d(&data->center2d, &q0, &v0);
                    vector_from_points2d(&data->center2d, &q1, &v1);

                    if (cross_product2d(&v0, &v1) < 0.0f)
                    {
                        inside = false;
                        break;
                    }

                    edge_index = edge->edge_indices[edge_reversed];
                }
                while (edge_index != COLLISION_SURFACE_VIEW(surface)->first_edge_index);
            }

            if (vertex_or_edge_added || inside)
            {
                add_feature(&data->result->surface_count, data->result->surface_indices, data->result->surface_padding, surface_index, bsp3d_leaf_index);
            }
        }
    }
}

void add_feature(long * count, long * indices, long * bsp3d_leaf_indices, long index, long bsp3d_leaf_index)
{
    for (short feature_index = 0; feature_index < *count; feature_index++)
    {
        if (indices[feature_index] == index)
        {
            return;
        }
    }

    if (*count < MAXIMUM_COLLISION_FEATURES_PER_SPHERE_TEST)
    {
        indices[*count] = index;
        bsp3d_leaf_indices[*count] = bsp3d_leaf_index;
        (*count)++;
    }
}

template<typename t_bsp_types>
bool collision_surface_test_material_extant(typename t_bsp_types::t_bsp const * bsp, s_collision_materials_extant_flags const * collision_materials_extant_flags, long surface_index)
{
    typename t_bsp_types::t_surface const * surface = t_bsp_types::collision_bsp_get_surface(bsp, surface_index);

    if (collision_materials_extant_flags != NULL && !collision_materials_extant_flags_test(collision_materials_extant_flags, surface->material_index))
    {
        return false;
    }
    else
    {
        return true;
    }
}

template<typename t_bsp_types>
bool collision_surface_test_pill(test_pill_data<typename t_bsp_types::t_bsp> * data, long surface_index)
{
    bool hit = false;
    typename t_bsp_types::t_surface const * surface = t_bsp_types::collision_bsp_get_surface(data->bsp, surface_index);
    long edge_index = COLLISION_SURFACE_VIEW(surface)->first_edge_index;

    do
    {
        typename t_bsp_types::t_edge const * edge = t_bsp_types::collision_bsp_get_edge(data->bsp, edge_index);
        bool edge_reversed = edge->surface_indices[1] == surface_index;
        real_point3d const * p0 = &t_bsp_types::collision_bsp_get_vertex(data->bsp, edge->vertex_indices[edge_reversed])->point;
        real_point3d const * p1 = &t_bsp_types::collision_bsp_get_vertex(data->bsp, edge->vertex_indices[!edge_reversed])->point;
        vector3d v;
        float t;
        float u;

        vector_from_points3d(p0, p1, &v);

        if (pill_test_vector(p0, &v, data->radius, data->point, data->vector, &t, &u) && data->result->t > t)
        {
            real_point3d q;
            real_point3d sphere_center;

            data->result->t = t;
            point_from_line3d(p0, &v, u, &q);
            point_from_line3d(data->point, data->vector, t, &sphere_center);
            vector_from_points3d(&q, &sphere_center, &data->result->plane.n);
            normalize3d(&data->result->plane.n);
            data->result->plane.d = k_real_max;
            data->result->surface_index = surface_index;
            data->result->material_index = surface->material_index;
            hit = true;
        }

        edge_index = edge->edge_indices[edge_reversed];
    }
    while (edge_index != COLLISION_SURFACE_VIEW(surface)->first_edge_index);

    return hit;
}

bool pill_test_vector(real_point3d const * base, vector3d const * height, float width, real_point3d const * point, vector3d const * vector, float * t_reference, float * u_reference)
{
    vector3d p;

    vector_from_points3d(base, point, &p);

    float hh = magnitude_squared3d(height);
    float hv = dot_product3d(height, vector);
    float vv = magnitude_squared3d(vector);
    float a = hh * vv - hv * hv;

    if (a != 0.0f)
    {
        float hx = dot_product3d(height, &p);
        float vx = dot_product3d(vector, &p);
        float xx = magnitude_squared3d(&p);
        float ww = width * width;
        float b = hx * hv - hh * vx;
        float c = hh * (xx - ww) - hx * hx;
        float d = b * b - a * c;

        if (d >= 0.0f)
        {
            float r = square_root(d);
            float ooa = 1.0f / a;
            float t_in = (b - r) * ooa;
            float t_out = (b + r) * ooa;

            if (t_in <= 1.0f && t_out >= 0.0f)
            {
                float t = real_max(t_in, 0.0f);
                float u = hx + hv * t;

                if (u < 0.0f)
                {
                    if (sphere_test_vector(base, width, point, vector, t_reference))
                    {
                        *u_reference = 0.0f;
                        return true;
                    }
                }
                else if (u > hh)
                {
                    real_point3d center;

                    center.x = base->x + height->i;
                    center.y = base->y + height->j;
                    center.z = base->z + height->k;

                    if (sphere_test_vector(&center, width, point, vector, t_reference))
                    {
                        *u_reference = 1.0f;
                        return true;
                    }
                }
                else
                {
                    *t_reference = t;
                    *u_reference = u / hh;
                    return true;
                }
            }
        }
    }

    return false;
}

bool sphere_test_vector(real_point3d const * center, float radius, real_point3d const * point, vector3d const * vector, float * t_reference)
{
    vector3d x;

    vector_from_points3d(point, center, &x);

    float xx_rr = magnitude_squared3d(&x) - radius * radius;

    if (xx_rr <= 0.0f)
    {
        *t_reference = 0.0f;
        return true;
    }
    else
    {
        float xv = dot_product3d(&x, vector);

        if (xv > 0.0f)
        {
            float vv = magnitude_squared3d(vector);
            float d = xv * xv - vv * xx_rr;

            if (d >= 0.0f)
            {
                float t = (xv - square_root(d)) / vv;

                if (t <= 1.0f)
                {
                    *t_reference = t;
                    return true;
                }
            }
        }
    }

    return false;
}

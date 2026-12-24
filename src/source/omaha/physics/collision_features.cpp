/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\collision_features.cpp"

#include "omaha\physics\collision_features.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\matrix_math.h"
#include "omaha\physics\collision_bsp.h"
#include "omaha\render\render_debug.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structure_seams.h"
#include "omaha\tag_files\tag_groups.h"

#include <string.h>

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void collision_features_new(collision_feature_list * features)
{
    memset(features, 0, sizeof(features->count));
}

void collision_features_from_point(
    real_point3d const * point,
    float height_min,
    float height_max,
    long bsp_index,
    unsigned long flags,
    long object_index,
    long surface_index,
    unsigned char surface_flags,
    unsigned char breakable_surface_index,
    short material_index,
    collision_feature_list * features)
{
    if (features->count[_collision_feature_sphere] >= 0 && features->count[_collision_feature_sphere] < MAXIMUM_COLLISION_FEATURES_PER_TEST)
    {
        collision_sphere * sphere = &features->spheres[features->count[_collision_feature_sphere]++];
        sphere->bsp_index = bsp_index;
        sphere->flags = flags;
        sphere->object_index = object_index;
        sphere->bsp_reference_index = surface_index;
        sphere->surface_index = surface_flags;
        sphere->breakable_surface_index = breakable_surface_index;
        sphere->material_index = material_index;
        sphere->center = *point;
        sphere->radius = height_max;
    }

    if (height_min > 0.0f)
    {
        float z_bottom = point->z - height_min;
        if (features->count[_collision_feature_sphere] < MAXIMUM_COLLISION_FEATURES_PER_TEST)
        {
            collision_sphere * bottom_sphere = &features->spheres[features->count[_collision_feature_sphere]++];
            bottom_sphere->bsp_index = bsp_index;
            bottom_sphere->flags = flags;
            bottom_sphere->object_index = object_index;
            bottom_sphere->bsp_reference_index = surface_index;
            bottom_sphere->surface_index = surface_flags;
            bottom_sphere->breakable_surface_index = breakable_surface_index;
            bottom_sphere->material_index = material_index;
            set_real_point3d(&bottom_sphere->center, point->x, point->y, z_bottom);
            bottom_sphere->radius = height_max;
        }

        if (features->count[_collision_feature_cylinder] >= 0 && features->count[_collision_feature_cylinder] < MAXIMUM_COLLISION_FEATURES_PER_TEST)
        {
            collision_cylinder * cylinder = &features->cylinders[features->count[_collision_feature_cylinder]++];
            cylinder->bsp_index = bsp_index;
            cylinder->flags = flags;
            cylinder->object_index = object_index;
            cylinder->bsp_reference_index = surface_index;
            cylinder->surface_index = surface_flags;
            cylinder->breakable_surface_index = breakable_surface_index;
            cylinder->material_index = material_index;
            set_real_point3d(&cylinder->base, point->x, point->y, z_bottom);
            set_real_vector3d(&cylinder->height, 0.0f, 0.0f, height_min);
            cylinder->radius = height_max;
        }
    }
}

void collision_features_from_line(
    real_point3d const * point,
    vector3d const * vector,
    float height_min,
    float height_max,
    long bsp_index,
    unsigned long flags,
    long object_index,
    long surface_index,
    unsigned char surface_flags,
    unsigned char breakable_surface_index,
    short material_index,
    collision_feature_list * features)
{
    if (features->count[_collision_feature_cylinder] >= 0 && features->count[_collision_feature_cylinder] < MAXIMUM_COLLISION_FEATURES_PER_TEST)
    {
        collision_cylinder * cylinder = &features->cylinders[features->count[_collision_feature_cylinder]++];
        cylinder->bsp_index = bsp_index;
        cylinder->flags = flags;
        cylinder->object_index = object_index;
        cylinder->bsp_reference_index = surface_index;
        cylinder->surface_index = surface_flags;
        cylinder->breakable_surface_index = breakable_surface_index;
        cylinder->material_index = material_index;
        cylinder->base = *point;
        cylinder->height = *vector;
        cylinder->radius = height_max;
    }

    if (height_min > 0.0f)
    {
        collision_cylinder * second_cylinder;
        if (features->count[_collision_feature_cylinder] < MAXIMUM_COLLISION_FEATURES_PER_TEST)
        {
            second_cylinder = &features->cylinders[features->count[_collision_feature_cylinder]++];
            second_cylinder->bsp_index = bsp_index;
            second_cylinder->flags = flags;
            second_cylinder->object_index = object_index;
            second_cylinder->bsp_reference_index = surface_index;
            second_cylinder->surface_index = surface_flags;
            second_cylinder->breakable_surface_index = breakable_surface_index;
            second_cylinder->material_index = material_index;
            set_real_point3d(&second_cylinder->base, point->x, point->y, point->z - height_min);
            second_cylinder->height = *vector;
            second_cylinder->radius = height_max;
        }

        vector2d normal;
        perpendicular2d((vector2d const *)vector, &normal);
        if (normalize2d(&normal) != 0.0f)
        {
            float distance = dot_product2d((vector2d const *)point, &normal);
            real_point3d quad_points[4];
            quad_points[0] = *point;
            add_vectors3d((vector3d const *)point, vector, (vector3d *)&quad_points[1]);
            quad_points[2] = quad_points[1];
            quad_points[2].z -= height_min;
            quad_points[3] = quad_points[0];
            quad_points[3].z -= height_min;

            if (features->count[_collision_feature_prism] < MAXIMUM_COLLISION_FEATURES_PER_TEST)
            {
                collision_prism * front_prism = &features->prisms[features->count[_collision_feature_prism]++];
                front_prism->bsp_index = bsp_index;
                front_prism->flags = flags;
                front_prism->object_index = object_index;
                front_prism->bsp_reference_index = surface_index;
                front_prism->surface_index = surface_flags;
                front_prism->breakable_surface_index = breakable_surface_index;
                front_prism->material_index = material_index;
                set_real_vector3d(&front_prism->plane.n, normal.i, normal.j, 0.0f);
                front_prism->plane.d = distance;
                front_prism->height = height_max;
                front_prism->projection_axis = projection_from_vector3d(&front_prism->plane.n);
                front_prism->projection_sign = projection_sign_from_vector3d(&front_prism->plane.n, front_prism->projection_axis);
                front_prism->point_count = 4;
                for (short vertex_index = 0; vertex_index < front_prism->point_count; vertex_index++)
                {
                    project_point3d(&quad_points[vertex_index], front_prism->projection_axis, front_prism->projection_sign, &front_prism->points[vertex_index]);
                }
            }

            {
                real_point3d temp = quad_points[1];
                quad_points[1] = quad_points[3];
                quad_points[3] = temp;
            }

            if (features->count[_collision_feature_prism] < MAXIMUM_COLLISION_FEATURES_PER_TEST)
            {
                collision_prism * back_prism = &features->prisms[features->count[_collision_feature_prism]++];
                back_prism->bsp_index = bsp_index;
                back_prism->flags = flags;
                back_prism->object_index = object_index;
                back_prism->bsp_reference_index = surface_index;
                back_prism->surface_index = surface_flags;
                back_prism->breakable_surface_index = breakable_surface_index;
                back_prism->material_index = material_index;
                set_real_vector3d(&back_prism->plane.n, -normal.i, -normal.j, 0.0f);
                back_prism->plane.d = -distance;
                back_prism->height = height_max;
                back_prism->projection_axis = projection_from_vector3d(&back_prism->plane.n);
                back_prism->projection_sign = projection_sign_from_vector3d(&back_prism->plane.n, back_prism->projection_axis);
                back_prism->point_count = 4;
                for (short vertex_index = 0; vertex_index < back_prism->point_count; vertex_index++)
                {
                    project_point3d(&quad_points[vertex_index], back_prism->projection_axis, back_prism->projection_sign, &back_prism->points[vertex_index]);
                }
            }
        }
    }
}

void collision_features_from_polygon(
    short point_count,
    real_point3d const * points,
    plane3d const * plane,
    float height_min,
    float height_max,
    long bsp_index,
    unsigned long flags,
    long object_index,
    long surface_index,
    unsigned char surface_flags,
    unsigned char breakable_surface_index,
    short material_index,
    collision_feature_list * features)
{
    collision_prism * prism = NULL;
    assert_tag_debug_untracked_jul_11_2011(270, point_count<=MAXIMUM_POINTS_PER_COLLISION_PRISM);

    if (features->count[_collision_feature_prism] < MAXIMUM_COLLISION_FEATURES_PER_TEST)
    {
        prism = &features->prisms[features->count[_collision_feature_prism]++];
        prism->bsp_index = bsp_index;
        prism->flags = flags;
        prism->object_index = object_index;
        prism->bsp_reference_index = surface_index;
        prism->surface_index = surface_flags;
        prism->breakable_surface_index = breakable_surface_index;
        prism->material_index = material_index;
        prism->plane = *plane;
        prism->height = height_max;
        prism->projection_axis = projection_from_vector3d(&prism->plane.n);
        prism->projection_sign = projection_sign_from_vector3d(&prism->plane.n, prism->projection_axis);
        prism->point_count = point_count;
        for (short vertex_index = 0; vertex_index < prism->point_count; vertex_index++)
        {
            project_point3d(&points[vertex_index], prism->projection_axis, prism->projection_sign, &prism->points[vertex_index]);
        }

        if (height_min > 0.0f && plane->n.k < 0.0f)
        {
            prism->plane.d -= height_min * prism->plane.n.k;
            if (prism->projection_axis != _z)
            {
                short component = global_projection3d_mappings[prism->projection_axis][prism->projection_sign][1] == _z;
                assert_tag_debug_untracked_jul_11_2011(314, global_projection3d_mappings[prism->projection_axis][prism->projection_sign][component]==_z);
                for (short vertex_index = 0; vertex_index < prism->point_count; vertex_index++)
                {
                    prism->points[vertex_index].n[component] -= height_min;
                }
            }
        }
    }
}

bool collision_sphere_test_point(
    collision_sphere const * sphere,
    real_point3d const * point,
    float * distance_out,
    plane3d * plane_out)
{
    vector3d offset;
    vector_from_points3d(&sphere->center, point, &offset);
    float distance_squared = magnitude_squared3d(&offset);
    if (distance_squared < sphere->radius * sphere->radius)
    {
        float distance = square_root(distance_squared);
        if (distance > 0.0f)
        {
            scale_vector3d(&offset, 1.0f / distance, &plane_out->n);
        }
        else
        {
            set_real_vector3d(&plane_out->n, 0.0f, 0.0f, 1.0f);
        }
        plane_out->d = dot_product3d((vector3d const *)&sphere->center, &plane_out->n) + sphere->radius;
        *distance_out = sphere->radius - distance;
        return true;
    }
    return false;
}

bool collision_cylinder_test_point(
    collision_cylinder const * cylinder,
    real_point3d const * point,
    float * distance_out,
    plane3d * plane_out)
{
    vector3d offset;
    vector_from_points3d(&cylinder->base, point, &offset);
    float height_dot_vector = dot_product3d(&offset, &cylinder->height);
    if (height_dot_vector >= 0.0f)
    {
        float height_sq = magnitude_squared3d(&cylinder->height);
        if (height_dot_vector <= height_sq)
        {
            if (magnitude_squared3d(&offset) * height_sq - height_dot_vector * height_dot_vector < cylinder->radius * cylinder->radius * height_sq)
            {
                if (height_sq > 0.0f)
                {
                    vector3d projection;
                    scale_vector3d(&cylinder->height, height_dot_vector / height_sq, &projection);
                    subtract_vectors3d(&offset, &projection, &plane_out->n);
                }
                else
                {
                    plane_out->n = offset;
                }
                float distance = normalize3d(&plane_out->n);
                if (distance == 0.0f)
                {
                    set_real_vector3d(&plane_out->n, 0.0f, 0.0f, 1.0f);
                }
                plane_out->d = dot_product3d((vector3d const *)&cylinder->base, &plane_out->n) + cylinder->radius;
                *distance_out = cylinder->radius - distance;
                return true;
            }
        }
    }
    return false;
}

bool collision_prism_test_point(
    collision_prism const * prism,
    real_point3d const * point,
    float * distance_out,
    plane3d * plane_out)
{
    float dist = plane3d_distance_to_point(&prism->plane, point);
    if (dist >= 0.0f && dist < prism->height)
    {
        real_point3d projected_3d;
        real_point2d projected_2d;
        point_from_line3d(point, &prism->plane.n, -dist, &projected_3d);
        project_point3d(&projected_3d, prism->projection_axis, prism->projection_sign, &projected_2d);
        for (long i = 0; i < prism->point_count; i++)
        {
            real_point2d const * p0 = &prism->points[i];
            real_point2d const * p1 = &prism->points[i + 1 < prism->point_count ? i + 1 : 0];
            vector2d edge_vec;
            vector2d point_vector;
            vector_from_points2d(&projected_2d, p0, &edge_vec);
            vector_from_points2d(&projected_2d, p1, &point_vector);
            if (cross_product2d(&edge_vec, &point_vector) < 0.0f)
            {
                return false;
            }
        }
        plane_out->n = prism->plane.n;
        plane_out->d = prism->plane.d + prism->height;
        *distance_out = prism->height - dist;
        return true;
    }
    return false;
}

bool collision_features_test_point(
    collision_feature_list const * features,
    real_point3d const * point,
    collision_plane * plane_out)
{
    short closest_type = NONE;
    short closest_index = NONE;
    float best_distance = k_real_min;
    plane3d best_plane;

    short type;
    for (type = 0; type < NUMBER_OF_COLLISION_FEATURE_TYPES; type++)
    {
        for (short index = 0; index < features->count[type]; index++)
        {
            float hit_distance;
            plane3d hit_plane;
            if ((type == _collision_feature_sphere && collision_sphere_test_point(&features->spheres[index], point, &hit_distance, &hit_plane)) ||
                (type == _collision_feature_cylinder && collision_cylinder_test_point(&features->cylinders[index], point, &hit_distance, &hit_plane)) ||
                (type == _collision_feature_prism && collision_prism_test_point(&features->prisms[index], point, &hit_distance, &hit_plane)))
            {
                if (best_distance < hit_distance)
                {
                    closest_type = type;
                    closest_index = index;
                    best_distance = hit_distance;
                    best_plane = hit_plane;
                }
            }
        }
    }

    if (closest_type != NONE)
    {
        plane_out->t = best_distance;
        plane_out->plane = best_plane;
        switch (closest_type)
        {
        case _collision_feature_sphere:
            {
                collision_sphere const * sphere = &features->spheres[closest_index];
                plane_out->bsp_index = sphere->bsp_index;
                plane_out->flags = sphere->flags;
                plane_out->bsp_reference_index = sphere->bsp_reference_index;
                plane_out->surface_index = sphere->surface_index;
                plane_out->breakable_surface_index = sphere->breakable_surface_index;
                plane_out->material_index = sphere->material_index;
            }
            break;
        case _collision_feature_cylinder:
            {
                collision_cylinder const * cylinder = &features->cylinders[closest_index];
                plane_out->bsp_index = cylinder->bsp_index;
                plane_out->flags = cylinder->flags;
                plane_out->bsp_reference_index = cylinder->bsp_reference_index;
                plane_out->surface_index = cylinder->surface_index;
                plane_out->breakable_surface_index = cylinder->breakable_surface_index;
                plane_out->material_index = cylinder->material_index;
            }
            break;
        case _collision_feature_prism:
            {
                collision_prism const * prism = &features->prisms[closest_index];
                plane_out->bsp_index = prism->bsp_index;
                plane_out->flags = prism->flags;
                plane_out->bsp_reference_index = prism->bsp_reference_index;
                plane_out->surface_index = prism->surface_index;
                plane_out->breakable_surface_index = prism->breakable_surface_index;
                plane_out->material_index = prism->material_index;
            }
            break;
        }
        return true;
    }
    return false;
}

bool collision_sphere_test_vector(
    collision_sphere const * sphere,
    real_point3d const * origin,
    vector3d const * vector,
    float * t_out,
    plane3d * plane_out)
{
    bool hit = false;
    vector3d offset;
    vector_from_points3d(origin, &sphere->center, &offset);
    float c = magnitude_squared3d(&offset) - sphere->radius * sphere->radius;
    if (c <= 0.0f)
    {
        *t_out = 0.0f;
        hit = true;
    }
    else
    {
        float b = dot_product3d(&offset, vector);
        if (b > 0.0f)
        {
            float a = magnitude_squared3d(vector);
            float disc = b * b - a * c;
            if (disc >= 0.0f)
            {
                float t_num = b - square_root(disc);
                if (t_num <= a)
                {
                    *t_out = t_num / a;
                    hit = true;
                }
            }
        }
    }

    if (hit)
    {
        vector3d scaled;
        scale_vector3d(vector, *t_out, &scaled);
        subtract_vectors3d(&scaled, &offset, &plane_out->n);
        if (normalize3d(&plane_out->n) == 0.0f)
        {
            set_real_vector3d(&plane_out->n, 0.0f, 0.0f, 1.0f);
        }
        plane_out->d = dot_product3d((vector3d const *)&sphere->center, &plane_out->n) + sphere->radius;
    }
    return hit;
}

bool collision_cylinder_test_vector(
    collision_cylinder const * cylinder,
    real_point3d const * origin,
    vector3d const * vector,
    float * t_out,
    plane3d * plane_out)
{
    float height_sq = magnitude_squared3d(&cylinder->height);
    float h_dot_v = dot_product3d(&cylinder->height, vector);
    float v2 = magnitude_squared3d(vector);
    float denom = height_sq * v2 - h_dot_v * h_dot_v;
    if (denom == 0.0f)
    {
        return false;
    }
    else
    {
        vector3d delta_pos;
        vector_from_points3d(&cylinder->base, origin, &delta_pos);
        float hd = dot_product3d(&cylinder->height, &delta_pos);
        float dv = dot_product3d(vector, &delta_pos);
        float d2 = magnitude_squared3d(&delta_pos);
        float effective_radius_sq = cylinder->radius * cylinder->radius;
        float b = hd * h_dot_v - height_sq * dv;
        float c_term = height_sq * (d2 - effective_radius_sq) - hd * hd;
        float discriminant = b * b - denom * c_term;
        if (discriminant < 0.0f)
        {
            return false;
        }
        else
        {
            float disc_sqrt = square_root(discriminant);
            float one_over_denom = 1.0f / denom;
            float t_near = (b - disc_sqrt) * one_over_denom;
            float t_far = (b + disc_sqrt) * one_over_denom;
            if (t_near > 1.0f || t_far < 0.0f)
            {
                return false;
            }
            else
            {
                t_near = t_near > 0.0f ? t_near : 0.0f;
                t_far = t_far < 1.0f ? t_far : 1.0f;

                if (h_dot_v != 0.0f)
                {
                    float height_enter = -hd / h_dot_v;
                    float height_exit = (height_sq - hd) / h_dot_v;
                    if (h_dot_v > 0.0f)
                    {
                        if (t_near < height_enter) t_near = height_enter;
                        if (t_far > height_exit) t_far = height_exit;
                    }
                    else
                    {
                        if (t_near < height_exit) t_near = height_exit;
                        if (t_far > height_enter) t_far = height_enter;
                    }
                    if (t_near > t_far)
                    {
                        return false;
                    }
                }
                else
                {
                    if (hd < 0.0f || hd > height_sq)
                    {
                        return false;
                    }
                }

                *t_out = t_near;
                {
                    real_point3d hit_offset;
                    point_from_line3d((real_point3d const *)&delta_pos, vector, *t_out, &hit_offset);
                    point_from_line3d(
                        &hit_offset,
                        &cylinder->height,
                        -dot_product3d(&cylinder->height, (vector3d const *)&hit_offset) / height_sq,
                        (real_point3d *)plane_out);
                }
                if (normalize3d(&plane_out->n) == 0.0f)
                {
                    set_real_vector3d(&plane_out->n, 1.0f, 0.0f, 0.0f);
                }
                plane_out->d = dot_product3d((vector3d const *)&cylinder->base, &plane_out->n) + cylinder->radius;
            }
        }
    }
    return true;
}

bool collision_prism_test_vector(
    collision_prism const * prism,
    real_point3d const * origin,
    vector3d const * vector,
    float * t_out,
    plane3d * plane_out)
{
    float tmin = 0.0f;
    float tmax = 1.0f;
    float d0 = plane3d_distance_to_point(&prism->plane, origin);
    float dv = dot_product3d(vector, &prism->plane.n);
    if (fabs(dv - 0.0f) >= k_real_epsilon)
    {
        float inv_n_dot_v = 1.0f / dv;
        float t_bottom = -inv_n_dot_v * d0;
        float t_top = -inv_n_dot_v * (d0 - prism->height);
        if (dv > 0.0f)
        {
            if (tmin < t_bottom) tmin = t_bottom;
            if (tmax > t_top) tmax = t_top;
        }
        else
        {
            if (tmin < t_top) tmin = t_top;
            if (tmax > t_bottom) tmax = t_bottom;
        }
        if (tmin > tmax)
        {
            return false;
        }
    }
    else
    {
        if (d0 < 0.0f || d0 >= prism->height)
        {
            return false;
        }
    }

    {
        real_point3d point_3d;
        real_point3d vector_3d;
        point_from_line3d(origin, &prism->plane.n, -d0, &point_3d);
        point_from_line3d((real_point3d const *)vector, &prism->plane.n, -dv, &vector_3d);
        real_point2d projected_point;
        vector2d v2d;
        project_point3d(&point_3d, prism->projection_axis, prism->projection_sign, &projected_point);
        project_vector3d((vector3d const *)&vector_3d, prism->projection_axis, prism->projection_sign, &v2d);

        for (long i = 0; i < prism->point_count; i++)
        {
            real_point2d const * e0 = &prism->points[i];
            real_point2d const * e1 = &prism->points[i + 1 < prism->point_count ? i + 1 : 0];
            vector2d edge_vec;
            vector2d origin_vec;
            vector_from_points2d(e0, e1, &edge_vec);
            vector_from_points2d(e0, &projected_point, &origin_vec);
            float cross_0 = cross_product2d(&v2d, &edge_vec);
            float cross_e = cross_product2d(&edge_vec, &origin_vec);
            if (fabs(cross_0 - 0.0f) >= k_real_epsilon)
            {
                float t_seg = cross_e / cross_0;
                if (cross_0 < 0.0f)
                {
                    if (tmin < t_seg) tmin = t_seg;
                }
                else
                {
                    if (tmax > t_seg) tmax = t_seg;
                }
                if (tmin > tmax)
                {
                    return false;
                }
            }
            else
            {
                if (cross_e < 0.0f)
                {
                    return false;
                }
            }
        }
    }

    *t_out = tmin;
    plane_out->n = prism->plane.n;
    plane_out->d = prism->plane.d + prism->height;
    return true;
}

bool collision_features_test_vector(
    collision_feature_list const * features,
    real_point3d const * origin,
    vector3d const * vector,
    collision_plane * plane_out)
{
    short closest_type = NONE;
    short closest_feature_index = NONE;
    float closest_t = k_real_max;
    plane3d closest_plane;

    for (short type = 0; type < NUMBER_OF_COLLISION_FEATURE_TYPES; type++)
    {
        for (short index = 0; index < features->count[type]; index++)
        {
            float hit_t;
            plane3d hit_plane;
            if ((type == _collision_feature_sphere && collision_sphere_test_vector(&features->spheres[index], origin, vector, &hit_t, &hit_plane)) ||
                (type == _collision_feature_cylinder && collision_cylinder_test_vector(&features->cylinders[index], origin, vector, &hit_t, &hit_plane)) ||
                (type == _collision_feature_prism && collision_prism_test_vector(&features->prisms[index], origin, vector, &hit_t, &hit_plane)))
            {
                if (closest_t > hit_t && dot_product3d(vector, &hit_plane.n) < -k_real_epsilon)
                {
                    closest_t = hit_t;
                    closest_type = type;
                    closest_feature_index = index;
                    closest_plane = hit_plane;
                }
            }
        }
    }

    if (closest_type != NONE)
    {
        plane_out->t = closest_t;
        point_from_line3d(origin, vector, closest_t, &plane_out->point);
        plane_out->plane = closest_plane;
        assert_tag_debug_untracked_jul_11_2011(1128, VALID_INDEX(closest_feature_index, NUMBEROF(features->spheres)));
        switch (closest_type)
        {
        case _collision_feature_sphere:
            {
                collision_sphere const * sphere = &features->spheres[closest_feature_index];
                plane_out->bsp_index = sphere->bsp_index;
                plane_out->flags = sphere->flags;
                plane_out->bsp_reference_index = sphere->bsp_reference_index;
                plane_out->surface_index = sphere->surface_index;
                plane_out->breakable_surface_index = sphere->breakable_surface_index;
                plane_out->material_index = sphere->material_index;
            }
            break;
        case _collision_feature_cylinder:
            {
                collision_cylinder const * cylinder = &features->cylinders[closest_feature_index];
                plane_out->bsp_index = cylinder->bsp_index;
                plane_out->flags = cylinder->flags;
                plane_out->bsp_reference_index = cylinder->bsp_reference_index;
                plane_out->surface_index = cylinder->surface_index;
                plane_out->breakable_surface_index = cylinder->breakable_surface_index;
                plane_out->material_index = cylinder->material_index;
            }
            break;
        case _collision_feature_prism:
            {
                collision_prism const * prism = &features->prisms[closest_feature_index];
                plane_out->bsp_index = prism->bsp_index;
                plane_out->flags = prism->flags;
                plane_out->bsp_reference_index = prism->bsp_reference_index;
                plane_out->surface_index = prism->surface_index;
                plane_out->breakable_surface_index = prism->breakable_surface_index;
                plane_out->material_index = prism->material_index;
            }
            break;
        }
        return true;
    }
    else
    {
        plane_out->t = 1.0f;
        point_from_line3d(origin, vector, plane_out->t, &plane_out->point);
        return false;
    }
}

void render_debug_collision_sphere(collision_sphere const * sphere, argb_color const * color)
{
    render_debug_sphere(true, &sphere->center, sphere->radius, color);
}

void render_debug_collision_cylinder(collision_cylinder const * cylinder, argb_color const * color)
{
    render_debug_cylinder(true, &cylinder->base, &cylinder->height, cylinder->radius, color);
}

void render_debug_collision_prism(collision_prism const * prism, argb_color const * color)
{
    real_point3d points[MAXIMUM_POINTS_PER_COLLISION_PRISM];
    long count = prism->point_count > MAXIMUM_POINTS_PER_COLLISION_PRISM ? MAXIMUM_POINTS_PER_COLLISION_PRISM : prism->point_count;
    assert_tag_debug_untracked_jul_11_2011(1214, prism->point_count<=MAXIMUM_POINTS_PER_COLLISION_PRISM);
    for (short i = 0; i < count; i++)
    {
        project_point2d(&prism->points[i], &prism->plane, prism->projection_axis, prism->projection_sign, &points[i]);
        point_from_line3d(&points[i], &prism->plane.n, prism->height, &points[i]);
    }
    for (short i = 0; i < count; i++)
    {
        render_debug_line(true, &points[i], &points[(i + 1) % count], color);
    }
}

void render_debug_collision_features(collision_feature_list const * features)
{
    assert_tag_debug_untracked_jul_11_2011(1243, features->count[_collision_feature_sphere]<=MAXIMUM_COLLISION_FEATURES_PER_TEST);
    assert_tag_debug_untracked_jul_11_2011(1244, features->count[_collision_feature_cylinder]<=MAXIMUM_COLLISION_FEATURES_PER_TEST);
    assert_tag_debug_untracked_jul_11_2011(1245, features->count[_collision_feature_prism]<=MAXIMUM_COLLISION_FEATURES_PER_TEST);

    for (short i = 0; i < features->count[_collision_feature_prism]; i++)
    {
        collision_prism const * prism = &features->prisms[i];
        render_debug_collision_prism(prism, global_real_argb_blue);
    }
    for (short i = 0; i < features->count[_collision_feature_cylinder]; i++)
    {
        collision_cylinder const * cylinder = &features->cylinders[i];
        render_debug_collision_cylinder(cylinder, global_real_argb_green);
    }
    for (short i = 0; i < features->count[_collision_feature_sphere]; i++)
    {
        collision_sphere const * sphere = &features->spheres[i];
        render_debug_collision_sphere(sphere, global_real_argb_red);
    }
}

void collision_features_from_vertex(
    c_collision_bsp_reference bsp_reference,
    long vertex_index,
    real_matrix4x3 const * matrix,
    float height_min,
    float height_max,
    long bsp_index,
    unsigned long flags,
    long object_index,
    collision_feature_list * features)
{
    if (bsp_reference.get_small_bsp())
    {
        collision_features_from_vertex_internal<s_small_bsp_types>(
            bsp_reference.get_small_bsp(), vertex_index, matrix, height_min, height_max, bsp_index, flags, object_index, features);
    }
    else
    {
        collision_features_from_vertex_internal<s_large_bsp_types>(
            bsp_reference.get_large_bsp(), vertex_index, matrix, height_min, height_max, bsp_index, flags, object_index, features);
    }
}

void collision_features_from_edge(
    c_collision_bsp_reference bsp_reference,
    long edge_index,
    real_matrix4x3 const * matrix,
    float height_min,
    float height_max,
    long bsp_index,
    unsigned long flags,
    long object_index,
    collision_feature_list * features)
{
    if (bsp_reference.get_small_bsp())
    {
        collision_features_from_edge_internal<s_small_bsp_types>(
            bsp_reference.get_small_bsp(), edge_index, matrix, height_min, height_max, bsp_index, flags, object_index, features);
    }
    else
    {
        collision_features_from_edge_internal<s_large_bsp_types>(
            bsp_reference.get_large_bsp(), edge_index, matrix, height_min, height_max, bsp_index, flags, object_index, features);
    }
}

void collision_features_from_surface(
    c_collision_bsp_reference bsp_reference,
    long surface_index,
    real_matrix4x3 const * matrix,
    float height_min,
    float height_max,
    long bsp_index,
    unsigned long flags,
    long object_index,
    collision_feature_list * features)
{
    if (bsp_reference.get_small_bsp())
    {
        collision_features_from_surface_internal<s_small_bsp_types>(
            bsp_reference.get_small_bsp(), surface_index, matrix, height_min, height_max, bsp_index, flags, object_index, features);
    }
    else
    {
        collision_features_from_surface_internal<s_large_bsp_types>(
            bsp_reference.get_large_bsp(), surface_index, matrix, height_min, height_max, bsp_index, flags, object_index, features);
    }
}

void collision_bsp_get_features_in_sphere(
    c_collision_bsp_reference bsp_reference,
    collision_bsp_test_sphere_result const * result,
    real_matrix4x3 const * matrix,
    float height_min,
    float height_max,
    long bsp_index,
    unsigned long flags,
    long object_index,
    long structure_bsp_index,
    collision_feature_list * features)
{
    if (bsp_reference.get_small_bsp())
    {
        collision_bsp_get_features_in_sphere_internal<s_small_bsp_types>(
            bsp_reference.get_small_bsp(), result, matrix, height_min, height_max, bsp_index, flags, object_index, structure_bsp_index, features);
    }
    else
    {
        collision_bsp_get_features_in_sphere_internal<s_large_bsp_types>(
            bsp_reference.get_large_bsp(), result, matrix, height_min, height_max, bsp_index, flags, object_index, structure_bsp_index, features);
    }
}

template<typename t_bsp_types>
void collision_features_from_vertex_internal(
    typename t_bsp_types::t_bsp const * bsp,
    long vertex_index,
    real_matrix4x3 const * matrix,
    float height_min,
    float height_max,
    long bsp_index,
    unsigned long flags,
    long object_index,
    collision_feature_list * features)
{
    typename t_bsp_types::t_vertex const * vertex = t_bsp_types::collision_bsp_get_vertex(bsp, vertex_index);
    typename t_bsp_types::t_edge const * edge = t_bsp_types::collision_bsp_get_edge(bsp, vertex->first_edge_index);
    typename t_bsp_types::t_surface const * surface = t_bsp_types::collision_bsp_get_surface(bsp, edge->surface_indices[0]);

    real_point3d transformed_position;
    real_point3d const * point_ptr;
    if (matrix)
    {
        point_ptr = matrix4x3_transform_point(matrix, &vertex->point, &transformed_position);
    }
    else
    {
        point_ptr = &vertex->point;
    }

    collision_features_from_point(
        point_ptr,
        height_min,
        height_max,
        bsp_index,
        flags,
        object_index,
        edge->surface_indices[0],
        surface->flags,
        (unsigned char)surface->breakable_surface_index,
        surface->material_index,
        features);
}

template<typename t_bsp_types>
void collision_features_from_edge_internal(
    typename t_bsp_types::t_bsp const * bsp,
    long edge_index,
    real_matrix4x3 const * matrix,
    float height_min,
    float height_max,
    long bsp_index,
    unsigned long flags,
    long object_index,
    collision_feature_list * features)
{
    typename t_bsp_types::t_edge const * edge = t_bsp_types::collision_bsp_get_edge(bsp, edge_index);
    typename t_bsp_types::t_surface const * front_surface = t_bsp_types::collision_bsp_get_surface(bsp, edge->surface_indices[0]);
    typename t_bsp_types::t_surface const * surface1 = t_bsp_types::collision_bsp_get_surface(bsp, edge->surface_indices[1]);

    if (front_surface->plane_index != surface1->plane_index ||
        (TEST_BIT(front_surface->flags, 7) != 0) != (TEST_BIT(surface1->flags, 7) != 0))
    {
        typename t_bsp_types::t_vertex const * vertex_start = t_bsp_types::collision_bsp_get_vertex(bsp, edge->vertex_indices[0]);
        typename t_bsp_types::t_vertex const * point1 = t_bsp_types::collision_bsp_get_vertex(bsp, edge->vertex_indices[1]);
        long front_plane_idx = front_surface->plane_index;
        long surface1_plane_index = surface1->plane_index;
        plane3d const * front_plane = t_bsp_types::collision_bsp_get_plane(bsp, front_plane_idx);
        plane3d const * back_plane = t_bsp_types::collision_bsp_get_plane(bsp, surface1_plane_index);
        bool front_plane_flipped = TEST_BIT(front_surface->flags, 7) != 0;
        bool back_flipped_flag = TEST_BIT(surface1->flags, 7) != 0;

        vector3d edge_vector;
        vector_from_points3d(&vertex_start->point, &point1->point, &edge_vector);
        if (front_plane_idx == surface1_plane_index ||
            (front_plane_flipped == back_flipped_flag && triple_product3d(&front_plane->n, &back_plane->n, &edge_vector) > -k_real_epsilon) ||
            (front_plane_flipped != back_flipped_flag && triple_product3d(&front_plane->n, &back_plane->n, &edge_vector) < k_real_epsilon))
        {
            real_point3d transformed_position;
            vector3d const * vector;
            if (matrix)
            {
                vector = matrix4x3_transform_vector(matrix, &edge_vector, &edge_vector);
            }
            else
            {
                vector = &edge_vector;
            }
            real_point3d const * point_ptr;
            if (matrix)
            {
                point_ptr = matrix4x3_transform_point(matrix, &vertex_start->point, &transformed_position);
            }
            else
            {
                point_ptr = &vertex_start->point;
            }
            collision_features_from_line(
                point_ptr,
                vector,
                height_min,
                height_max,
                bsp_index,
                flags,
                object_index,
                edge->surface_indices[0],
                front_surface->flags,
                (unsigned char)front_surface->breakable_surface_index,
                front_surface->material_index,
                features);
        }
    }
}

template<typename t_bsp_types>
void collision_features_from_surface_internal(
    typename t_bsp_types::t_bsp const * bsp,
    long surface_index,
    real_matrix4x3 const * matrix,
    float height_min,
    float height_max,
    long bsp_index,
    unsigned long flags,
    long object_index,
    collision_feature_list * features)
{
    real_point3d points[MAXIMUM_POINTS_PER_COLLISION_PRISM];
    plane3d plane;
    typename t_bsp_types::t_surface const * surface = t_bsp_types::collision_bsp_get_surface(bsp, surface_index);
    short point_count = (short)collision_surface_polygon(bsp, surface_index, points);
    bsp3d_get_plane_from_designator(bsp, surface->plane_index, TEST_BIT(surface->flags, 7) != 0, &plane);

    if (matrix)
    {
        for (short i = 0; i < point_count; i++)
        {
            matrix4x3_transform_point(matrix, &points[i], &points[i]);
        }
        matrix4x3_transform_plane(matrix, &plane, &plane);
    }

    collision_features_from_polygon(
        point_count,
        points,
        &plane,
        height_min,
        height_max,
        bsp_index,
        flags,
        object_index,
        surface_index,
        surface->flags,
        (unsigned char)surface->breakable_surface_index,
        surface->material_index,
        features);
}

bool structure_bsp_surface_is_active(long structure_bsp_index, long surface_index)
{
    structure_bsp const * bsp = global_structure_bsp_get(structure_bsp_index);
    c_collision_bsp_reference bsp_ref(bsp);
    c_collision_surface_reference surface(bsp_ref, surface_index);
    bool active = true;
    if (surface.get_material_index() != NONE)
    {
        s_structure_material const * material = (s_structure_material const *)tag_block_get_element_with_size(&bsp->materials, surface.get_material_index(), sizeof(s_structure_material));
        if (material->seam_mapping_index != NONE &&
            structure_seams_connected_structure_bsp_get(structure_bsp_index, material->seam_mapping_index) != NONE)
        {
            active = false;
        }
    }
    return active;
}

bool structure_bsp_edge_is_active(long structure_bsp_index, long edge_index)
{
    structure_bsp const * bsp = global_structure_bsp_get(structure_bsp_index);
    c_collision_bsp_reference collision_bsp_reference(bsp);
    c_collision_edge_reference edge(collision_bsp_reference, edge_index);
    bool active = false;
    for (long side_index = 0; side_index < 2; side_index++)
    {
        long surface_index = edge.get_surface_index(side_index);
        if (surface_index != NONE && structure_bsp_surface_is_active(structure_bsp_index, surface_index))
        {
            active = true;
            break;
        }
    }
    return active;
}

bool structure_bsp_vertex_is_active(long structure_bsp_index, long vertex_index)
{
    structure_bsp const * bsp = global_structure_bsp_get(structure_bsp_index);
    c_collision_bsp_reference collision_bsp_reference(bsp);
    c_collision_vertex_reference vertex(collision_bsp_reference, vertex_index);
    c_collision_edge_reference edge(collision_bsp_reference, vertex.get_first_edge_index());
    long second_edge_index = edge.get_vertex_index(0) == vertex_index ? edge.get_edge_index(0) : edge.get_edge_index(1);
    bool active = false;
    assert_tag_debug_untracked_jul_11_2011(524, second_edge_index!=vertex.get_first_edge_index());
    if (structure_bsp_edge_is_active(structure_bsp_index, vertex.get_first_edge_index()) ||
        (second_edge_index != NONE && structure_bsp_edge_is_active(structure_bsp_index, second_edge_index)))
    {
        active = true;
    }
    return active;
}

template<typename t_bsp_types>
void collision_bsp_get_features_in_sphere_internal(
    typename t_bsp_types::t_bsp const * bsp,
    collision_bsp_test_sphere_result const * result,
    real_matrix4x3 const * matrix,
    float height_min,
    float height_max,
    long bsp_index,
    unsigned long flags,
    long object_index,
    long structure_bsp_index,
    collision_feature_list * features)
{
    assert_tag_debug_untracked_jul_11_2011(547, features->count[_collision_feature_sphere]>=0 && features->count[_collision_feature_sphere]<=MAXIMUM_COLLISION_FEATURES_PER_TEST);
    assert_tag_debug_untracked_jul_11_2011(548, features->count[_collision_feature_cylinder]>=0 && features->count[_collision_feature_cylinder]<=MAXIMUM_COLLISION_FEATURES_PER_TEST);
    assert_tag_debug_untracked_jul_11_2011(549, features->count[_collision_feature_prism]>=0 && features->count[_collision_feature_prism]<=MAXIMUM_COLLISION_FEATURES_PER_TEST);

    assert_tag_debug_untracked_jul_11_2011(555, VALID_COUNT(result->vertex_count, NUMBEROF(result->vertex_indices)));
    for (long i = 0; i < result->vertex_count; i++)
    {
        if (bsp_index != NONE || object_index != NONE || (structure_bsp_index != NONE && structure_bsp_vertex_is_active(structure_bsp_index, result->vertex_indices[i])))
        {
            collision_features_from_vertex_internal<t_bsp_types>(
                bsp, result->vertex_indices[i], matrix, height_min, height_max, bsp_index, flags, structure_bsp_index, features);
        }
    }

    assert_tag_debug_untracked_jul_11_2011(570, VALID_COUNT(result->edge_count, NUMBEROF(result->edge_indices)));
    for (long i = 0; i < result->edge_count; i++)
    {
        if (bsp_index != NONE || object_index != NONE || (structure_bsp_index != NONE && structure_bsp_edge_is_active(structure_bsp_index, result->edge_indices[i])))
        {
            collision_features_from_edge_internal<t_bsp_types>(
                bsp, result->edge_indices[i], matrix, height_min, height_max, bsp_index, flags, structure_bsp_index, features);
        }
    }

    assert_tag_debug_untracked_jul_11_2011(585, VALID_COUNT(result->surface_count, NUMBEROF(result->surface_indices)));
    for (long i = 0; i < result->surface_count; i++)
    {
        if (bsp_index != NONE || object_index != NONE || (structure_bsp_index != NONE && structure_bsp_surface_is_active(structure_bsp_index, result->surface_indices[i])))
        {
            collision_features_from_surface_internal<t_bsp_types>(
                bsp, result->surface_indices[i], matrix, height_min, height_max, bsp_index, flags, structure_bsp_index, features);
        }
    }
}

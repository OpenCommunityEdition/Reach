/* ---------- headers */

#include "omaha\objects\widgets\antenna.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\main\main_game.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\widgets\antenna_definitions.h"
#include "omaha\physics\point_physics.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_sprite.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\widgets\\antenna.cpp"

/* ---------- constants */

enum
{
    MAXIMUM_ANTENNAS_PER_MAP = 12,
};

/* ---------- definitions */

/* ---------- prototypes */

static void antenna_update(antenna_datum * antenna, antenna_definition const * definition, float dt);
static void antenna_update_attachment(antenna_datum * antenna, antenna_definition const * definition, s_location * attachment_location, real_point3d * attachment_point, vector3d * attachment_vector);
static void antenna_get_hermite_vectors(antenna_datum * antenna, real_point3d * p1, real_point3d * p2, vector3d * v1, vector3d * v2);
static void antenna_render_proper(antenna_datum * antenna, antenna_definition const * definition);

/* ---------- globals */

bool render_debug_antennas = false;
__declspec(thread) s_data_array * antenna_data;
t_restricted_allocation_manager<4, NULL, NULL, &__tls_set_g_antenna_data_allocator> g_antenna_data_allocator;

/* ---------- public code */

void __tls_set_g_antenna_data_allocator(void * new_address)
{
    data_set_new_base_address(&antenna_data, static_cast<s_data_array *>(new_address));
}

void antennas_initialize(void)
{
    antenna_data = data_new("antenna", MAXIMUM_ANTENNAS_PER_MAP, sizeof(antenna_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 82, &g_antenna_data_allocator);
    vassert_tag_debug_untracked_jul_11_2011(86, antenna_data != NULL, "couldn't allocate antenna globals");
}

void antennas_initialize_for_new_map(void)
{
    data_make_valid(antenna_data);
}

void antennas_dispose_from_old_map(void)
{
    data_make_invalid(antenna_data);
}

void antennas_dispose(void)
{
    if (antenna_data != NULL)
    {
        antenna_data = NULL;
    }
}

long antenna_new(long antenna_definition_index, long object_index, real_matrix4x3 * unattached_matrix)
{
    long antenna_index = NONE;
    if (antenna_definition_index != NONE && object_index != NONE)
    {
        antenna_definition const * definition = static_cast<antenna_definition const *>(tag_get(ANTENNA_DEFINITION_TAG, antenna_definition_index));
        if (object_has_markers_by_string_id(object_index, definition->attachment_marker_id))
        {
            antenna_index = datum_new(antenna_data);
            if (antenna_index != NONE)
            {
                antenna_datum * antenna = DATUM_GET(antenna_data, antenna_datum, antenna_index);
                real_point3d last_position;

                antenna->first_update = true;
                antenna->invalid = definition->vertices.count < 2;
                antenna->definition_index = antenna_definition_index;
                antenna->object_index = object_index;
                antenna->last_update_index = NONE;
                antenna->last_attachment_location.z = 0.0f;
                antenna->last_attachment_location.y = 0.0f;
                antenna->last_attachment_location.x = 0.0f;

                for (long vertex_index = 0; vertex_index < 2; vertex_index++)
                {
                    antenna_vertex_datum * vertex_data = &antenna->vertices[vertex_index];

                    vertex_data->sprite_index = 0;
                    set_real_vector3d(&vertex_data->velocity, 0.0f, 0.0f, 0.0f);
                    if (vertex_index == 0)
                    {
                        vertex_data->position = antenna->last_attachment_location;
                        last_position = vertex_data->position;
                    }
                    else
                    {
                        point_from_line3d(&last_position, global_up3d, definition->runtime_total_length, &vertex_data->position);
                    }
                }
            }
        }
    }
    return antenna_index;
}

void antenna_delete(long antenna_index)
{
    datum_delete(antenna_data, antenna_index);
}

void antenna_render_transparent(void const * user_data, long context, short arg2, short arg3)
{
    long antenna_index = context;
    antenna_datum * antenna = DATUM_GET(antenna_data, antenna_datum, antenna_index);
    antenna_definition const * definition = static_cast<antenna_definition const *>(tag_get(ANTENNA_DEFINITION_TAG, antenna->definition_index));
    if (!antenna->invalid)
    {
        antenna_render_proper(antenna, definition);
    }
}

void antenna_get_sorting_position(long antenna_index, real_point3d * position, s_location * location, long * object_index)
{
    antenna_datum const * antenna = DATUM_GET(antenna_data, antenna_datum, antenna_index);
    *position = antenna->last_attachment_location;
    *object_index = antenna->object_index;
    object_get_location(antenna->object_index, location);
}

void antennas_update(float dt)
{
    for (long antenna_index = data_next_index(antenna_data, NONE); antenna_index != NONE; antenna_index = data_next_index(antenna_data, antenna_index))
    {
        antenna_datum * antenna = DATUM_GET(antenna_data, antenna_datum, antenna_index);
        antenna_definition const * definition = static_cast<antenna_definition const *>(tag_get(ANTENNA_DEFINITION_TAG, antenna->definition_index));
        if (!antenna->invalid && antenna->object_index != 0)
        {
            static float maximum_antenna_dt = 0.0333f;

            antenna_update(antenna, definition, maximum_antenna_dt);
        }
    }
}

void get_vertex_scale_by_distance(antenna_definition const * definition, long vertex_definition_index, float world_length, vector2d * out_scale)
{
    *out_scale = *global_zero_vector2d;
    if (definition->texture.index != NONE)
    {
        antenna_vertex const * vertex_definition = static_cast<antenna_vertex const *>(tag_block_get_element_with_size(&definition->vertices, vertex_definition_index, sizeof(antenna_vertex)));
        bitmap_group const * group = static_cast<bitmap_group const *>(tag_get(BITMAP_GROUP_TAG, definition->texture.index));

        if (vertex_definition->sequence_index >= 0 && vertex_definition->sequence_index < group->sequences.count)
        {
            bitmap_group_sequence const * sequence = static_cast<bitmap_group_sequence const *>(tag_block_get_element_with_size(&group->sequences, vertex_definition->sequence_index, sizeof(bitmap_group_sequence)));

            if (sequence->sprites.count != 0)
            {
                bitmap_group_sprite const * sprite = static_cast<bitmap_group_sprite const *>(tag_block_get_element_with_size(&sequence->sprites, 0, sizeof(bitmap_group_sprite)));
                bitmap_data * bitmap = bitmap_group_try_and_get_bitmap(definition->texture.index, sprite->bitmap_index);
                if (bitmap != NULL)
                {
                    float tex_to_world_scale = bitmap->width * (sprite->bounds.x1 - sprite->bounds.x0) - 2.0f * group->sprite_spacing - 0.5f;
                    if (tex_to_world_scale > 0.0f)
                    {
                        out_scale->i = world_length / tex_to_world_scale;
                        out_scale->j = definition->vertex_height;
                    }
                }
            }
        }
    }
}

void antenna_render_debug(long object_index, long antenna_index)
{
    if (render_debug_antennas)
    {
        float steps = 20.0f;
        real_point3d p1;
        real_point3d p2;
        vector3d v1;
        vector3d v2;

        antenna_get_hermite_vectors(DATUM_GET(antenna_data, antenna_datum, antenna_index), &p1, &p2, &v1, &v2);

        c_hermite hermite(p1, p2, v1, v2);
        real_point3d last_point = p1;

        for (long t = 1; static_cast<float>(t) < steps; t++)
        {
            float s = static_cast<float>(t) / steps;
            real_point3d p;

            hermite.evaluate(s, &p);
            render_debug_line(true, &last_point, &p, global_real_argb_red);
            last_point = p;
        }
        render_debug_line(true, &last_point, &p2, global_real_argb_red);
    }
}

/* ---------- private code */

static void antenna_update(antenna_datum * antenna, antenna_definition const * definition, float dt)
{
    real_point3d next_desired_point;
    vector3d vector_to_next_point;
    real_point3d new_position_of_previous_point;
    bool update;
    vector3d attachment_vector;
    real_point3d attachment_point;
    s_location attachment_location;

    update = game_in_progress() && game_time_get() > antenna->last_update_index;

    antenna_update_attachment(antenna, definition, &attachment_location, &attachment_point, &attachment_vector);
    antenna->attachment_vector = attachment_vector;

    if (!antenna->invalid && dt > 0.0f && update)
    {
        float oo_dt = 1.0f / dt;

        antenna->last_update_index = game_time_get();

        for (long vertex_index = 0; vertex_index < 2; vertex_index++)
        {
            real_point3d new_position;
            antenna_vertex_datum * vertex = &antenna->vertices[vertex_index];
            float spring_coefficient = definition->spring_coefficient;

            vertex->sprite_index++;
            if (vertex_index == 0)
            {
                new_position = attachment_point;
                vector_to_next_point = attachment_vector;
            }
            else
            {
                new_position = vertex->position;
                if (definition->physics.index != NONE)
                {
                    point_physics_update(0, static_cast<point_physics_definition const *>(tag_get(POINT_PHYSICS_DEFINITION_TAG, definition->physics.index)), &attachment_location, NONE, &new_position, &vertex->velocity, NULL, NULL, NULL, 0.02f, dt);
                }

                {
                    vector3d to_new;
                    float parent_distance;
                    float scale;
                    real_point3d new_pos;

                    to_new.i = new_position.x - new_position_of_previous_point.x;
                    to_new.j = new_position.y - new_position_of_previous_point.y;
                    to_new.k = new_position.z - new_position_of_previous_point.z;
                    parent_distance = magnitude3d(&to_new);
                    scale = definition->runtime_total_length / parent_distance;
                    new_pos.x = new_position_of_previous_point.x + scale * to_new.i;
                    new_pos.y = new_position_of_previous_point.y + scale * to_new.j;
                    new_pos.z = new_position_of_previous_point.z + scale * to_new.k;
                    new_position.x = (1.0f - spring_coefficient) * new_pos.x + spring_coefficient * next_desired_point.x;
                    new_position.y = (1.0f - spring_coefficient) * new_pos.y + spring_coefficient * next_desired_point.y;
                    new_position.z = (1.0f - spring_coefficient) * new_pos.z + spring_coefficient * next_desired_point.z;
                }

                vector_to_next_point.i = new_position.x - new_position_of_previous_point.x;
                vector_to_next_point.j = new_position.y - new_position_of_previous_point.y;
                vector_to_next_point.k = new_position.z - new_position_of_previous_point.z;
            }

            {
                real_vector3d up = *global_up3d;
                real_vector3d rotation_axis;
                real_vector3d rotated_vector_to_next;
                float theta;

                cross_product3d(&up, &vector_to_next_point, &rotation_axis);
                if (normalize3d(&rotation_axis) == 0.0f)
                {
                    rotation_axis = *global_left3d;
                }

                scale_vector3d(global_up3d, definition->runtime_total_length, &rotated_vector_to_next);
                theta = angle_between_vectors3d(&up, &vector_to_next_point);
                rotate_vector_about_axis(&rotated_vector_to_next, &rotation_axis, sine(theta), cosine(theta));

                next_desired_point.x = new_position.x + rotated_vector_to_next.i;
                next_desired_point.y = new_position.y + rotated_vector_to_next.j;
                next_desired_point.z = new_position.z + rotated_vector_to_next.k;
            }

            new_position_of_previous_point = new_position;
            vertex->velocity.i = (new_position.x - vertex->position.x) * oo_dt;
            vertex->velocity.j = (new_position.y - vertex->position.y) * oo_dt;
            vertex->velocity.k = (new_position.z - vertex->position.z) * oo_dt;
            vertex->position = new_position;
        }
    }
}

static void antenna_update_attachment(antenna_datum * antenna, antenna_definition const * definition, s_location * attachment_location, real_point3d * attachment_point, vector3d * attachment_vector)
{
    float const discontinuity_threshold = 1.0f;
    object_marker marker;

    if (object_get_markers_by_string_id(antenna->object_index, definition->attachment_marker_id, &marker, 1) != 0)
    {
        *attachment_point = marker.matrix.position;
        *attachment_vector = marker.matrix.forward;
        scenario_location_from_point(attachment_location, &marker.matrix.position);

        {
            vector3d attachment_displacement;

            attachment_displacement.i = attachment_point->x - antenna->last_attachment_location.x;
            attachment_displacement.j = attachment_point->y - antenna->last_attachment_location.y;
            attachment_displacement.k = attachment_point->z - antenna->last_attachment_location.z;
            if (abs(attachment_displacement.i) > discontinuity_threshold
                || abs(attachment_displacement.j) > discontinuity_threshold
                || abs(attachment_displacement.k) > discontinuity_threshold)
            {
                for (short vertex_index = 0; vertex_index < 2; vertex_index++)
                {
                    antenna_vertex_datum * vertex_data = &antenna->vertices[vertex_index];

                    vertex_data->position.x += attachment_displacement.i;
                    vertex_data->position.y += attachment_displacement.j;
                    vertex_data->position.z += attachment_displacement.k;
                }
            }
        }

        antenna->last_attachment_location = *attachment_point;
    }
    else
    {
        antenna->invalid = true;
    }
}

static void antenna_get_hermite_vectors(antenna_datum * antenna, real_point3d * p1, real_point3d * p2, vector3d * v1, vector3d * v2)
{
    antenna_definition const * definition = static_cast<antenna_definition const *>(tag_get(ANTENNA_DEFINITION_TAG, antenna->definition_index));
    antenna_vertex_datum * vertex0 = &antenna->vertices[0];
    antenna_vertex_datum * vertex1 = &antenna->vertices[1];
    real_point3d temp;

    *p1 = vertex0->position;
    *p2 = vertex1->position;
    *v1 = antenna->attachment_vector;

    point_from_line3d(p1, v1, definition->runtime_total_length * definition->point_of_bend, &temp);
    vector_from_points3d(&temp, p2, v2);
    scale_vector3d(v1, definition->render_starting_bend, v1);
    scale_vector3d(v2, definition->render_ending_bend, v2);
}

static void antenna_render_proper(antenna_datum * antenna, antenna_definition const * definition)
{
    if (definition->vertices.count != 0)
    {
        real_point3d p1;
        real_point3d p2;
        vector3d v1;
        vector3d v2;

        antenna_get_hermite_vectors(antenna, &p1, &p2, &v1, &v2);

        c_hermite hermite(p1, p2, v1, v2);
        real_point3d last_point = p1;

        for (short vertex_definition_index = 0; vertex_definition_index < definition->vertices.count; vertex_definition_index++)
        {
            vector3d difference;
            vector2d scale;
            antenna_vertex const * src_vertex;
            real_point3d current_point;

            src_vertex = static_cast<antenna_vertex const *>(tag_block_get_element_with_size(&definition->vertices, vertex_definition_index, sizeof(antenna_vertex)));

            hermite.evaluate(src_vertex->hermite_t, &current_point);
            vector_from_points3d(&last_point, &current_point, &difference);
            get_vertex_scale_by_distance(definition, vertex_definition_index, magnitude3d(&difference), &scale);
            if (scale.i > 0.0f && scale.j > 0.0f)
            {
                build_sprite(definition->texture.index, _build_sprite_parallel, src_vertex->sequence_index, 0, &last_point, &difference, 0.0f, scale, 0, &src_vertex->color);
            }
            last_point = current_point;
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

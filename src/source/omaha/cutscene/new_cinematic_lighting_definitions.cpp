/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\cutscene\new_cinematic_lighting_definitions.h"
#include "omaha\math\matrix_math.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\lights.h"
#include "omaha\objects\objects.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include <math.h>

/* ---------- globals */

static s_tag_struct_legacy_vtable cinematic_dynamic_light_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition cinematic_dynamic_light_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cinematic_dynamic_light_block_struct_definition_vtable_shim(
    &cinematic_dynamic_light_block_struct_definition_legacy_vtable,
    &cinematic_dynamic_light_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable new_cinematic_lighting_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    s_cinematic_lighting::initialize_on_new,
    NULL,
    NULL,
    NULL,
    NULL,
};
static s_tag_struct_manual_fixup_definition new_cinematic_lighting_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim new_cinematic_lighting_struct_definition_vtable_shim(
    &new_cinematic_lighting_struct_definition_legacy_vtable,
    &new_cinematic_lighting_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_new_cinematic_lighting_vtable =
{
    s_cinematic_lighting::postprocess,
    NULL,
    NULL,
    NULL,
};
s_tag_group_stream_definition legacy_new_cinematic_lighting_stream_definition;
s_tag_group_sync_definition legacy_new_cinematic_lighting_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_new_cinematic_lighting_vtable_shim(
    &legacy_new_cinematic_lighting_vtable,
    &legacy_new_cinematic_lighting_stream_definition,
    &legacy_new_cinematic_lighting_xsync_declaration);

/* ---------- public code */

bool s_cinematic_lighting::initialize_on_new(void * element)
{
    s_cinematic_lighting * lighting = static_cast<s_cinematic_lighting *>(element);
    lighting->sampled_vmf_light_weight = 1.0f;
    lighting->sampled_analytical_light_weight = 1.0f;
    lighting->vmf_light_scale = 1.0f;
    lighting->analytical_light_scale = 1.0f;
    return true;
}

bool s_cinematic_lighting::postprocess(long tag_index, bool for_editor)
{
    s_cinematic_lighting * data = static_cast<s_cinematic_lighting *>(tag_get('nclt', tag_index));
    bool success = true;
    if (data->vmf_light_scale == 0.0f &&
        data->analytical_light_scale == 0.0f &&
        data->ambient_scale == 0.0f &&
        data->directional_scale == 0.0f &&
        data->analytical_scale == 0.0f)
    {
        data->analytical_scale = 1.0f;
        data->directional_scale = 1.0f;
        data->ambient_scale = 1.0f;
        data->vmf_light_scale = 1.0f;
        data->analytical_light_scale = 1.0f;
    }
    return success;
}

void s_cinematic_light_direction::get_direction(real_matrix4x3 const * transform, vector3d * forward, vector3d * up) const
{
    real rotation = direction * k_degrees_to_radians;
    real t = front_back * k_degrees_to_radians;
    real scale = sin(t);
    vector3d local;
    local.k = -scale * cos(rotation);
    local.j = scale * sin(rotation);
    local.i = cos(t);
    matrix3x3_transform_vector(&transform->matrix3x3, &local, forward);
    if (up)
        *up = transform->up;
}

long s_cinematic_dynamic_light::create(
    real_point3d const * target,
    real_matrix4x3 const * transform,
    long object_index,
    long marker_name)
{
    vector3d y;
    object_marker marker;
    long result = NONE;
    if (light.index == NONE)
        goto done;
    {
        bool marker_valid = object_index != NONE &&
            marker_name != 0 &&
            object_try_and_get(object_index) &&
            object_get_markers_by_string_id(object_index, marker_name, &marker, 1) > 0;

        vector3d x, z;
        real_point3d location;
        if ((flags & (1UL << _position_at_marker_bit)) && marker_valid)
        {
            location = marker.matrix.position;
            x = marker.matrix.forward;
            z = marker.matrix.up;
        }
        else
        {
            direction.get_direction(transform, &x, &z);
            point_from_line3d(target, &x, -distance, &location);
        }
        real_vector3d_build_axes_from_vectors(&x, &z, &x, &y, &z);

        if (flags & (1UL << _follow_object_bit))
        {
            // The light follows its parent in node space.
            real_matrix4x3 base;
            long node_index = 0;
            if (marker_valid)
                node_index = marker.node_index;
            real_matrix4x3 const * node = object_get_node_matrix(object_index, (short)node_index);
            matrix4x3_inverse(node, &base);

            real_point3d offset;
            vector3d f, node_up;
            matrix4x3_transform_point(&base, &location, &offset);
            matrix4x3_transform_normal(&base, &x, &f);
            matrix4x3_transform_normal(&base, &z, &node_up);
            result = light_new_unattached(light.index, object_index, (short)node_index,
                &offset, &f, &node_up, 1.0f, 0, 0);
        }
        else
        {
            result = light_new_unattached(light.index, NONE, NONE, &location, &x, &y, 1.0f, 0, 0);
        }
    }
done:
    return result;
}

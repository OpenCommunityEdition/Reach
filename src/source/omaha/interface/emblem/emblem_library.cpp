/* ---------- headers */

#include "omaha\interface\emblem\emblem_library.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\tag_files\string_ids.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"

#include <xtl.h>
#include <xboxmath.h>
#include <string.h>

/* ---------- prototypes */

extern vector4d * set_real_vector4d(vector4d * vector, float i, float j, float k, float l);

/* ---------- globals */

static s_tag_struct_legacy_vtable emblem_bitmap_list_struct_definition_legacy_vtable =
{
    NULL, NULL, s_emblem_library::s_bitmap::on_new, NULL, NULL, NULL, NULL
};
static s_tag_struct_manual_fixup_definition const emblem_bitmap_list_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim emblem_bitmap_list_struct_definition_vtable_shim(
    &emblem_bitmap_list_struct_definition_legacy_vtable, &emblem_bitmap_list_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const emblem_transform_legacy_vtable =
{
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
};
static s_tag_struct_manual_fixup_definition const emblem_transform_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim emblem_transform_vtable_shim(
    &emblem_transform_legacy_vtable, &emblem_transform_manual_fixup);

static s_tag_struct_legacy_vtable emblem_shape_list_struct_definition_legacy_vtable =
{
    NULL, NULL, s_emblem_library::s_shape::on_new, NULL, NULL, NULL, NULL
};
static s_tag_struct_manual_fixup_definition const emblem_shape_list_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim emblem_shape_list_struct_definition_vtable_shim(
    &emblem_shape_list_struct_definition_legacy_vtable, &emblem_shape_list_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const emblem_layer_legacy_vtable =
{
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
};
static s_tag_struct_manual_fixup_definition const emblem_layer_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim emblem_layer_vtable_shim(
    &emblem_layer_legacy_vtable, &emblem_layer_manual_fixup);

static s_tag_struct_legacy_vtable emblem_front_list_struct_definition_legacy_vtable =
{
    NULL, NULL, s_emblem_library::s_emblem_front::on_new, NULL, NULL, NULL, NULL
};
static s_tag_struct_manual_fixup_definition const emblem_front_list_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim emblem_front_list_struct_definition_vtable_shim(
    &emblem_front_list_struct_definition_legacy_vtable, &emblem_front_list_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable emblem_back_list_struct_definition_legacy_vtable =
{
    NULL, NULL, s_emblem_library::s_emblem_back::on_new, NULL, NULL, NULL, NULL
};
static s_tag_struct_manual_fixup_definition const emblem_back_list_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim emblem_back_list_struct_definition_vtable_shim(
    &emblem_back_list_struct_definition_legacy_vtable, &emblem_back_list_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const emblem_runtime_back_list_struct_definition_legacy_vtable =
{
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
};
static s_tag_struct_manual_fixup_definition const emblem_runtime_back_list_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim emblem_runtime_back_list_struct_definition_vtable_shim(
    &emblem_runtime_back_list_struct_definition_legacy_vtable, &emblem_runtime_back_list_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const emblem_runtime_front_list_struct_definition_legacy_vtable =
{
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
};
static s_tag_struct_manual_fixup_definition const emblem_runtime_front_list_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim emblem_runtime_front_list_struct_definition_vtable_shim(
    &emblem_runtime_front_list_struct_definition_legacy_vtable, &emblem_runtime_front_list_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable emblem_library_struct_definition_legacy_vtable =
{
    NULL, s_emblem_library::postprocess, s_emblem_library::on_new, NULL, NULL, NULL, NULL
};
static s_tag_struct_manual_fixup_definition const emblem_library_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim emblem_library_struct_definition_vtable_shim(
    &emblem_library_struct_definition_legacy_vtable, &emblem_library_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_emblem_library_vtable;
s_tag_group_stream_definition legacy_emblem_library_stream_definition;
s_tag_group_sync_definition legacy_emblem_library_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_emblem_library_vtable_shim(
    &legacy_emblem_library_vtable, &legacy_emblem_library_stream_definition, &legacy_emblem_library_xsync_declaration);

/* ---------- public code */

bool s_emblem_library::s_bitmap::on_new(void * element)
{
    s_bitmap * bitmap = static_cast<s_bitmap *>(element);
    bitmap->name = 0;
    bitmap->bitmap_index = 0;
    bitmap->gradient_size = 8.0f;
    return true;
}

bool s_emblem_library::s_transform::on_new(void)
{
    scale.i = 1.0f;
    scale.j = 1.0f;
    return true;
}

bool s_emblem_library::s_shape::on_new(void * element)
{
    s_shape * shape = static_cast<s_shape *>(element);
    shape->address_mode_x = 1;
    shape->address_mode_y = 1;
    shape->transform.on_new();
    return true;
}

bool s_emblem_library::s_layer::on_new(void)
{
    transform0.on_new();
    transform1.on_new();
    multiplier0 = 1.0f;
    multiplier1 = 1.0f;
    return true;
}

bool s_emblem_library::s_emblem_front::on_new(void * element)
{
    s_emblem_front * emblem = static_cast<s_emblem_front *>(element);
    emblem->name = 0;
    emblem->layers[0].on_new();
    emblem->layers[1].on_new();
    return true;
}

bool s_emblem_library::s_emblem_back::on_new(void * element)
{
    s_emblem_back * emblem = static_cast<s_emblem_back *>(element);
    emblem->name = 0;
    emblem->layer.on_new();
    return true;
}

bool s_emblem_library::on_new(void * element)
{
    s_emblem_library * library = static_cast<s_emblem_library *>(element);
    library->version = 1;
    library->bitmap_resolution = 64.0f;
    library->antialias_sharpen = 1.0f;
    tag_reference_initialize(&library->emblem_bitmaps);
    tag_reference_initialize(&library->emblem_bitmaps_high_resolution);
    return true;
}

void s_emblem_library::s_transform_descriptor::init(void)
{
    set_real_point2d(&origin, 0.0f, 0.0f);
    set_real_point2d(&x_axis, 1.0f, 0.0f);
    set_real_point2d(&y_axis, 0.0f, 1.0f);
    expand_contract = 0.0f;
    blur = 0.0f;
}

void s_emblem_library::s_transform_descriptor::append(s_transform const * transform)
{
    real_point2d new_origin = origin;
    real_point2d new_x = x_axis;
    real_point2d new_y = y_axis;

    new_origin.x = origin.x * transform->scale.i + origin.y * transform->shear.i;
    new_origin.y = origin.x * transform->shear.j + origin.y * transform->scale.j;
    new_x.x = x_axis.x * transform->scale.i + x_axis.y * transform->shear.i;
    new_x.y = x_axis.x * transform->shear.j + x_axis.y * transform->scale.j;
    new_y.x = y_axis.x * transform->scale.i + y_axis.y * transform->shear.i;
    new_y.y = y_axis.x * transform->shear.j + y_axis.y * transform->scale.j;

    float sin_rotation = sin(transform->rotation * k_pi / 180.0f);
    float cos_rotation = cos(transform->rotation * k_pi / 180.0f);
    origin.x = new_origin.x * cos_rotation + new_origin.y * -sin_rotation + transform->translation.i;
    origin.y = new_origin.x * sin_rotation + new_origin.y * cos_rotation + transform->translation.j;
    x_axis.x = new_x.x * cos_rotation + new_x.y * -sin_rotation + transform->translation.i;
    x_axis.y = new_x.x * sin_rotation + new_x.y * cos_rotation + transform->translation.j;
    y_axis.x = new_y.x * cos_rotation + new_y.y * -sin_rotation + transform->translation.i;
    y_axis.y = new_y.x * sin_rotation + new_y.y * cos_rotation + transform->translation.j;

    float average_scale = (fabs(transform->scale.i) + fabs(transform->scale.j)) * 0.5f;
    float inverse_scale = 1.0f / real_max(average_scale, k_real_epsilon);
    expand_contract = expand_contract * inverse_scale + transform->expand_contract;
    blur = blur * inverse_scale + transform->blur;
}

float s_emblem_library::s_transform_descriptor::generate(vector4d * transform, float * out_expand_contract, float * out_blur)
{
    *out_expand_contract = expand_contract;
    *out_blur = blur;

    vector2d x_direction;
    vector2d y_vector;
    vector_from_points2d(&origin, &x_axis, &x_direction);
    vector_from_points2d(&origin, &y_axis, &y_vector);
    real_point2d position;
    position.x = origin.x * 0.5f + 0.5f;
    position.y = origin.y * 0.5f + 0.5f;
    real_point2d center;
    point_from_line2d(&position, &x_direction, -0.5f, &center);
    point_from_line2d(&center, &y_vector, -0.5f, &center);

    float det = x_direction.i * y_vector.j - x_direction.j * y_vector.i;
    if (fabs(det) > k_real_epsilon)
    {
        float inverse_det = 1.0f / det;
        transform[0].i = inverse_det * y_vector.j;
        transform[0].j = inverse_det * -y_vector.i;
        transform[0].k = -(transform[0].i * center.x + transform[0].j * center.y);
        transform[0].l = 0.0f;
        transform[1].i = inverse_det * -x_direction.j;
        transform[1].j = inverse_det * x_direction.i;
        transform[1].k = -(transform[1].i * center.x + transform[1].j * center.y);
        transform[1].l = 0.0f;
    }
    else
    {
        memset(transform, 0, sizeof(vector4d) * 2);
        transform[0].k = center.x;
        transform[1].k = center.y;
    }

    return (magnitude2d(&x_direction) + magnitude2d(&y_vector)) * 0.5f;
}

void s_emblem_library::s_transform::evaluate_and_append(vector4d * transform, float * out_blur, float * out_expand_contract)
{
    XMMATRIX transformation = XMMatrixAffineTransformation2D(
        XMVectorSet(scale.i, scale.j, 1.0f, 1.0f),
        XMVectorSet(0.5f, 0.5f, 0.0f, 0.0f),
        rotation * k_pi / 180.0f,
        XMVectorSet(translation.i, translation.j, 0.0f, 0.0f));
    XMMATRIX shear_matrix = XMMatrixIdentity();
    shear_matrix._12 = shear.i;
    shear_matrix._21 = shear.j;
    XMMATRIX matrix = XMMatrixMultiply(transformation, shear_matrix);
    XMMATRIX current_transform = XMMatrixSet(
        transform[0].i, transform[0].j, 0.0f, transform[0].k,
        transform[1].i, transform[1].j, 0.0f, transform[0].k,
        0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f);
    current_transform = XMMatrixMultiply(matrix, current_transform);
    transform[0].i = current_transform._11;
    transform[0].j = current_transform._12;
    transform[0].k = current_transform._14;
    transform[1].i = current_transform._21;
    transform[1].j = current_transform._22;
    transform[1].k = current_transform._24;
    *out_expand_contract += expand_contract;
    *out_blur += blur;
}

void init_2d_transform(vector4d * transform, float * blur, float * expand_contract)
{
    set_real_vector4d(&transform[0], 1.0f, 0.0f, 0.0f, 0.0f);
    set_real_vector4d(&transform[1], 0.0f, 1.0f, 0.0f, 0.0f);
}

s_emblem_library::s_bitmap * s_emblem_library::get_bitmap(long index)
{
    return static_cast<s_bitmap *>(tag_block_get_element_with_size(&bitmaps, index, sizeof(s_bitmap)));
}

s_emblem_library::s_shape * s_emblem_library::get_shape(long index)
{
    return static_cast<s_shape *>(tag_block_get_element_with_size(&shapes, index, sizeof(s_shape)));
}

s_emblem_library::s_emblem_front * s_emblem_library::get_front_emblem(long index)
{
    return static_cast<s_emblem_front *>(tag_block_get_element_with_size(&front_emblems, index, sizeof(s_emblem_front)));
}

s_emblem_library::s_emblem_back * s_emblem_library::get_back_emblem(long index)
{
    return static_cast<s_emblem_back *>(tag_block_get_element_with_size(&back_emblems, index, sizeof(s_emblem_back)));
}

bool s_emblem_library::postprocess(long tag_index, void * element, bool for_editor)
{
    s_emblem_library * library = static_cast<s_emblem_library *>(element);
    switch (library->version)
    {
    case 0:
        on_new(element);
        library->version = 1;
        break;
    }

    if (!for_editor)
    {
        tag_block_resize(&library->runtime_front, library->front_emblems.count);
        tag_block_resize(&library->runtime_back, library->back_emblems.count);

        long bitmap_count = 0;
        if (!resolve_tag_reference(&library->emblem_bitmaps))
        {
            generate_event(_event_error, "shaders: emblem library bitmap does not exist, emblems may appear corrupted");
        }
        else
        {
            bitmap_group const * group = static_cast<bitmap_group const *>(tag_get(BITMAP_GROUP_TAG, library->emblem_bitmaps.index));
            bitmap_count = group->bitmaps.count;
        }

        for (long index = 0; index < library->bitmaps.count; ++index)
        {
            s_bitmap * bitmap = library->get_bitmap(index);
            if (!VALID_INDEX(bitmap->bitmap_index, bitmap_count))
            {
                generate_event(_event_error,
                    "shaders: emblem library bitmap (%s) is declared as index %d, which is invalid (bitmap group '%s' contains %d bitmaps)",
                    string_id_get_string_const(bitmap->name), bitmap->bitmap_index,
                    library->emblem_bitmaps.index == NONE ? "NONE" : tag_get_name(library->emblem_bitmaps.index),
                    bitmap_count);
            }
        }

        for (long index = 0; index < library->front_emblems.count; ++index)
        {
            s_emblem_front * emblem = library->get_front_emblem(index);
            s_emblem_front_runtime * runtime_emblem = const_cast<s_emblem_front_runtime *>(library->get_runtime_front_emblem(index));
            runtime_emblem->layers[0].postprocess(library, &emblem->layers[0]);
            runtime_emblem->layers[1].postprocess(library, &emblem->layers[1]);
            runtime_emblem->primary_layer = emblem->primary_layer;
        }

        for (long index = 0; index < library->back_emblems.count; ++index)
        {
            s_emblem_back * emblem = library->get_back_emblem(index);
            s_emblem_runtime * runtime_emblem = const_cast<s_emblem_runtime *>(library->get_runtime_back_emblem(index));
            runtime_emblem->postprocess(library, &emblem->layer);
        }

        tag_block_resize(&library->front_emblems, 0);
        tag_block_resize(&library->back_emblems, 0);
        tag_block_resize(&library->shapes, 0);
        tag_block_resize(&library->bitmaps, 0);
    }
    return true;
}

void s_emblem_library::s_emblem_runtime::postprocess(s_emblem_library * library, s_layer * layer)
{
    {
        layer->shape0 = static_cast<short>(PIN(layer->shape0, 0, library->shapes.count - 1));
        s_shape * shape0 = library->get_shape(layer->shape0);
        shape0->bitmap_index = static_cast<short>(PIN(shape0->bitmap_index, 0, library->bitmaps.count - 1));
        s_bitmap * bitmap0 = library->get_bitmap(shape0->bitmap_index);
        bitmap0_index = bitmap0->bitmap_index;
        bitmap0_address_x = shape0->address_mode_x;
        bitmap0_address_y = shape0->address_mode_y;

        float expand_contract0 = 0.0f;
        float blur0 = 0.0f;
        s_transform_descriptor transform_descriptor;
        transform_descriptor.init();
        transform_descriptor.append(&shape0->transform);
        transform_descriptor.append(&layer->transform0);
        float scale = transform_descriptor.generate(&bitmap_transform[0], &expand_contract0, &blur0);
        float inverse_blur0 = 1.0f / real_max(blur0, k_real_epsilon);
        float antialias_sharpen0 = scale * library->antialias_sharpen * (bitmap0->gradient_size + 2.0f)
            / real_max(library->bitmap_resolution, 1.0f);
        bitmap_params[0].i = inverse_blur0;
        bitmap_params[0].j = antialias_sharpen0;
        bitmap_params[0].k = expand_contract0;
        bitmap_params[0].l = layer->multiplier0;
    }

    {
        layer->shape1 = static_cast<short>(PIN(layer->shape1, 0, library->shapes.count - 1));
        s_shape * shape1 = library->get_shape(layer->shape1);
        shape1->bitmap_index = static_cast<short>(PIN(shape1->bitmap_index, 0, library->bitmaps.count - 1));
        s_bitmap * bitmap1 = library->get_bitmap(shape1->bitmap_index);
        bitmap1_index = bitmap1->bitmap_index;
        bitmap1_address_x = shape1->address_mode_x;
        bitmap1_address_y = shape1->address_mode_y;

        float expand_contract1 = 0.0f;
        float blur_radius1 = 0.0f;
        s_transform_descriptor transform1;
        transform1.init();
        transform1.append(&shape1->transform);
        transform1.append(&layer->transform1);
        float shape_scale1 = transform1.generate(&bitmap_transform[2], &expand_contract1, &blur_radius1);
        float bitmap1_blur_scale = 1.0f / real_max(blur_radius1, k_real_epsilon);
        float antialias_scale1 = shape_scale1 * library->antialias_sharpen * (bitmap1->gradient_size + 2.0f)
            / real_max(library->bitmap_resolution, 1.0f);
        bitmap_params[1].i = bitmap1_blur_scale;
        bitmap_params[1].j = antialias_scale1;
        bitmap_params[1].k = expand_contract1;
        bitmap_params[1].l = layer->multiplier1;
    }
}

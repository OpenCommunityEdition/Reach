/* ---------- headers */

#include "omaha\effects\cheap_particle_system_definitions.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable const cheap_particle_scalar_object_function_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cheap_particle_scalar_object_function_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cheap_particle_scalar_object_function_struct_vtable_shim(
    &cheap_particle_scalar_object_function_struct_legacy_vtable,
    &cheap_particle_scalar_object_function_struct_manual_fixup);

static s_tag_struct_legacy_vtable cheap_particle_emitter_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    s_cheap_particle_emitter::on_new,
};
static s_tag_struct_manual_fixup_definition const cheap_particle_emitter_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cheap_particle_emitter_struct_definition_vtable_shim(
    &cheap_particle_emitter_struct_definition_legacy_vtable,
    &cheap_particle_emitter_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_cheap_particle_emitter_vtable =
{
    s_cheap_particle_emitter::postprocess,
    NULL,
    s_cheap_particle_emitter::on_save,
};
s_tag_group_stream_definition legacy_cheap_particle_emitter_stream_definition;
s_tag_group_sync_definition legacy_cheap_particle_emitter_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_cheap_particle_emitter_vtable_shim(
    &legacy_cheap_particle_emitter_vtable,
    &legacy_cheap_particle_emitter_stream_definition,
    &legacy_cheap_particle_emitter_xsync_declaration);

static s_tag_struct_legacy_vtable const cheap_particle_bitmap_reference_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cheap_particle_bitmap_reference_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cheap_particle_bitmap_reference_block_struct_definition_vtable_shim(
    &cheap_particle_bitmap_reference_block_struct_definition_legacy_vtable,
    &cheap_particle_bitmap_reference_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable cheap_particle_type_block_struct_definition_legacy_vtable =
{
    NULL,
    s_cheap_particle_type::postprocess,
    s_cheap_particle_type::on_new,
};
static s_tag_struct_manual_fixup_definition const cheap_particle_type_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cheap_particle_type_block_struct_definition_vtable_shim(
    &cheap_particle_type_block_struct_definition_legacy_vtable,
    &cheap_particle_type_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cheap_particle_type_library_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cheap_particle_type_library_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cheap_particle_type_library_struct_definition_vtable_shim(
    &cheap_particle_type_library_struct_definition_legacy_vtable,
    &cheap_particle_type_library_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_cheap_particle_type_library_vtable;
s_tag_group_stream_definition legacy_cheap_particle_type_library_stream_definition;
s_tag_group_sync_definition legacy_cheap_particle_type_library_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_cheap_particle_type_library_vtable_shim(
    &legacy_cheap_particle_type_library_vtable,
    &legacy_cheap_particle_type_library_stream_definition,
    &legacy_cheap_particle_type_library_xsync_declaration);

/* ---------- public code */

void type_library_compile_callback(long tag_index, long field_index, char * buffer, long buffer_size)
{
    switch (field_index)
    {
    case 0:
        csnzprintf(buffer, buffer_size, "%s", tag_get_name(tag_index));
        break;
    }
}

bool s_cheap_particle_emitter::on_new(void * element)
{
    s_cheap_particle_emitter * emitter = static_cast<s_cheap_particle_emitter *>(element);

    emitter->flags = 0;
    emitter->version = k_cheap_particle_emitter_version;
    emitter->spawn_rate = 0.0f;
    {
        c_function_definition_editor editor(&emitter->spawn_rate_function.mapping);
        editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
        editor.set_function_type(c_function_definition::_function_type_constant);
        editor.calc_default_values();
        editor.set_clamp_range_min(100.0f);
        editor.set_clamp_range_max(100.0f);
    }
    emitter->lod_fade_start = 5.0f;
    emitter->lod_fade_end = 20.0f;
    emitter->types[0].weight = 1.0f;
    emitter->lifetime_min = 3.0f;
    emitter->lifetime_max = 6.0f;
    tag_reference_set(&emitter->position_texture, 'bitm', "shaders\\default_bitmaps\\bitmaps\\random_in_sphere");
    emitter->position_scale = 0.5f;
    emitter->position_flatten = 1.0f;
    tag_reference_set(&emitter->velocity_texture, 'bitm', "shaders\\default_bitmaps\\bitmaps\\random_in_sphere_center_biased");
    emitter->directionality_min = 0.4f;
    emitter->directionality_max = 1.0f;
    emitter->speed_scale_min = 5.0f;
    emitter->speed_scale_max = 6.0f;
    emitter->subframe_offset_min = 0.0f;
    emitter->subframe_offset_max = 1.0f;
    emitter->rotation_randomness = 0.0f;
    emitter->particle_scale_modifier = 1.0f;
    emitter->lighting_contrast = 1.0f;
    emitter->lighting_offset = 0.0f;
    emitter->lighting_min = -11.0f;
    emitter->lighting_max = 11.0f;
    tag_reference_set(&emitter->type_library, CHEAP_PARTICLE_TYPE_LIBRARY_TAG, "globals\\global");

    return true;
}

void s_cheap_particle_emitter::on_save(long tag_index)
{
    s_cheap_particle_emitter * emitter = get_modifiable(tag_index);
    tag_reference_set(&emitter->type_library, CHEAP_PARTICLE_TYPE_LIBRARY_TAG, "globals\\global");
}

s_cheap_particle_emitter * s_cheap_particle_emitter::get_modifiable(long tag_index)
{
    return static_cast<s_cheap_particle_emitter *>(tag_get(CHEAP_PARTICLE_EMITTER_TAG, tag_index));
}

long s_cheap_particle_type_library::find_type_by_name(long name) const
{
    long result = NONE;
    for (long index = 0; index < types.count; index++)
    {
        s_cheap_particle_type const * type = get_type(index);
        if (type->name == name)
        {
            result = index;
            break;
        }
    }
    return result;
}

s_cheap_particle_type const * s_cheap_particle_type_library::get_type(long type_index) const
{
    return static_cast<s_cheap_particle_type const *>(tag_block_get_element_with_size(&types, type_index, sizeof(s_cheap_particle_type)));
}

bool s_cheap_particle_emitter::postprocess(long tag_index, bool new_tag)
{
    bool result = true;
    s_cheap_particle_emitter * emitter = get_modifiable(tag_index);

    switch (emitter->version)
    {
    case 0:
        emitter->lod_fade_start = 5.0f;
        emitter->lod_fade_end = 20.0f;
        {
            c_function_definition_editor editor(&emitter->spawn_rate_function.mapping);
            editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
            editor.set_function_type(c_function_definition::_function_type_constant);
            editor.calc_default_values();
            editor.set_clamp_range_min(emitter->spawn_rate);
            editor.set_clamp_range_max(emitter->spawn_rate);
        }
        emitter->version = 1;
    case 1:
        emitter->lighting_contrast = 1.0f;
        emitter->lighting_offset = 0.0f;
        emitter->lighting_min = -11.0f;
        emitter->lighting_max = 11.0f;
        emitter->version = 2;
    case 2:
        emitter->rotation_randomness = 0.0f;
        emitter->particle_scale_modifier = 1.0f;
        emitter->version = k_cheap_particle_emitter_version;
        break;
    }

    if (!new_tag)
    {
        float min_inv_life;
        float max_inv_lifetime;

        resolve_tag_reference(&emitter->type_library);
        s_cheap_particle_type_library const * type_library = s_cheap_particle_type_library::get(emitter->type_library.index);

        if (!resolve_tag_reference(&emitter->position_texture))
        {
            tag_reference_set(&emitter->position_texture, 'bitm', "shaders\\default_bitmaps\\bitmaps\\random_in_sphere");
            if (!resolve_tag_reference(&emitter->position_texture))
            {
                generate_event(
                    _event_critical,
                    "effects:cheap_particles: emitter (%s) does not have a position texture defined, and I cannot find the default position texture!  FAIL!",
                    tag_get_name(tag_index));
            }
        }

        if (!resolve_tag_reference(&emitter->velocity_texture))
        {
            tag_reference_set(&emitter->velocity_texture, 'bitm', "shaders\\default_bitmaps\\bitmaps\\random_in_sphere_center_biased");
            if (!resolve_tag_reference(&emitter->velocity_texture))
            {
                generate_event(
                    _event_critical,
                    "effects:cheap_particles: emitter (%s) does not have a velocity texture defined, and I cannot find the default velocity texture!  FAIL!",
                    tag_get_name(tag_index));
            }
        }

        {
            float lod_delta = fabs(emitter->lod_fade_end - emitter->lod_fade_start);
            float scale = -1.0f / __max(lod_delta, k_valid_real_epsilon);
            float distance_offset = -__max(emitter->lod_fade_start, emitter->lod_fade_end) * scale;
            emitter->lod_fade_start = scale;
            emitter->lod_fade_end = distance_offset;

            set_real_vector4d(
                &emitter->spawn_params0,
                emitter->position_scale,
                emitter->position_flatten,
                real_pin_0_1(emitter->rotation_randomness),
                (real_pin(emitter->particle_scale_modifier, 0.0f, 2.0f) * 4.0f * 127.0f) / 2.0f);

            set_real_vector4d(
                &emitter->spawn_params1,
                emitter->directionality_min,
                emitter->directionality_max - emitter->directionality_min,
                emitter->speed_scale_min,
                emitter->speed_scale_max - emitter->speed_scale_min);

            min_inv_life = 1.0f / __max(emitter->lifetime_min, k_real_epsilon);
            max_inv_lifetime = 1.0f / __max(emitter->lifetime_max, k_real_epsilon);
            set_real_vector4d(
                &emitter->spawn_params2,
                emitter->subframe_offset_min,
                emitter->subframe_offset_max - emitter->subframe_offset_min,
                min_inv_life,
                max_inv_lifetime - min_inv_life);

            float total = 0.0f;
            long emitter_types[k_cheap_particle_emitter_type_count];
            for (long index = 0; index < k_cheap_particle_emitter_type_count; index++)
            {
                emitter_types[index] = type_library->find_type_by_name(emitter->types[index].name);
                if (emitter_types[index] != NONE)
                {
                    total += fabs(emitter->types[index].weight);
                }
            }

            if (total == 0.0f)
            {
                generate_event(
                    _event_error,
                    "All cheap particle types for tag (%s) have weight zero!  Defaulting to type 0",
                    tag_get_name(tag_index));
                emitter_types[0] = 0;
                emitter->types[0].weight = 1.0f;
                total = 1.0f;
            }

            float probability_table[k_cheap_particle_emitter_type_count];
            memset(probability_table, 0, sizeof(probability_table));
            if (emitter_types[0] == NONE)
            {
                probability_table[0] = 0.0f;
                emitter_types[0] = 0;
            }
            float prev_particle_index = static_cast<float>(emitter_types[0]);
            for (long index = 1; index < k_cheap_particle_emitter_type_count; index++)
            {
                if (emitter_types[index] == NONE)
                {
                    probability_table[index] = probability_table[index - 1];
                    emitter_types[index] = 0;
                }
                else
                {
                    probability_table[index] = probability_table[index - 1] + fabs(emitter->types[index - 1].weight) / total;
                    float current_index = static_cast<float>(emitter_types[index]);
                    emitter_types[index] = static_cast<long>(current_index - prev_particle_index);
                    prev_particle_index = current_index;
                }
            }

            set_real_vector4d(
                &emitter->spawn_params3,
                probability_table[0],
                probability_table[1],
                probability_table[2],
                probability_table[3]);
            set_real_vector4d(
                &emitter->spawn_params4,
                static_cast<float>(emitter_types[0]),
                static_cast<float>(emitter_types[1]),
                static_cast<float>(emitter_types[2]),
                static_cast<float>(emitter_types[3]));
        }
    }

    return result;
}

bool s_cheap_particle_type::postprocess(long tag_index, void * element, bool new_tag)
{
    return true;
}

bool s_cheap_particle_type::on_new(void * element)
{
    s_cheap_particle_type * type = static_cast<s_cheap_particle_type *>(element);

    type->drag = 0.0f;
    type->gravity = 0.0f;
    type->turbulence = 0.0f;
    type->collision_depth_range = 0.1f;
    type->collision_elasticity = 0.9f;
    type->collision_death = 0.0f;
    type->collision_type_index = NONE;
    type->red = 1.0f;
    type->green = 1.0f;
    type->blue = 1.0f;
    type->alpha = 1.0f;
    type->intensity = 1.0f;
    type->fade_start = 0.5f;
    type->size_min = 0.005f;
    type->size_max = 0.01f;
    type->motion_blur_stretch = 4.0f;
    type->texture_index = 0;
    type->texture_y_scale = 1.0f;

    return true;
}

float s_cheap_particle_emitter::calculate_LOD_scale(float distance) const
{
    float scale = distance * lod_fade_start + lod_fade_end;
    return real_pin_0_1(scale);
}

/* ---------- private code */

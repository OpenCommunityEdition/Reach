/* ---------- headers */

#include "omaha\physics\character_physics_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\materials.h"
#include "omaha\math\real_math.h"
#include "omaha\physics\collision_bsp_physics_definitions.h"
#include "omaha\physics\havok.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\physics\physics_model_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\character_physics_definitions.cpp"

/* ---------- constants */

enum
{
    _w = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

bool postprocess_character_physics_ground_field_struct(long tag_index, void * data, bool for_editor);
bool postprocess_character_physics_field_struct(long tag_index, void * data, bool for_editor);

/* ---------- globals */

static s_tag_struct_legacy_vtable character_physics_ground_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition character_physics_ground_struct_manual_fixup;
c_legacy_tag_struct_vtable_shim character_physics_ground_struct_vtable_shim(
    &character_physics_ground_struct_legacy_vtable,
    &character_physics_ground_struct_manual_fixup);

static s_tag_struct_legacy_vtable character_physics_flying_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition character_physics_flying_struct_manual_fixup;
c_legacy_tag_struct_vtable_shim character_physics_flying_struct_vtable_shim(
    &character_physics_flying_struct_legacy_vtable,
    &character_physics_flying_struct_manual_fixup);

static s_tag_struct_legacy_vtable character_physics_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition character_physics_struct_manual_fixup;
c_legacy_tag_struct_vtable_shim character_physics_struct_vtable_shim(
    &character_physics_struct_legacy_vtable,
    &character_physics_struct_manual_fixup);

/* ---------- private code */

#define character_physics_definition_get_pill(character_physics_definition, pills_block_index) \
    static_cast<s_physics_model_pill *>( \
        tag_block_get_element_with_size(&(character_physics_definition)->pills, (pills_block_index), sizeof(s_physics_model_pill)))

#define tag_block_element_offset(block, element) \
    pointer_distance32((block)->address, (element))

/* ---------- public code */

bool postprocess_character_physics_ground_field_struct(long tag_index, void * data, bool for_editor)
{
    if (!for_editor)
    {
        s_character_physics_ground_definition * ground_definition = static_cast<s_character_physics_ground_definition *>(data);
        ground_definition->runtime_minimum_normal_k = cosine(ground_definition->maximum_slope_angle);
        ground_definition->runtime_downhill_k[0] = sine(-ground_definition->downhill_falloff_angle);
        ground_definition->runtime_downhill_k[1] = sine(-ground_definition->downhill_cutoff_angle);
        ground_definition->runtime_uphill_k[0] = sine(ground_definition->uphill_falloff_angle);
        ground_definition->runtime_uphill_k[1] = sine(ground_definition->uphill_cutoff_angle);
    }

    return true;
}

bool postprocess_character_physics_field_struct(long tag_index, void * data, bool for_editor)
{
    s_character_physics_definition * character_physics_definition = static_cast<s_character_physics_definition *>(data);

    if (!for_editor)
    {
        bool centered_at_origin = character_physics_definition->physics_flags.test(s_character_physics_definition::_centered_at_origin_bit);
        bool is_spherical = character_physics_definition->physics_flags.test(s_character_physics_definition::_shape_spherical_bit);

        tag_block_resize(&character_physics_definition->pills, 0);
        tag_block_resize(&character_physics_definition->spheres, 0);

        if (character_physics_definition->collision_radius <= 0.0f)
        {
            character_physics_definition->collision_radius = 0.1f;
        }

        character_physics_definition->collision_radius =
            ((float)character_physics_definition->collision_radius) > get_havok_constants()->havok_collision_tolerance
                ? character_physics_definition->collision_radius
                : get_havok_constants()->havok_collision_tolerance;

        float minimum_height = 2.0f * character_physics_definition->collision_radius + 0.001f;
        character_physics_definition->height_crouching =
            character_physics_definition->height_crouching > minimum_height
                ? character_physics_definition->height_crouching
                : minimum_height;
        character_physics_definition->height_standing =
            character_physics_definition->height_standing > minimum_height
                ? character_physics_definition->height_standing
                : minimum_height;

        tag_block_resize(&character_physics_definition->dead_spheres, 3);
        for (long dead_sphere_index = 0; dead_sphere_index < 3; dead_sphere_index++)
        {
            float dead_sphere_radius =
                character_physics_definition->collision_radius * (0.35f * static_cast<float>(dead_sphere_index) + 1.0f);
            s_physics_model_sphere * dead_sphere = static_cast<s_physics_model_sphere *>(
                tag_block_get_element_with_size(&character_physics_definition->dead_spheres, dead_sphere_index, sizeof(s_physics_model_sphere)));

            hkVector4 translation;
            hkVector4_from_real_point3d(&translation, global_origin3d);
            if (!centered_at_origin)
            {
                translation(_z) += dead_sphere_radius;
            }

            new (&dead_sphere->sphere_shape) hkpSphereShape(dead_sphere_radius);
            new (&dead_sphere->convex_translate_shape) hkpConvexTranslateShape(
                &dead_sphere->sphere_shape,
                translation,
                hkpShapeContainer::REFERENCE_POLICY_INCREMENT);

            assert_tag_debug_untracked_jul_11_2011(197, dead_sphere->convex_translate_shape.getTranslation()(_w)==0.0f);
        }

        if (is_spherical)
        {
            tag_block_resize(&character_physics_definition->spheres, 2);
            for (long sphere_index = 0; sphere_index < 2; sphere_index++)
            {
                s_physics_model_sphere * sphere = static_cast<s_physics_model_sphere *>(
                    tag_block_get_element_with_size(&character_physics_definition->spheres, sphere_index, sizeof(s_physics_model_sphere)));

                hkVector4 translation;
                hkVector4_from_real_point3d(&translation, global_origin3d);
                if (!centered_at_origin)
                {
                    translation(_z) += character_physics_definition->collision_radius;
                }

                new (&sphere->sphere_shape) hkpSphereShape(character_physics_definition->collision_radius);
                new (&sphere->convex_translate_shape) hkpConvexTranslateShape(
                    &sphere->sphere_shape,
                    translation,
                    hkpShapeContainer::REFERENCE_POLICY_INCREMENT);

                assert_tag_debug_untracked_jul_11_2011(220, sphere->convex_translate_shape.getTranslation()(_w)==0.0f);
            }
        }
        else
        {
            tag_block_resize(&character_physics_definition->pills, 2);
            for (long pill_index = 0; pill_index < 2; pill_index++)
            {
                s_physics_model_pill * pill = static_cast<s_physics_model_pill *>(
                    tag_block_get_element_with_size(&character_physics_definition->pills, pill_index, sizeof(s_physics_model_pill)));

                hkVector4 point_a;
                hkVector4 point_b;
                float height = 0.0f;
                switch (pill_index)
                {
                case 0:
                    height = character_physics_definition->height_standing;
                    break;
                case 1:
                    height = character_physics_definition->height_crouching;
                    break;
                default:
                    halt_tag_debug_untracked_jul_11_2011(245, "unreachable");
                    break;
                }

                point_b.set(0.0f, 0.0f, character_physics_definition->collision_radius, 0.0f);
                point_a.set(0.0f, 0.0f, height - character_physics_definition->collision_radius, 0.0f);

                if (centered_at_origin)
                {
                    float half_height = 0.5f * height;
                    point_a(_z) -= half_height;
                    point_b(_z) -= half_height;
                }

                new (&pill->pill_shape) c_capsule_shape(point_a, point_b, character_physics_definition->collision_radius);
            }
        }

        character_physics_definition->mass = havok_compute_runtime_mass_from_definition_mass(
            character_physics_definition->mass > 30.0f
                ? character_physics_definition->mass
                : 30.0f);

        reinterpret_cast<c_global_material_type &>(character_physics_definition->runtime_living_material_index) =
            global_material_name_resolve(character_physics_definition->living_material_name, _material_usage_type_collision);
        if (!reinterpret_cast<c_global_material_type &>(character_physics_definition->runtime_living_material_index).valid())
        {
            reinterpret_cast<c_global_material_type &>(character_physics_definition->runtime_living_material_index) = k_global_material_type_default;
            generate_event(
                _event_warning,
                "object_materials: character '%s' has no valid collision global material name set.  Using default material",
                tag_get_name(tag_index));
        }

        reinterpret_cast<c_global_material_type &>(character_physics_definition->runtime_dead_material_index) =
            global_material_name_resolve(character_physics_definition->dead_material_name, _material_usage_type_collision);
        if (!reinterpret_cast<c_global_material_type &>(character_physics_definition->runtime_dead_material_index).valid())
        {
            reinterpret_cast<c_global_material_type &>(character_physics_definition->runtime_dead_material_index) = k_global_material_type_default;
            generate_event(
                _event_warning,
                "object_materials: character '%s' has no valid dead collision global material name set.  Using default material",
                tag_get_name(tag_index));
        }
    }

    postprocess_character_physics_ground_field_struct(tag_index, &character_physics_definition->ground, for_editor);

    if (!for_editor)
    {
        character_physics_definition_fixup(character_physics_definition);
    }

    return true;
}

c_capsule_shape::c_capsule_shape(hkVector4 const & vertex_a, hkVector4 const & vertex_b, float radius) :
    hkpCapsuleShape(vertex_a, vertex_b, radius)
{
    update_shape_definition_reference_count_and_user_data(this, 0);
}

void character_physics_definition_fixup(s_character_physics_definition * character_physics_definition)
{
    for (long dead_physics_index = 0; dead_physics_index < character_physics_definition->dead_spheres.count; dead_physics_index++)
    {
        s_physics_model_sphere * dead_sphere = static_cast<s_physics_model_sphere *>(
            tag_block_get_element_with_size(&character_physics_definition->dead_spheres, dead_physics_index, sizeof(s_physics_model_sphere)));

        new (&dead_sphere->sphere_shape) c_sphere_shape(finish_loaded_object_flag_get(true));
        new (&dead_sphere->convex_translate_shape) c_convex_translate_shape(
            finish_loaded_object_flag_get(true),
            0,
            &dead_sphere->sphere_shape);

        assert_tag_debug_untracked_jul_11_2011(381, dead_sphere->convex_translate_shape.getTranslation()(_w)==0.0f);
        assert_tag_debug_untracked_jul_11_2011(382, dead_sphere->sphere_shape.getReferenceCount()==k_minimum_physics_model_shape_reference_count);
        assert_tag_debug_untracked_jul_11_2011(383, dead_sphere->convex_translate_shape.getReferenceCount()==k_minimum_physics_model_shape_reference_count);
    }

    for (long pills_block_index = 0; pills_block_index < character_physics_definition->pills.count; pills_block_index++)
    {
        new (&character_physics_definition_get_pill(character_physics_definition, pills_block_index)->pill_shape)
            c_capsule_shape(finish_loaded_object_flag_get(true));

        assert_tag_debug_untracked_jul_11_2011(391, character_physics_definition_get_pill(character_physics_definition, pills_block_index)->pill_shape.getReferenceCount()==k_minimum_physics_model_shape_reference_count);
    }

    for (long spheres_block_index = 0; spheres_block_index < character_physics_definition->spheres.count; spheres_block_index++)
    {
        s_physics_model_sphere * sphere = static_cast<s_physics_model_sphere *>(
            tag_block_get_element_with_size(&character_physics_definition->spheres, spheres_block_index, sizeof(s_physics_model_sphere)));

        new (&sphere->sphere_shape) c_sphere_shape(finish_loaded_object_flag_get(true));
        new (&sphere->convex_translate_shape) c_convex_translate_shape(
            finish_loaded_object_flag_get(true),
            0,
            &sphere->sphere_shape);

        assert_tag_debug_untracked_jul_11_2011(402, sphere->convex_translate_shape.getTranslation()(_w)==0.0f);
        assert_tag_debug_untracked_jul_11_2011(403, sphere->sphere_shape.getReferenceCount()==k_minimum_physics_model_shape_reference_count);
        assert_tag_debug_untracked_jul_11_2011(404, sphere->convex_translate_shape.getReferenceCount()==k_minimum_physics_model_shape_reference_count);
    }
}

hkpShape const * character_physics_definition_get_shape(
    s_character_physics_definition const * character_physics_definition,
    s_character_physics_definition::e_shape_type type)
{
    hkpShape const * shape = NULL;
    if (character_physics_definition->pills.count != 0)
    {
        shape = &character_physics_definition_get_pill(character_physics_definition, type)->pill_shape;
    }
    else
    {
        bool centered_at_origin = character_physics_definition->physics_flags.test(s_character_physics_definition::_centered_at_origin_bit);
        if (!centered_at_origin)
        {
            shape = &static_cast<s_physics_model_sphere *>(
                tag_block_get_element_with_size(&character_physics_definition->spheres, type, sizeof(s_physics_model_sphere)))->convex_translate_shape;
        }
        else
        {
            shape = &static_cast<s_physics_model_sphere *>(
                tag_block_get_element_with_size(&character_physics_definition->spheres, type, sizeof(s_physics_model_sphere)))->sphere_shape;
        }
    }
    return shape;
}

void character_physics_definition_teardown(s_character_physics_definition * character_physics_definition)
{
    for (long dead_physics_index = 0; dead_physics_index < character_physics_definition->dead_spheres.count; dead_physics_index++)
    {
        s_physics_model_sphere * dead_sphere = static_cast<s_physics_model_sphere *>(
            tag_block_get_element_with_size(&character_physics_definition->dead_spheres, dead_physics_index, sizeof(s_physics_model_sphere)));

        dead_sphere->sphere_shape.setUserData(tag_block_element_offset(&character_physics_definition->dead_spheres, dead_sphere));
        dead_sphere->convex_translate_shape.setUserData(tag_block_element_offset(&character_physics_definition->dead_spheres, dead_sphere) + 32);
        dead_sphere->convex_translate_shape.m_childShape.m_childShape = NULL;
    }

    for (long pills_block_index = 0; pills_block_index < character_physics_definition->pills.count; pills_block_index++)
    {
        s_physics_model_pill * pill = character_physics_definition_get_pill(character_physics_definition, pills_block_index);

        pill->pill_shape.setUserData(tag_block_element_offset(&character_physics_definition->pills, pill));
    }

    for (long spheres_block_index = 0; spheres_block_index < character_physics_definition->spheres.count; spheres_block_index++)
    {
        s_physics_model_sphere * sphere = static_cast<s_physics_model_sphere *>(
            tag_block_get_element_with_size(&character_physics_definition->spheres, spheres_block_index, sizeof(s_physics_model_sphere)));

        sphere->sphere_shape.setUserData(tag_block_element_offset(&character_physics_definition->spheres, sphere));
        sphere->convex_translate_shape.setUserData(tag_block_element_offset(&character_physics_definition->spheres, sphere) + 32);
        sphere->convex_translate_shape.m_childShape.m_childShape = NULL;
    }
}

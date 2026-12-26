#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\collision_bsp_physics_definitions.cpp"

#include "omaha\physics\collision_bsp_physics_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\physics\havok_memory.h"
#include "omaha\physics\havok_mopp_code_definitions.h"
#include "omaha\tag_files\tag_groups.h"

static long const k_minimum_physics_model_shape_reference_count = 128;
static long const k_havok_alignment_bits = 4;

c_tag_struct_vtable<c_null_tag_vtable> collision_geometry_shape_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> mopp_bv_tree_shape_struct_struct_vtable;

static s_tag_struct_legacy_vtable const collision_bsp_physics_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const collision_bsp_physics_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim collision_bsp_physics_block_struct_definition_vtable_shim(
    &collision_bsp_physics_block_struct_definition_legacy_vtable,
    &collision_bsp_physics_block_struct_definition_manual_fixup);

bool collision_bsp_physics_build(s_collision_bsp_physics_definition * collision_bsp_physics_definition,
    bool build_mopp, long mopp_code_index, s_tag_block * mopp_codes, c_collision_bsp_reference bsp,
    float scale, long model_index)
{
    bool result = false;
    if (bsp.get_surface_count() > 0)
    {
        new (&collision_bsp_physics_definition->collision_geometry_shape) c_collision_geometry_shape(
            c_collision_geometry_shape::_collision_geometry_shape_type_collision_bsp,
            bsp, -1, -1, model_index, scale, true, NULL, NULL);
        if (build_mopp)
        {
            hkpMoppCompilerInput input;
            input.setAbsoluteFitToleranceOfTriangles(0.0625f);
            {
                havok_prepare_fpu_for_update();
                c_havok_memory_enable_system_allocator system_allocator;
                havok_can_modify_state_allow();
                hkpMoppCode * mopp_code = hkpMoppUtility::buildCode(&collision_bsp_physics_definition->collision_geometry_shape, input, NULL);
                tag_block_resize(mopp_codes, mopp_code_index);
                havok_mopp_code_definitions_append_mopp_code(mopp_codes, mopp_code);
                assert_tag_debug_untracked_jul_11_2011(136, mopp_code->getReferenceCount()==1);
                mopp_code->removeReference();
                mopp_code = NULL;
                havok_can_modify_state_disallow();
                havok_restore_fpu_from_update();
            }
        }
        {
            hkpMoppCode const * mopp_code = havok_mopp_code_definitions_get_mopp_code(mopp_codes, mopp_code_index);
            assert_tag_debug_untracked_jul_11_2011(153, mopp_code->getReferenceCount()==k_minimum_physics_model_shape_reference_count);
            new (&collision_bsp_physics_definition->mopp_bv_tree_shape) c_mopp_bv_tree_shape(
                &collision_bsp_physics_definition->collision_geometry_shape, mopp_code, scale, true);
            assert_tag_debug_untracked_jul_11_2011(157, mopp_code->getReferenceCount()==k_minimum_physics_model_shape_reference_count);
        }
        assert_tag_debug_untracked_jul_11_2011(160, pointer_is_aligned(&collision_bsp_physics_definition->collision_geometry_shape, k_havok_alignment_bits));
        assert_tag_debug_untracked_jul_11_2011(161, pointer_is_aligned(&collision_bsp_physics_definition->collision_geometry_shape, k_havok_alignment_bits));
        result = true;
    }
    return result;
}

bool collision_bsp_physics_fixup(s_collision_bsp_physics_definition * collision_bsp_physics_definition,
    long model_index, long mopp_code_index, s_tag_block * mopp_codes, c_collision_bsp_reference bsp)
{
    bool result = false;
    if (bsp.get_surface_count() > 0)
    {
        havok_mopp_code_definitions_fixup(mopp_codes);
        hkpMoppCode const * mopp_code = havok_mopp_code_definitions_get_mopp_code(mopp_codes, mopp_code_index);
        collision_bsp_physics_fixup(collision_bsp_physics_definition, model_index, mopp_code, bsp);
        assert_tag_debug_untracked_jul_11_2011(187, mopp_code->getReferenceCount()==k_minimum_physics_model_shape_reference_count);
        result = true;
    }
    return result;
}

void collision_bsp_physics_fixup(s_collision_bsp_physics_definition * collision_bsp_physics_definition,
    long model_index, hkpMoppCode const * mopp_code, c_collision_bsp_reference bsp)
{
    new (&collision_bsp_physics_definition->collision_geometry_shape) c_collision_geometry_shape(finish_loaded_object_flag_get(true), bsp);
    new (&collision_bsp_physics_definition->mopp_bv_tree_shape) c_mopp_bv_tree_shape(
        finish_loaded_object_flag_get(true), 0, &collision_bsp_physics_definition->collision_geometry_shape, mopp_code);
    collision_bsp_physics_definition->collision_geometry_shape.m_model_index = model_index;
    assert_tag_debug_untracked_jul_11_2011(205, pointer_is_aligned(&collision_bsp_physics_definition->collision_geometry_shape, k_havok_alignment_bits));
    assert_tag_debug_untracked_jul_11_2011(206, pointer_is_aligned(&collision_bsp_physics_definition->collision_geometry_shape, k_havok_alignment_bits));
}

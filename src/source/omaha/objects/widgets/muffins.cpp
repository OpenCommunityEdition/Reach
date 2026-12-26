/* ---------- headers */

#include "omaha\objects\widgets\muffins.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\effect_globals.h"
#include "omaha\effects\effects.h"
#include "omaha\geometry\geometry_definitions.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\array.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\widgets\widgets.h"
#include "omaha\render\lighting_interface.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_mesh.h"
#include "omaha\render\render_objects.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

#include <limits.h>
#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\widgets\\muffins.cpp"

/* ---------- constants */

static float const k_instant_event_duration = 1.0f / 30.0f;
static float const k_longer_than_instant_event_duration = k_instant_event_duration * (1.0f + k_real_epsilon);

/* ---------- prototypes */

static bool muffin_should_render(long muffin_datum_index);

/* ---------- globals */

bool g_render_muffins = true;
bool g_render_debug_muffins = false;
__declspec(thread) s_data_array * muffin_data;
t_restricted_allocation_manager<4, NULL, NULL, &__tls_set_g_muffin_data_allocator> g_muffin_data_allocator;

static s_tag_struct_legacy_vtable muffin_permutation_name_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition muffin_permutation_name_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim muffin_permutation_name_block_struct_definition_vtable_shim(
    &muffin_permutation_name_block_struct_definition_legacy_vtable,
    &muffin_permutation_name_block_struct_definition_manual_fixup);

static s_tag_field muffin_permutation_name_block_fields[] =
{
    { _field_string_id, "name^" },
    { _field_terminator },
};

s_tag_struct_definition muffin_permutation_name_block_struct_definition =
{
    "muffin_permutation_name_block",
    "muffin_permutation_name_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1010,
    { 0x549A4CAB, 0xC2DE4599, 0x8E98C68E, 0xC87E36AA },
    muffin_permutation_name_block_fields,
    sizeof(long),
    "sizeof(string_id)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL, 0, NULL, 0, NULL, false,
    &muffin_permutation_name_block_struct_definition_vtable_shim,
};

s_tag_block_definition muffin_permutation_name_block =
{
    "muffin_permutation_name_block",
    "muffin_permutation_name_block",
    SHRT_MAX,
    "SHORT_MAX",
    &muffin_permutation_name_block_struct_definition,
};

static s_tag_struct_legacy_vtable muffin_scalar_function_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition muffin_scalar_function_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim muffin_scalar_function_struct_vtable_shim(
    &muffin_scalar_function_struct_legacy_vtable,
    &muffin_scalar_function_struct_manual_fixup);

static s_tag_field muffin_scalar_function_fields[] =
{
    { _field_custom, NULL, NULL, reinterpret_cast<void const *>(-1) },
    { _field_struct, "Mapping", &mapping_function },
    { _field_terminator },
};

static s_tag_struct_definition muffin_scalar_function_struct =
{
    "muffin_scalar_function_struct",
    "muffin_scalar_function_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1023,
    { 0xE0DF474A, 0xDBEB491C, 0xB0EC54D4, 0x593073E1 },
    muffin_scalar_function_fields,
    sizeof(s_muffin_scalar_function),
    "sizeof(s_muffin_scalar_function)",
    0,
    'mfnx',
    NONE,
    NULL, 0, NULL, 0, NULL, false,
    &muffin_scalar_function_struct_vtable_shim,
};

static char const *muffin_type_flag_names[] =
{
    "disable for debug",
    "jump to marker on transition#forces the muffins to the new marker location when they are transferred to a new model, may cause popping if the markers aren't aligned",
};

static s_string_list_definition muffin_type_flags_definition =
{
    "muffin_type_flags_definition",
    k_muffin_type_flag_count,
    muffin_type_flag_names,
    NULL,
    NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1032 },
};

static s_tag_field global_muffin_type_fields[] =
{
    { _field_short_block_index, "mesh^", &muffin_permutation_name_block },
    { _field_word_flags, "flags", &muffin_type_flags_definition },
    { _field_real_bounds, "spawn delay:seconds#how long to wait before spawning these muffins" },
    { _field_explanation, "SCALE", "animates the size of the muffin" },
    { _field_real_bounds, "random scale:[0-1]" },
    { _field_struct, "initial growth", &muffin_scalar_function_struct },
    { _field_real, "growth time:seconds" },
    { _field_struct, "periodic noise", &muffin_scalar_function_struct },
    { _field_explanation, "JIGGLE", "Jigglypuff will kick your ass..." },
    { _field_real, "jiggle:[0.0 - 1.0]#how much the muffin jiggles (0 = perfectly rigid, 1 = full jiggle, subject to parameters below)" },
    { _field_real, "jiggle spring length:world units#spring length affects how the spring reacts to the model moving (this should be approximately how far the muffin sticks out from the model)" },
    { _field_real, "jiggle spring strength:[0.01 - 1.0]#spring strength affects how fast the muffins jiggle (higher numbers jiggle faster)" },
    { _field_real, "jiggle velocity damp:[0.5 - 0.95]#velocity damp affects how long the muffins jiggle (the higher numbers jiggle exponentially longer, 1.0 will never stop jiggling)" },
    { _field_real, "jiggle max velocity:world units per frame#this just clamps how fast the muffin can jiggle, to keep it from exploding" },
    { _field_explanation, "DEATH", "... and then you will be dead." },
    { _field_real_bounds, "lifetime:seconds#how long before the muffins die" },
    { _field_real, "immortality chance:[0.0 - 1.0]#the chance that any give muffin of this type will live forever" },
    { _field_tag_reference, "death effect", &global_effect_reference },
    { _field_terminator },
};

c_tag_struct_vtable<c_global_muffin_type_struct_vtable> global_muffin_type_struct_struct_vtable;

s_tag_struct_definition global_muffin_type_struct =
{
    "global_muffin_type_struct",
    "global_muffin_type_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1041,
    { 0x0EB31413, 0xE68F4840, 0xB0E7C088, 0x51EED254 },
    global_muffin_type_fields,
    sizeof(s_muffin_type),
    "sizeof(s_muffin_type)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL, 0, NULL, 0, NULL, false,
    &global_muffin_type_struct_struct_vtable,
};

s_tag_block_definition global_muffin_type_block =
{
    "global_muffin_type_block",
    "global_muffin_type_block",
    16,
    "16",
    &global_muffin_type_struct,
};

static s_tag_struct_legacy_vtable muffin_marker_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition muffin_marker_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim muffin_marker_block_struct_definition_vtable_shim(
    &muffin_marker_block_struct_definition_legacy_vtable,
    &muffin_marker_block_struct_definition_manual_fixup);

static s_tag_field muffin_marker_block_fields[] =
{
    { _field_string_id, "name^" },
    { _field_short_integer, "muffinage chance:percent [0 - 100]#how often muffins will appear on this marker" },
    { _field_word_block_flags, "allowed muffin types", &global_muffin_type_block },
    { _field_terminator },
};

s_tag_struct_definition muffin_marker_block_struct_definition =
{
    "muffin_marker_block",
    "muffin_marker_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1087,
    { 0x02BF185B, 0xBDE44510, 0x94C0C253, 0x327F1A01 },
    muffin_marker_block_fields,
    sizeof(s_muffin_marker),
    "sizeof(s_muffin_marker)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL, 0, NULL, 0, NULL, false,
    &muffin_marker_block_struct_definition_vtable_shim,
};

s_tag_block_definition muffin_marker_block =
{
    "muffin_marker_block",
    "muffin_marker_block",
    SHRT_MAX,
    "SHORT_MAX",
    &muffin_marker_block_struct_definition,
};

static s_tag_reference_definition muffin_render_model_reference =
{
    0,
    'mode',
    NULL,
};

s_custom_tool_command_definition muffin_link_to_render_model_definition =
{
    "muffin-link-render-model",
    &muffin_link_to_render_model_callback,
    NULL,
};

static s_tag_field muffin_block_fields[] =
{
    { _field_custom, "link to render model", &muffin_link_to_render_model_definition, reinterpret_cast<void const *>('ctcd') },
    { _field_tag_reference, "render model*", &muffin_render_model_reference },
    { _field_block, "render model permutation names!", &muffin_permutation_name_block },
    { _field_long_integer, "render model permutation name valid count!" },
    { _field_block, "muffin markers{default markers}#defines where muffins appear, how often, and which types", &muffin_marker_block },
    { _field_block, "muffin types", &global_muffin_type_block },
    { _field_terminator },
};

s_tag_group_legacy_vtable legacy_muffin_vtable = {};
s_tag_group_stream_definition legacy_muffin_stream_definition = {};
s_tag_group_sync_definition legacy_muffin_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_muffin_vtable_shim(
    &legacy_muffin_vtable,
    &legacy_muffin_stream_definition,
    &legacy_muffin_xsync_declaration);

static s_tag_struct_legacy_vtable muffin_block_struct_definition_legacy_vtable = {
    NULL,
    &s_muffin_definition::postprocess,
};
static s_tag_struct_manual_fixup_definition muffin_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim muffin_block_struct_definition_vtable_shim(
    &muffin_block_struct_definition_legacy_vtable,
    &muffin_block_struct_definition_manual_fixup);

s_tag_struct_definition muffin_block_struct_definition =
{
    "muffin_block",
    "muffin_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1147,
    { 0x9457B543, 0xE9544059, 0xB3F1A8B8, 0x4492C9F1 },
    muffin_block_fields,
    sizeof(s_muffin_definition),
    "sizeof(s_muffin_definition)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL, 0, NULL, 0, NULL, false,
    &muffin_block_struct_definition_vtable_shim,
};

s_tag_block_definition muffin_block =
{
    "muffin_block",
    "muffin_block",
    1,
    "1",
    &muffin_block_struct_definition,
};

s_tag_group muffin_group =
{
    "muffin",
    2,
    MUFFIN_DEFINITION_TAG,
    static_cast<unsigned long>(NONE),
    0,
    false,
    &legacy_muffin_vtable_shim,
    &muffin_block,
};

/* ---------- public code */

void __tls_set_g_muffin_data_allocator(void * new_address)
{
    data_set_new_base_address(&muffin_data, static_cast<s_data_array *>(new_address));
}

void muffins_update(float dt)
{
    (void)dt;
}

void script_muffins_create(char const * name, long object_index)
{
    long muffin_definition_index;
    if (object_index == NONE)
    {
        generate_event(_event_warning, "cannot find object to attach muffins to");
        return;
    }
    else
    {
        muffin_definition_index = tag_load(MUFFIN_DEFINITION_TAG, name, 0);
        if (muffin_definition_index == NONE)
        {
            generate_event(_event_warning, "cannot find muffin definition to create muffin with");
            return;
        }
        else
        {
            muffins_create(muffin_definition_index, object_index);
        }
    }
}

void muffins_create(long muffin_definition_index, long object_index)
{
    widget_type_new_on_object(object_index, _widget_type_muffin, muffin_definition_index);
}

void muffins_transfer_to_new_object(long old_object_index, long new_object_index)
{
    for (long widget_index = object_get_first_widget(old_object_index); widget_index != NONE; )
    {
        long widget_type;
        long widget_type_datum_index = NONE;
        widget_get_type_data(widget_index, &widget_type, &widget_type_datum_index);

        long next_widget_index = widget_get_next_widget(widget_index);
        if (widget_type == _widget_type_muffin)
        {
            s_muffin_datum const * muffin = s_muffin_datum::get(widget_type_datum_index);
            assert_tag_debug_untracked_jul_11_2011(237, muffin->object_index == old_object_index);

            widget_transfer_objects(widget_index, old_object_index, new_object_index);
        }

        widget_index = next_widget_index;
    }
}

s_muffin_datum * s_muffin_datum::get(long muffin_datum_index)
{
    return DATUM_GET(muffin_data, s_muffin_datum, muffin_datum_index);
}

bool object_has_muffins(long object_index)
{
    long widget_index = object_get_first_widget(object_index);
    bool result = false;
    while (widget_index != NONE)
    {
        long widget_type;
        long widget_type_datum_index = NONE;
        widget_get_type_data(widget_index, &widget_type, &widget_type_datum_index);

        if (widget_type == _widget_type_muffin)
        {
            result = true;
            break;
        }
        else
        {
            widget_index = widget_get_next_widget(widget_index);
        }
    }
    return result;
}

long muffins_new(long muffin_definition_index, long object_index, real_matrix4x3 * unattached_matrix)
{
    (void)muffin_definition_index;
    (void)object_index;
    (void)unattached_matrix;

    long muffin_index = NONE;
    return muffin_index;
}

void muffins_delete(long muffin_datum_index)
{
    datum_delete(muffin_data, muffin_datum_index);
}

void muffins_initialize(void)
{
    muffin_data = NULL;
}

void muffins_initialize_for_new_map(void)
{
}

void muffins_dispose_from_old_map(void)
{
}

void muffins_dispose(void)
{
}

void muffins_render_opaque(long muffin_index, long entry_point)
{
    if (muffin_should_render(muffin_index))
    {
        s_muffin_datum const * muffin = s_muffin_datum::get(muffin_index);
        s_muffin_definition const * muffin_definition = s_muffin_definition::get(muffin->definition_index);
        long render_state_index = object_get_cached_render_state(muffin->object_index);
        if (render_state_index != NONE && muffin_definition->render_model.index != NONE)
        {
            object_render_state const * state = DATUM_GET(cached_object_render_states, object_render_state, render_state_index);
            render_model_definition * render_model = static_cast<render_model_definition *>(tag_get(RENDER_MODEL_DEFINITION_TAG, muffin_definition->render_model.index));
            s_compression_info * compression_info = static_cast<s_compression_info *>(tag_block_get_element_with_size(&render_model->render_geometry.compression_infos, 0, sizeof(s_compression_info)));

            render_mesh_submit_compression(compression_info);
            render_method_submit_data(global_structure_bsp_first_active_index_get(), &state->render_info);
            c_lighting_interface::setup_object_lighting_for_pass(reinterpret_cast<render_lighting const *>(&state->render_info.lighting), 0.0f, static_cast<e_pass>(entry_point));

            assert_tag_debug_untracked_jul_11_2011(380, VALID_COUNT(muffin->muffin_count, NUMBEROF(muffin->muffins)));
            for (long index = 0; index < muffin->muffin_count; index++)
            {
                s_muffin_datum::s_muffin const * instance = &muffin->muffins[index];
                if (TEST_BIT(instance->flags, s_muffin_datum::s_muffin::_muffin_visible_bit))
                {
                    assert_tag_debug_untracked_jul_11_2011(386, TEST_BIT(instance->flags, s_muffin_datum::s_muffin::_muffin_matrices_valid_bit));

                    render_mesh_submit_matrices(&instance->fixed_world_to_muffin_matrix, 2);

                    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&render_model->render_geometry.meshes, instance->mesh_index, sizeof(s_mesh)));
                    for (long part_index = 0; part_index < mesh->parts.count; part_index++)
                    {
                        geometry_material const * materials = static_cast<geometry_material const *>(tag_block_get_element_with_size(&render_model->materials, 0, sizeof(geometry_material)));
                        s_part const * part = static_cast<s_part const *>(tag_block_get_element_with_size(&mesh->parts, part_index, sizeof(s_part)));
                        if (part_is_renderable(part, materials, render_model->materials.count))
                        {
                            assert_tag_debug_untracked_jul_11_2011(398, (part->render_method_index != NONE) && (materials[part->render_method_index].render_method.index != NONE));
                            render_mesh_part(
                                &render_model->render_geometry,
                                mesh,
                                static_cast<s_part const *>(tag_block_get_element_with_size(&mesh->parts, part_index, sizeof(s_part))),
                                static_cast<e_pass>(entry_point),
                                NULL,
                                &materials[part->render_method_index].render_method,
                                _lightmap_availability_none,
                                _lighting_policy_modifier_none,
                                false,
                                false,
                                NONE);
                        }
                    }
                }
            }
        }
    }
}

s_muffin_definition const * s_muffin_definition::get(long tag_index)
{
    return static_cast<s_muffin_definition const *>(tag_get(MUFFIN_DEFINITION_TAG, tag_index));
}

void muffins_render_debug(long object_index, long muffin_index)
{
    {
        s_muffin_datum const * muffin = s_muffin_datum::get(muffin_index);
        assert_tag_debug_untracked_jul_11_2011(418, muffin->object_index==object_index);
    }

    if (g_render_debug_muffins)
    {
        s_muffin_datum * muffin = s_muffin_datum::get(muffin_index);
        s_muffin_definition const * muffin_definition = s_muffin_definition::get(muffin->definition_index);

        assert_tag_debug_untracked_jul_11_2011(428, VALID_COUNT(muffin->muffin_count, NUMBEROF(muffin->muffins)));
        for (long index = 0; index < muffin->muffin_count; index++)
        {
            s_muffin_datum::s_muffin * instance = &muffin->muffins[index];
            if (TEST_BIT(instance->flags, s_muffin_datum::s_muffin::_muffin_visible_bit))
            {
                assert_tag_debug_untracked_jul_11_2011(434, TEST_BIT(instance->flags, s_muffin_datum::s_muffin::_muffin_matrices_valid_bit));

                real_point3d target_position;
                s_muffin_type * type = muffin_definition->get_muffin_type(instance->type_index);

                render_debug_line(true, &instance->jiggle_position, &instance->fixed_world_to_muffin_matrix.position, global_real_argb_yellow);

                instance->calculate_jiggle_target_position(&target_position, type);
                render_debug_line(true, &target_position, &instance->fixed_world_to_muffin_matrix.position, global_real_argb_green);
            }
        }
    }
}

s_muffin_type * s_muffin_definition::get_muffin_type(long index) const
{
    return static_cast<s_muffin_type *>(tag_block_get_element_with_size(&muffin_types, index, sizeof(s_muffin_type)));
}

bool muffins_get_is_transparent(long muffin_index)
{
    (void)muffin_index;

    bool transparent = false;
    return transparent;
}

void muffins_render_transparent(void const * user_data, long context)
{
    (void)user_data;
    (void)context;
}

void muffins_get_sorting_position(long widget_index, real_point3d * position)
{
    (void)widget_index;

    position->z = 0.0f;
    position->y = 0.0f;
    position->x = 0.0f;
}

void muffins_transfer(long object_widget_index, long old_object_index, long new_object_index)
{
    assert_tag_debug_untracked_jul_11_2011(485, old_object_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(486, new_object_index!=NONE);

    long widget_type;
    long muffin_datum_index = NONE;
    widget_get_type_data(object_widget_index, &widget_type, &muffin_datum_index);
    assert_tag_debug_untracked_jul_11_2011(490, widget_type == _widget_type_muffin);

    s_muffin_datum * muffin = s_muffin_datum::get(muffin_datum_index);
    assert_tag_debug_untracked_jul_11_2011(493, muffin->object_index==old_object_index);

    s_muffin_definition const * muffin_definition = s_muffin_definition::get(muffin->definition_index);

    muffin->object_index = new_object_index;

    for (long index = 0; index < muffin->muffin_count; index++)
    {
        s_muffin_datum::s_muffin * instance = &muffin->muffins[index];
        assert_tag_debug_untracked_jul_11_2011(501, SUFFICIENT_INDEX_BITS(MAXIMUM_NODES_PER_MODEL, sizeof(instance->attached_node_index) * CHAR_BITS));
        if (!TEST_BIT(instance->flags, s_muffin_datum::s_muffin::_muffin_dead_bit))
        {
            object_marker new_marker;
            s_muffin_type * muffin_type = muffin_definition->get_muffin_type(instance->type_index);
            object_marker old_marker;

            long old_found_count = object_get_markers_by_string_id(old_object_index, instance->marker_name, &old_marker, 1);
            assert_tag_debug_untracked_jul_11_2011(512, old_found_count > 0);

            long new_found_count = object_get_markers_by_string_id(new_object_index, instance->marker_name, &new_marker, 1);
            if (new_found_count <= 0)
            {
                instance->kill_muffin(muffin, muffin_type);
            }
            else
            {
                long old_node_index = instance->attached_node_index;
                instance->attached_node_index = static_cast<unsigned char>(new_marker.node_index);

                real_matrix4x3 const * old_node_matrix = object_get_node_matrix(old_object_index, static_cast<short>(old_node_index));
                real_matrix4x3 const * new_node_matrix = object_get_node_matrix(new_object_index, new_marker.node_index);

                if (TEST_BIT(muffin_type->flags, _muffin_type_jump_to_marker_on_transition_bit))
                {
                    instance->fixed_node_to_muffin_matrix = new_marker.node_matrix;
                }
                else
                {
                    real_matrix4x3 old_fixed_world_to_muffin_matrix;
                    real_matrix4x3 inverse_new_node_matrix;

                    matrix4x3_multiply(old_node_matrix, &instance->fixed_node_to_muffin_matrix, &old_fixed_world_to_muffin_matrix);
                    matrix4x3_inverse(new_node_matrix, &inverse_new_node_matrix);
                    matrix4x3_multiply(&inverse_new_node_matrix, &old_fixed_world_to_muffin_matrix, &instance->fixed_node_to_muffin_matrix);
                }
            }
        }
    }
}

void s_muffin_datum::s_muffin::calculate_jiggle_target_position(real_point3d * target_position, s_muffin_type const * type) const
{
    assert_tag_debug_untracked_jul_11_2011(631, TEST_BIT(flags, s_muffin_datum::s_muffin::_muffin_matrices_valid_bit));

    point_from_line3d(&fixed_world_to_muffin_matrix.position, &fixed_world_to_muffin_matrix.up, type->jiggle_spring_length, target_position);
}

void s_muffin_datum::s_muffin::kill_muffin(s_muffin_datum const * muffin, s_muffin_type const * type)
{
    assert_tag_debug_untracked_jul_11_2011(869, !TEST_BIT(this->flags, s_muffin_datum::s_muffin::_muffin_dead_bit));

    SET_FLAG(flags, _muffin_dead_bit, true);
    if (TEST_BIT(flags, _muffin_visible_bit))
    {
        SET_FLAG(flags, _muffin_visible_bit, false);

        if (type->death_effect.index != NONE)
        {
            object_marker marker;
            bool marker_exists = false;
            if (object_try_and_get_and_verify_type(muffin->object_index, static_cast<unsigned long>(NONE)) != NULL
                && object_get_markers_by_string_id(muffin->object_index, marker_name, &marker, 1) != 0)
            {
                marker_exists = true;
            }
            if (marker_exists)
            {
                s_damage_reporting_info damage_reporting_info;
                damage_reporting_info_build(&damage_reporting_info, _damage_reporting_type_unknown, _damage_reporting_modifier_none);
                effect_new_attached_from_marker_name(
                    type->death_effect.index,
                    NULL,
                    damage_reporting_info,
                    muffin->object_index,
                    attached_node_index,
                    marker_name,
                    1.0f,
                    1.0f,
                    NULL,
                    NULL,
                    0,
                    _effect_not_deterministic,
                    false);
            }
            else if (TEST_BIT(flags, _muffin_matrices_valid_bit))
            {
                effect_new_from_point_vector(
                    type->death_effect.index,
                    &fixed_world_to_muffin_matrix.position,
                    &fixed_world_to_muffin_matrix.forward,
                    &fixed_world_to_muffin_matrix.forward,
                    _match_all_markers_yes,
                    _effect_not_deterministic,
                    NULL,
                    NULL);
            }
        }
    }
}

void s_muffin_datum::s_muffin::calculate_jiggle(s_muffin_type const * type)
{
    if (type->jiggle_amount > 0.0f)
    {
        real_point3d target_position;
        real_point3d modified_jiggle_position;
        real_matrix4x3 jiggle_matrix;
        vector3d delta_position;
        vector3d relative_position;

        calculate_jiggle_target_position(&target_position, type);

        vector_from_points3d(&jiggle_position, &target_position, &delta_position);
        point_from_line3d(reinterpret_cast<real_point3d const *>(&jiggle_velocity), &delta_position, type->jiggle_spring_strength, reinterpret_cast<real_point3d *>(&jiggle_velocity));
        scale_vector3d(&jiggle_velocity, type->jiggle_velocity_damp, &jiggle_velocity);
        limit3d(&jiggle_velocity, type->jiggle_max_velocity);

        point_from_line3d(&jiggle_position, &jiggle_velocity, 1.0f, &jiggle_position);

        modified_jiggle_position = jiggle_position;
        if (type->jiggle_amount < 1.0f)
        {
            scale_vector3d(reinterpret_cast<vector3d const *>(&modified_jiggle_position), type->jiggle_amount, reinterpret_cast<vector3d *>(&modified_jiggle_position));
            point_from_line3d(&modified_jiggle_position, reinterpret_cast<vector3d const *>(&target_position), 1.0f - type->jiggle_amount, &modified_jiggle_position);
        }

        assert_tag_debug_untracked_jul_11_2011(958, TEST_BIT(this->flags, s_muffin_datum::s_muffin::_muffin_matrices_valid_bit));

        vector_from_points3d(&fixed_world_to_muffin_matrix.position, &modified_jiggle_position, &relative_position);
        limit3d(&relative_position, MAX(type->jiggle_spring_length, k_real_epsilon) * 2.0f);

        point_from_line3d(&fixed_world_to_muffin_matrix.position, &relative_position, 1.0f, &jiggle_position);

        normalize3d(&relative_position);
        if (!valid_real_normal3d(&relative_position))
        {
            relative_position = fixed_world_to_muffin_matrix.up;
            assert_tag_debug_untracked_jul_11_2011(973, valid_real_normal3d(&relative_position));
        }

        matrix4x3_rotation_between_vectors(&jiggle_matrix, &relative_position, &fixed_world_to_muffin_matrix.up);
        matrix4x3_multiply(&fixed_world_to_muffin_matrix, &jiggle_matrix, &jiggle_world_to_muffin_matrix);
    }
    else
    {
        jiggle_world_to_muffin_matrix = fixed_world_to_muffin_matrix;
    }
}

void muffin_link_to_render_model_callback(long tag_index, long field, char * buffer, long buffer_size)
{
    switch (field)
    {
    case 0:
        csnzprintf(buffer, buffer_size, "%s", tag_get_name(tag_index));
        break;
    case 1:
        {
            s_muffin_definition const * definition = s_muffin_definition::get(tag_index);
            if (definition->render_model.name == NULL)
            {
                csnzprintf(buffer, buffer_size, "");
            }
            else
            {
                csnzprintf(buffer, buffer_size, "%s", definition->render_model.name);
            }
        }
        break;
    }
}

bool s_muffin_definition::postprocess(long tag_index, void * definition_data, bool for_editor)
{
    (void)tag_index;

    if (!for_editor)
    {
        s_muffin_definition * definition = static_cast<s_muffin_definition *>(definition_data);
        definition->link_render_model();
        definition->remove_invalid_links();
        tag_block_resize(&definition->render_model_permutation_names, 0);
        for (long index = 0; index < definition->muffin_types.count; index++)
        {
            s_muffin_type * muffin_type = definition->get_muffin_type(index);
            muffin_type->postprocess(for_editor);
        }
    }
    return true;
}

void s_muffin_definition::link_render_model(void)
{
    if (!resolve_tag_reference(&render_model))
    {
        generate_event(_event_error, "muffin_definition: cannot resolve render model reference (%s)", render_model.name);
    }
    else
    {
        array_template<long> old_permutation_names;
        old_permutation_names.resize(render_model_permutation_names.count);
        old_permutation_names.fill(0);
        for (long index = 0; index < render_model_permutation_names.count; index++)
        {
            old_permutation_names[index] = *get_render_model_permutation_name(index);
        }

        array_template<long> permutation_mapping;
        permutation_mapping.resize(render_model_permutation_names.count);
        permutation_mapping.fill(NONE);

        render_model_definition * geometry_model = static_cast<render_model_definition *>(tag_get(RENDER_MODEL_DEFINITION_TAG, render_model.index));
        if (geometry_model->regions.count > 0)
        {
            render_model_region * region = static_cast<render_model_region *>(tag_block_get_element_with_size(&geometry_model->regions, 0, sizeof(render_model_region)));
            bool success = tag_block_resize(&render_model_permutation_names, region->permutations.count);
            assert_tag_debug_untracked_jul_11_2011(1219, success);

            for (long permutation_index = 0; permutation_index < region->permutations.count; permutation_index++)
            {
                render_model_permutation * permutation = static_cast<render_model_permutation *>(tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(render_model_permutation)));
                *get_render_model_permutation_name(permutation_index) = permutation->name;

                for (long old_index = 0; old_index < old_permutation_names.count; old_index++)
                {
                    if (old_permutation_names[old_index] == permutation->name)
                    {
                        permutation_mapping[old_index] = permutation_index;
                    }
                }
            }
        }

        render_model_permutation_count = render_model_permutation_names.count;

        for (long old_index = 0; old_index < permutation_mapping.count; old_index++)
        {
            if (permutation_mapping[old_index] == NONE)
            {
                long new_index = tag_block_add_element(&render_model_permutation_names);
                *get_render_model_permutation_name(new_index) = old_permutation_names[old_index];
                permutation_mapping[old_index] = new_index;
            }
        }

        for (long type_index = 0; type_index < muffin_types.count; type_index++)
        {
            s_muffin_type * muffin_type = get_muffin_type(type_index);
            muffin_type->permutation_index = static_cast<short>(permutation_mapping[muffin_type->permutation_index]);
        }
    }
}

long * s_muffin_definition::get_render_model_permutation_name(long index) const
{
    return static_cast<long *>(tag_block_get_element_with_size(&render_model_permutation_names, index, sizeof(long)));
}

void s_muffin_definition::remove_invalid_links(void)
{
    for (long index = 0; index < muffin_types.count; index++)
    {
        s_muffin_type * muffin_type = get_muffin_type(index);
        if (muffin_type->permutation_index >= render_model_permutation_count)
        {
            long name = *get_render_model_permutation_name(muffin_type->permutation_index);
            generate_event(_event_warning, "decorator_set: render model permutation '%s' does not exist", string_id_get_string_const(name));
            muffin_type->permutation_index = NONE;
        }
    }
}

bool c_global_muffin_type_struct_vtable::on_new_proc(void * data)
{
    s_muffin_type * muffin_type = static_cast<s_muffin_type *>(data);
    muffin_type->set_defaults();
    return true;
}

void s_muffin_type::set_defaults(void)
{
    permutation_index = NONE;
    delay_min = 0.0f;
    delay_max = 1.5f;
    scale_min = 0.9f;
    scale_max = 1.0f;
    growth_time = 1.0f;
    jiggle_amount = 1.0f;
    jiggle_spring_length = 0.1f;
    jiggle_spring_strength = 0.05f;
    jiggle_velocity_damp = 0.9f;
    jiggle_max_velocity = 0.2f;
    lifetime_min = 10.0f;
    lifetime_max = 15.0f;
    immortal_percentage = 0.5f;

    c_function_definition_editor growth_editor(&growth_function);
    c_function_definition_editor scale_noise_function_editor(&scale_noise_function);

    growth_editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    growth_editor.set_function_type(c_function_definition::_function_type_linear);
    growth_editor.calc_default_values();
    growth_editor.set_clamp_range_min(0.0f);
    growth_editor.set_clamp_range_max(1.0f);

    scale_noise_function_editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    scale_noise_function_editor.set_function_type(c_function_definition::_function_type_constant);
    scale_noise_function_editor.calc_default_values();
    scale_noise_function_editor.set_clamp_range_min(1.0f);
    scale_noise_function_editor.set_clamp_range_max(2.0f);
}

void s_muffin_type::postprocess(bool for_editor)
{
    (void)for_editor;

    growth_time = MAX(growth_time, 0.01f);
    jiggle_amount = PIN(jiggle_amount, 0.0f, 1.0f);
    jiggle_spring_length = MAX(jiggle_spring_length, 0.01f);
    jiggle_spring_strength = PIN(jiggle_spring_strength, 0.0f, 10.0f);
    jiggle_velocity_damp = PIN(jiggle_velocity_damp, 0.0f, 1.0f);
    jiggle_max_velocity = PIN(jiggle_max_velocity, 0.01f, 100.0f);
}

/* ---------- private code */

static bool muffin_should_render(long muffin_datum_index)
{
    (void)muffin_datum_index;

    return g_render_muffins;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

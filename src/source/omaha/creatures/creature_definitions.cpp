/* ---------- headers */

#include "omaha\creatures\creature_definitions.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\render_models.h"
#include "omaha\physics\character_physics_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

long const k_creature_marker_name_center_of_mass = 0xE2;
long const k_creature_marker_name_head = 0xC2;

static float const k_seconds_per_tick = 1.0f / 30.0f;
static float const k_longer_than_instant_event_duration = k_seconds_per_tick * (1.0f + k_real_epsilon);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable const creature_scalar_timing_block_legacy_vtable =
{
    0,
    0,
    creature_effects_timing_new_block_proc,
    0,
};
static s_tag_struct_manual_fixup_definition const creature_scalar_timing_block_manual_fixup = { 0, 0 };
static c_legacy_tag_struct_vtable_shim creature_scalar_timing_block_struct_definition_vtable_shim(
    &creature_scalar_timing_block_legacy_vtable,
    &creature_scalar_timing_block_manual_fixup);

static s_tag_struct_legacy_vtable const creature_struct_legacy_vtable = { 0 };
static s_tag_struct_manual_fixup_definition const creature_struct_manual_fixup = { 0, 0 };
static c_legacy_tag_struct_vtable_shim creature_struct_definition_vtable_shim(
    &creature_struct_legacy_vtable,
    &creature_struct_manual_fixup);

s_tag_group_legacy_vtable legacy_creature_vtable =
{
    creature_postprocess,
    0,
    0,
    0,
};
s_tag_group_stream_definition legacy_creature_stream_definition = { 0, 0 };
s_tag_group_sync_definition legacy_creature_xsync_declaration = { 0, 0, 0 };
c_legacy_tag_group_vtable_shim legacy_creature_vtable_shim(
    &legacy_creature_vtable,
    &legacy_creature_stream_definition,
    &legacy_creature_xsync_declaration);

c_tag_group_vtable<c_null_tag_vtable> big_battle_creature_vtable;
c_tag_struct_vtable<c_null_tag_vtable> big_battle_creature_block_struct_struct_vtable;

/* ---------- public code */

bool creature_effects_timing_new_block_proc(void * element)
{
    c_function_definition_editor editor(static_cast<c_function_definition *>(element));
    editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    editor.set_function_type(c_function_definition::_function_type_linear);
    editor.calc_default_values();
    editor.set_control_point_y(0, 0, 1.0f);
    editor.set_control_point_y(0, 1, 1.0f);
    editor.set_clamp_range_min(0.0f);
    return true;
}

bool creature_postprocess(long creature_definition_index, bool for_editor)
{
    creature_definition * definition = static_cast<creature_definition *>(tag_get(CREATURE_DEFINITION_TAG, creature_definition_index));
    if (!for_editor)
    {
        if (definition->object.model.index != NONE)
        {
            s_model_definition * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, definition->object.model.index));
            if (model->render_model.index != NONE)
            {
                if (render_model_find_marker_group_by_name(model->render_model.index, k_creature_marker_name_head) == NONE)
                {
                    generate_event(_event_warning, "objects: creature '%s' has no 'head' marker", tag_get_name(creature_definition_index));
                }
                if (render_model_find_marker_group_by_name(model->render_model.index, k_creature_marker_name_center_of_mass) == NONE)
                {
                    generate_event(_event_warning, "objects: the creature '%s' has no 'body' marker", tag_get_name(creature_definition_index));
                }
            }
        }
        else
        {
            generate_event(_event_error, "objects: creature '%s' has no model", tag_get_name(creature_definition_index));
        }
    }
    postprocess_character_physics_field_struct(creature_definition_index, &definition->creature.physics, for_editor);
    return true;
}

void creature_definition_fixup(long creature_definition_index)
{
    creature_definition * definition = static_cast<creature_definition *>(tag_get(CREATURE_DEFINITION_TAG, creature_definition_index));
    character_physics_definition_fixup(&definition->creature.physics);
}

void creature_definition_teardown(long creature_definition_index)
{
    creature_definition * definition = static_cast<creature_definition *>(tag_get(CREATURE_DEFINITION_TAG, creature_definition_index));
    character_physics_definition_teardown(&definition->creature.physics);
}

void c_tag_group_vtable_defaults::optimize_tag_for_cache_file(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * registry, bool new_tag)
{
    s_tag_vtable_default_entry<void>::call();
}

/* ---------- private code */

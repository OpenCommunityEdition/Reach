#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_controller_globals.cpp"

/* ---------- headers */

#include "omaha\game\game_controller_globals.h"

#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable input_mapping_function_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition input_mapping_function_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim input_mapping_function_block_struct_definition_vtable_shim(&input_mapping_function_block_struct_definition_legacy_vtable, &input_mapping_function_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable gamepad_stick_info_block_struct_definition_legacy_vtable =
{
    NULL,
    postprocess_gamepad_stick_info_block,
};
static s_tag_struct_manual_fixup_definition gamepad_stick_info_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim gamepad_stick_info_block_struct_definition_vtable_shim(&gamepad_stick_info_block_struct_definition_legacy_vtable, &gamepad_stick_info_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable controller_input_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition controller_input_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim controller_input_block_struct_definition_vtable_shim(&controller_input_block_struct_definition_legacy_vtable, &controller_input_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable player_control_block_struct_definition_legacy_vtable =
{
    NULL,
    postprocess_player_control_block,
};
static s_tag_struct_manual_fixup_definition player_control_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim player_control_block_struct_definition_vtable_shim(&player_control_block_struct_definition_legacy_vtable, &player_control_block_struct_definition_manual_fixup);

/* ---------- public code */

bool postprocess_gamepad_stick_info_block(long tag_index, void * element, bool for_editor)
{
    if (!for_editor)
    {
        float const maximum_angular_velocity = k_full_circle;
        s_gamepad_stick_settings * stick_info = static_cast<s_gamepad_stick_settings *>(element);

        if (stick_info->maximum_peg_angular_velocity < k_real_epsilon)
        {
            stick_info->maximum_peg_angular_velocity = maximum_angular_velocity;
        }
    }

    return true;
}

bool postprocess_player_control_block(long tag_index, void * element, bool for_editor)
{
    if (!for_editor)
    {
        s_game_globals_player_control * player_control = static_cast<s_game_globals_player_control *>(element);

        if (player_control->minimum_action_hold_time <= 0.0f)
        {
            player_control->minimum_action_hold_time = 0.2333f;
        }

        if (player_control->auto_unzoom_ticks <= 0)
        {
            player_control->auto_unzoom_ticks = 15;
        }
    }

    return true;
}

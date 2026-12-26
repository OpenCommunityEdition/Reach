#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_widget_group.cpp"

/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_tag_utilities.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable const color_presets_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const color_presets_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim color_presets_block_struct_definition_vtable_shim(
    &color_presets_block_struct_definition_vtable,
    &color_presets_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const color_list_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const color_list_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim color_list_block_struct_definition_vtable_shim(
    &color_list_block_struct_definition_vtable,
    &color_list_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const tint_colors_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const tint_colors_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim tint_colors_block_struct_definition_vtable_shim(
    &tint_colors_block_struct_definition_vtable,
    &tint_colors_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const gui_alert_description_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const gui_alert_description_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim gui_alert_description_block_struct_definition_vtable_shim(
    &gui_alert_description_block_struct_definition_vtable,
    &gui_alert_description_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const gui_dialog_description_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const gui_dialog_description_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim gui_dialog_description_block_struct_definition_vtable_shim(
    &gui_dialog_description_block_struct_definition_vtable,
    &gui_dialog_description_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const user_interface_sounds_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const user_interface_sounds_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim user_interface_sounds_definition_struct_definition_vtable_shim(
    &user_interface_sounds_definition_struct_definition_vtable,
    &user_interface_sounds_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_user_interface_sounds_definition_vtable = {};
s_tag_group_stream_definition legacy_user_interface_sounds_definition_stream_definition = {};
s_tag_group_sync_definition legacy_user_interface_sounds_definition_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_user_interface_sounds_definition_vtable_shim(
    &legacy_user_interface_sounds_definition_vtable,
    &legacy_user_interface_sounds_definition_stream_definition,
    &legacy_user_interface_sounds_definition_xsync_declaration);

c_tag_struct_vtable<c_pgcr_incident_block_struct_vtable> pgcr_incident_block_struct_struct_vtable;

static s_tag_struct_legacy_vtable const pgcr_player_to_category_entry_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const pgcr_player_to_category_entry_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim pgcr_player_to_category_entry_block_struct_definition_vtable_shim(
    &pgcr_player_to_category_entry_block_struct_definition_vtable,
    &pgcr_player_to_category_entry_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const pgcr_enemy_to_category_entry_block_struct_definition_vtable =
{
    NULL,
    postprocess_pgcr_enemy_to_category_entry_block,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL
};
static s_tag_struct_manual_fixup_definition const pgcr_enemy_to_category_entry_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim pgcr_enemy_to_category_entry_block_struct_definition_vtable_shim(
    &pgcr_enemy_to_category_entry_block_struct_definition_vtable,
    &pgcr_enemy_to_category_entry_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const pgcr_enemy_to_category_list_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const pgcr_enemy_to_category_list_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim pgcr_enemy_to_category_list_block_struct_definition_vtable_shim(
    &pgcr_enemy_to_category_list_block_struct_definition_vtable,
    &pgcr_enemy_to_category_list_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const pgcr_enemy_to_category_mapping_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const pgcr_enemy_to_category_mapping_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim pgcr_enemy_to_category_mapping_definition_struct_definition_vtable_shim(
    &pgcr_enemy_to_category_mapping_definition_struct_definition_vtable,
    &pgcr_enemy_to_category_mapping_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_pgcr_enemy_to_category_mapping_definition_vtable = {};
s_tag_group_stream_definition legacy_pgcr_enemy_to_category_mapping_definition_stream_definition = {};
s_tag_group_sync_definition legacy_pgcr_enemy_to_category_mapping_definition_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_pgcr_enemy_to_category_mapping_definition_vtable_shim(
    &legacy_pgcr_enemy_to_category_mapping_definition_vtable,
    &legacy_pgcr_enemy_to_category_mapping_definition_stream_definition,
    &legacy_pgcr_enemy_to_category_mapping_definition_xsync_declaration);

static s_tag_struct_legacy_vtable const user_interface_shared_globals_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const user_interface_shared_globals_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim user_interface_shared_globals_definition_struct_definition_vtable_shim(
    &user_interface_shared_globals_definition_struct_definition_vtable,
    &user_interface_shared_globals_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_user_interface_shared_globals_definition_vtable =
{
    user_interface_shared_globals_postprocess,
    NULL,
    NULL,
    NULL
};
s_tag_group_stream_definition legacy_user_interface_shared_globals_definition_stream_definition = {};
s_tag_group_sync_definition legacy_user_interface_shared_globals_definition_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_user_interface_shared_globals_definition_vtable_shim(
    &legacy_user_interface_shared_globals_definition_vtable,
    &legacy_user_interface_shared_globals_definition_stream_definition,
    &legacy_user_interface_shared_globals_definition_xsync_declaration);

static s_tag_struct_legacy_vtable const cui_component_screen_reference_block_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const cui_component_screen_reference_block_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cui_component_screen_reference_block_definition_struct_definition_vtable_shim(
    &cui_component_screen_reference_block_definition_struct_definition_vtable,
    &cui_component_screen_reference_block_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cui_overlay_camera_block_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const cui_overlay_camera_block_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cui_overlay_camera_block_definition_struct_definition_vtable_shim(
    &cui_overlay_camera_block_definition_struct_definition_vtable,
    &cui_overlay_camera_block_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cui_player_model_camera_settings_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const cui_player_model_camera_settings_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cui_player_model_camera_settings_definition_struct_definition_vtable_shim(
    &cui_player_model_camera_settings_definition_struct_definition_vtable,
    &cui_player_model_camera_settings_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cui_player_model_controller_settings_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const cui_player_model_controller_settings_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cui_player_model_controller_settings_definition_struct_definition_vtable_shim(
    &cui_player_model_controller_settings_definition_struct_definition_vtable,
    &cui_player_model_controller_settings_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cui_player_model_transition_settings_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const cui_player_model_transition_settings_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cui_player_model_transition_settings_definition_struct_definition_vtable_shim(
    &cui_player_model_transition_settings_definition_struct_definition_vtable,
    &cui_player_model_transition_settings_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cui_active_roster_settings_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const cui_active_roster_settings_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cui_active_roster_settings_block_struct_definition_vtable_shim(
    &cui_active_roster_settings_block_struct_definition_vtable,
    &cui_active_roster_settings_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const campaign_state_screen_script_block_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const campaign_state_screen_script_block_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim campaign_state_screen_script_block_definition_struct_definition_vtable_shim(
    &campaign_state_screen_script_block_definition_struct_definition_vtable,
    &campaign_state_screen_script_block_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const user_interface_globals_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const user_interface_globals_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim user_interface_globals_definition_struct_definition_vtable_shim(
    &user_interface_globals_definition_struct_definition_vtable,
    &user_interface_globals_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_user_interface_globals_definition_vtable =
{
    postprocess_user_interface_globals_tag,
    NULL,
    NULL,
    NULL
};
s_tag_group_stream_definition legacy_user_interface_globals_definition_stream_definition = {};
s_tag_group_sync_definition legacy_user_interface_globals_definition_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_user_interface_globals_definition_vtable_shim(
    &legacy_user_interface_globals_definition_vtable,
    &legacy_user_interface_globals_definition_stream_definition,
    &legacy_user_interface_globals_definition_xsync_declaration);

/* ---------- public code */

bool c_pgcr_incident_block_struct_vtable::on_new_proc(void *data)
{
    s_pgcr_incident *incident = static_cast<s_pgcr_incident *>(data);
    incident->value = 1023;
    return true;
}

bool s_gui_alert_description_design_mode_comparator::operator()(
    s_gui_alert_description const *lhs,
    s_gui_alert_description const *rhs) const
{
    return strcmp(string_id_get_string_const(lhs->error_name), string_id_get_string_const(rhs->error_name)) < 0;
}

bool s_gui_dialog_description_design_mode_comparator::operator()(
    s_gui_dialog_description const *lhs,
    s_gui_dialog_description const *rhs) const
{
    return strcmp(string_id_get_string_const(lhs->dialog_name), string_id_get_string_const(rhs->dialog_name)) < 0;
}

bool postprocess_pgcr_enemy_to_category_entry_block(long tag_index, void *element, bool for_editor)
{
    if (!for_editor)
    {
        s_pgcr_enemy_to_category_entry *entry = static_cast<s_pgcr_enemy_to_category_entry *>(element);
        entry->bucket_type = static_cast<e_campaign_metagame_bucket_type>(static_cast<e_campaign_metagame_bucket_type>(entry->bucket_type) - 1);
        entry->bucket_class = static_cast<e_campaign_metagame_bucket_class>(static_cast<e_campaign_metagame_bucket_class>(entry->bucket_class) - 1);
    }
    return true;
}

bool user_interface_shared_globals_postprocess(long tag_index, bool for_editor)
{
    s_user_interface_shared_globals *globals = static_cast<s_user_interface_shared_globals *>(
        tag_get(k_user_interface_shared_globals_tag, tag_index));

    e_scenario_type scenario_type = global_scenario_try_and_get_type(NULL);
    if (scenario_type != k_scenario_type_none)
    {
        bool clear_reference = true;
        switch (scenario_type)
        {
        case _scenario_type_solo:
            break;
        case _scenario_type_multiplayer:
            break;
        case _scenario_type_main_menu:
            clear_reference = false;
            break;
        case _scenario_type_multiplayer_shared:
            break;
        case _scenario_type_single_player_shared:
            break;
        default:
#line 850
            halt_tag_debug_untracked_jul_11_2011(850, "unreachable");
            break;
        }

        if (clear_reference)
        {
            tag_reference_clear(&globals->main_menu_music);
        }
    }

    if (for_editor)
    {
        cui_tag_block_sort(&globals->alert_descriptions, s_gui_alert_description_design_mode_comparator());
        cui_tag_block_sort(&globals->dialog_descriptions, s_gui_dialog_description_design_mode_comparator());
    }

    return true;
}

bool postprocess_user_interface_globals_tag(long tag_index, bool for_editor)
{
    s_user_interface_tag_globals *globals = static_cast<s_user_interface_tag_globals *>(
        tag_get(k_user_interface_globals_tag, tag_index));
    return postprocess_user_interface_globals(globals, for_editor);
}

bool postprocess_user_interface_globals(s_user_interface_tag_globals *globals, bool for_editor)
{
    cui_definitions_postprocess_overlay_cameras_block(&globals->cui_overlay_cameras, for_editor);
    return true;
}

s_user_interface_tag_globals const * user_interface_globals_definition_get(long tag_index)
{
    return static_cast<s_user_interface_tag_globals const *>(
        tag_get(k_user_interface_globals_tag, tag_index));
}

s_user_interface_shared_globals const * user_interface_shared_globals_definition_get(long tag_index)
{
    return static_cast<s_user_interface_shared_globals const *>(
        tag_get(k_user_interface_shared_globals_tag, tag_index));
}

/* ---------- private code */

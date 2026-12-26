/* ---------- headers */

#include "omaha\interface\chud\chud_definitions.h"
#include <string.h>
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_group_definitions.h"

#include "omaha\math\real_math.h"
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include "omaha\tag_files\tag_api_interop.h"
#undef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include "omaha\text\draw_string.h"
#include "omaha\game\incidents\incident_definitions_internal.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp"

/* ---------- constants */

static float const k_maximum_state_timer_msec = k_real_max / 2.0f;

/* ---------- prototypes */

char * format_chud_widget_state_or(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size);
char * format_chud_widget_state_or_internal(s_tag_block * block, long element_index, char * buffer, long buffer_size);
char * format_chud_widget_state_and(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size);
char * format_chud_widget_state_and_internal(s_tag_block * block, long element_index, char * buffer, long buffer_size);
char * format_chud_widget_state_expression_element(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size);
char * format_chud_widget_state_expression_element_internal(s_tag_block * block, long element_index, char * buffer, long buffer_size);

bool postprocess_chud_widget_placement_data_base_block(long, void *, bool);
char * format_chud_widget_placement_data_base(long, __int64, struct s_tag_block *, long, char *, long);
bool postprocess_chud_datasource_position_definition_block(long, void *, bool);
bool postprocess_chud_widget_bitmap_block(long, void *, bool);
bool chud_color_animation_new_proc(void *);
bool postprocess_chud_animation_definition_block(long, void *, bool);
char * format_state(long, __int64, struct s_tag_block *, long, char *, long);

/* ---------- globals */

static s_tag_struct_legacy_vtable const chud_widget_state_or_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, format_chud_widget_state_or };
static s_tag_struct_manual_fixup_definition const chud_widget_state_or_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_state_or_block_struct_definition_vtable_shim(
    &chud_widget_state_or_block_struct_definition_legacy_vtable,
    &chud_widget_state_or_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_state_and_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, format_chud_widget_state_and };
static s_tag_struct_manual_fixup_definition const chud_widget_state_and_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_state_and_block_struct_definition_vtable_shim(
    &chud_widget_state_and_block_struct_definition_legacy_vtable,
    &chud_widget_state_and_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_state_editor_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, format_chud_widget_state_expression_element };
static s_tag_struct_manual_fixup_definition const chud_widget_state_editor_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_state_editor_block_struct_definition_vtable_shim(
    &chud_widget_state_editor_block_struct_definition_legacy_vtable,
    &chud_widget_state_editor_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_state_data_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_state_data_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_state_data_struct_vtable_shim(
    &chud_widget_state_data_struct_legacy_vtable,
    &chud_widget_state_data_struct_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_state_data_template_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_state_data_template_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_state_data_template_struct_definition_vtable_shim(
    &chud_widget_state_data_template_struct_definition_legacy_vtable,
    &chud_widget_state_data_template_struct_definition_manual_fixup);


c_tag_struct_vtable<c_chud_widget_state_data_base_block_vtable> chud_widget_state_data_base_block_struct_struct_vtable;

s_tag_group_legacy_vtable legacy_chud_widget_state_data_template_vtable;
s_tag_group_stream_definition legacy_chud_widget_state_data_template_stream_definition;
s_tag_group_sync_definition legacy_chud_widget_state_data_template_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_chud_widget_state_data_template_vtable_shim(
    &legacy_chud_widget_state_data_template_vtable,
    &legacy_chud_widget_state_data_template_stream_definition,
    &legacy_chud_widget_state_data_template_xsync_declaration);

static s_tag_struct_legacy_vtable const chud_widget_placement_data_base_block_struct_definition_legacy_vtable = { NULL, postprocess_chud_widget_placement_data_base_block, NULL, NULL, NULL, format_chud_widget_placement_data_base };
static s_tag_struct_manual_fixup_definition const chud_widget_placement_data_base_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_placement_data_base_block_struct_definition_vtable_shim(
    &chud_widget_placement_data_base_block_struct_definition_legacy_vtable,
    &chud_widget_placement_data_base_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_placement_data_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_placement_data_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_placement_data_struct_vtable_shim(
    &chud_widget_placement_data_struct_legacy_vtable,
    &chud_widget_placement_data_struct_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_placement_data_template_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_placement_data_template_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_placement_data_template_struct_definition_vtable_shim(
    &chud_widget_placement_data_template_struct_definition_legacy_vtable,
    &chud_widget_placement_data_template_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_chud_widget_placement_data_template_vtable;
s_tag_group_stream_definition legacy_chud_widget_placement_data_template_stream_definition;
s_tag_group_sync_definition legacy_chud_widget_placement_data_template_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_chud_widget_placement_data_template_vtable_shim(
    &legacy_chud_widget_placement_data_template_vtable,
    &legacy_chud_widget_placement_data_template_stream_definition,
    &legacy_chud_widget_placement_data_template_xsync_declaration);

static s_tag_struct_legacy_vtable const chud_datasource_position_block_struct_definition_legacy_vtable = { NULL, postprocess_chud_datasource_position_definition_block };
static s_tag_struct_manual_fixup_definition const chud_datasource_position_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_datasource_position_block_struct_definition_vtable_shim(
    &chud_datasource_position_block_struct_definition_legacy_vtable,
    &chud_datasource_position_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_datasource_resolution_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_datasource_resolution_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_datasource_resolution_block_struct_definition_vtable_shim(
    &chud_datasource_resolution_block_struct_definition_legacy_vtable,
    &chud_datasource_resolution_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_datasource_base_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_datasource_base_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_datasource_base_block_struct_definition_vtable_shim(
    &chud_widget_datasource_base_block_struct_definition_legacy_vtable,
    &chud_widget_datasource_base_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_datasource_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_datasource_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_datasource_struct_vtable_shim(
    &chud_widget_datasource_struct_legacy_vtable,
    &chud_widget_datasource_struct_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_datasource_template_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_datasource_template_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_datasource_template_struct_definition_vtable_shim(
    &chud_widget_datasource_template_struct_definition_legacy_vtable,
    &chud_widget_datasource_template_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_chud_widget_datasource_template_vtable;
s_tag_group_stream_definition legacy_chud_widget_datasource_template_stream_definition;
s_tag_group_sync_definition legacy_chud_widget_datasource_template_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_chud_widget_datasource_template_vtable_shim(
    &legacy_chud_widget_datasource_template_vtable,
    &legacy_chud_widget_datasource_template_stream_definition,
    &legacy_chud_widget_datasource_template_xsync_declaration);

c_tag_struct_vtable<c_chud_widget_render_data_base_block_vtable> chud_widget_render_data_base_block_struct_struct_vtable;

c_tag_struct_vtable<c_chud_widget_render_data_struct_vtable> chud_widget_render_data_struct_struct_vtable;

static s_tag_struct_legacy_vtable const chud_widget_render_data_template_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_render_data_template_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_render_data_template_struct_definition_vtable_shim(
    &chud_widget_render_data_template_struct_definition_legacy_vtable,
    &chud_widget_render_data_template_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_chud_widget_render_data_template_vtable;
s_tag_group_stream_definition legacy_chud_widget_render_data_template_stream_definition;
s_tag_group_sync_definition legacy_chud_widget_render_data_template_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_chud_widget_render_data_template_vtable_shim(
    &legacy_chud_widget_render_data_template_vtable,
    &legacy_chud_widget_render_data_template_stream_definition,
    &legacy_chud_widget_render_data_template_xsync_declaration);

static s_tag_struct_legacy_vtable const chud_widget_animation_block_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_animation_block_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_animation_block_struct_vtable_shim(
    &chud_widget_animation_block_struct_legacy_vtable,
    &chud_widget_animation_block_struct_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_animation_data_base_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_animation_data_base_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_animation_data_base_block_struct_definition_vtable_shim(
    &chud_widget_animation_data_base_block_struct_definition_legacy_vtable,
    &chud_widget_animation_data_base_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_animation_data_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_animation_data_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_animation_data_struct_vtable_shim(
    &chud_widget_animation_data_struct_legacy_vtable,
    &chud_widget_animation_data_struct_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_animation_data_template_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_animation_data_template_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_animation_data_template_struct_definition_vtable_shim(
    &chud_widget_animation_data_template_struct_definition_legacy_vtable,
    &chud_widget_animation_data_template_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_chud_widget_animation_data_template_vtable;
s_tag_group_stream_definition legacy_chud_widget_animation_data_template_stream_definition;
s_tag_group_sync_definition legacy_chud_widget_animation_data_template_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_chud_widget_animation_data_template_vtable_shim(
    &legacy_chud_widget_animation_data_template_vtable,
    &legacy_chud_widget_animation_data_template_stream_definition,
    &legacy_chud_widget_animation_data_template_xsync_declaration);

c_tag_struct_vtable<c_chud_widget_base_struct_vtable> chud_widget_base_struct_struct_vtable;

static s_tag_struct_legacy_vtable const chud_widget_bitmap_block_struct_definition_legacy_vtable = { NULL, postprocess_chud_widget_bitmap_block };
static s_tag_struct_manual_fixup_definition const chud_widget_bitmap_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_bitmap_block_struct_definition_vtable_shim(
    &chud_widget_bitmap_block_struct_definition_legacy_vtable,
    &chud_widget_bitmap_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_text_block_v1_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_text_block_v1_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_text_block_v1_struct_definition_vtable_shim(
    &chud_widget_text_block_v1_struct_definition_legacy_vtable,
    &chud_widget_text_block_v1_struct_definition_manual_fixup);

c_tag_struct_vtable<c_chud_widget_text_block_vtable> chud_widget_text_block_struct_struct_vtable;

static s_tag_struct_legacy_vtable const chud_widget_object_highlight_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_object_highlight_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_object_highlight_block_struct_definition_vtable_shim(
    &chud_widget_object_highlight_block_struct_definition_legacy_vtable,
    &chud_widget_object_highlight_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_collection_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_collection_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_collection_block_struct_definition_vtable_shim(
    &chud_widget_collection_block_struct_definition_legacy_vtable,
    &chud_widget_collection_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_definition_info_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_definition_info_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_definition_info_struct_vtable_shim(
    &chud_definition_info_struct_legacy_vtable,
    &chud_definition_info_struct_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_update_cache_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_update_cache_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_update_cache_block_struct_definition_vtable_shim(
    &chud_widget_update_cache_block_struct_definition_legacy_vtable,
    &chud_widget_update_cache_block_struct_definition_manual_fixup);

c_tag_group_vtable<c_chud_definition_vtable> chud_definition_vtable;

c_tag_struct_vtable<c_chud_definition_vtable> chud_definition_block_struct_struct_vtable;

static s_tag_struct_legacy_vtable const chud_keyframe_base_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_keyframe_base_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_keyframe_base_struct_vtable_shim(
    &chud_keyframe_base_struct_legacy_vtable,
    &chud_keyframe_base_struct_manual_fixup);

static s_tag_struct_legacy_vtable const chud_keyframe_position_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_keyframe_position_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_keyframe_position_block_struct_definition_vtable_shim(
    &chud_keyframe_position_block_struct_definition_legacy_vtable,
    &chud_keyframe_position_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_keyframe_rotation_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_keyframe_rotation_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_keyframe_rotation_block_struct_definition_vtable_shim(
    &chud_keyframe_rotation_block_struct_definition_legacy_vtable,
    &chud_keyframe_rotation_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_keyframe_scale_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_keyframe_scale_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_keyframe_scale_block_struct_definition_vtable_shim(
    &chud_keyframe_scale_block_struct_definition_legacy_vtable,
    &chud_keyframe_scale_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_keyframe_color_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_keyframe_color_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_keyframe_color_block_struct_definition_vtable_shim(
    &chud_keyframe_color_block_struct_definition_legacy_vtable,
    &chud_keyframe_color_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_keyframe_scalar_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_keyframe_scalar_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_keyframe_scalar_block_struct_definition_vtable_shim(
    &chud_keyframe_scalar_block_struct_definition_legacy_vtable,
    &chud_keyframe_scalar_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_keyframe_texture_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_keyframe_texture_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_keyframe_texture_block_struct_definition_vtable_shim(
    &chud_keyframe_texture_block_struct_definition_legacy_vtable,
    &chud_keyframe_texture_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_keyframe_external_input_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_keyframe_external_input_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_keyframe_external_input_block_struct_definition_vtable_shim(
    &chud_keyframe_external_input_block_struct_definition_legacy_vtable,
    &chud_keyframe_external_input_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_animation_position_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_animation_position_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_animation_position_block_struct_definition_vtable_shim(
    &chud_animation_position_block_struct_definition_legacy_vtable,
    &chud_animation_position_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_animation_rotation_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_animation_rotation_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_animation_rotation_block_struct_definition_vtable_shim(
    &chud_animation_rotation_block_struct_definition_legacy_vtable,
    &chud_animation_rotation_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_animation_scale_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_animation_scale_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_animation_scale_block_struct_definition_vtable_shim(
    &chud_animation_scale_block_struct_definition_legacy_vtable,
    &chud_animation_scale_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_animation_scalar_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_animation_scalar_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_animation_scalar_block_struct_definition_vtable_shim(
    &chud_animation_scalar_block_struct_definition_legacy_vtable,
    &chud_animation_scalar_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_animation_texture_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_animation_texture_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_animation_texture_block_struct_definition_vtable_shim(
    &chud_animation_texture_block_struct_definition_legacy_vtable,
    &chud_animation_texture_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_animation_external_input_a_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_animation_external_input_a_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_animation_external_input_a_block_struct_definition_vtable_shim(
    &chud_animation_external_input_a_block_struct_definition_legacy_vtable,
    &chud_animation_external_input_a_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_animation_external_input_b_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_animation_external_input_b_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_animation_external_input_b_block_struct_definition_vtable_shim(
    &chud_animation_external_input_b_block_struct_definition_legacy_vtable,
    &chud_animation_external_input_b_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_animation_color_block_struct_definition_legacy_vtable = { NULL, NULL, chud_color_animation_new_proc };
static s_tag_struct_manual_fixup_definition const chud_animation_color_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_animation_color_block_struct_definition_vtable_shim(
    &chud_animation_color_block_struct_definition_legacy_vtable,
    &chud_animation_color_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_animation_definition_struct_definition_legacy_vtable = { NULL, postprocess_chud_animation_definition_block };
static s_tag_struct_manual_fixup_definition const chud_animation_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_animation_definition_struct_definition_vtable_shim(
    &chud_animation_definition_struct_definition_legacy_vtable,
    &chud_animation_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_chud_animation_definition_vtable;
s_tag_group_stream_definition legacy_chud_animation_definition_stream_definition;
s_tag_group_sync_definition legacy_chud_animation_definition_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_chud_animation_definition_vtable_shim(
    &legacy_chud_animation_definition_vtable,
    &legacy_chud_animation_definition_stream_definition,
    &legacy_chud_animation_definition_xsync_declaration);

static s_tag_struct_legacy_vtable const chud_widget_state_data_block_v1_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, format_state };
static s_tag_struct_manual_fixup_definition const chud_widget_state_data_block_v1_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_state_data_block_v1_struct_definition_vtable_shim(
    &chud_widget_state_data_block_v1_struct_definition_legacy_vtable,
    &chud_widget_state_data_block_v1_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_animation_data_base_block_v1_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_animation_data_base_block_v1_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_animation_data_base_block_v1_struct_definition_vtable_shim(
    &chud_widget_animation_data_base_block_v1_struct_definition_legacy_vtable,
    &chud_widget_animation_data_base_block_v1_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_base_struct_v1_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_base_struct_v1_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_base_struct_v1_vtable_shim(
    &chud_widget_base_struct_v1_legacy_vtable,
    &chud_widget_base_struct_v1_manual_fixup);

static s_tag_struct_legacy_vtable const chud_widget_render_data_base_block_v1_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_render_data_base_block_v1_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_render_data_base_block_v1_struct_definition_vtable_shim(
    &chud_widget_render_data_base_block_v1_struct_definition_legacy_vtable,
    &chud_widget_render_data_base_block_v1_struct_definition_manual_fixup);

c_tag_struct_vtable<c_chud_widget_render_data_base_block_v2_vtable> chud_widget_render_data_base_block_v2_struct_struct_vtable;

static s_tag_struct_legacy_vtable const chud_widget_render_data_struct_v1_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_widget_render_data_struct_v1_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_widget_render_data_struct_v1_vtable_shim(
    &chud_widget_render_data_struct_v1_legacy_vtable,
    &chud_widget_render_data_struct_v1_manual_fixup);

c_tag_struct_vtable<c_chud_widget_base_struct_vtable_v2> chud_widget_base_struct_v2_struct_vtable;

s_tag_reference_definition global_chud_animation_reference = { 0, 'chad', NULL };

char const * chud_state_enum_strings[] =
{
    "FLAG DELETED FROM CODE",
    "fullscreen wide",
    "fullscreen standard",
    "halfscreen",
    "quarterscreen wide",
    "quarterscreen standard",
    "texture camera available",
    "chud_state_debug_flag",
    "hs variable 1 active",
    "hs variable 2 active",
    "hs variable 3 active",
    "hs variable 4 active",
    "hs variable 5 active",
    "hs variable 6 active",
    "hs variable 7 active",
    "hs variable 8 active",
    "hs variable 9 active",
    "hs variable 10 active",
    "hs screen training active",
    "hs screen objective active",
    "hs screen chapter title active",
    "spartan",
    "elite",
    "monitor",
    "first person",
    "third person",
    "unshielded minor",
    "unshielded major",
    "unshielded critical",
    "shielded minor",
    "shielded major",
    "shielded critical",
    "shield available",
    "overshield 2",
    "overshield 3",
    "overshield 4",
    "player training available",
    "minimap enabled",
    "sensor range 10m",
    "sensor range 25m",
    "sensor range 75m",
    "sensor range 150m",
    "unarmed",
    "single wielding",
    "dual wielding",
    "support weapon",
    "in sabre",
    "motion sensor enabled",
    "motion sensor disabled",
    "binoculars enabled",
    "binoculars disabled",
    "equipment active",
    "equipment inactive",
    "equipment disabled by player traits",
    "equipment reached minimum activation energy",
    "lasing enabled",
    "lasing disabled",
    "player is firing",
    "player is talking",
    "player is broadcasting",
    "VOICE no",
    "VOICE banned",
    "VOICE radio",
    "VOICE radio brdcst",
    "VOICE open",
    "VOICE open brdcst",
    "in space",
    "airstrike enabled",
    "airstrike is offscreen",
    "ghost target available",
    "hologram target available",
    "airstrike target available",
    "target tracking available",
    "tracked target is offscreen",
    "heat is on fire",
    "heat is on betrayal penalty",
    "3d motion sensor enabled",
    "out of bounds",
    "vtol altitude locked",
    "missile locked",
    "missile tracking",
    "missile locked really close",
    "backpack weapon unavailable",
    "zoomed",
    "unzoomed",
    "zoom lvl 1",
    "zoom lvl 2",
    "zoom changing 0 to 1",
    "zoom changing 1 to 2",
    "zoom changing 1 to 0",
    "zoom changing 2 to 0",
    "sniper flava available",
    "grenades unusable",
    "<grenade> selected",
    "<grenade> unselected",
    "<grenade> pickup",
    "<grenade> empty",
    "weapon is right hand",
    "weapon is left hand",
    "weapon is backpacked",
    "crosshair normal",
    "crosshair friendly",
    "crosshair enemy",
    "crosshair enemy headshot",
    "crosshair enemy weakpoint",
    "crosshair invincible",
    "plasma track",
    "ammo loaded low",
    "ammo loaded empty",
    "ammo reserve low",
    "ammo reserve empty",
    "battery low",
    "battery empty",
    "overheating",
    "locking on available",
    "lock available",
    "lock unavailable",
    "locked on available",
    "locked on unavailable",
    "ammo pickup",
    "<skull> active",
    "<skull> is primary",
    "<skull> is secondary",
    "<skull> is custom",
    "fireteam command mode available",
    "fireteam possible action object valid",
    "fireteam pending action object valid",
    "fireteam current target object valid",
    "fireteam possible action object offscreen",
    "fireteam pending action object offscreen",
    "fireteam current target object offscreen",
    "fireteam pending directive unit valid",
    "fireteam current directive unit valid",
    "fireteam pending directive unit offscreen",
    "fireteam current directive unit offscreen",
    "campaign fireteam regroup enabled",
    "campaign fireteam slot 1 open",
    "campaign fireteam slot 2 open",
    "campaign fireteam slot 3 open",
    "campaign fireteam slot 4 open",
    "campaign fireteam slot 5 open",
    "<campaign ft member> active",
    "<campaign ft member> slot open",
    "<campaign ft member> directive given",
    "<campaign ft member> directive complete",
    "<campaign ft member> health critical",
    "<campaign ft member> dead",
    "<campaign ft member> speaking",
    "<medal> valid",
    "<progression toast> active{<achievement toast> active}",
    "<progression toast> level clear",
    "<progression toast> level steel",
    "<progression toast> level bronze",
    "<progression toast> level silver",
    "<progression toast> level gold",
    "<progression toast> level onyx",
    "<progression toast> level max",
    "<player> active",
    "<player> alive",
    "<player> is me",
    "<player> on same team/fireteam",
    "<player> is enemy",
    "<player> is talking",
    "<player> in line of sight",
    "<player> taking damage",
    "<player> is shooting",
    "<player> has been spotted",
    "<player> is being spawned on",
    "<player> offscreen",
    "watermark compass on",
    "commendation callout active",
    "commendation callout level steel",
    "commendation callout level bronze",
    "commendation callout level silver",
    "commendation callout level gold",
    "commendation callout level onyx",
    "commendation callout level max",
    "transient cookies available",
    "campaign solo",
    "campaign coop",
    "campaign survival",
    "difficulty easy",
    "difficulty normal",
    "difficulty heroic",
    "difficulty legendary",
    "campaign objective available",
    "<metagame player> active",
    "<metagame player> talking",
    "metagame p1 talking",
    "metagame p2 enabled",
    "metagame p2 talking",
    "metagame p3 enabled",
    "metagame p3 talking",
    "metagame p4 enabled",
    "metagame p4 talking",
    "transient score avail.",
    "metagame multikill avail",
    "metagame neg. score avail.",
    "metagame FFA scoring",
    "metagame team scoring",
    "<scripted object> valid",
    "<scripted object> alive",
    "<scripted object> offscreen",
    "<scripted object> taken recent body damage{<scripted object> taken recent damage}",
    "<scripted object> taken recent shield damage",
    "<scripted object> priority 0",
    "<scripted object> priority 1",
    "<scripted object> priority 2",
    "<scripted object> priority 3",
    "<scripted object> priority 4",
    "<scripted object> priority 5",
    "<scripted object> priority 6",
    "<scripted object> priority 7",
    "<scripted object> priority 8",
    "<scripted object> priority 9",
    "<scripted object> priority 10",
    "<scripted object> priority 11",
    "<scripted object> priority 12",
    "<scripted object> priority 13",
    "<scripted object> priority 14",
    "<scripted object> priority 15",
    "<scripted object> priority 16",
    "<scripted object> priority 17",
    "<scripted object> priority 18",
    "<scripted object> priority 19",
    "<scripted object> priority 20",
    "<scripted object> priority 21",
    "<scripted object> priority 22",
    "<scripted object> priority 23",
    "<scripted object> priority 24",
    "<scripted object> priority 25",
    "<scripted object> priority 26",
    "<scripted object> priority 27",
    "<scripted object> priority 28",
    "<scripted object> priority 29",
    "survival wave 0",
    "survival wave 1",
    "survival wave 2",
    "survival wave 3",
    "survival wave 4",
    "survival wave 5",
    "survival wave 6",
    "survival wave 7",
    "survival wave 8",
    "survival wave 9",
    "survival round 0",
    "survival round 1",
    "survival round 2",
    "survival round 3",
    "survival round 4",
    "survival round 5",
    "survival round 6",
    "survival round 7",
    "survival round 8",
    "survival round 9",
    "survival lives infinite",
    "survival lives 0",
    "survival lives 1",
    "survival lives 2",
    "survival lives 3",
    "survival lives 4",
    "survival lives 5",
    "survival bonus round",
    "multi ffa",
    "multi team",
    "mp sandbox",
    "mp megalo",
    "offense",
    "defense",
    "game has no teams",
    "player is special",
    "player special and defense",
    "friendly score available",
    "enemy score available",
    "variant name available",
    "variant objective available",
    "variant objective designator available",
    "talking player available",
    "arming meter available",
    "time left available",
    "friendly posession",
    "enemy posession",
    "variant custom a",
    "variant custom b",
    "variant custom c",
    "variant custom d",
    "variant custom e",
    "variant custom f",
    "round start period",
    "test enabled",
    "<megalo omni widget> available",
    "<megalo omni widget> label string available",
    "<megalo omni widget> value string available",
    "<megalo omni widget> meter available",
    "<megalo omni widget> icon available",
    "megalo progress bar available",
    "last man standing",
    "teammate attempting to spawn",
    "status ready to spawn",
    "status waiting to spawn",
    "status enemy territory",
    "status teammate damage",
    "status enemy nearby",
    "status projectiles",
    "ft member 1",
    "ft member 2",
    "ft member 3",
    "<ft member> is member 1",
    "<ft member> is member 2",
    "<ft member> is member 3",
    "<ft member> exists",
    "<ft member> alive",
    "<ft member> idle",
    "<ft member> arming",
    "<ft member> disarming",
    "<ft member> dead",
    "<ft member> buying",
    "<ft member> taking damage",
    "<ft member> shield empty",
    "budget available",
    "default crosshair",
    "active crosshair",
    "manipulation crosshair",
    "not-allowed crosshair",
    "forge screen open",
    "film playback",
    "saved film recording mode",
    "saved film normal mode",
};

s_string_list_definition chud_state_enum =
{
    "chud_state_enum", NUMBEROF(chud_state_enum_strings), chud_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 56 }
};

static char const * chud_widget_state_flags_strings[] =
{
    "Invert condition#Check if the condition is false",
};

static s_string_list_definition chud_widget_state_flags =
{
    "chud_widget_state_flags", NUMBEROF(chud_widget_state_flags_strings), chud_widget_state_flags_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 418 }
};

static char const * chud_widget_state_editor_data_type_enum_strings[] =
{
    "state",
    "AND",
    "OR",
};

static s_string_list_definition chud_widget_state_editor_data_type_enum =
{
    "chud_widget_state_editor_data_type_enum", NUMBEROF(chud_widget_state_editor_data_type_enum_strings), chud_widget_state_editor_data_type_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 517 }
};

static s_tag_reference_definition chud_widget_state_data_template_reference = { 0, 'wsdt', NULL };

char const * chud_anchor_type_enum_strings[] =
{
    "parent",
    "top left",
    "top center",
    "top right",
    "center",
    "bottom left",
    "bottom center",
    "bottom right",
    "motion sensor",
    "d-damge",
    "messaging",
    "state msg left",
    "state msg right",
    "msg bottom state",
    "msg bottom prim",
    "tracked target",
    "<tracking object>",
    "crosshair",
    "backpack weapon",
    "grenade",
    "equipment",
    "weapon target",
    "ghost reticule",
    "hologram target",
    "airstrike target",
    "<player>",
    "<scripted object>",
    "metagame bar",
    "metagame p1",
    "metagame p2",
    "metagame p3",
    "metagame p4",
    "s.b. friendly",
    "s.b. enemy",
    "territory 1",
    "territory 2",
    "territory 3",
    "territory 4",
    "territory 5",
    "state msg fireteam",
    "fireteam possible action object",
    "fireteam pending target object",
    "fireteam current target object{fireteam current target obert}",
    "fireteam pending directive unit",
    "fireteam current directive unit",
    "enemy objective object",
    "friendly objective object",
    "neutral objective object",
    "lasing target object",
    "<campaign fireteam member>",
    "top center savedfilm",
};

s_string_list_definition chud_anchor_type_enum =
{
    "chud_anchor_type_enum", NUMBEROF(chud_anchor_type_enum_strings), chud_anchor_type_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 1346 }
};

static char const * chud_widget_placement_flags_strings[] =
{
    "clamp placement to screen circle",
    "clamp placement unless splitscreen",
    "do not rotate",
};

static s_string_list_definition chud_widget_placement_flags =
{
    "chud_widget_placement_flags", NUMBEROF(chud_widget_placement_flags_strings), chud_widget_placement_flags_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 1419 }
};

static s_tag_reference_definition chud_widget_placement_data_template_reference = { 0, 'wpdt', NULL };

static char const * chud_shader_type_enum_strings[] =
{
    "really simple{simple}",
    "anti-alias",
    "meter",
    "text simple",
    "meter shield",
    "meter gradient",
    "crosshair",
    "d-dmg (don't use)",
    "solid (don't use)",
    "sensor (don't use)",
    "meter single-color",
    "navpoints",
    "medal",
    "texture cam",
    "meter chapter",
    "meter double gradient",
    "meter radial gradient",
    "distortion and blur",
    "emblem",
    "ddamage apply",
    "damage tracker (don't use)",
};

static s_string_list_definition chud_shader_type_enum =
{
    "chud_shader_type_enum", NUMBEROF(chud_shader_type_enum_strings), chud_shader_type_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 1705 }
};

static char const * chud_render_external_input_enum_strings[] =
{
    "zero",
    "one",
    "datasource data index",
    "datasource render slot",
    "impulse value",
    "debug slide 1",
    "debug slide 100",
    "hs object function 1",
    "hs object function 2",
    "hs object function 3",
    "hs object function 4",
    "scripted hs variable 1",
    "scripted hs variable 2",
    "scripted hs variable 3",
    "scripted hs variable 4",
    "scripted hs variable 5",
    "scripted hs variable 6",
    "scripted hs variable 7",
    "scripted hs variable 8",
    "scripted hs variable 9",
    "scripted hs variable 10",
    "vehicle health",
    "vehicle health percentage",
    "unshielded vitality",
    "unshielded recent damage",
    "shield amount",
    "shield amount 2",
    "shield amount 3",
    "shield amount 4",
    "shield recent damage",
    "shield recent damage 2",
    "shield recent damage 3",
    "shield recent damage 4",
    "shield percentage",
    "vehicle shield percentage",
    "vehicle boost meter",
    "vehicle boost recharge",
    "camera yaw",
    "camera pitch",
    "camera roll",
    "motion sensor range",
    "altitude(f)",
    "altitude fraction",
    "game heat{heat}",
    "out of bounds timer",
    "transient cookies",
    "total cookies",
    "weapon ammo loaded",
    "weapon ammo reserve",
    "weapon ammo pickup",
    "weapon heat",
    "weapon heat percentage",
    "weapon battery",
    "weapon pickup",
    "weapon autoaim scale",
    "weapon barrel error scale",
    "weapon barrel pinned error scale",
    "weapon autoaim target{autoaim}",
    "weapon autoaim target distance",
    "airstrike distance to target",
    "airstrike warmup time",
    "airstrike launches left",
    "airstrike launch state",
    "<grenade> selected",
    "<grenade> count",
    "<grenade> pickup",
    "weapon charge",
    "weapon reload percentage",
    "barrel recovery percentage{weapon reload timer}",
    "weapon tether percentage",
    "locking amount",
    "flava tgt. distance",
    "flava tgt. elevation",
    "equipment energy",
    "equipment energy minimum activation energy",
    "<player> distance",
    "<medal> sequence index",
    "<progression toast> current progress{<achievement toast> current progress}",
    "<progression toast> goal{<achievement toast> goal}",
    "<progression toast> sequence index{<achievement toast> sequence index}",
    "commendation callout sequence index",
    "<scripted object> health",
    "<scripted object> recent body damage{<scripted object> recent damage}",
    "<scripted object> recent shield damage",
    "<scripted object> distance#meters",
    "<scripted object> elevation#meters",
    "<scripted object> combat status",
    "<scripted object> priority onscreen sequence index",
    "<scripted object> priority offscreen sequence index",
    "license plate icon index",
    "license plate designator icon index",
    "metagame time",
    "metagame transient score",
    "metagame p1 score",
    "metagame p2 score",
    "metagame p3 score",
    "metagame p4 score",
    "<metagame player> score",
    "metagame time multiplier",
    "metagame skull/diff mult",
    "metagame total multiplier",
    "metagame neg. trans score",
    "survival mode set",
    "survival mode round",
    "survival mode wave",
    "survival mode lives",
    "survival mode enemy lives",
    "survival mode bonus round timer",
    "survival mode bonus round points",
    "enemy player kills",
    "s.b. friendly score",
    "s.b. enemy score",
    "s.b. max score",
    "arming meter frac",
    "megalo engine icon index",
    "<megalo omni widget> meter value",
    "<megalo omni widget> augmentation icon sequence index",
    "megalo progress bar meter value",
    "<campaign ft> shield",
    "campaign ft possible action obj dist#meters",
    "campaign ft pending target obj dist#meters",
    "campaign ft current target obj dist#meters",
    "mp obj ft 1 shield",
    "mp obj ft 2 shield",
    "mp obj ft 3 shield",
    "mp obj ft 1 meter",
    "mp obj ft 2 meter",
    "mp obj ft 3 meter",
    "mp obj ft 1 yaw",
    "mp obj ft 2 yaw",
    "mp obj ft 3 yaw",
    "mp obj ft 1 damage yaw",
    "mp obj ft 2 damage yaw",
    "mp obj ft 3 damage yaw",
    "<ft member> shield",
    "<ft member> meter",
    "<ft member> yaw",
    "<ft member> damage yaw",
    "budget fraction",
    "budget left",
    "s.f. total time",
    "s.f. marker time",
    "s.f. chap width",
    "s.f. buffered theta",
    "s.f. curr. pos. theta",
    "s.f. record start theta",
    "s.f. pie fraction",
    "network latency",
    "network latency quality",
    "network host quality",
    "network local quality",
};

static s_string_list_definition chud_render_external_input_enum =
{
    "chud_render_external_input_enum", NUMBEROF(chud_render_external_input_enum_strings), chud_render_external_input_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 1730 }
};

static char const * chud_render_color_output_enum_strings[] =
{
    "custom color A",
    "custom color B",
    "custom color C",
    "custom color D",
    "color animation A",
    "color animation B",
    "scoreboard friendly",
    "scoreboard enemy",
    "arming meter",
    "metagame p1 color",
    "metagame p2 color",
    "metagame p3 color",
    "metagame p4 color",
    "<metagame player> color",
    "commendation game type color",
    "commendation callout level color",
    "<scripted object> primary color",
    "<scripted object> secondary color",
    "primary background",
    "secondary background",
    "highlight",
    "flash",
    "crosshair normal",
    "crosshair enemy",
    "crosshair friendly",
    "navpt normal",
    "navpt ally",
    "navpt neutral",
    "navpt enemy",
    "navpt dead",
    "navpt laser point open",
    "navpt laser point locked",
    "navpt text",
    "msg flash self",
    "msg flash friend",
    "msg flash enemy",
    "msg flash neutral",
    "invincible shield",
    "player navpoint (firing)",
    "player navpoint (taking damage)",
    "player navpoint (speaking)",
    "player navpoint (coop spawning)",
    "custom 0",
    "custom 1",
    "custom 2",
    "neutral territory",
    "fire team triangle (close)",
    "fire team triangle (far)",
    "fire team triangle border (close)",
    "fire team triangle border (far)",
};

static s_string_list_definition chud_render_color_output_enum =
{
    "chud_render_color_output_enum", NUMBEROF(chud_render_color_output_enum_strings), chud_render_color_output_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 1910 }
};

static char const * chud_render_scalar_output_enum_strings[] =
{
    "zero",
    "one",
    "external input A",
    "external input B",
    "custom scalar A",
    "custom scalar B",
    "custom scalar C",
    "custom scalar D",
    "flash animation",
    "scalar animation B",
};

static s_string_list_definition chud_render_scalar_output_enum =
{
    "chud_render_scalar_output_enum", NUMBEROF(chud_render_scalar_output_enum_strings), chud_render_scalar_output_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 1966 }
};

static s_tag_reference_definition chud_widget_render_data_template_reference = { 0, 'wrdt', NULL };

static char const * chud_widget_animation_flags_strings[] =
{
    "play reverse",
};

static s_string_list_definition chud_widget_animation_flags =
{
    "chud_widget_animation_flags", NUMBEROF(chud_widget_animation_flags_strings), chud_widget_animation_flags_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2281 }
};

static char const * chud_widget_animation_input_type_enum_strings[] =
{
    "time",
    "extern 1",
    "extern 2",
    "zero",
};

static s_string_list_definition chud_widget_animation_input_type_enum =
{
    "chud_widget_animation_input_type_enum", NUMBEROF(chud_widget_animation_input_type_enum_strings), chud_widget_animation_input_type_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2286 }
};

static s_tag_reference_definition chud_widget_animation_data_template_reference = { 0, 'wadt', NULL };

static char const * chud_scripting_class_enum_strings[] =
{
    "undefined/use parent",
    "weapon stats",
    "crosshair",
    "shield",
    "grenades",
    "messages",
    "motion sensor",
    "chapter title",
    "cinematics",
};

static s_string_list_definition chud_scripting_class_enum =
{
    "chud_scripting_class_enum", NUMBEROF(chud_scripting_class_enum_strings), chud_scripting_class_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2370 }
};

static char const * chud_widget_base_flags_strings[] =
{
    "die on active",
    "skip input update when unreadying",
    "reset timer on input change",
    "inherit sort layer",
    "special saved film layer",
    "no curvature (and on top)",
};

static s_string_list_definition chud_widget_base_flags =
{
    "chud_widget_base_flags", NUMBEROF(chud_widget_base_flags_strings), chud_widget_base_flags_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2383 }
};

static char const * chud_widget_text_flags_strings[] =
{
    "string is a number",
    "force 2-digit number",
    "force 3-digit number",
    "kudos",
    "postfix m for meters",
    "decimal 1 digit",
    "decimal 2 digits",
    "decimal 3 digits",
    "decimal 5 digits",
    "superhuge nubmer",
    "postfix x",
    "wrap with brackets",
    "format as time",
    "format as hh-mm-ss time",
    "format as budget number",
    "kudos(negative)",
};

static s_string_list_definition chud_widget_text_flags =
{
    "chud_widget_text_flags", NUMBEROF(chud_widget_text_flags_strings), chud_widget_text_flags_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2660 }
};

static char const * chud_widget_text_font_type_enum_strings[] =
{
    "full screen hud message",
    "split screen hud message",
    "terminal",
    "body text",
    "title",
    "super large",
    "large body text",
    "english body text",
    "hud number",
    "subtitle",
    "main menu",
};

static s_string_list_definition chud_widget_text_font_type_enum =
{
    "chud_widget_text_font_type_enum", NUMBEROF(chud_widget_text_font_type_enum_strings), chud_widget_text_font_type_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2697 }
};

static char const * chud_game_state_enum_strings[] =
{
    "campaign solo",
    "campaign coop",
    "multi ffa",
    "multi team",
    "mp sandbox",
    "mp megalo",
    "film playback",
};

static s_string_list_definition chud_game_state_enum =
{
    "chud_game_state_enum", NUMBEROF(chud_game_state_enum_strings), chud_game_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3499 }
};

static char const * chud_skin_state_enum_strings[] =
{
    "spartan",
    "elite",
    "monitor",
};

static s_string_list_definition chud_skin_state_enum =
{
    "chud_skin_state_enum", NUMBEROF(chud_skin_state_enum_strings), chud_skin_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3510 }
};

static char const * chud_game_team_enum_strings[] =
{
    "offense",
    "defense",
    "doesn't apply",
    "player is special",
    "player special and defense",
    "VOICE no",
    "VOICE banned",
    "VOICE radio",
    "VOICE radio brdcst",
    "VOICE open",
    "VOICE open brdcst",
};

static s_string_list_definition chud_game_team_enum =
{
    "chud_game_team_enum", NUMBEROF(chud_game_team_enum_strings), chud_game_team_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3517 }
};

static char const * chud_window_state_enum_strings[] =
{
    "720p fullscreen",
    "720p halfscreen",
    "480p fullscreen",
    "480i fullscreen",
    "720p quarterscreen",
    "480 halfscreen",
    "480p quarterscreen",
    "480i quarterscreen",
};

static s_string_list_definition chud_window_state_enum =
{
    "chud_window_state_enum", NUMBEROF(chud_window_state_enum_strings), chud_window_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3532 }
};

static char const * chud_game_engine_state_enum_strings[] =
{
    "friendly score available",
    "enemy score available",
    "variant name available",
    "talking player available",
    "arming meter available",
    "time left available",
    "friendly posession",
    "enemy posession",
    "variant custom a",
    "variant custom b",
    "variant custom c",
    "variant custom d",
    "variant custom e",
    "variant custom f",
    "round start period",
    "test enabled",
};

static s_string_list_definition chud_game_engine_state_enum =
{
    "chud_game_engine_state_enum", NUMBEROF(chud_game_engine_state_enum_strings), chud_game_engine_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3544 }
};

static char const * chud_misc_state_enum_strings[] =
{
    "texture cam available",
    "sniper flava available",
    "saved film recording mode",
    "saved film normal mode",
    "player training available",
    "campaign objective available",
    "user placed waypoint available",
    "fireteam command mode available",
    "minimap enabled",
};

static s_string_list_definition chud_misc_state_enum =
{
    "chud_misc_state_enum", NUMBEROF(chud_misc_state_enum_strings), chud_misc_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3565 }
};

static char const * chud_mp_objective_state_enum_strings[] =
{
    "fireteam leader",
    "fireteam non leader",
    "fireteam 1 member",
    "fireteam 2 member",
    "fireteam 3 member",
    "fireteam 1 regroup",
    "fireteam 1 defend_guns",
    "fireteam 1 defend_core",
    "fireteam 1 attack_guns",
    "fireteam 1 attack_core",
    "fireteam 1 hold_bfg",
    "fireteam 1 hold_bfg_2",
    "fireteam 1 hold_bfg_3",
    "fireteam 2 regroup",
    "fireteam 2 defend_guns",
    "fireteam 2 defend_core",
    "fireteam 2 attack_guns",
    "fireteam 2 attack_core",
    "fireteam 2 hold_bfg",
    "fireteam 2 hold_bfg_2",
    "fireteam 2 hold_bfg_3",
    "fireteam 3 regroup",
    "fireteam 3 defend_guns",
    "fireteam 3 defend_core",
    "fireteam 3 attack_guns",
    "fireteam 3 attack_core",
    "fireteam 3 hold_bfg",
    "fireteam 3 hold_bfg_2",
    "fireteam 3 hold_bfg_3",
    "fireteam tier 0",
    "fireteam tier 1",
    "fireteam tier 2",
};

static s_string_list_definition chud_mp_objective_state_enum =
{
    "chud_mp_objective_state_enum", NUMBEROF(chud_mp_objective_state_enum_strings), chud_mp_objective_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3579 }
};

static char const * chud_mp_objective_fireteam_member_state_enum_strings[] =
{
    "ft member 1",
    "ft member 1 alive",
    "ft member 1 idle",
    "ft member 1 arming",
    "ft member 1 disarming",
    "ft member 1 dead",
    "ft member 1 buying",
    "ft member 1 obj guns arming",
    "ft member 1 obj guns disarming",
    "ft member 1 obj dish arming",
    "ft member 1 obj dish disarming",
    "ft member 1 obj core arming",
    "ft member 1 obj core disarming",
    "ft member 1 taking damage",
    "ft member 2",
    "ft member 2 alive",
    "ft member 2 idle",
    "ft member 2 arming",
    "ft member 2 disarming",
    "ft member 2 dead",
    "ft member 2 buying",
    "ft member 2 obj guns arming",
    "ft member 2 obj guns disarming",
    "ft member 2 obj dish arming",
    "ft member 2 obj dish disarming",
    "ft member 2 obj core arming",
    "ft member 2 obj core disarming",
    "ft member 2 taking damage",
};

static s_string_list_definition chud_mp_objective_fireteam_member_state_enum =
{
    "chud_mp_objective_fireteam_member_state_enum", NUMBEROF(chud_mp_objective_fireteam_member_state_enum_strings), chud_mp_objective_fireteam_member_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3615 }
};

static char const * chud_mp_objective_fireteam_member_3_state_enum_strings[] =
{
    "ft member 3",
    "ft member 3 alive",
    "ft member 3 idle",
    "ft member 3 arming",
    "ft member 3 disarming",
    "ft member 3 dead",
    "ft member 3 buying",
    "ft member 3 obj guns arming",
    "ft member 3 obj guns disarming",
    "ft member 3 obj dish arming",
    "ft member 3 obj dish disarming",
    "ft member 3 obj core arming",
    "ft member 3 obj core disarming",
    "ft member 3 taking damage",
    "<ft member> is member 1",
    "<ft member> is member 2",
    "<ft member> is member 3",
    "<ft member> exists",
    "<ft member> alive",
    "<ft member> idle",
    "<ft member> arming",
    "<ft member> disarming",
    "<ft member> dead",
    "<ft member> buying",
    "<ft member> taking damage",
};

static s_string_list_definition chud_mp_objective_fireteam_member_3_state_enum =
{
    "chud_mp_objective_fireteam_member_3_state_enum", NUMBEROF(chud_mp_objective_fireteam_member_3_state_enum_strings), chud_mp_objective_fireteam_member_3_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3647 }
};

static char const * chud_mp_objective_objectives_state_enum_strings[] =
{
    "friendly objective 1 safe",
    "friendly objective 1 arming",
    "friendly objective 1 armed",
    "friendly objective 1 disarming",
    "friendly objective 1 destroyed",
    "friendly objective 2 safe",
    "friendly objective 2 arming",
    "friendly objective 2 armed",
    "friendly objective 2 disarming",
    "friendly objective 2 destroyed",
    "neutral objective 1 neutral",
    "neutral objective 1 controlled",
    "neutral objective 1 lost",
    "neutral objective 2 neutral",
    "neutral objective 2 controlled",
    "neutral objective 2 lost",
    "neutral objective 3 neutral",
    "neutral objective 3 controlled",
    "neutral objective 3 lost",
    "enemy objective 1 safe",
    "enemy objective 1 arming",
    "enemy objective 1 armed",
    "enemy objective 1 disarming",
    "enemy objective 1 destroyed",
    "enemy objective 2 safe",
    "enemy objective 2 arming",
    "enemy objective 2 armed",
    "enemy objective 2 disarming",
    "enemy objective 2 destroyed",
};

static s_string_list_definition chud_mp_objective_objectives_state_enum =
{
    "chud_mp_objective_objectives_state_enum", NUMBEROF(chud_mp_objective_objectives_state_enum_strings), chud_mp_objective_objectives_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3677 }
};

static char const * chud_mp_objective_objectives_state_2_enum_strings[] =
{
    "neutral objective 1 capturing",
    "neutral objective 1 losing",
    "neutral objective 1 contesting",
    "neutral objective 2 capturing",
    "neutral objective 2 losing",
    "neutral objective 2 contesting",
    "neutral objective 3 capturing",
    "neutral objective 3 losing",
    "neutral objective 3 contesting",
};

static s_string_list_definition chud_mp_objective_objectives_state_2_enum =
{
    "chud_mp_objective_objectives_state_2_enum", NUMBEROF(chud_mp_objective_objectives_state_2_enum_strings), chud_mp_objective_objectives_state_2_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3716 }
};

static char const * chud_sandbox_state_enum_strings[] =
{
    "default crosshair",
    "active crosshair",
    "manipulation crosshair",
    "not-allowed crosshair",
    "budget available",
};

static s_string_list_definition chud_sandbox_state_enum =
{
    "chud_sandbox_state_enum", NUMBEROF(chud_sandbox_state_enum_strings), chud_sandbox_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3731 }
};

static char const * chud_datasource_metagame_player_state_enum_strings[] =
{
    "<metagame player> active",
    "<metagame player> talking",
};

static s_string_list_definition chud_datasource_metagame_player_state_enum =
{
    "chud_datasource_metagame_player_state_enum", NUMBEROF(chud_datasource_metagame_player_state_enum_strings), chud_datasource_metagame_player_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3740 }
};

static char const * chud_hindsight_state_enum_strings[] =
{
    "sensor range 10m",
    "sensor range 25m",
    "sensor range 75m",
    "sensor range 150m",
    "unused",
    "metagame p1 talking",
    "metagame p2 enabled",
    "metagame p2 talking",
    "metagame p3 enabled",
    "metagame p3 talking",
    "metagame p4 enabled",
    "metagame p4 talking",
    "transient score avail.",
    "metagame multikill avail",
    "metagame neg. score avail.",
};

static s_string_list_definition chud_hindsight_state_enum =
{
    "chud_hindsight_state_enum", NUMBEROF(chud_hindsight_state_enum_strings), chud_hindsight_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3746 }
};

static char const * chud_skull_state_enum_strings[] =
{
    "primary iron",
    "primary black eye",
    "primary tough luck",
    "primary catch",
    "primary fog",
    "primary famine",
    "primary thunderstorm",
    "primary tilt",
    "primary mythic",
    "secondary assassin",
    "secondary blind",
    "secondary superman",
    "secondary grunt birthday party",
    "secondary IWHBYD",
};

static s_string_list_definition chud_skull_state_enum =
{
    "chud_skull_state_enum", NUMBEROF(chud_skull_state_enum_strings), chud_skull_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3765 }
};

static char const * chud_unit_impulse_state_enum_strings[] =
{
    "<grenade> pickup",
    "zoom 0 to 1",
    "zoom 1 to 2",
    "zoom 1 to 0",
    "zoom 2 to 0",
};

static s_string_list_definition chud_unit_impulse_state_enum =
{
    "chud_unit_impulse_state_enum", NUMBEROF(chud_unit_impulse_state_enum_strings), chud_unit_impulse_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3783 }
};

static char const * chud_unit_zoom_state_enum_strings[] =
{
    "unzoomed",
    "zoom lvl 1",
    "zoom lvl 2",
};

static s_string_list_definition chud_unit_zoom_state_enum =
{
    "chud_unit_zoom_state_enum", NUMBEROF(chud_unit_zoom_state_enum_strings), chud_unit_zoom_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3792 }
};

static char const * chud_unit_armed_state_enum_strings[] =
{
    "unarmed",
    "single wielding",
    "dual wielding",
    "support weapon",
};

static s_string_list_definition chud_unit_armed_state_enum =
{
    "chud_unit_armed_state_enum", NUMBEROF(chud_unit_armed_state_enum_strings), chud_unit_armed_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3799 }
};

static char const * chud_unit_misc_state_enum_strings[] =
{
    "motion sensor enabled",
    "motion sensor disabled",
    "<grenade> selected",
    "<grenade> unselected",
    "binoculars enabled",
    "binoculars disabled",
    "first person",
    "third person",
    "player is talking",
    "player is broadcasting",
    "overshield 2",
    "overshield 3",
    "overshield 4",
    "shield available",
    "equipment active",
    "equipment inactive",
    "lasing enabled",
    "lasing disabled",
};

static s_string_list_definition chud_unit_misc_state_enum =
{
    "chud_unit_misc_state_enum", NUMBEROF(chud_unit_misc_state_enum_strings), chud_unit_misc_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3807 }
};

static char const * chud_weapon_impulse_state_enum_strings[] =
{
    "ammo used",
    "ammo pickup",
    "ammo threshold",
};

static s_string_list_definition chud_weapon_impulse_state_enum =
{
    "chud_weapon_impulse_state_enum", NUMBEROF(chud_weapon_impulse_state_enum_strings), chud_weapon_impulse_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3829 }
};

static char const * chud_weapon_armed_state_enum_strings[] =
{
    "right hand",
    "left hand",
    "backpack",
    "hidden",
};

static s_string_list_definition chud_weapon_armed_state_enum =
{
    "chud_weapon_armed_state_enum", NUMBEROF(chud_weapon_armed_state_enum_strings), chud_weapon_armed_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3836 }
};

static char const * chud_weapon_crosshair_state_enum_strings[] =
{
    "normal",
    "friendly",
    "enemy",
    "enemy headshot",
    "enemy weakpoint",
    "invincible",
    "lock available",
    "plasma track",
    "lock unavailable",
};

static s_string_list_definition chud_weapon_crosshair_state_enum =
{
    "chud_weapon_crosshair_state_enum", NUMBEROF(chud_weapon_crosshair_state_enum_strings), chud_weapon_crosshair_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3844 }
};

static char const * chud_weapon_misc_state_enum_strings[] =
{
    "locking on available",
    "locked on available",
    "locked on unavailable",
};

static s_string_list_definition chud_weapon_misc_state_enum =
{
    "chud_weapon_misc_state_enum", NUMBEROF(chud_weapon_misc_state_enum_strings), chud_weapon_misc_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3857 }
};

static char const * chud_flash_non_weapon_state_enum_strings[] =
{
    "unshielded minor",
    "unshielded major",
    "unshielded critical",
    "shielded minor",
    "shielded major",
    "shielded critical",
    "<grenade> empty",
    "ft member 1 shield empty",
    "ft member 2 shield empty",
    "ft member 3 shield empty",
    "<ft member> shield empty",
};

static s_string_list_definition chud_flash_non_weapon_state_enum =
{
    "chud_flash_non_weapon_state_enum", NUMBEROF(chud_flash_non_weapon_state_enum_strings), chud_flash_non_weapon_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3864 }
};

static char const * chud_flash_weapon_state_enum_strings[] =
{
    "ammo loaded low",
    "ammo loaded empty",
    "ammo reserve low",
    "ammo reserve empty",
    "battery low",
    "battery empty",
    "overheating",
};

static s_string_list_definition chud_flash_weapon_state_enum =
{
    "chud_flash_weapon_state_enum", NUMBEROF(chud_flash_weapon_state_enum_strings), chud_flash_weapon_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3879 }
};

static char const * chud_misc_hidden_state_enum_strings[] =
{
    "zoomed",
    "grenades unusable",
    "backpack weapon unavailable",
};

static s_string_list_definition chud_misc_hidden_state_enum =
{
    "chud_misc_hidden_state_enum", NUMBEROF(chud_misc_hidden_state_enum_strings), chud_misc_hidden_state_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3890 }
};

static char const * chud_widget_base_layer_enum_strings[] =
{
    "background",
    "flashes",
    "parent",
    "middle",
    "child",
    "foreground",
    "inherited",
    "saved film",
};

static s_string_list_definition chud_widget_base_layer_enum =
{
    "chud_widget_base_layer_enum", NUMBEROF(chud_widget_base_layer_enum_strings), chud_widget_base_layer_enum_strings,
    NULL, NULL, { "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 4080 }
};

extern s_string_list_definition chud_curvature_res_flags;

extern s_string_list_definition render_blend_mode;

static s_tag_field const chud_widget_state_data_block_v1_struct_definition_fields[] =
{
    { _field_explanation, "Global", "", NULL },
    { static_cast<e_tag_field>(13), "game state", &chud_game_state_enum, NULL },
    { _field_word_flags, "skin state", &chud_skin_state_enum, NULL },
    { _field_word_flags, "game team", &chud_game_team_enum, NULL },
    { _field_word_flags, "window state", &chud_window_state_enum, NULL },
    { _field_word_flags, "game engine state", &chud_game_engine_state_enum, NULL },
    { static_cast<e_tag_field>(13), "misc state", &chud_misc_state_enum, NULL },
    { _field_word_flags, "sandbox state", &chud_sandbox_state_enum, NULL },
    { _field_word_flags, "<metagame player> state", &chud_datasource_metagame_player_state_enum, NULL },
    { _field_word_flags, "hindsight state", &chud_hindsight_state_enum, NULL },
    { _field_word_flags, "skull state", &chud_skull_state_enum, NULL },
    { static_cast<e_tag_field>(13), "mp objective state", &chud_mp_objective_state_enum, NULL },
    { static_cast<e_tag_field>(13), "mp objective ft member state", &chud_mp_objective_fireteam_member_state_enum, NULL },
    { static_cast<e_tag_field>(13), "mp objective ft member 3 state", &chud_mp_objective_fireteam_member_3_state_enum, NULL },
    { static_cast<e_tag_field>(13), "mp objective objectives state", &chud_mp_objective_objectives_state_enum, NULL },
    { static_cast<e_tag_field>(13), "mp objective objectives state 2", &chud_mp_objective_objectives_state_2_enum, NULL },
    { _field_explanation, "Unit", "", NULL },
    { _field_word_flags, "unit impulse state", &chud_unit_impulse_state_enum, NULL },
    { _field_word_flags, "unit zoom state", &chud_unit_zoom_state_enum, NULL },
    { static_cast<e_tag_field>(13), "unit misc state", &chud_unit_misc_state_enum, NULL },
    { _field_word_flags, "unit armed state", &chud_unit_armed_state_enum, NULL },
    { _field_pad, "pad", reinterpret_cast<void const *>(2), NULL },
    { _field_explanation, "Weapon", "", NULL },
    { _field_word_flags, "weapon impulse state", &chud_weapon_impulse_state_enum, NULL },
    { _field_word_flags, "weapon armed state", &chud_weapon_armed_state_enum, NULL },
    { _field_word_flags, "weapon crosshair state", &chud_weapon_crosshair_state_enum, NULL },
    { _field_word_flags, "weapon misc state", &chud_weapon_misc_state_enum, NULL },
    { _field_explanation, "Flash", "", NULL },
    { _field_word_flags, "non weapon flash", &chud_flash_non_weapon_state_enum, NULL },
    { _field_word_flags, "weapon flash", &chud_flash_weapon_state_enum, NULL },
    { _field_explanation, "Misc", "if any flags in the hidden state resolve to true\nthen the widget stays active but becomes hidden", NULL },
    { _field_word_flags, "hidden state", &chud_misc_hidden_state_enum, NULL },
    { _field_pad, "BYERUMMY", reinterpret_cast<void const *>(2), NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_state_data_block_v1_struct_definition =
{
    "chud_widget_state_data_block_v1", "chud_widget_state_data_block_v1",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 3977,
    { { 0xF835F4AA, 0xD93B4BAB, 0xA8039E9B, 0x03946C07 } },
    chud_widget_state_data_block_v1_struct_definition_fields, sizeof(struct s_chud_widget_state_data_v1), "sizeof(struct s_chud_widget_state_data_v1)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_state_data_block_v1_struct_definition_vtable_shim
};

static s_tag_block_definition chud_widget_state_data_block_v1 =
{
    "chud_widget_state_data_block_v1", "chud_widget_state_data_block_v1",
    1, "1", &chud_widget_state_data_block_v1_struct_definition
};

static s_tag_field const chud_widget_render_data_base_block_v2_struct_fields[] =
{
    { _field_custom, NULL, NULL, reinterpret_cast<void const *>('creb') },
    { _field_explanation, "Render Data", "Shader type selects type of chud shader to render with\nExternal Inputs are how widgets get game values.\nCustom values are a palette of values to optionally supply as outputs\nOutput values are what actually pipes into the shader.  you can output\nexternal or custom values\nscissor rect defines the clip region of the box", NULL },
    { _field_enum, "shader type^", &chud_shader_type_enum, NULL },
    { _field_pad, "XJZPOOP", reinterpret_cast<void const *>(2), NULL },
    { _field_explanation, "Custom Colors", "", NULL },
    { static_cast<e_tag_field>(19), "custom color A", NULL, NULL },
    { static_cast<e_tag_field>(19), "custom color B", NULL, NULL },
    { static_cast<e_tag_field>(19), "custom color C", NULL, NULL },
    { static_cast<e_tag_field>(19), "custom color D", NULL, NULL },
    { _field_explanation, "Custom Scalars", "", NULL },
    { _field_real, "custom scalar A", NULL, NULL },
    { _field_real, "custom scalar B", NULL, NULL },
    { _field_real, "custom scalar C", NULL, NULL },
    { _field_real, "custom scalar D", NULL, NULL },
    { _field_explanation, "Color Outputs", "", NULL },
    { _field_enum, "color output A", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output B", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output C", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output D", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output E", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output F", &chud_render_color_output_enum, NULL },
    { _field_explanation, "Scalar Outputs", "", NULL },
    { _field_enum, "scalar output A", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output B", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output C", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output D", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output E", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output F", &chud_render_scalar_output_enum, NULL },
    { static_cast<e_tag_field>(17), "scissor rect", NULL, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_render_data_base_block_v2_struct =
{
    "chud_widget_render_data_base_block_v2_struct", "chud_widget_render_data_base_block_v2_struct",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 4179,
    { { 0x69B19853, 0xA5AC455B, 0x92A829EF, 0xB47941BA } },
    chud_widget_render_data_base_block_v2_struct_fields, sizeof(struct s_chud_widget_render_data_base_v2), "sizeof(struct s_chud_widget_render_data_base_v2)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_render_data_base_block_v2_struct_struct_vtable
};

static s_tag_block_definition chud_widget_render_data_base_block_v2 =
{
    "chud_widget_render_data_base_block_v2", "chud_widget_render_data_base_block_v2",
    1, "1", &chud_widget_render_data_base_block_v2_struct
};

static s_tag_field const chud_widget_state_or_block_struct_definition_fields[] =
{
    { _field_byte_flags, "flags", &chud_widget_state_flags, NULL },
    { _field_pad, "VKLJALFNE", reinterpret_cast<void const *>(3), NULL },
    { _field_long_enum, "condition^", &chud_state_enum, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_state_or_block_struct_definition =
{
    "chud_widget_state_or_block", "chud_widget_state_or_block",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 458,
    { { 0x4AA6F349, 0xC24647AA, 0x86616251, 0x831BF6C3 } },
    chud_widget_state_or_block_struct_definition_fields, sizeof(s_chud_widget_state_or), "sizeof(s_chud_widget_state_or)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_state_or_block_struct_definition_vtable_shim
};

static s_tag_block_definition chud_widget_state_or_block =
{
    "chud_widget_state_or_block", "chud_widget_state_or_block",
    10, "k_maximum_chud_widget_state_ors", &chud_widget_state_or_block_struct_definition
};

static s_tag_field const chud_widget_state_and_block_struct_definition_fields[] =
{
    { _field_block, "OR", &chud_widget_state_or_block, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_state_and_block_struct_definition =
{
    "chud_widget_state_and_block", "chud_widget_state_and_block",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 509,
    { { 0xA2958491, 0xDCFC44E4, 0xAC9E8F61, 0x7EB8D970 } },
    chud_widget_state_and_block_struct_definition_fields, sizeof(s_chud_widget_state_and), "sizeof(s_chud_widget_state_and)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_state_and_block_struct_definition_vtable_shim
};

static s_tag_block_definition chud_widget_state_and_block =
{
    "chud_widget_state_and_block", "chud_widget_state_and_block",
    10, "k_maximum_chud_widget_state_ands", &chud_widget_state_and_block_struct_definition
};

extern s_tag_block_definition chud_widget_state_editor_block;

static s_tag_field const chud_widget_state_editor_block_struct_definition_fields[] =
{
    { static_cast<e_tag_field>(13), "flags", &chud_widget_state_flags, NULL },
    { _field_long_enum, "type", &chud_widget_state_editor_data_type_enum, NULL },
    { _field_long_enum, "condition", &chud_state_enum, NULL },
    { static_cast<e_tag_field>(46), "parent", &chud_widget_state_editor_block, NULL },
    { static_cast<e_tag_field>(46), "first child", &chud_widget_state_editor_block, NULL },
    { static_cast<e_tag_field>(46), "next sibling", &chud_widget_state_editor_block, NULL },
    { _field_pad, "XJZPOOP", reinterpret_cast<void const *>(2), NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_state_editor_block_struct_definition =
{
    "chud_widget_state_editor_block", "chud_widget_state_editor_block",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 544,
    { { 0x045440D7, 0x4E284273, 0xA0A9928B, 0xB4E74DF5 } },
    chud_widget_state_editor_block_struct_definition_fields, sizeof(s_chud_widget_state_expression_element), "sizeof(s_chud_widget_state_expression_element)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_state_editor_block_struct_definition_vtable_shim
};

s_tag_block_definition chud_widget_state_editor_block =
{
    "chud_widget_state_editor_block", "chud_widget_state_editor_block",
    4068, "k_maximum_chud_widget_state_editor_elements", &chud_widget_state_editor_block_struct_definition
};

static s_tag_field const chud_widget_state_data_base_block_struct_fields[] =
{
    { _field_custom, NULL, NULL, reinterpret_cast<void const *>('cseb') },
    { _field_block, "Active State", &chud_widget_state_and_block, NULL },
    { _field_block, "Flash State", &chud_widget_state_and_block, NULL },
    { _field_block, "Hidden State", &chud_widget_state_and_block, NULL },
    { static_cast<e_tag_field>(46), "Active State Editor Root!", &chud_widget_state_editor_block, NULL },
    { static_cast<e_tag_field>(46), "Flash State Editor Root!", &chud_widget_state_editor_block, NULL },
    { static_cast<e_tag_field>(46), "Hidden State Editor Root!", &chud_widget_state_editor_block, NULL },
    { _field_pad, "XJZPOOP", reinterpret_cast<void const *>(2), NULL },
    { _field_block, "State Editor Data!", &chud_widget_state_editor_block, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_state_data_base_block_struct =
{
    "chud_widget_state_data_base_block_struct", "chud_widget_state_data_base_block_struct",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 1278,
    { { 0xF9C498C0, 0x5F044E4B, 0xA6CEC60F, 0x8F75FFBE } },
    chud_widget_state_data_base_block_struct_fields, sizeof(struct s_chud_widget_state_data_base), "sizeof(struct s_chud_widget_state_data_base)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_state_data_base_block_struct_struct_vtable
};

static s_tag_block_definition chud_widget_state_data_base_block =
{
    "chud_widget_state_data_base_block", "chud_widget_state_data_base_block",
    1, "1", &chud_widget_state_data_base_block_struct
};

static s_tag_field const chud_widget_state_data_struct_fields[] =
{
    { _field_tag_reference, "state data template|00FF00", &chud_widget_state_data_template_reference, NULL },
    { _field_block, "state data|00FF00", &chud_widget_state_data_base_block, reinterpret_cast<void const *>('slap') },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_state_data_struct =
{
    "chud_widget_state_data_struct", "chud_widget_state_data_struct",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 1320,
    { { 0xC399B870, 0xD8CE4536, 0x8B2BE2EF, 0x63CD658F } },
    chud_widget_state_data_struct_fields, sizeof(struct s_chud_widget_state_data), "sizeof(struct s_chud_widget_state_data)",
    0, 'wsds', NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_state_data_struct_vtable_shim
};

static s_tag_field const chud_widget_placement_data_base_block_struct_definition_fields[] =
{
    { _field_byte_flags, "window state", &chud_curvature_res_flags, NULL },
    { _field_char_enum, "anchor type^", &chud_anchor_type_enum, NULL },
    { _field_byte_flags, "anchor flags", &chud_widget_placement_flags, NULL },
    { _field_pad, "DSFKSLVJ", reinterpret_cast<void const *>(1), NULL },
    { static_cast<e_tag_field>(22), "widget origin", NULL, NULL },
    { static_cast<e_tag_field>(22), "origin offset", NULL, NULL },
    { static_cast<e_tag_field>(22), "widget scale", NULL, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_placement_data_base_block_struct_definition =
{
    "chud_widget_placement_data_base_block", "chud_widget_placement_data_base_block",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 1449,
    { { 0x46DF1012, 0xE89642C2, 0x87B81DA3, 0x467CD4AD } },
    chud_widget_placement_data_base_block_struct_definition_fields, sizeof(struct s_chud_widget_placement_data_base), "sizeof(struct s_chud_widget_placement_data_base)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_placement_data_base_block_struct_definition_vtable_shim
};

static s_tag_block_definition chud_widget_placement_data_base_block =
{
    "chud_widget_placement_data_base_block", "chud_widget_placement_data_base_block",
    5, "k_chud_window_state_count", &chud_widget_placement_data_base_block_struct_definition
};

static s_tag_field const chud_widget_placement_data_struct_fields[] =
{
    { _field_tag_reference, "placement data template", &chud_widget_placement_data_template_reference, NULL },
    { _field_block, "placement data", &chud_widget_placement_data_base_block, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_placement_data_struct =
{
    "chud_widget_placement_data_struct", "chud_widget_placement_data_struct",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 1530,
    { { 0x259EC3A6, 0xD1824827, 0x8EAF1CFC, 0xC2D4A4A6 } },
    chud_widget_placement_data_struct_fields, sizeof(s_chud_widget_placement_data), "sizeof(s_chud_widget_placement_data)",
    0, 'wpdb', NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_placement_data_struct_vtable_shim
};

static s_tag_field const chud_widget_animation_block_struct_fields[] =
{
    { _field_byte_flags, "flags", &chud_widget_animation_flags, NULL },
    { _field_char_enum, "input type", &chud_widget_animation_input_type_enum, NULL },
    { _field_pad, "DLKJESHRN", reinterpret_cast<void const *>(2), NULL },
    { _field_tag_reference, "animation", &global_chud_animation_reference, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_animation_block_struct =
{
    "chud_widget_animation_block_struct", "chud_widget_animation_block_struct",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2294,
    { { 0x2B858790, 0xB95A47AF, 0xB34604D3, 0xB3BBB9F3 } },
    chud_widget_animation_block_struct_fields, sizeof(struct s_chud_widget_animation_block), "sizeof(struct s_chud_widget_animation_block)",
    0, 'cwab', NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_animation_block_struct_vtable_shim
};

static s_tag_field const chud_widget_animation_data_base_block_struct_definition_fields[] =
{
    { _field_explanation, "initializing", "", NULL },
    { _field_struct, "initializing", &chud_widget_animation_block_struct, NULL },
    { _field_explanation, "active", "", NULL },
    { _field_struct, "active", &chud_widget_animation_block_struct, NULL },
    { _field_explanation, "flashing", "", NULL },
    { _field_struct, "flashing", &chud_widget_animation_block_struct, NULL },
    { _field_explanation, "readying", "", NULL },
    { _field_struct, "readying", &chud_widget_animation_block_struct, NULL },
    { _field_explanation, "unreadying", "", NULL },
    { _field_struct, "unreadying", &chud_widget_animation_block_struct, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_animation_data_base_block_struct_definition =
{
    "chud_widget_animation_data_base_block", "chud_widget_animation_data_base_block",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2307,
    { { 0x9EAA2CDA, 0xDDAC44D7, 0x93981FE0, 0x138D087E } },
    chud_widget_animation_data_base_block_struct_definition_fields, sizeof(struct s_chud_widget_animation_data_base), "sizeof(struct s_chud_widget_animation_data_base)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_animation_data_base_block_struct_definition_vtable_shim
};

static s_tag_block_definition chud_widget_animation_data_base_block =
{
    "chud_widget_animation_data_base_block", "chud_widget_animation_data_base_block",
    2, "2", &chud_widget_animation_data_base_block_struct_definition
};

static s_tag_field const chud_widget_animation_data_struct_fields[] =
{
    { _field_tag_reference, "animation data template", &chud_widget_animation_data_template_reference, NULL },
    { _field_block, "animation data", &chud_widget_animation_data_base_block, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_animation_data_struct =
{
    "chud_widget_animation_data_struct", "chud_widget_animation_data_struct",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2344,
    { { 0x8F871CA8, 0x88EE4636, 0x9337A4AC, 0x62228BC4 } },
    chud_widget_animation_data_struct_fields, sizeof(s_chud_widget_animation_data), "sizeof(s_chud_widget_animation_data)",
    0, 'wadb', NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_animation_data_struct_vtable_shim
};

static s_tag_field const chud_widget_render_data_base_block_struct_fields[] =
{
    { _field_custom, NULL, NULL, reinterpret_cast<void const *>('creb') },
    { _field_explanation, "Render Data", "Shader type selects type of chud shader to render with\nExternal Inputs are how widgets get game values.\nCustom values are a palette of values to optionally supply as outputs\nOutput values are what actually pipes into the shader.  you can output\nexternal or custom values\nscissor rect defines the clip region of the box", NULL },
    { _field_char_enum, "shader type^", &chud_shader_type_enum, NULL },
    { _field_pad, "VJSLUE", reinterpret_cast<void const *>(3), NULL },
    { _field_explanation, "Custom Colors", "", NULL },
    { static_cast<e_tag_field>(32), "custom color A", NULL, NULL },
    { static_cast<e_tag_field>(32), "custom color B", NULL, NULL },
    { static_cast<e_tag_field>(32), "custom color C", NULL, NULL },
    { static_cast<e_tag_field>(32), "custom color D", NULL, NULL },
    { _field_explanation, "Custom Scalars", "", NULL },
    { _field_real, "custom scalar A", NULL, NULL },
    { _field_real, "custom scalar B", NULL, NULL },
    { _field_real, "custom scalar C", NULL, NULL },
    { _field_real, "custom scalar D", NULL, NULL },
    { _field_explanation, "Color Outputs", "", NULL },
    { _field_enum, "color output A", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output B", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output C", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output D", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output E", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output F", &chud_render_color_output_enum, NULL },
    { _field_explanation, "Scalar Outputs", "", NULL },
    { _field_enum, "scalar output A", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output B", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output C", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output D", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output E", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output F", &chud_render_scalar_output_enum, NULL },
    { static_cast<e_tag_field>(17), "scissor rect", NULL, NULL },
    { _field_enum, "alpha blend mode", &render_blend_mode, NULL },
    { _field_pad, "VMOWELA", reinterpret_cast<void const *>(2), NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_render_data_base_block_struct =
{
    "chud_widget_render_data_base_block_struct", "chud_widget_render_data_base_block_struct",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2108,
    { { 0xEE34E107, 0x162F4EE4, 0xB004A1AD, 0xE36D9459 } },
    chud_widget_render_data_base_block_struct_fields, sizeof(struct s_chud_widget_render_data_base), "sizeof(struct s_chud_widget_render_data_base)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_render_data_base_block_struct_struct_vtable
};

static s_tag_block_definition chud_widget_render_data_base_block =
{
    "chud_widget_render_data_base_block", "chud_widget_render_data_base_block",
    1, "1", &chud_widget_render_data_base_block_struct
};

static s_tag_field const chud_widget_render_data_struct_fields[] =
{
    { _field_tag_reference, "render data template", &chud_widget_render_data_template_reference, NULL },
    { _field_block, "render data", &chud_widget_render_data_base_block, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_render_data_struct =
{
    "chud_widget_render_data_struct", "chud_widget_render_data_struct",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2255,
    { { 0x8E1D81A7, 0xAC1146C3, 0x886EDAC7, 0xB65E2B07 } },
    chud_widget_render_data_struct_fields, sizeof(s_chud_widget_render_data), "sizeof(s_chud_widget_render_data)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_render_data_struct_struct_vtable
};

static s_tag_field const chud_widget_base_struct_fields[] =
{
    { _field_string_id, "artist name^", NULL, NULL },
    { _field_char_enum, "scripting class", &chud_scripting_class_enum, NULL },
    { _field_char_integer, "postprocessed intermediate list index*!", NULL, NULL },
    { _field_byte_flags, "base flags", &chud_widget_base_flags, NULL },
    { _field_char_integer, "sort layer{new sort layer}", NULL, NULL },
    { _field_enum, "external input A", &chud_render_external_input_enum, NULL },
    { _field_enum, "external input B", &chud_render_external_input_enum, NULL },
    { _field_struct, "state data|00FF00", &chud_widget_state_data_struct, NULL },
    { _field_struct, "placement data|0000FF", &chud_widget_placement_data_struct, NULL },
    { _field_struct, "animation data|0000FF", &chud_widget_animation_data_struct, NULL },
    { _field_struct, "render data", &chud_widget_render_data_struct, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_base_struct =
{
    "chud_widget_base_struct", "chud_widget_base_struct",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2560,
    { { 0xC49FAADE, 0x5A934759, 0xA11891CD, 0x928F09B3 } },
    chud_widget_base_struct_fields, sizeof(struct s_chud_widget_base), "sizeof(struct s_chud_widget_base)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_base_struct_struct_vtable
};

static s_tag_field const chud_widget_text_block_v1_struct_definition_fields[] =
{
    { _field_struct, "base", &chud_widget_base_struct, NULL },
    { _field_word_flags, "flags", &chud_widget_text_flags, NULL },
    { _field_enum, "font type", &chud_widget_text_font_type_enum, NULL },
    { _field_string_id, "input string", NULL, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_text_block_v1_struct_definition =
{
    "chud_widget_text_block_v1", "chud_widget_text_block_v1",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 2768,
    { { 0xD5245524, 0x48904D19, 0x955891F4, 0xED3A7CD5 } },
    chud_widget_text_block_v1_struct_definition_fields, sizeof(struct s_chud_widget_text), "sizeof(struct s_chud_widget_text)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_text_block_v1_struct_definition_vtable_shim
};

static s_tag_block_definition chud_widget_text_block_v1 =
{
    "chud_widget_text_block_v1", "chud_widget_text_block_v1",
    32, "32", &chud_widget_text_block_v1_struct_definition
};

static s_tag_field const chud_widget_render_data_base_block_v1_struct_definition_fields[] =
{
    { _field_explanation, "Render Data", "Shader type selects type of chud shader to render with\nExternal Inputs are how widgets get game values.\nCustom values are a palette of values to optionally supply as outputs\nOutput values are what actually pipes into the shader.  you can output\nexternal or custom values\nscissor rect defines the clip region of the box", NULL },
    { _field_custom, NULL, NULL, reinterpret_cast<void const *>('creb') },
    { _field_enum, "shader type^", &chud_shader_type_enum, NULL },
    { _field_pad, "XJZPOOP", reinterpret_cast<void const *>(2), NULL },
    { _field_explanation, "External Inputs", "", NULL },
    { _field_enum, "external input A", &chud_render_external_input_enum, NULL },
    { _field_enum, "external input B", &chud_render_external_input_enum, NULL },
    { _field_explanation, "Custom Colors", "", NULL },
    { static_cast<e_tag_field>(19), "custom color A", NULL, NULL },
    { static_cast<e_tag_field>(19), "custom color B", NULL, NULL },
    { static_cast<e_tag_field>(19), "custom color C", NULL, NULL },
    { static_cast<e_tag_field>(19), "custom color D", NULL, NULL },
    { _field_explanation, "Custom Scalars", "", NULL },
    { _field_real, "custom scalar A", NULL, NULL },
    { _field_real, "custom scalar B", NULL, NULL },
    { _field_real, "custom scalar C", NULL, NULL },
    { _field_real, "custom scalar D", NULL, NULL },
    { _field_explanation, "Color Outputs", "", NULL },
    { _field_enum, "color output A", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output B", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output C", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output D", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output E", &chud_render_color_output_enum, NULL },
    { _field_enum, "color output F", &chud_render_color_output_enum, NULL },
    { _field_explanation, "Scalar Outputs", "", NULL },
    { _field_enum, "scalar output A", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output B", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output C", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output D", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output E", &chud_render_scalar_output_enum, NULL },
    { _field_enum, "scalar output F", &chud_render_scalar_output_enum, NULL },
    { static_cast<e_tag_field>(17), "scissor rect", NULL, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_render_data_base_block_v1_struct_definition =
{
    "chud_widget_render_data_base_block_v1", "chud_widget_render_data_base_block_v1",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 4119,
    { { 0x6B0C4008, 0x2B5C42E7, 0x854D15EB, 0x2601FDF2 } },
    chud_widget_render_data_base_block_v1_struct_definition_fields, sizeof(struct s_chud_widget_render_data_base_v1), "sizeof(struct s_chud_widget_render_data_base_v1)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_render_data_base_block_v1_struct_definition_vtable_shim
};

static s_tag_block_definition chud_widget_render_data_base_block_v1 =
{
    "chud_widget_render_data_base_block_v1", "chud_widget_render_data_base_block_v1",
    1, "1", &chud_widget_render_data_base_block_v1_struct_definition
};

static s_tag_field const chud_widget_render_data_struct_v1_fields[] =
{
    { _field_tag_reference, "render data template", &chud_widget_render_data_template_reference, NULL },
    { _field_block, "render data", &chud_widget_render_data_base_block_v1, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_render_data_struct_v1 =
{
    "chud_widget_render_data_struct_v1", "chud_widget_render_data_struct_v1",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 4233,
    { { 0x6B6A21EA, 0xB6994D73, 0x9CA8226A, 0x5FE30C1D } },
    chud_widget_render_data_struct_v1_fields, sizeof(s_chud_widget_render_data), "sizeof(s_chud_widget_render_data)",
    0, 'wrds', NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_render_data_struct_v1_vtable_shim
};

static s_tag_field const chud_widget_base_struct_v2_fields[] =
{
    { _field_string_id, "artist name^", NULL, NULL },
    { _field_char_enum, "scripting class", &chud_scripting_class_enum, NULL },
    { _field_char_integer, "postprocessed intermediate list index*!", NULL, NULL },
    { _field_byte_flags, "base flags", &chud_widget_base_flags, NULL },
    { _field_char_integer, "sort layer{new sort layer}", NULL, NULL },
    { _field_string_id, "datasource name", NULL, NULL },
    { _field_struct, "state data|00FF00", &chud_widget_state_data_struct, NULL },
    { _field_struct, "placement data|0000FF", &chud_widget_placement_data_struct, NULL },
    { _field_struct, "animation data|0000FF", &chud_widget_animation_data_struct, NULL },
    { _field_struct, "render data", &chud_widget_render_data_struct_v1, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_base_struct_v2 =
{
    "chud_widget_base_struct_v2", "chud_widget_base_struct_v2",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 4241,
    { { 0xFD37A28B, 0x642E4562, 0x8FA8C3AE, 0x242134BD } },
    chud_widget_base_struct_v2_fields, sizeof(struct s_chud_widget_base_v2), "sizeof(struct s_chud_widget_base_v2)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_base_struct_v2_struct_vtable
};

static s_tag_field const chud_widget_animation_data_base_block_v1_struct_definition_fields[] =
{
    { _field_explanation, "initializing", "", NULL },
    { _field_struct, "initializing", &chud_widget_animation_block_struct, NULL },
    { _field_explanation, "active", "", NULL },
    { _field_struct, "active", &chud_widget_animation_block_struct, NULL },
    { _field_explanation, "flashing", "", NULL },
    { _field_struct, "flashing", &chud_widget_animation_block_struct, NULL },
    { _field_explanation, "readying", "", NULL },
    { _field_struct, "readying", &chud_widget_animation_block_struct, NULL },
    { _field_explanation, "unreadying", "", NULL },
    { _field_struct, "unreadying", &chud_widget_animation_block_struct, NULL },
    { _field_explanation, "impulse", "", NULL },
    { _field_struct, "impulse", &chud_widget_animation_block_struct, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_animation_data_base_block_v1_struct_definition =
{
    "chud_widget_animation_data_base_block_v1", "chud_widget_animation_data_base_block_v1",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 4061,
    { { 0x14CA715E, 0xBB264BB5, 0x96EC1FCA, 0x16E96BC6 } },
    chud_widget_animation_data_base_block_v1_struct_definition_fields, sizeof(struct s_chud_widget_animation_data_v1), "sizeof(struct s_chud_widget_animation_data_v1)",
    0, NONE, NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_animation_data_base_block_v1_struct_definition_vtable_shim
};

static s_tag_block_definition chud_widget_animation_data_base_block_v1 =
{
    "chud_widget_animation_data_base_block_v1", "chud_widget_animation_data_base_block_v1",
    2, "2", &chud_widget_animation_data_base_block_v1_struct_definition
};

static s_tag_field const chud_widget_base_struct_v1_fields[] =
{
    { _field_string_id, "artist name^", NULL, NULL },
    { _field_char_enum, "scripting class", &chud_scripting_class_enum, NULL },
    { _field_char_integer, "postprocessed intermediate list index*!", NULL, NULL },
    { _field_byte_flags, "base flags", &chud_widget_base_flags, NULL },
    { _field_char_enum, "sort layer", &chud_widget_base_layer_enum, NULL },
    { _field_string_id, "datasource name", NULL, NULL },
    { _field_block, "state data", &chud_widget_state_data_block_v1, reinterpret_cast<void const *>('slap') },
    { _field_block, "placement data", &chud_widget_placement_data_base_block, NULL },
    { _field_block, "animation data", &chud_widget_animation_data_base_block_v1, NULL },
    { _field_block, "render data", &chud_widget_render_data_base_block_v1, NULL },
    { _field_terminator }
};

static s_tag_struct_definition chud_widget_base_struct_v1 =
{
    "chud_widget_base_struct_v1", "chud_widget_base_struct_v1",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_definitions.cpp", 4092,
    { { 0x92C89298, 0x4215479E, 0xA60D017D, 0x05C91503 } },
    chud_widget_base_struct_v1_fields, sizeof(struct s_chud_widget_base_v1), "sizeof(struct s_chud_widget_base_v1)",
    0, 'cwbs', NONE, NULL, 0, NULL, 0, NULL, false, &chud_widget_base_struct_v1_vtable_shim
};

/* ---------- public code */

char * format_chud_widget_state_or(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    csstrnzcpy(buffer, "", buffer_size);
    return format_chud_widget_state_or_internal(block, element_index, buffer, buffer_size);
}

char * format_chud_widget_state_and(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    csstrnzcpy(buffer, "", buffer_size);
    return format_chud_widget_state_and_internal(block, element_index, buffer, buffer_size);
}

char * format_chud_widget_state_expression_element(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    return format_chud_widget_state_expression_element_internal(block, element_index, buffer, buffer_size);
}

char * format_chud_widget_state_expression_element_internal(s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    return buffer;
}

s_tag_struct_definition * c_chud_widget_state_data_base_block_vtable::get_fixup_source_definition_proc(void)
{
    return chud_widget_state_data_block_v1.struct_definition;
}

s_tag_struct_definition * c_chud_widget_render_data_base_block_vtable::get_fixup_source_definition_proc(void)
{
    return chud_widget_render_data_base_block_v2.struct_definition;
}

s_tag_struct_definition * c_chud_widget_text_block_vtable::get_fixup_source_definition_proc(void)
{
    return chud_widget_text_block_v1.struct_definition;
}

s_tag_struct_definition * c_chud_widget_render_data_base_block_v2_vtable::get_fixup_source_definition_proc(void)
{
    return chud_widget_render_data_base_block_v1.struct_definition;
}

s_tag_struct_definition * c_chud_widget_render_data_struct_vtable::get_fixup_source_definition_proc(void)
{
    return &chud_widget_render_data_struct_v1;
}

s_tag_struct_definition * c_chud_widget_base_struct_vtable::get_fixup_source_definition_proc(void)
{
    return &chud_widget_base_struct_v2;
}

s_tag_struct_definition * c_chud_widget_base_struct_vtable_v2::get_fixup_source_definition_proc(void)
{
    return &chud_widget_base_struct_v1;
}

char * format_chud_widget_state_or_internal(s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    s_chud_widget_state_or * state = static_cast<s_chud_widget_state_or *>(tag_block_get_element_with_size(block, element_index, sizeof(s_chud_widget_state_or)));
    if (state->condition >= 0 && state->condition < static_cast<long>(NUMBEROF(chud_state_enum_strings)))
    {
        if (state->flags.test(_chud_widget_state_invert_condition_bit))
            csnzappendf(buffer, buffer_size, "NOT ");
        c_tag_field_name_splitter field_name(chud_state_enum_strings[state->condition]);
        csnzappendf(buffer, buffer_size, "%s", field_name.get_field_name().get_elements());
    }
    return buffer;
}

char * format_chud_widget_state_and_internal(s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    s_chud_widget_state_and * state = static_cast<s_chud_widget_state_and *>(tag_block_get_element_with_size(block, element_index, sizeof(s_chud_widget_state_and)));
    csnzappendf(buffer, buffer_size, "(");
    for (long i = 0; i < state->or_states.count; ++i)
    {
        format_chud_widget_state_or_internal(&state->or_states, i, buffer, buffer_size);
        if (i + 1 < state->or_states.count)
            csnzappendf(buffer, buffer_size, " OR ");
    }
    csnzappendf(buffer, buffer_size, ")");
    return buffer;
}

bool c_chud_widget_state_data_base_block_vtable::postprocess_proc(long tag_index, void * address, bool new_tag)
{
    bool result = true;
    if (!new_tag)
    {
        s_chud_widget_state_data_base * state_data = static_cast<s_chud_widget_state_data_base *>(address);
        tag_block_delete_all_elements(&state_data->state_editor_data);
    }
    return result;
}

#define FIXUP_CHUD_WIDGET_STATES(old_flags, new_block, ...) \
    { \
        long state_index = tag_block_add_element(&(new_block)); \
        s_chud_widget_state_and * and_state = static_cast<s_chud_widget_state_and *>(tag_block_get_element_with_size(&(new_block), state_index, sizeof(s_chud_widget_state_and))); \
        s_chud_widget_state_bit_mapping conversions[] = { __VA_ARGS__ }; \
        for (long bit_index = 0; bit_index < NUMBEROF(conversions); ++bit_index) \
            fixup_state_bit((old_flags), conversions[bit_index].bit, conversions[bit_index].condition, and_state); \
        if (and_state->or_states.count == 0) \
            tag_block_delete_element(&(new_block), state_index); \
    }

bool c_chud_widget_state_data_base_block_vtable::fixup_old_struct_proc(
    s_chud_widget_state_data_v1 * old_state_data, s_chud_widget_state_data_base * new_state_data)
{
    bool result = true;

    FIXUP_CHUD_WIDGET_STATES(old_state_data->game_state, new_state_data->active_state,
        { 0, 178 }, // campaign solo
        { 1, 179 }, // campaign coop
        { 2, 263 }, // multi ffa
        { 3, 264 }, // multi team
        { 4, 265 }, // mp sandbox
        { 5, 266 }, // mp megalo
        { 6, 325 }); // film playback

    FIXUP_CHUD_WIDGET_STATES(old_state_data->skin_state, new_state_data->active_state,
        { 0, 21 }, // spartan
        { 1, 22 }, // elite
        { 2, 23 }); // monitor

    FIXUP_CHUD_WIDGET_STATES(old_state_data->game_team, new_state_data->active_state,
        { 0, 267 }, // offense
        { 1, 268 }, // defense
        { 2, 269 }, // doesn't apply -> game has no teams
        { 3, 270 }, // player is special
        { 4, 271 }, // player special and defense
        { 5, 60 }, // VOICE no
        { 6, 61 }, // VOICE banned
        { 7, 62 }, // VOICE radio
        { 8, 63 }, // VOICE radio brdcst
        { 9, 64 }, // VOICE open
        { 10, 65 }); // VOICE open brdcst

    FIXUP_CHUD_WIDGET_STATES(old_state_data->window_state, new_state_data->active_state,
        { 0, 1 }, // 720p fullscreen -> fullscreen wide
        { 1, 3 }, // 720p halfscreen -> halfscreen
        { 2, 1 }, // 480p fullscreen -> fullscreen wide
        { 3, 2 }, // 480i fullscreen -> fullscreen standard
        { 4, 4 }, // 720p quarterscreen -> quarterscreen wide
        { 5, 3 }, // 480 halfscreen -> halfscreen
        { 6, 4 }, // 480p quarterscreen -> quarterscreen wide
        { 7, 5 }); // 480i quarterscreen -> quarterscreen standard

    FIXUP_CHUD_WIDGET_STATES(old_state_data->game_engine_state, new_state_data->active_state,
        { 0, 272 }, // friendly score available
        { 1, 273 }, // enemy score available
        { 2, 274 }, // variant name available
        { 3, 277 }, // talking player available
        { 4, 278 }, // arming meter available
        { 5, 279 }, // time left available
        { 6, 280 }, // friendly posession
        { 7, 281 }, // enemy posession
        { 8, 282 }, // variant custom a
        { 9, 283 }, // variant custom b
        { 10, 284 }, // variant custom c
        { 11, 285 }, // variant custom d
        { 12, 286 }, // variant custom e
        { 13, 287 }, // variant custom f
        { 14, 288 }, // round start period
        { 15, 289 }); // test enabled

    FIXUP_CHUD_WIDGET_STATES(old_state_data->misc_state, new_state_data->active_state,
        { 0, 6 }, // texture cam available -> texture camera available
        { 1, 91 }, // sniper flava available
        { 2, 326 }, // saved film recording mode
        { 3, 327 }, // saved film normal mode
        { 4, 36 }, // player training available
        { 5, 185 }, // campaign objective available
        { 6, NONE }, // user placed waypoint available -> removed
        { 7, 124 }, // fireteam command mode available
        { 8, 37 }); // minimap enabled

    FIXUP_CHUD_WIDGET_STATES(old_state_data->sandbox_state, new_state_data->active_state,
        { 0, 320 }, // default crosshair
        { 1, 321 }, // active crosshair
        { 2, 322 }, // manipulation crosshair
        { 3, 323 }, // not-allowed crosshair
        { 4, 319 }); // budget available

    FIXUP_CHUD_WIDGET_STATES(old_state_data->metagame_player_state, new_state_data->active_state,
        { 0, 186 }, // <metagame player> active
        { 1, 187 }); // <metagame player> talking

    FIXUP_CHUD_WIDGET_STATES(old_state_data->hindsight_state, new_state_data->active_state,
        { 0, 38 }, // sensor range 10m
        { 1, 39 }, // sensor range 25m
        { 2, 40 }, // sensor range 75m
        { 3, 41 }); // sensor range 150m

    FIXUP_CHUD_WIDGET_STATES(old_state_data->hindsight_state, new_state_data->active_state,
        { 5, 188 }, // metagame p1 talking
        { 6, 189 }, // metagame p2 enabled
        { 7, 190 }, // metagame p2 talking
        { 8, 191 }, // metagame p3 enabled
        { 9, 192 }, // metagame p3 talking
        { 10, 193 }, // metagame p4 enabled
        { 11, 194 }, // metagame p4 talking
        { 12, 195 }, // transient score avail.
        { 13, 196 }, // metagame multikill avail
        { 14, 197 }); // metagame neg. score avail.

    FIXUP_CHUD_WIDGET_STATES(old_state_data->mp_objective_fireteam_member_3_state, new_state_data->active_state,
        { 14, 307 }, // <ft member> is member 1
        { 15, 308 }, // <ft member> is member 2
        { 16, 309 }, // <ft member> is member 3
        { 17, 310 }, // <ft member> exists
        { 18, 311 }, // <ft member> alive
        { 19, 312 }, // <ft member> idle
        { 20, 313 }, // <ft member> arming
        { 21, 314 }, // <ft member> disarming
        { 22, 315 }, // <ft member> dead
        { 23, 316 }, // <ft member> buying
        { 24, 317 }); // <ft member> taking damage

    FIXUP_CHUD_WIDGET_STATES(old_state_data->unit_impulse_state, new_state_data->active_state,
        { 0, 95 }, // <grenade> pickup
        { 1, 87 }, // zoom 0 to 1 -> zoom changing 0 to 1
        { 2, 88 }, // zoom 1 to 2 -> zoom changing 1 to 2
        { 3, 89 }, // zoom 1 to 0 -> zoom changing 1 to 0
        { 4, 90 }); // zoom 2 to 0 -> zoom changing 2 to 0

    FIXUP_CHUD_WIDGET_STATES(old_state_data->unit_zoom_state, new_state_data->active_state,
        { 0, 84 }, // unzoomed
        { 1, 85 }, // zoom lvl 1
        { 2, 86 }); // zoom lvl 2

    FIXUP_CHUD_WIDGET_STATES(old_state_data->unit_misc_state, new_state_data->active_state,
        { 0, 47 }, // motion sensor enabled
        { 1, 48 }, // motion sensor disabled
        { 2, 93 }, // <grenade> selected
        { 3, 94 }, // <grenade> unselected
        { 4, 49 }, // binoculars enabled
        { 5, 50 }, // binoculars disabled
        { 6, 24 }, // first person
        { 7, 25 }, // third person
        { 8, 58 }, // player is talking
        { 9, 59 }, // player is broadcasting
        { 10, 33 }, // overshield 2
        { 11, 34 }, // overshield 3
        { 12, 35 }, // overshield 4
        { 13, 32 }, // shield available
        { 14, 51 }, // equipment active
        { 15, 52 }, // equipment inactive
        { 16, 55 }, // lasing enabled
        { 17, 56 }); // lasing disabled

    FIXUP_CHUD_WIDGET_STATES(old_state_data->unit_armed_state, new_state_data->active_state,
        { 0, 42 }, // unarmed
        { 1, 43 }, // single wielding
        { 2, 44 }, // dual wielding
        { 3, 45 }); // support weapon

    FIXUP_CHUD_WIDGET_STATES(old_state_data->weapon_impulse_state, new_state_data->active_state,
        { 1, 119 }); // ammo pickup

    FIXUP_CHUD_WIDGET_STATES(old_state_data->weapon_armed_state, new_state_data->active_state,
        { 0, 97 }, // right hand -> weapon is right hand
        { 1, 98 }, // left hand -> weapon is left hand
        { 2, 99 }); // backpack -> weapon is backpacked

    FIXUP_CHUD_WIDGET_STATES(old_state_data->weapon_crosshair_state, new_state_data->active_state,
        { 0, 100 }, // normal -> crosshair normal
        { 1, 101 }, // friendly -> crosshair friendly
        { 2, 102 }, // enemy -> crosshair enemy
        { 3, 103 }, // enemy headshot -> crosshair enemy headshot
        { 4, 104 }, // enemy weakpoint -> crosshair enemy weakpoint
        { 5, 105 }, // invincible -> crosshair invincible
        { 6, 117 }, // lock available -> locked on available
        { 7, 106 }, // plasma track
        { 8, 118 }); // lock unavailable -> locked on unavailable

    FIXUP_CHUD_WIDGET_STATES(old_state_data->weapon_misc_state, new_state_data->active_state,
        { 0, 114 }, // locking on available
        { 1, 115 }, // locked on available -> lock available
        { 2, 116 }); // locked on unavailable -> lock unavailable

    FIXUP_CHUD_WIDGET_STATES(old_state_data->non_weapon_flash, new_state_data->flash_state,
        { 0, 26 }, // unshielded minor
        { 1, 27 }, // unshielded major
        { 2, 28 }, // unshielded critical
        { 3, 29 }, // shielded minor
        { 4, 30 }, // shielded major
        { 5, 31 }, // shielded critical
        { 6, 96 }, // <grenade> empty
        { 10, 318 }); // <ft member> shield empty

    FIXUP_CHUD_WIDGET_STATES(old_state_data->weapon_flash, new_state_data->flash_state,
        { 0, 107 }, // ammo loaded low
        { 1, 108 }, // ammo loaded empty
        { 2, 109 }, // ammo reserve low
        { 3, 110 }, // ammo reserve empty
        { 4, 111 }, // battery low
        { 5, 112 }, // battery empty
        { 6, 113 }); // overheating

    FIXUP_CHUD_WIDGET_STATES(old_state_data->hidden_state, new_state_data->hidden_state,
        { 0, 83 }, // zoomed
        { 1, 92 }, // grenades unusable
        { 2, 82 }); // backpack weapon unavailable

    return result;
}

#undef FIXUP_CHUD_WIDGET_STATES

void c_chud_widget_state_data_base_block_vtable::fixup_state_bit(long state_flags, long bit, long condition, s_chud_widget_state_and * state)
{
    if ((state_flags & (1 << bit)) && condition != NONE)
    {
        long state_index = tag_block_add_element(&state->or_states);
        s_chud_widget_state_or * or_state = static_cast<s_chud_widget_state_or *>(tag_block_get_element_with_size(&state->or_states, state_index, sizeof(s_chud_widget_state_or)));
        or_state->flags.clear();
        or_state->condition = condition;
    }
}

bool c_chud_widget_render_data_base_block_vtable::on_new_proc(void * address)
{
    s_chud_widget_render_data_base * render_data = static_cast<s_chud_widget_render_data_base *>(address);
    render_data->alpha_blend_mode = static_cast<e_alpha_blend_mode>(3);
    return true;
}

bool c_chud_widget_render_data_base_block_vtable::fixup_old_struct_proc(
    s_chud_widget_render_data_base_v2 * old_data, s_chud_widget_render_data_base * new_data)
{
    bool result = true;
    for (long i = 0; i < NUMBEROF(new_data->custom_colors); ++i)
        pixel32_to_real_argb_color(old_data->custom_colors[i], &new_data->custom_colors[i]);
    for (long i = 0; i < NUMBEROF(new_data->custom_scalars); ++i)
        new_data->custom_scalars[i] = old_data->custom_scalars[i];
    for (long i = 0; i < NUMBEROF(new_data->color_outputs); ++i)
        new_data->color_outputs[i] = old_data->color_outputs[i];
    for (long i = 0; i < NUMBEROF(new_data->scalar_outputs); ++i)
        new_data->scalar_outputs[i] = old_data->scalar_outputs[i];
    new_data->shader_type = static_cast<e_chud_shader_type>(old_data->shader_type);
    new_data->scissor_rect = old_data->scissor_rect;
    new_data->alpha_blend_mode = static_cast<e_alpha_blend_mode>(3);
    return result;
}

bool c_chud_widget_render_data_base_block_v2_vtable::fixup_old_struct_proc(
    s_chud_widget_render_data_base_v1 * old_data, s_chud_widget_render_data_base_v2 * new_data)
{
    bool result = true;
    new_data->shader_type = old_data->shader_type;
    new_data->scissor_rect = old_data->scissor_rect;
    for (long i = 0; i < 4; ++i)
        new_data->custom_colors[i] = old_data->custom_colors[i];
    for (long i = 0; i < 4; ++i)
        new_data->custom_scalars[i] = old_data->custom_scalars[i];
    for (long i = 0; i < 6; ++i)
        new_data->color_outputs[i] = old_data->color_outputs[i];
    for (long i = 0; i < 6; ++i)
        new_data->scalar_outputs[i] = old_data->scalar_outputs[i];
    return result;
}

bool c_chud_widget_state_data_base_block_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source_buffer, s_tag_struct_definition const * source_definition,
    c_basic_buffer<void> & destination_buffer, s_tag_struct_definition const * destination_definition,
    c_tag_allocator * allocator, bool can_dispose_source)
{
    s_chud_widget_state_data_v1 * old_state_data = source_buffer.checked_cast();
    s_chud_widget_state_data_base * new_state_data = destination_buffer.checked_cast();
    return fixup_old_struct_proc(old_state_data, new_state_data);
}

bool c_chud_widget_render_data_base_block_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source_buffer, s_tag_struct_definition const * source_definition,
    c_basic_buffer<void> & destination_buffer, s_tag_struct_definition const * destination_definition,
    c_tag_allocator * allocator, bool can_dispose_source)
{
    s_chud_widget_render_data_base_v2 * chud_widget_render_data_base_v2 = source_buffer.checked_cast();
    s_chud_widget_render_data_base * chud_widget_render_data_base_v3 = destination_buffer.checked_cast();
    return fixup_old_struct_proc(chud_widget_render_data_base_v2, chud_widget_render_data_base_v3);
}

bool c_chud_widget_render_data_base_block_v2_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source_buffer, s_tag_struct_definition const * source_definition,
    c_basic_buffer<void> & destination_buffer, s_tag_struct_definition const * destination_definition,
    c_tag_allocator * allocator, bool can_dispose_source)
{
    s_chud_widget_render_data_base_v1 * chud_widget_render_data_base_v1 = source_buffer.checked_cast();
    s_chud_widget_render_data_base_v2 * chud_widget_render_data_base_v2 = destination_buffer.checked_cast();
    return fixup_old_struct_proc(chud_widget_render_data_base_v1, chud_widget_render_data_base_v2);
}

bool c_chud_widget_text_block_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source_buffer, s_tag_struct_definition const * source_definition,
    c_basic_buffer<void> & destination_buffer, s_tag_struct_definition const * destination_definition,
    c_tag_allocator * allocator, bool can_dispose_source)
{
    s_chud_widget_text * old_text = source_buffer.checked_cast();
    s_chud_widget_text * new_text = destination_buffer.checked_cast();
    tag_struct_copy(old_text, &chud_widget_base_struct, new_text, &chud_widget_base_struct);
    new_text->flags = old_text->flags;
    new_text->input_string = old_text->input_string;
    new_text->font_type = convert_font_type(old_text->font_type);
    return true;
}

e_font_id c_chud_widget_text_block_vtable::convert_font_type(short font_type)
{
    e_font_id result = static_cast<e_font_id>(NONE);
    switch (font_type)
    {
    case 0: result = static_cast<e_font_id>(6); break;
    case 1: result = static_cast<e_font_id>(5); break;
    case 2: result = static_cast<e_font_id>(0); break;
    case 3: result = static_cast<e_font_id>(1); break;
    case 4: result = static_cast<e_font_id>(2); break;
    case 5: result = static_cast<e_font_id>(3); break;
    case 6: result = static_cast<e_font_id>(4); break;
    case 7: result = static_cast<e_font_id>(7); break;
    case 8: result = static_cast<e_font_id>(8); break;
    case 9: result = static_cast<e_font_id>(9); break;
    case 10: result = static_cast<e_font_id>(10); break;
    default: halt_tag_debug_untracked_jul_11_2011(2811, "unreachable"); break;
    }
    return result;
}

bool c_chud_widget_render_data_struct_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source_buffer, s_tag_struct_definition const * source_definition,
    c_basic_buffer<void> & destination_buffer, s_tag_struct_definition const * destination_definition,
    c_tag_allocator * allocator, bool can_dispose_source)
{
    bool result = true;
    s_chud_widget_render_data * chud_widget_render_data_v1 = source_buffer.checked_cast();
    s_chud_widget_render_data * chud_widget_render_data_v2 = destination_buffer.checked_cast();
    tag_reference_copy(&chud_widget_render_data_v1->render_data_template, &chud_widget_render_data_v1->render_data_template);
    if (chud_widget_render_data_v1->render_data.count > 0)
    {
        s_chud_widget_render_data_base_v1 * old_data = static_cast<s_chud_widget_render_data_base_v1 *>(tag_block_get_element_with_size(&chud_widget_render_data_v1->render_data, 0, sizeof(s_chud_widget_render_data_base_v1)));
        assert_tag_debug_untracked_jul_11_2011(2194, chud_widget_render_data_v2->render_data.count==0);
        if (tag_block_add_element(&chud_widget_render_data_v2->render_data) != NONE)
        {
            s_chud_widget_render_data_base_v2 chud_widget_render_data_base_v2;
            s_chud_widget_render_data_base * chud_widget_render_data_base_v3 = static_cast<s_chud_widget_render_data_base *>(tag_block_get_element_with_size(&chud_widget_render_data_v2->render_data, 0, sizeof(s_chud_widget_render_data_base)));
            c_chud_widget_render_data_base_block_v2_vtable::fixup_old_struct_proc(old_data, &chud_widget_render_data_base_v2);
            c_chud_widget_render_data_base_block_vtable::fixup_old_struct_proc(&chud_widget_render_data_base_v2, chud_widget_render_data_base_v3);
        }
    }
    return result;
}

template<long k_count>
void chud_animation_interpolate_reals(float const * a, float const * b, float t, float * result)
{
    for (long i = 0; i < k_count; ++i)
        scalars_interpolate(a[i], b[i], t, &result[i]);
}

void s_chud_keyframe_position::lerp(real_point3d const * a, real_point3d const * b, float t, real_point3d * result)
{
    chud_animation_interpolate_reals<3>(a->n, b->n, t, result->n);
}

void s_chud_keyframe_position::initialize_result(real_point3d * result)
{
    set_real_point3d(result, 0.0f, 0.0f, 0.0f);
}

void s_chud_keyframe_rotation::lerp(euler_angles3d const * a, euler_angles3d const * b, float t, euler_angles3d * result)
{
    chud_animation_interpolate_reals<3>(a->n, b->n, t, result->n);
}

void s_chud_keyframe_rotation::initialize_result(euler_angles3d * result)
{
    set_real_point3d(reinterpret_cast<real_point3d *>(result), 0.0f, 0.0f, 0.0f);
}

void s_chud_keyframe_scale::lerp(vector2d const * a, vector2d const * b, float t, vector2d * result)
{
    chud_animation_interpolate_reals<2>(a->n, b->n, t, result->n);
}

void s_chud_keyframe_scale::initialize_result(vector2d * result)
{
    set_real_vector2d(result, 1.0f, 1.0f);
}

void s_chud_keyframe_color::lerp(short const * a, short const * b, float t, argb_color * result)
{
    chud_animation_interpolate_reals<4>(reinterpret_cast<float const *>(global_real_argb_yellow), reinterpret_cast<float const *>(global_real_argb_cyan), t, reinterpret_cast<float *>(result));
}

void s_chud_keyframe_color::initialize_result(argb_color * result)
{
    *result = *global_real_argb_white;
}

void s_chud_keyframe_scalar::lerp(float const * a, float const * b, float t, float * result)
{
    chud_animation_interpolate_reals<1>(a, b, t, result);
}

void s_chud_keyframe_scalar::initialize_result(float * result)
{
    *result = 1.0f;
}

void s_chud_keyframe_scalar_zero::lerp(float const * a, float const * b, float t, float * result)
{
    chud_animation_interpolate_reals<1>(a, b, t, result);
}

void s_chud_keyframe_scalar_zero::initialize_result(float * result)
{
    *result = 0.0f;
}

void s_chud_keyframe_texture::lerp(vector4d const * a, vector4d const * b, float t, vector4d * result)
{
    chud_animation_interpolate_reals<4>(a->n, b->n, t, result->n);
}

void s_chud_keyframe_texture::initialize_result(vector4d * result)
{
    set_real_vector4d(result, 1.0f, 1.0f, 0.0f, 0.0f);
}

bool chud_color_animation_new_proc(void * element)
{
    s_chud_animation * animation = static_cast<s_chud_animation *>(element);
    c_function_definition * color_function = &animation->color_function;
    c_function_definition_editor function_editor(color_function);
    function_editor.set_color_graph_type(c_function_definition::_color_graph_two_colors);
    function_editor.set_function_type(c_function_definition::_function_type_constant);
    function_editor.calc_default_values();
    function_editor.set_color(0, 0x00000000);
    function_editor.set_color(1, 0x0000FF00);
    function_editor.set_color(2, 0x00FF0000);
    function_editor.set_color(3, 0xFFFFFFFF);
    return true;
}

bool postprocess_chud_widget_placement_data_base_block(long tag_index, void * element, bool for_editor)
{
    if (!for_editor)
    {
        s_chud_widget_placement_data_base * placement = static_cast<s_chud_widget_placement_data_base *>(element);
        if (placement->widget_scale.i == 0.0f)
        {
            placement->widget_scale.i = 1.0f;
        }
        if (placement->widget_scale.j == 0.0f)
        {
            placement->widget_scale.j = 1.0f;
        }
        placement->widget_origin.x = 0.5f * (placement->widget_origin.x + 1.0f);
        placement->widget_origin.y = 0.5f * (placement->widget_origin.y + 1.0f);
    }
    return true;
}

bool postprocess_chud_animation_definition_block(long tag_index, void * element, bool for_editor)
{
    if (!for_editor)
    {
        s_chud_animation_definition * definition = static_cast<s_chud_animation_definition *>(element);
        float maximum_duration = 0.0f;

        for (e_chud_animation_type type = _chud_animation_position; type < k_chud_animation_type_count; type++)
        {
            if (definition->animations[type].count > 0)
            {
                s_chud_animation * animation = static_cast<s_chud_animation *>(
                    tag_block_get_element_with_size(&definition->animations[type], 0, sizeof(s_chud_animation)));
                long block_size = s_chud_animation_definition::get_type_block_size(type);
                float last_time = 0.0f;
                if (animation->keyframe_block.count == 0)
                {
                    tag_block_add_element(&animation->keyframe_block);
                    tag_block_add_element(&animation->keyframe_block);
                    s_chud_keyframe_base * first_keyframe = static_cast<s_chud_keyframe_base *>(
                        tag_block_get_element_with_size(&animation->keyframe_block, 0, block_size));
                    s_chud_keyframe_base * second_keyframe = static_cast<s_chud_keyframe_base *>(
                        tag_block_get_element_with_size(&animation->keyframe_block, 1, block_size));
                    first_keyframe->time_offset_msec = 0.0f;
                    second_keyframe->time_offset_msec = 1000.0f;
                }
                else if (animation->keyframe_block.count == 1)
                {
                    tag_block_add_element(&animation->keyframe_block);
                    s_chud_keyframe_base * first_keyframe = static_cast<s_chud_keyframe_base *>(
                        tag_block_get_element_with_size(&animation->keyframe_block, 0, block_size));
                    s_chud_keyframe_base * second_keyframe = static_cast<s_chud_keyframe_base *>(
                        tag_block_get_element_with_size(&animation->keyframe_block, 1, block_size));
                    memcpy(second_keyframe, first_keyframe, block_size);
                    second_keyframe->time_offset_msec += 10.0f;
                }

                for (long keyframe_index = 0; keyframe_index < animation->keyframe_block.count; ++keyframe_index)
                {
                    s_chud_keyframe_base * keyframe = static_cast<s_chud_keyframe_base *>(
                        tag_block_get_element_with_size(&animation->keyframe_block, keyframe_index, block_size));
                    if (keyframe_index > 0 && keyframe->time_offset_msec < last_time)
                    {
                        keyframe->time_offset_msec = last_time + 10.0f;
                    }
                    last_time = keyframe->time_offset_msec;
                }
                maximum_duration = maximum_duration > last_time ? maximum_duration : last_time;
            }
        }

        for (e_chud_animation_type type = _chud_animation_position; type < k_chud_animation_type_count; type++)
        {
            if (definition->animations[type].count > 0)
            {
                s_chud_animation * animation = static_cast<s_chud_animation *>(
                    tag_block_get_element_with_size(&definition->animations[type], 0, sizeof(s_chud_animation)));
                if (animation != NULL)
                {
                    assert_tag_debug_untracked_jul_11_2011(4384, animation->keyframe_block.count>0);
                    long block_size = s_chud_animation_definition::get_type_block_size(type);
                    unsigned char * keyframe_address = static_cast<unsigned char *>(animation->keyframe_block.address)
                        + (animation->keyframe_block.count - 1) * block_size;
                    s_chud_keyframe_base * final_keyframe = reinterpret_cast<s_chud_keyframe_base *>(keyframe_address);
                    if (final_keyframe->time_offset_msec < maximum_duration)
                    {
                        tag_block_add_element(&animation->keyframe_block);
                        s_chud_keyframe_base * first_keyframe = static_cast<s_chud_keyframe_base *>(
                            tag_block_get_element_with_size(&animation->keyframe_block, animation->keyframe_block.count - 2, block_size));
                        s_chud_keyframe_base * second_keyframe = static_cast<s_chud_keyframe_base *>(
                            tag_block_get_element_with_size(&animation->keyframe_block, animation->keyframe_block.count - 1, block_size));
                        memcpy(second_keyframe, first_keyframe, block_size);
                        second_keyframe->time_offset_msec = maximum_duration;
                    }
                }
            }
        }
        definition->runtime_period_msec = maximum_duration < 10.0f ? 10.0f : maximum_duration;
    }
    return true;
}

e_chud_animation_type operator++(e_chud_animation_type & type, int)
{
    e_chud_animation_type previous = type;
    type = static_cast<e_chud_animation_type>(type + 1);
    return previous;
}

s_chud_widget_base * s_chud_widget_collection::get_widget_by_index(long widget_index)
{
    s_chud_widget_base * result = NULL;
    if (widget_index < bitmap_widgets.count)
    {
        assert_tag_debug_untracked_jul_11_2011(4422, widget_index>=0);
        result = static_cast<s_chud_widget_bitmap *>(tag_block_get_element_with_size(&bitmap_widgets, widget_index, sizeof(s_chud_widget_bitmap)));
    }
    else
    {
        widget_index -= bitmap_widgets.count;
        if (widget_index < text_widgets.count)
        {
            assert_tag_debug_untracked_jul_11_2011(4431, widget_index>=0);
            result = static_cast<s_chud_widget_text *>(tag_block_get_element_with_size(&text_widgets, widget_index, sizeof(s_chud_widget_text)));
        }
        else
        {
            widget_index -= text_widgets.count;
            assert_tag_debug_untracked_jul_11_2011(4438, widget_index<object_highlight_widgets.count);
            result = static_cast<s_chud_widget_object_highlight *>(tag_block_get_element_with_size(&object_highlight_widgets, widget_index, sizeof(s_chud_widget_object_highlight)));
        }
    }
    return result;
}

e_chud_widget_type s_chud_widget_collection::get_widget_type_by_index(long widget_index)
{
    e_chud_widget_type result = k_chud_widget_type_count;
    if (widget_index < bitmap_widgets.count)
    {
        assert_tag_debug_untracked_jul_11_2011(4453, widget_index>=0);
        result = _chud_widget_bitmap;
    }
    else
    {
        widget_index -= bitmap_widgets.count;
        if (widget_index < text_widgets.count)
        {
            assert_tag_debug_untracked_jul_11_2011(4463, widget_index>=0);
            result = _chud_widget_text;
        }
        else
        {
            widget_index -= text_widgets.count;
            assert_tag_debug_untracked_jul_11_2011(4471, widget_index<object_highlight_widgets.count);
            result = _chud_widget_object_highlight;
        }
    }
    return result;
}

long s_chud_widget_collection::get_widget_count(void) const
{
    return bitmap_widgets.count + text_widgets.count + object_highlight_widgets.count;
}

long chud_definition_postprocess_sort_layer(s_chud_widget_base * widget, s_chud_widget_collection * collection)
{
    long sort_layer = 0;
    if (widget)
    {
        s_chud_widget_render_data_base const * render_data = chud_widget_get_render_data(widget);
        if (render_data && render_data->shader_type == static_cast<e_chud_shader_type>(17))
            sort_layer = -5;
        else if (widget->base_flags.test(_chud_widget_inherit_sort_layer))
        {
            if (collection->base_flags.test(_chud_widget_special_saved_film_layer))
                sort_layer = 5;
            else if (collection->base_flags.test(_chud_widget_no_curvature))
                sort_layer = 4;
            else
                sort_layer = PIN(collection->sort_layer, -3, 3);
        }
        else if (widget->base_flags.test(_chud_widget_special_saved_film_layer))
            sort_layer = 5;
        else if (widget->base_flags.test(_chud_widget_no_curvature))
            sort_layer = 4;
        else
            sort_layer = PIN(widget->sort_layer, -3, 3);
    }
    return sort_layer;
}

float s_chud_widget_animation_data_base::compute_type_duration_msec(long type) const
{
    float duration_msec = 0.0f;
    if (animations[type].animation.index != NONE)
    {
        s_chud_animation_definition const * animation_def = static_cast<s_chud_animation_definition const *>(tag_get('chad', animations[type].animation.index));
        assert_tag_debug_untracked_jul_11_2011(4495, animation_def);
        if (animation_def->flags.test(static_cast<e_chud_animation_flags>(1)) || animation_def->flags.test(static_cast<e_chud_animation_flags>(2)))
            duration_msec = k_real_max;
        else
            duration_msec = animation_def->get_period_msec();
    }
    return duration_msec;
}

float s_chud_widget_base::compute_state_duration_msec(e_widget_state state) const
{
    float duration_msec = 0.0f;
    if (state == -1)
        duration_msec = k_real_max;
    else
    {
        for (long animation_index = 0; animation_index < chud_widget_get_animation_data_count(this); ++animation_index)
        {
            assert_tag_debug_untracked_jul_11_2011(4525, chud_widget_get_animation_data(this, animation_index));
            duration_msec = MAX(chud_widget_get_animation_data(this, animation_index)->compute_type_duration_msec(state), duration_msec);
        }
    }
    return duration_msec;
}

bool s_chud_widget_base::state_animation_exists(e_widget_state state) const
{
    bool result = false;
    if (state == -1)
        result = false;
    else
    {
        for (long animation_index = 0; animation_index < chud_widget_get_animation_data_count(this); ++animation_index)
        {
            assert_tag_debug_untracked_jul_11_2011(4547, chud_widget_get_animation_data(this, animation_index));
            result = result || chud_widget_get_animation_data(this, animation_index)->animations[state].animation.index != NONE;
        }
    }
    return result;
}

float s_chud_animation_definition::get_period_msec(void) const
{
    return runtime_period_msec;
}

long s_chud_animation_definition::get_type_block_size(long type)
{
    long size = 0;
    switch (type)
    {
    case _chud_animation_position: size = sizeof(s_chud_keyframe_position); break;
    case _chud_animation_rotation: size = sizeof(s_chud_keyframe_rotation); break;
    case _chud_animation_scale: size = sizeof(s_chud_keyframe_scale); break;
    case _chud_animation_color: size = sizeof(s_chud_keyframe_color); break;
    case _chud_animation_alpha: size = sizeof(s_chud_keyframe_scalar); break;
    case _chud_animation_flash: size = sizeof(s_chud_keyframe_scalar_zero); break;
    case _chud_animation_texture: size = sizeof(s_chud_keyframe_texture); break;
    case _chud_animation_external_input_a: size = sizeof(s_chud_keyframe_scalar); break;
    case _chud_animation_external_input_b: size = sizeof(s_chud_keyframe_scalar); break;
    default: halt_tag_debug_untracked_jul_11_2011(4615, "unreachable"); break;
    }
    return size;
}

char * c_chud_widget_state_data_base_block_vtable::format_proc(
    long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    s_chud_widget_state_data_base * state_data = static_cast<s_chud_widget_state_data_base *>(tag_block_get_element_with_size(block, element_index, sizeof(s_chud_widget_state_data_base)));
    csnzprintf(buffer, buffer_size, "");
    if (state_data->active_state.count > 0)
    {
        csnzappendf(buffer, buffer_size, "A:");
        for (long i = 0; i < state_data->active_state.count; ++i)
        {
            format_chud_widget_state_and_internal(&state_data->active_state, i, buffer, buffer_size);
            if (i + 1 < state_data->active_state.count)
                csnzappendf(buffer, buffer_size, " AND ");
        }
    }
    if (state_data->flash_state.count > 0)
    {
        csnzappendf(buffer, buffer_size, " F:");
        for (long i = 0; i < state_data->flash_state.count; ++i)
        {
            format_chud_widget_state_and_internal(&state_data->flash_state, i, buffer, buffer_size);
            if (i + 1 < state_data->flash_state.count)
                csnzappendf(buffer, buffer_size, " AND ");
        }
    }
    if (state_data->hidden_state.count > 0)
    {
        csnzappendf(buffer, buffer_size, " H:");
        for (long i = 0; i < state_data->hidden_state.count; ++i)
        {
            format_chud_widget_state_and_internal(&state_data->hidden_state, i, buffer, buffer_size);
            if (i + 1 < state_data->hidden_state.count)
                csnzappendf(buffer, buffer_size, " AND ");
        }
    }
    return buffer;
}

bool c_chud_widget_base_struct_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source_buffer, s_tag_struct_definition const * source_definition,
    c_basic_buffer<void> & destination_buffer, s_tag_struct_definition const * destination_definition,
    c_tag_allocator * allocator, bool can_dispose_source)
{
    bool result = true;
    s_chud_widget_base_v2 * chud_widget_base_v2 = source_buffer.checked_cast();
    s_chud_widget_base * chud_widget_base_v3 = destination_buffer.checked_cast();
    chud_widget_base_v3->artist_name = chud_widget_base_v2->artist_name;
    chud_widget_base_v3->scripting_class = static_cast<e_chud_scripting_class>(chud_widget_base_v2->scripting_class);
    chud_widget_base_v3->base_flags = chud_widget_base_v2->base_flags;
    tag_reference_copy(&chud_widget_base_v2->templatized_animation_data.animation_data_template, &chud_widget_base_v3->templatized_animation_data.animation_data_template);
    tag_reference_copy(&chud_widget_base_v2->templatized_state_data.state_data_template, &chud_widget_base_v3->templatized_state_data.state_data_template);
    tag_reference_copy(&chud_widget_base_v2->templatized_placement_data.placement_data_template, &chud_widget_base_v3->templatized_placement_data.placement_data_template);
    tag_reference_copy(&chud_widget_base_v2->templatized_render_data.render_data_template, &chud_widget_base_v3->templatized_render_data.render_data_template);
    result = result && duplicate_recursive_tag_block_elements(&chud_widget_base_v2->templatized_animation_data.animation_data, &chud_widget_base_v3->templatized_animation_data.animation_data);
    result = result && duplicate_recursive_tag_block_elements(&chud_widget_base_v2->templatized_state_data.state_data, &chud_widget_base_v3->templatized_state_data.state_data);
    result = result && duplicate_recursive_tag_block_elements(&chud_widget_base_v2->templatized_placement_data.placement_data, &chud_widget_base_v3->templatized_placement_data.placement_data);
    if (chud_widget_base_v2->templatized_render_data.render_data.count > 0)
    {
        s_chud_widget_render_data_base_v1 * render_data_v1 = static_cast<s_chud_widget_render_data_base_v1 *>(
            tag_block_get_element_with_size(&chud_widget_base_v2->templatized_render_data.render_data, 0, sizeof(s_chud_widget_render_data_base_v1)));
        assert_tag_debug_untracked_jul_11_2011(2533, chud_widget_base_v3->templatized_render_data.render_data.count==0);
        if (tag_block_add_element(&chud_widget_base_v3->templatized_render_data.render_data) != NONE)
        {
            s_chud_widget_render_data_base * chud_widget_render_data_base_v3 = static_cast<s_chud_widget_render_data_base *>(
                tag_block_get_element_with_size(&chud_widget_base_v3->templatized_render_data.render_data, 0, sizeof(s_chud_widget_render_data_base)));
            s_chud_widget_render_data_base_v2 chud_widget_render_data_base_v2 = {};
            c_chud_widget_render_data_base_block_v2_vtable::fixup_old_struct_proc(render_data_v1, &chud_widget_render_data_base_v2);
            c_chud_widget_render_data_base_block_vtable::fixup_old_struct_proc(&chud_widget_render_data_base_v2, chud_widget_render_data_base_v3);
        }
        for (long i = 0; i < 2; ++i)
            chud_widget_base_v3->external_inputs[i] = static_cast<e_widget_render_external_input>(render_data_v1->external_inputs[i]);
    }
    return result;
}

template<typename t_flag_type>
void add_state_data_to_state_cache(
    s_tag_block * state_data,
    short * state_cache,
    t_flag_type * state_invert_cache,
    long * state_cache_index)
{
    for (long and_index = 0; and_index < state_data->count; and_index++)
    {
        s_chud_widget_state_and const * and_state = static_cast<s_chud_widget_state_and const *>(
            tag_block_get_element_with_size(state_data, and_index, sizeof(s_chud_widget_state_and)));
        assert_tag_debug_untracked_jul_11_2011(3029, (*state_cache_index)<t_flag_type::k_maximum_count);
        state_cache[(*state_cache_index)++] = static_cast<short>(and_state->or_states.count);

        for (long or_index = 0; or_index < and_state->or_states.count; or_index++)
        {
            s_chud_widget_state_or const * or_state = static_cast<s_chud_widget_state_or const *>(
                tag_block_get_element_with_size(&and_state->or_states, or_index, sizeof(s_chud_widget_state_or)));
            assert_tag_debug_untracked_jul_11_2011(3037, (*state_cache_index)<t_flag_type::k_maximum_count);
            state_invert_cache->set(*state_cache_index, or_state->flags.test(_chud_widget_state_invert_condition_bit));
            state_cache[(*state_cache_index)++] = static_cast<short>(or_state->condition);
        }
    }
}

void add_state_data_to_widget_update_cache(
    s_chud_widget_state_data_base * widget_state_data,
    s_chud_widget_state_data_base * collection_state_data,
    s_chud_widget_update_cache * update_cache)
{
    long update_cache_state_data_index = 0;

    update_cache->state_cache[update_cache_state_data_index++] = static_cast<short>(widget_state_data->active_state.count);
    add_state_data_to_state_cache(&widget_state_data->active_state, update_cache->state_cache, &update_cache->state_invert_cache, &update_cache_state_data_index);

    update_cache->flashing_state_cache_start_index = static_cast<char>(update_cache_state_data_index);
    update_cache->state_cache[update_cache_state_data_index++] = static_cast<short>(widget_state_data->flash_state.count);
    add_state_data_to_state_cache(&widget_state_data->flash_state, update_cache->state_cache, &update_cache->state_invert_cache, &update_cache_state_data_index);
    add_state_data_to_state_cache(&collection_state_data->flash_state, update_cache->state_cache, &update_cache->state_invert_cache, &update_cache_state_data_index);

    update_cache->hidden_state_cache_start_index = static_cast<char>(update_cache_state_data_index);
    update_cache->state_cache[update_cache_state_data_index++] = static_cast<short>(widget_state_data->hidden_state.count);
    add_state_data_to_state_cache(&widget_state_data->hidden_state, update_cache->state_cache, &update_cache->state_invert_cache, &update_cache_state_data_index);

    assert_tag_debug_untracked_jul_11_2011(3091, update_cache_state_data_index<=s_chud_widget_update_cache::k_maximum_state_cache_count);
}

void add_to_widget_update_cache(
    s_tag_block * update_cache_block,
    s_chud_widget_collection * collection,
    s_chud_widget_base * widget)
{
    long update_cache_index = tag_block_add_element(update_cache_block);
    assert_tag_debug_untracked_jul_11_2011(3103, update_cache_index!=NONE);
    if (update_cache_index != NONE)
    {
        s_chud_widget_update_cache * update_cache = static_cast<s_chud_widget_update_cache *>(
            tag_block_get_element_with_size(update_cache_block, update_cache_index, sizeof(s_chud_widget_update_cache)));
        update_cache->scripting_class = widget->scripting_class;
        update_cache->base_flags = widget->base_flags;
        update_cache->intermediate_list_index = widget->postprocessed_intermediate_list_index;

        for (long state_index = 0; state_index < k_widget_state_count; state_index++)
        {
            update_cache->animation_exists_flags.set(
                static_cast<e_widget_state>(state_index),
                collection->state_animation_exists(static_cast<e_widget_state>(state_index)) ||
                widget->state_animation_exists(static_cast<e_widget_state>(state_index)));
            update_cache->animation_state_duration[state_index] = MAX(
                collection->compute_state_duration_msec(static_cast<e_widget_state>(state_index)),
                widget->compute_state_duration_msec(static_cast<e_widget_state>(state_index)));
        }

        for (long input_index = 0; input_index < 2; input_index++)
        {
            update_cache->external_inputs[input_index] = widget->external_inputs[input_index];
        }

        s_chud_widget_state_data_base * widget_state_data = static_cast<s_chud_widget_state_data_base *>(
            tag_block_get_element_with_size(&widget->templatized_state_data.state_data, 0, sizeof(s_chud_widget_state_data_base)));
        s_chud_widget_state_data_base * collection_state_data = static_cast<s_chud_widget_state_data_base *>(
            tag_block_get_element_with_size(&collection->templatized_state_data.state_data, 0, sizeof(s_chud_widget_state_data_base)));

        assert_tag_debug_untracked_jul_11_2011(3139,
            widget_state_data->active_state.count +
            widget_state_data->flash_state.count +
            collection_state_data->flash_state.count +
            widget_state_data->hidden_state.count +
            collection_state_data->hidden_state.count <= s_chud_widget_update_cache::k_maximum_state_cache_count);
        add_state_data_to_widget_update_cache(widget_state_data, collection_state_data, update_cache);
    }
}

bool c_chud_definition_vtable::postprocess_tag(long tag_index, bool for_editor)
{
    if (!for_editor)
    {
        s_chud_definition * definition = static_cast<s_chud_definition *>(tag_get('chdt', tag_index));
        long widget_cache_index = 0;
        long collection_count = definition->widget_collections.count;
        for (long collection_index = 0; collection_index < collection_count; collection_index++)
        {
            s_chud_widget_collection * collection = static_cast<s_chud_widget_collection *>(tag_block_get_element_with_size(&definition->widget_collections, collection_index, sizeof(s_chud_widget_collection)));

            chud_widget_state_data_propogate_templatized_data(&collection->templatized_state_data);
            chud_widget_placement_data_propogate_templatized_data(&collection->templatized_placement_data);
            chud_widget_placement_data_sort_by_resolution(&collection->templatized_placement_data);
            chud_widget_animation_data_propogate_templatized_data(&collection->templatized_animation_data);
            chud_widget_render_data_propogate_templatized_data(&collection->templatized_render_data);
            chud_widget_datasource_propogate_templatized_data(&collection->templatized_datasource);

            long widget_count = collection->get_widget_count();
            long widget_index;
            for (widget_index = 0; widget_index < widget_count; widget_index++)
            {
                s_chud_widget_base * widget = NULL;
                if (widget_index < collection->bitmap_widgets.count)
                {
                    s_chud_widget_bitmap * bitmap_widget = static_cast<s_chud_widget_bitmap *>(tag_block_get_element_with_size(&collection->bitmap_widgets, widget_index, sizeof(s_chud_widget_bitmap)));
                    widget = bitmap_widget;

                    chud_widget_state_data_propogate_templatized_data(&bitmap_widget->templatized_state_data);
                    chud_widget_placement_data_propogate_templatized_data(&bitmap_widget->templatized_placement_data);
                    chud_widget_placement_data_sort_by_resolution(&bitmap_widget->templatized_placement_data);
                    chud_widget_animation_data_propogate_templatized_data(&bitmap_widget->templatized_animation_data);
                    chud_widget_render_data_propogate_templatized_data(&bitmap_widget->templatized_render_data);

                    if (bitmap_widget->scripting_class == _chud_scripting_class_undefined)
                        bitmap_widget->scripting_class = collection->scripting_class;
                    assert_tag_debug_untracked_jul_11_2011(3200, VALID_INDEX(bitmap_widget->scripting_class, k_chud_scripting_class_count));

                    if (collection->base_flags.test(_chud_widget_die_on_active))
                        bitmap_widget->base_flags.set(_chud_widget_die_on_active, true);

                    long bitmap_widget_sort_layer = chud_definition_postprocess_sort_layer(bitmap_widget, collection);
                    bitmap_widget->postprocessed_intermediate_list_index = static_cast<char>((bitmap_widget_sort_layer + 5) * 2);
                    assert_tag_debug_untracked_jul_11_2011(3210, VALID_INDEX(bitmap_widget->postprocessed_intermediate_list_index, k_intermediate_widget_list_count));
                }
                else
                {
                    long text_widget_index = widget_index - collection->bitmap_widgets.count;
                    if (text_widget_index < collection->text_widgets.count)
                    {
                        s_chud_widget_text * text_widget = static_cast<s_chud_widget_text *>(tag_block_get_element_with_size(&collection->text_widgets, text_widget_index, sizeof(s_chud_widget_text)));
                        widget = text_widget;

                        chud_widget_state_data_propogate_templatized_data(&text_widget->templatized_state_data);
                        chud_widget_placement_data_propogate_templatized_data(&text_widget->templatized_placement_data);
                        chud_widget_placement_data_sort_by_resolution(&text_widget->templatized_placement_data);
                        chud_widget_animation_data_propogate_templatized_data(&text_widget->templatized_animation_data);
                        chud_widget_render_data_propogate_templatized_data(&text_widget->templatized_render_data);

                        if (text_widget->scripting_class == _chud_scripting_class_undefined)
                            text_widget->scripting_class = collection->scripting_class;
                        assert_tag_debug_untracked_jul_11_2011(3231, VALID_INDEX(text_widget->scripting_class, k_chud_scripting_class_count));

                        if (collection->base_flags.test(_chud_widget_die_on_active))
                            text_widget->base_flags.set(_chud_widget_die_on_active, true);

                        long text_widget_sort_layer = chud_definition_postprocess_sort_layer(text_widget, collection);
                        text_widget->postprocessed_intermediate_list_index = static_cast<char>((text_widget_sort_layer + 5) * 2 + 1);
                        assert_tag_debug_untracked_jul_11_2011(3241, VALID_INDEX(text_widget->postprocessed_intermediate_list_index, k_intermediate_widget_list_count));
                    }
                    else
                    {
                        long highlight_widget_index = text_widget_index - collection->text_widgets.count;
                        s_chud_widget_object_highlight * highlight_widget = static_cast<s_chud_widget_object_highlight *>(tag_block_get_element_with_size(&collection->object_highlight_widgets, highlight_widget_index, sizeof(s_chud_widget_object_highlight)));
                        widget = highlight_widget;

                        chud_widget_state_data_propogate_templatized_data(&highlight_widget->templatized_state_data);
                        chud_widget_placement_data_propogate_templatized_data(&highlight_widget->templatized_placement_data);
                        chud_widget_placement_data_sort_by_resolution(&highlight_widget->templatized_placement_data);
                        chud_widget_animation_data_propogate_templatized_data(&highlight_widget->templatized_animation_data);
                        chud_widget_render_data_propogate_templatized_data(&highlight_widget->templatized_render_data);

                        if (highlight_widget->scripting_class == _chud_scripting_class_undefined)
                            highlight_widget->scripting_class = collection->scripting_class;
                        assert_tag_debug_untracked_jul_11_2011(3260, VALID_INDEX(highlight_widget->scripting_class, k_chud_scripting_class_count));

                        if (collection->base_flags.test(_chud_widget_die_on_active))
                            highlight_widget->base_flags.set(_chud_widget_die_on_active, true);

                        highlight_widget->postprocessed_intermediate_list_index = 1;
                        assert_tag_debug_untracked_jul_11_2011(3269, VALID_INDEX(highlight_widget->postprocessed_intermediate_list_index, k_intermediate_widget_list_count));
                    }
                }

                add_to_widget_update_cache(&definition->update_cache, collection, widget);
                widget_cache_index++;
                assert_tag_debug_untracked_jul_11_2011(3276, widget_cache_index==definition->update_cache.count);
            }

            s_chud_widget_state_data_base * state_data = static_cast<s_chud_widget_state_data_base *>(tag_block_get_element_with_size(&collection->templatized_state_data.state_data, 0, sizeof(s_chud_widget_state_data_base)));
            long update_cache_state_data_index = 0;
            collection->state_cache[update_cache_state_data_index] = static_cast<short>(state_data->active_state.count);
            update_cache_state_data_index++;
            add_state_data_to_state_cache(&state_data->active_state, collection->state_cache, &collection->state_invert_cache, &update_cache_state_data_index);

            collection->hidden_state_cache_start_index = static_cast<unsigned char>(update_cache_state_data_index);
            collection->state_cache[update_cache_state_data_index] = static_cast<short>(state_data->hidden_state.count);
            update_cache_state_data_index++;
            add_state_data_to_state_cache(&state_data->hidden_state, collection->state_cache, &collection->state_invert_cache, &update_cache_state_data_index);
            assert_tag_debug_untracked_jul_11_2011(3300, update_cache_state_data_index<=s_chud_widget_collection::k_maximum_state_cache_count);
        }
    }

    return true;
}

bool c_chud_widget_base_struct_vtable_v2::fixup_old_struct_proc(
    c_basic_buffer<void> & source_buffer, s_tag_struct_definition const * source_definition,
    c_basic_buffer<void> & destination_buffer, s_tag_struct_definition const * destination_definition,
    c_tag_allocator * allocator, bool can_dispose_source)
{
    bool result = true;
    s_chud_widget_base_v1 * chud_widget_base_v1 = source_buffer.checked_cast();
    s_chud_widget_base_v2 * chud_widget_base_v2 = destination_buffer.checked_cast();

    chud_widget_base_v2->artist_name = chud_widget_base_v1->artist_name;
    chud_widget_base_v2->scripting_class = chud_widget_base_v1->scripting_class;
    chud_widget_base_v2->base_flags = chud_widget_base_v1->base_flags;
    chud_widget_base_v2->datasource_name = chud_widget_base_v1->datasource_name;

    result = result && duplicate_recursive_tag_block_elements(&chud_widget_base_v1->placement_data, &chud_widget_base_v2->templatized_placement_data.placement_data);
    result = result && duplicate_recursive_tag_block_elements(&chud_widget_base_v1->render_data, &chud_widget_base_v2->templatized_render_data.render_data);

    if (chud_widget_base_v1->state_data.count > 0)
    {
        s_chud_widget_state_data_v1 * state_data_v1 = static_cast<s_chud_widget_state_data_v1 *>(tag_block_get_element_with_size(&chud_widget_base_v1->state_data, 0, sizeof(s_chud_widget_state_data_v1)));
        assert_tag_debug_untracked_jul_11_2011(2431, chud_widget_base_v2->templatized_state_data.state_data.count==0);
        if (tag_block_add_element(&chud_widget_base_v2->templatized_state_data.state_data) != NONE)
        {
            s_chud_widget_state_data_base * state_data_v2 = static_cast<s_chud_widget_state_data_base *>(tag_block_get_element_with_size(&chud_widget_base_v2->templatized_state_data.state_data, 0, sizeof(s_chud_widget_state_data_base)));
            c_chud_widget_state_data_base_block_vtable::fixup_old_struct_proc(state_data_v1, state_data_v2);
        }
    }

    for (long animation_data_index = 0; animation_data_index < chud_widget_base_v1->animation_data.count; ++animation_data_index)
    {
        s_chud_widget_animation_data_v1 * animation_data_v1 = static_cast<s_chud_widget_animation_data_v1 *>(tag_block_get_element_with_size(&chud_widget_base_v1->animation_data, 0, sizeof(s_chud_widget_animation_data_v1)));
        long animation_index_v2 = tag_block_add_element(&chud_widget_base_v2->templatized_animation_data.animation_data);
        assert_tag_debug_untracked_jul_11_2011(2447, animation_index_v2==animation_data_index);
        if (animation_index_v2 != NONE)
        {
            s_chud_widget_animation_data_base * animation_data_v2 = static_cast<s_chud_widget_animation_data_base *>(tag_block_get_element_with_size(&chud_widget_base_v2->templatized_animation_data.animation_data, 0, sizeof(s_chud_widget_animation_data_base)));
            animation_data_v2->animations[_widget_state_initializing] = animation_data_v1->animations[_widget_state_initializing];
            animation_data_v2->animations[_widget_state_active] = animation_data_v1->animations[_widget_state_active];
            animation_data_v2->animations[_widget_state_flashing] = animation_data_v1->animations[_widget_state_flashing];
            animation_data_v2->animations[_widget_state_readying] = animation_data_v1->animations[_widget_state_readying];
            animation_data_v2->animations[_widget_state_unreadying] = animation_data_v1->animations[_widget_state_unreadying];
            if (reference_is_valid(&animation_data_v1->animations[_widget_state_impulse_v1].animation))
            {
                animation_data_v2->animations[_widget_state_unreadying] = animation_data_v1->animations[_widget_state_impulse_v1];
                chud_widget_base_v2->base_flags.set(_chud_widget_skip_input_update_when_unreadying, true);
            }
        }
    }

    chud_widget_base_v2->sort_layer = static_cast<char>(chud_widget_base_v1->sort_layer - _chud_widget_base_layer_middle);
    if (chud_widget_base_v1->sort_layer == _chud_widget_base_layer_saved_film)
        chud_widget_base_v2->base_flags.set(_chud_widget_special_saved_film_layer, true);
    else if (chud_widget_base_v1->sort_layer == _chud_widget_base_layer_inherited)
        chud_widget_base_v2->base_flags.set(_chud_widget_inherit_sort_layer, true);

    if (chud_widget_base_v2->templatized_render_data.render_data.count > 0)
    {
        s_chud_widget_render_data_base_v1 * render_data_v1 = static_cast<s_chud_widget_render_data_base_v1 *>(tag_block_get_element_with_size(&chud_widget_base_v2->templatized_render_data.render_data, 0, sizeof(s_chud_widget_render_data_base_v1)));
        if (render_data_v1->shader_type == 2)
            render_data_v1->scalar_outputs[4] = 0;
    }
    return result;
}

template<typename t_flags>
bool print_flags(t_flags flags, char const ** names, long flag_count, bool printed, char * buffer, long buffer_size)
{
    bool printed_flag = false;
    for (long flag_index = 0; flag_index < flag_count; ++flag_index)
    {
        if (flags & (1 << flag_index))
        {
            if (printed)
            {
                if (printed_flag)
                    csnzappendf(buffer, buffer_size, " OR ");
                else
                    csnzappendf(buffer, buffer_size, " AND ");
            }
            csnzappendf(buffer, buffer_size, "%s", names[flag_index]);
            printed = true;
            printed_flag = true;
        }
    }
    return printed;
}

char * format_state(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    bool printed_any_flags = false;
    csnzprintf(buffer, buffer_size, "");
    s_chud_widget_state_data_v1 * state_data = static_cast<s_chud_widget_state_data_v1 *>(tag_block_get_element_with_size(block, element_index, sizeof(s_chud_widget_state_data_v1)));
    printed_any_flags = print_flags(state_data->game_state, chud_game_state_enum_strings, NUMBEROF(chud_game_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->skin_state, chud_skin_state_enum_strings, NUMBEROF(chud_skin_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->game_team, chud_game_team_enum_strings, NUMBEROF(chud_game_team_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->window_state, chud_window_state_enum_strings, NUMBEROF(chud_window_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->game_engine_state, chud_game_engine_state_enum_strings, NUMBEROF(chud_game_engine_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->misc_state, chud_misc_state_enum_strings, NUMBEROF(chud_misc_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->metagame_player_state, chud_datasource_metagame_player_state_enum_strings, NUMBEROF(chud_datasource_metagame_player_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->sandbox_state, chud_sandbox_state_enum_strings, NUMBEROF(chud_sandbox_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->hindsight_state, chud_hindsight_state_enum_strings, NUMBEROF(chud_hindsight_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->skull_state, chud_skull_state_enum_strings, NUMBEROF(chud_skull_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->mp_objective_state, chud_mp_objective_state_enum_strings, NUMBEROF(chud_mp_objective_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->mp_objective_fireteam_member_state, chud_mp_objective_fireteam_member_state_enum_strings, NUMBEROF(chud_mp_objective_fireteam_member_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->mp_objective_fireteam_member_3_state, chud_mp_objective_fireteam_member_3_state_enum_strings, NUMBEROF(chud_mp_objective_fireteam_member_3_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->mp_objective_objectives_state, chud_mp_objective_objectives_state_enum_strings, NUMBEROF(chud_mp_objective_objectives_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->mp_objective_objectives_state_2, chud_mp_objective_objectives_state_2_enum_strings, NUMBEROF(chud_mp_objective_objectives_state_2_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->unit_impulse_state, chud_unit_impulse_state_enum_strings, NUMBEROF(chud_unit_impulse_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->unit_zoom_state, chud_unit_zoom_state_enum_strings, NUMBEROF(chud_unit_zoom_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->unit_armed_state, chud_unit_armed_state_enum_strings, NUMBEROF(chud_unit_armed_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->unit_misc_state, chud_unit_misc_state_enum_strings, NUMBEROF(chud_unit_misc_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->weapon_impulse_state, chud_weapon_impulse_state_enum_strings, NUMBEROF(chud_weapon_impulse_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->weapon_armed_state, chud_weapon_armed_state_enum_strings, NUMBEROF(chud_weapon_armed_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->weapon_crosshair_state, chud_weapon_crosshair_state_enum_strings, NUMBEROF(chud_weapon_crosshair_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->weapon_misc_state, chud_weapon_misc_state_enum_strings, NUMBEROF(chud_weapon_misc_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->non_weapon_flash, chud_flash_non_weapon_state_enum_strings, NUMBEROF(chud_flash_non_weapon_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->weapon_flash, chud_flash_weapon_state_enum_strings, NUMBEROF(chud_flash_weapon_state_enum_strings), printed_any_flags, buffer, buffer_size);
    printed_any_flags = print_flags(state_data->hidden_state, chud_misc_hidden_state_enum_strings, NUMBEROF(chud_misc_hidden_state_enum_strings), printed_any_flags, buffer, buffer_size);
    return buffer;
}

bool chud_widget_state_data_propogate_templatized_data(s_chud_widget_state_data * data)
{
    if (data->state_data_template.index != NONE)
    {
        s_chud_widget_state_data_template const * state_data_template = static_cast<s_chud_widget_state_data_template const *>(tag_get(data->state_data_template.group_tag, data->state_data_template.index));
        assert_tag_debug_untracked_jul_11_2011(1301, state_data_template->state_data.count>0);
        tag_block_delete_all_elements(&data->state_data);
        duplicate_recursive_tag_block_elements(&state_data_template->state_data, &data->state_data);
        tag_reference_clear(&data->state_data_template);
    }
    if (data->state_data.count == 0)
    {
        tag_block_add_element(&data->state_data);
    }
    return true;
}

char * format_chud_widget_placement_data_base(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    s_chud_widget_placement_data_base const * placement = static_cast<s_chud_widget_placement_data_base const *>(tag_block_get_element_with_size(block, element_index, sizeof(s_chud_widget_placement_data_base)));
    csnzprintf(buffer, buffer_size, "%s", chud_anchor_type_enum.strings[placement->anchor_type]);
    for (long index = 0; index < k_chud_window_state_count; index++)
    {
        if (placement->window_state.test(static_cast<e_chud_window_state>(index)))
        {
            csnzappendf(buffer, buffer_size, "%s", chud_curvature_res_flags.strings[index]);
        }
    }
    return buffer;
}

long chud_widget_placement_data_find_resolution(s_tag_block * block, e_chud_window_state state)
{
    long result = 0;
    for (long index = 0; index < block->count; index++)
    {
        s_chud_widget_placement_data_base const * placement = static_cast<s_chud_widget_placement_data_base const *>(tag_block_get_element_with_size(block, index, sizeof(s_chud_widget_placement_data_base)));
        if (placement->window_state.test(state))
        {
            result = index;
        }
    }
    return result;
}

bool chud_widget_placement_data_propogate_templatized_data(s_chud_widget_placement_data * data)
{
    if (data->placement_data_template.index != NONE)
    {
        s_chud_widget_placement_data_template const * placement_data_template = static_cast<s_chud_widget_placement_data_template const *>(tag_get(data->placement_data_template.group_tag, data->placement_data_template.index));
        assert_tag_debug_untracked_jul_11_2011(1491, placement_data_template->placement_data.count>0);
        tag_block_delete_all_elements(&data->placement_data);
        duplicate_recursive_tag_block_elements(&placement_data_template->placement_data, &data->placement_data);
        tag_reference_clear(&data->placement_data_template);
    }
    return true;
}

bool chud_widget_placement_data_sort_by_resolution(s_chud_widget_placement_data * data)
{
    if (data->placement_data.count > 0)
    {
        s_tag_block original;
        tag_block_initialize(&original, data->placement_data.definition);
        tag_block_resize(&original, 0);
        duplicate_recursive_tag_block_elements(&data->placement_data, &original);
        tag_block_resize(&data->placement_data, k_chud_window_state_count);
        for (long state = k_chud_window_state_count - 1; state >= 0; state--)
        {
            long source_index = chud_widget_placement_data_find_resolution(&original, static_cast<e_chud_window_state>(state));
            duplicate_recursive_tag_block(&original, source_index, &data->placement_data, state);
        }
        tag_block_resize(&original, 0);
    }
    return true;
}

bool postprocess_chud_datasource_position_definition_block(long tag_index, void * element, bool for_editor)
{
    s_chud_datasource_position_definition * position = static_cast<s_chud_datasource_position_definition *>(element);
    if (position)
    {
        if (realcmp(position->widget_scale.i, 0.0f))
        {
            position->widget_scale.i = 1.0f;
        }
        if (realcmp(position->widget_scale.j, 0.0f))
        {
            position->widget_scale.j = 1.0f;
        }
    }
    return true;
}

bool chud_widget_datasource_propogate_templatized_data(s_chud_widget_datasource * data)
{
    if (data->datasource_template.index != NONE)
    {
        s_chud_widget_datasource_template const * datasource_template = static_cast<s_chud_widget_datasource_template const *>(tag_get(data->datasource_template.group_tag, data->datasource_template.index));
        assert_tag_debug_untracked_jul_11_2011(1666, datasource_template->datasource.count>0);
        tag_block_delete_all_elements(&data->datasource);
        duplicate_recursive_tag_block_elements(&datasource_template->datasource, &data->datasource);
        tag_reference_clear(&data->datasource_template);
    }
    return true;
}

bool chud_widget_render_data_propogate_templatized_data(s_chud_widget_render_data * data)
{
    if (data->render_data_template.index != NONE)
    {
        s_chud_widget_render_data_template const * render_data_template = static_cast<s_chud_widget_render_data_template const *>(tag_get(data->render_data_template.group_tag, data->render_data_template.index));
        assert_tag_debug_untracked_jul_11_2011(2218, render_data_template->render_data.count>0);
        tag_block_delete_all_elements(&data->render_data);
        duplicate_recursive_tag_block_elements(&render_data_template->render_data, &data->render_data);
        tag_reference_clear(&data->render_data_template);
    }
    if (data->render_data.count == 0)
    {
        tag_block_add_element(&data->render_data);
        s_chud_widget_render_data_base * render_data = static_cast<s_chud_widget_render_data_base *>(tag_block_get_element_with_size(&data->render_data, 0, sizeof(s_chud_widget_render_data_base)));
        render_data->shader_type = static_cast<e_chud_shader_type>(1);
        render_data->alpha_blend_mode = static_cast<e_alpha_blend_mode>(3);
        render_data->color_outputs[0] = 18;
        render_data->color_outputs[1] = 19;
        render_data->color_outputs[2] = 20;
        render_data->color_outputs[3] = 21;
        render_data->scalar_outputs[0] = 0;
        render_data->scalar_outputs[1] = 0;
        render_data->scalar_outputs[2] = 0;
        render_data->scalar_outputs[3] = 0;
        render_data->scalar_outputs[4] = 0;
        render_data->scalar_outputs[5] = 0;
    }
    return true;
}

bool chud_widget_animation_data_propogate_templatized_data(s_chud_widget_animation_data * data)
{
    if (data->animation_data_template.index != NONE)
    {
        s_chud_widget_animation_data_template const * animation_data_template = static_cast<s_chud_widget_animation_data_template const *>(tag_get(data->animation_data_template.group_tag, data->animation_data_template.index));
        assert_tag_debug_untracked_jul_11_2011(2331, animation_data_template->animation_data.count>0);
        tag_block_delete_all_elements(&data->animation_data);
        duplicate_recursive_tag_block_elements(&animation_data_template->animation_data, &data->animation_data);
        tag_reference_clear(&data->animation_data_template);
    }
    return true;
}

bool postprocess_chud_widget_bitmap_block(long tag_index, void * element, bool for_editor)
{
    if (!for_editor)
    {
        s_chud_widget_bitmap * bitmap = static_cast<s_chud_widget_bitmap *>(element);
        bitmap->flags.set(static_cast<e_chud_widget_bitmap_flags>(23),
            bitmap->manual_texture_coordinates.x0 != 0 || bitmap->manual_texture_coordinates.x1 != 0 ||
            bitmap->manual_texture_coordinates.y0 != 0 || bitmap->manual_texture_coordinates.y1 != 0);
    }
    return true;
}

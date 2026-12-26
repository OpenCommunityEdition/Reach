/* ---------- headers */

#include "omaha\ai\ai_dialogue_definitions.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\ai\ai_dialogue.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const response_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const response_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim response_block_struct_definition_vtable_shim(
    &response_block_struct_definition_legacy_vtable,
    &response_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const vocalization_definitions_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const vocalization_definitions_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim vocalization_definitions_block_struct_definition_vtable_shim(
    &vocalization_definitions_block_struct_definition_legacy_vtable,
    &vocalization_definitions_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable vocalization_patterns_block_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    format_pattern_name,
    NULL,
};
static s_tag_struct_manual_fixup_definition const vocalization_patterns_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim vocalization_patterns_block_struct_definition_vtable_shim(
    &vocalization_patterns_block_struct_definition_legacy_vtable,
    &vocalization_patterns_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const dialogue_data_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const dialogue_data_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim dialogue_data_block_struct_definition_vtable_shim(
    &dialogue_data_block_struct_definition_legacy_vtable,
    &dialogue_data_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const involuntary_data_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const involuntary_data_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim involuntary_data_block_struct_definition_vtable_shim(
    &involuntary_data_block_struct_definition_legacy_vtable,
    &involuntary_data_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const predicted_data_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const predicted_data_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim predicted_data_block_struct_definition_vtable_shim(
    &predicted_data_block_struct_definition_legacy_vtable,
    &predicted_data_block_struct_definition_manual_fixup);

c_tag_struct_vtable<c_null_tag_vtable> default_stimulus_suppressor_block_struct_struct_vtable;

static s_tag_struct_legacy_vtable const ai_dialogue_globals_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const ai_dialogue_globals_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim ai_dialogue_globals_struct_definition_vtable_shim(
    &ai_dialogue_globals_struct_definition_legacy_vtable,
    &ai_dialogue_globals_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_ai_dialogue_globals_vtable =
{
    ai_dialogue_globals_postprocess,
    NULL,
    NULL,
    NULL,
};
s_tag_group_stream_definition legacy_ai_dialogue_globals_stream_definition;
s_tag_group_sync_definition legacy_ai_dialogue_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_ai_dialogue_globals_vtable_shim(
    &legacy_ai_dialogue_globals_vtable,
    &legacy_ai_dialogue_globals_stream_definition,
    &legacy_ai_dialogue_globals_xsync_declaration);

/* ---------- public code */

char * format_pattern_name(
    long tag_index,
    __int64 locator_offset,
    s_tag_block * block,
    long element_index,
    char * formatted_buffer,
    long buffer_size)
{
    csstrnzcpy(formatted_buffer, "", buffer_size);
    if (block)
    {
        vocalization_pattern const * pattern = static_cast<vocalization_pattern const *>(
            tag_block_get_element_with_size(block, element_index, sizeof(vocalization_pattern)));
        if (pattern->dialogue_type != NONE && pattern->dialogue_type < k_dialogue_type_count &&
            pattern->vocalization_name != k_string_id_invalid && pattern->vocalization_name != _string_id_empty_string)
        {
            char string_buffer[100];
            char dialogue_name[k_tag_string_id_length];
            char const * vocalization_name = string_id_get_string(pattern->vocalization_name, dialogue_name);
            ai_dialogue_type_get_name(pattern->dialogue_type, string_buffer, sizeof(string_buffer));
            if (vocalization_name)
            {
                csnzprintf(formatted_buffer, buffer_size, "%s/%s", string_buffer, vocalization_name);
            }
            else
            {
                csnzprintf(formatted_buffer, buffer_size, "%s/invalid", string_buffer);
            }
        }
        else if (pattern->dialogue_type != NONE && pattern->dialogue_type < k_dialogue_type_count)
        {
            char string_buffer[100];
            ai_dialogue_type_get_name(pattern->dialogue_type, string_buffer, sizeof(string_buffer));
            csnzprintf(formatted_buffer, buffer_size, "%s/NONE", string_buffer);
        }
        else
        {
            csnzprintf(formatted_buffer, buffer_size, "Invalid");
        }
    }

    return formatted_buffer;
}

bool ai_dialogue_globals_postprocess(long tag_index, bool for_editor)
{
    return true;
}

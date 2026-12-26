/* ---------- headers */

#include "omaha\game\player_rewards\player_grade_definitions.h"

#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\main\main_game.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- prototypes */

char * format_player_sub_grade_definition_block(long, __int64, s_tag_block *, long, char *, long);
char * format_player_grade_definition_block(long, __int64, s_tag_block *, long, char *, long);
bool pggd_postprocess(long, s_player_grade_globals_definition *, bool);

/* ---------- globals */

static s_tag_struct_manual_fixup_definition const player_sub_grade_definition_block_struct_definition_manual_fixup = {};
static s_tag_struct_legacy_vtable const player_sub_grade_definition_block_struct_definition_vtable =
{
    NULL, NULL, NULL, NULL, NULL, format_player_sub_grade_definition_block, NULL
};
static c_legacy_tag_struct_vtable_shim player_sub_grade_definition_block_struct_definition_vtable_shim(
    &player_sub_grade_definition_block_struct_definition_vtable,
    &player_sub_grade_definition_block_struct_definition_manual_fixup);

static s_tag_struct_manual_fixup_definition const player_grade_definition_block_struct_definition_manual_fixup = {};
static s_tag_struct_legacy_vtable const player_grade_definition_block_struct_definition_vtable =
{
    NULL, NULL, NULL, NULL, NULL, format_player_grade_definition_block, NULL
};
static c_legacy_tag_struct_vtable_shim player_grade_definition_block_struct_definition_vtable_shim(
    &player_grade_definition_block_struct_definition_vtable,
    &player_grade_definition_block_struct_definition_manual_fixup);

static s_tag_struct_manual_fixup_definition const player_grade_globals_definition_struct_definition_manual_fixup = {};
static s_tag_struct_legacy_vtable const player_grade_globals_definition_struct_definition_vtable =
{
    NULL, reinterpret_cast<bool (*)(long, void *, bool)>(pggd_postprocess), NULL, NULL, NULL, NULL, NULL
};
static c_legacy_tag_struct_vtable_shim player_grade_globals_definition_struct_definition_vtable_shim(
    &player_grade_globals_definition_struct_definition_vtable,
    &player_grade_globals_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_player_grade_globals_definition_vtable = {};
s_tag_group_stream_definition legacy_player_grade_globals_definition_stream_definition = {};
s_tag_group_sync_definition legacy_player_grade_globals_definition_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_player_grade_globals_definition_vtable_shim(
    &legacy_player_grade_globals_definition_vtable,
    &legacy_player_grade_globals_definition_stream_definition,
    &legacy_player_grade_globals_definition_xsync_declaration);

/* ---------- public code */

s_player_grade_globals_definition const * player_grade_globals_try_and_get(void)
{
    s_player_grade_globals_definition const * result = NULL;
    if (main_game_loaded_map())
    {
        c_game_tag_defense_push_scope scope(false);
        s_game_globals const * game_globals = scenario_try_and_get_game_globals();
        if (game_globals)
        {
            long player_grade_globals_index = game_globals->player_grade_globals.index;
            if (player_grade_globals_index != NONE)
                result = static_cast<s_player_grade_globals_definition const *>(tag_get(PLAYER_GRADE_GLOBALS_DEFINITION_TAG, player_grade_globals_index));
        }
    }
    return result;
}

char * format_player_sub_grade_definition_block(long tag_index, __int64 block_index, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    s_player_sub_grade_definition const * sub_grade = static_cast<s_player_sub_grade_definition const *>(
        tag_block_get_element_with_size(block, element_index, sizeof(s_player_sub_grade_definition)));
    csnzprintf(buffer, buffer_size, "%d cookies: %s", sub_grade->cookie_threshold, string_id_get_string_const(sub_grade->name));
    return buffer;
}

char * format_player_grade_definition_block(long tag_index, __int64 block_index, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    s_player_grade_definition const * grade = static_cast<s_player_grade_definition const *>(
        tag_block_get_element_with_size(block, element_index, sizeof(s_player_grade_definition)));
    long sub_grade_count = grade->sub_grades.count;
    s_player_sub_grade_definition const * first_sub_grade = sub_grade_count
        ? static_cast<s_player_sub_grade_definition const *>(tag_block_get_element_with_size(&grade->sub_grades, 0, sizeof(s_player_sub_grade_definition)))
        : NULL;
    if (first_sub_grade)
        csnzprintf(buffer, buffer_size, "%d+: %s, etc. (%i sub_grades)", first_sub_grade->cookie_threshold, string_id_get_string_const(first_sub_grade->name), sub_grade_count);
    else
        csnzprintf(buffer, buffer_size, "???: no sub_grades");
    return buffer;
}

bool pggd_postprocess(long tag_index, s_player_grade_globals_definition * definition, bool for_runtime)
{
    assert_decomp(definition, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\player_grade_definitions.cpp", 126);
    return true;
}

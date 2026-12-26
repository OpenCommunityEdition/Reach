#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\game_completion_rewards_definitions.cpp"

/* ---------- headers */

#include "omaha\game\player_rewards\game_completion_rewards_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- prototypes */

static char * format_game_completion_rewards_falloff_point_block(long tag_index, __int64 block_index, s_tag_block * block, long element_index, char * buffer, long buffer_size);
static char * format_game_completion_rewards_definition_block(long tag_index, __int64 block_index, s_tag_block * block, long element_index, char * buffer, long buffer_size);
static bool gcrg_postprocess(long tag_index, s_game_completion_rewards_globals * definition, bool for_editor);

/* ---------- globals */

static s_tag_struct_legacy_vtable const game_completion_rewards_falloff_point_block_vtable =
{
    NULL, NULL, NULL, NULL, NULL, format_game_completion_rewards_falloff_point_block, NULL
};
static s_tag_struct_manual_fixup_definition const game_completion_rewards_falloff_point_block_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_completion_rewards_falloff_point_block_struct_definition_vtable_shim(
    &game_completion_rewards_falloff_point_block_vtable, &game_completion_rewards_falloff_point_block_manual_fixup);

static s_tag_struct_legacy_vtable const game_completion_rewards_definition_block_vtable =
{
    NULL, NULL, NULL, NULL, NULL, format_game_completion_rewards_definition_block, NULL
};
static s_tag_struct_manual_fixup_definition const game_completion_rewards_definition_block_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_completion_rewards_definition_block_struct_definition_vtable_shim(
    &game_completion_rewards_definition_block_vtable, &game_completion_rewards_definition_block_manual_fixup);

static s_tag_struct_legacy_vtable const game_completion_rewards_difficulty_block_vtable = {};
static s_tag_struct_manual_fixup_definition const game_completion_rewards_difficulty_block_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_completion_rewards_difficulty_block_struct_definition_vtable_shim(
    &game_completion_rewards_difficulty_block_vtable, &game_completion_rewards_difficulty_block_manual_fixup);

static s_tag_struct_legacy_vtable const game_completion_rewards_multiplayer_block_vtable = {};
static s_tag_struct_manual_fixup_definition const game_completion_rewards_multiplayer_block_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_completion_rewards_multiplayer_block_struct_definition_vtable_shim(
    &game_completion_rewards_multiplayer_block_vtable, &game_completion_rewards_multiplayer_block_manual_fixup);

static s_tag_struct_legacy_vtable const game_completion_rewards_never_online_block_vtable = {};
static s_tag_struct_manual_fixup_definition const game_completion_rewards_never_online_block_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_completion_rewards_never_online_block_struct_definition_vtable_shim(
    &game_completion_rewards_never_online_block_vtable, &game_completion_rewards_never_online_block_manual_fixup);

static s_tag_struct_legacy_vtable const game_completion_rewards_globals_vtable =
{
    NULL, reinterpret_cast<bool (*)(long, void *, bool)>(gcrg_postprocess)
};
static s_tag_struct_manual_fixup_definition const game_completion_rewards_globals_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_completion_rewards_globals_struct_definition_vtable_shim(
    &game_completion_rewards_globals_vtable, &game_completion_rewards_globals_manual_fixup);

s_tag_group_legacy_vtable legacy_game_completion_rewards_globals_vtable = {};
s_tag_group_stream_definition legacy_game_completion_rewards_globals_stream_definition = {};
s_tag_group_sync_definition legacy_game_completion_rewards_globals_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_game_completion_rewards_globals_vtable_shim(
    &legacy_game_completion_rewards_globals_vtable,
    &legacy_game_completion_rewards_globals_stream_definition,
    &legacy_game_completion_rewards_globals_xsync_declaration);

/* ---------- private code */

static char * format_game_completion_rewards_falloff_point_block(long tag_index, __int64 block_index, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    typedef s_game_completion_rewards_globals::s_falloff_point s_falloff_point;
    s_falloff_point const * point = static_cast<s_falloff_point const *>(tag_block_get_element_with_size(block, element_index, sizeof(s_falloff_point)));
    csnzprintf(buffer, buffer_size, "%d min: %d cpm", point->start_time, point->cookies_per_minute);
    return buffer;
}

static char * format_game_completion_rewards_definition_block(long tag_index, __int64 block_index, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    typedef s_game_completion_rewards_globals::s_reward_definition s_reward_definition;
    s_reward_definition const * definition = static_cast<s_reward_definition const *>(tag_block_get_element_with_size(block, element_index, sizeof(s_reward_definition)));
    if (definition)
    {
        float cookies_per_minute = definition->initial_cookies_per_minute * definition->hopper_scaling_factor;
        csnzprintf(buffer, buffer_size, "%3.1f cpm %+2.0f%% win/%+2.0f%% place",
            cookies_per_minute,
            (definition->winner_scaling_factor - 1.0) * 100.0,
            (definition->performance_scaling_factor - 1.0) * 100.0);
    }
    return buffer;
}

static bool gcrg_postprocess(long tag_index, s_game_completion_rewards_globals * definition, bool for_editor)
{
    assert_tag_debug_untracked_jul_11_2011(146, definition);
    return true;
}


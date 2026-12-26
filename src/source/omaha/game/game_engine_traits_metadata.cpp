#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_traits_metadata.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_traits_metadata.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_variant.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void game_engine_variant_initialize_built_in_metadata(c_game_engine_base_variant * variant, unsigned int variant_size, e_game_engine_type game_engine_type, unsigned __int64 timestamp)
{
#line 24
    assert_tag_debug_untracked_jul_11_2011(24, variant);
    c_static_wchar_string<128> name;
    s_content_item_metadata * metadata = variant->get_metadata();
    name.set(variant->get_metadata()->display.name);
    content_item_metadata_initialize(metadata, _content_item_type_game_variant, sizeof(s_blffile_game_variant), name.get_string(), L"");

    s_content_item_general_metadata * general = &metadata->general;
    switch (game_engine_type)
    {
    case _game_engine_type_custom:
        general->gui_game_mode = _gui_game_mode_custom_games_lobby;
        general->game_mode = _game_mode_multiplayer;
        general->game_engine_type = _game_engine_type_custom;
        break;
    case _game_engine_type_sandbox:
        general->gui_game_mode = _gui_game_mode_map_editor_lobby;
        general->game_mode = _game_mode_multiplayer;
        general->game_engine_type = _game_engine_type_sandbox;
        break;
    case _game_engine_type_campaign:
        general->gui_game_mode = _gui_game_mode_campaign_lobby;
        general->game_mode = _game_mode_campaign;
        general->game_engine_type = _game_engine_type_campaign;
        break;
    case _game_engine_type_survival:
        general->gui_game_mode = _gui_game_mode_survival_lobby;
        general->game_mode = _game_mode_survival;
        general->game_engine_type = _game_engine_type_survival;
        break;
    }

    content_item_metadata_initialize_built_in_history(metadata, timestamp);
    metadata->game_variant.icon_index = NONE;
    update_built_in_metadata(variant, variant_size);
}

void game_engine_variant_update_built_in_metadata(c_game_engine_base_variant * variant, unsigned int variant_size)
{
#line 76
    assert_tag_debug_untracked_jul_11_2011(76, variant);
    update_built_in_metadata(variant, variant_size);
}

void update_built_in_metadata(c_game_engine_base_variant * variant, unsigned int variant_size)
{
    unsigned __int64 uid = game_engine_variant_get_uid(variant, variant_size);
    s_content_item_metadata * metadata = variant->get_metadata();
    metadata->general.uid = uid;
    metadata->general.parent_uid = uid;
    metadata->general.root_uid = uid;
}

/* ---------- private code */

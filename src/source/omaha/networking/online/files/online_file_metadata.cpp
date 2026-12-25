#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_metadata.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_metadata.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_survival_game_engine_icon_index = 37,
    k_sandbox_game_engine_icon_index = 38
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool operator==(s_online_file_general_metadata const & lhs, s_online_file_general_metadata const & rhs)
{
    return lhs.unique_id == rhs.unique_id &&
        lhs.type == rhs.type &&
        lhs.megalo_category_index == rhs.megalo_category_index &&
        lhs.file_size == rhs.file_size &&
        lhs.gui_game_mode == rhs.gui_game_mode &&
        lhs.game_mode == rhs.game_mode &&
        lhs.game_engine_type == rhs.game_engine_type &&
        lhs.map_id == rhs.map_id;
}

bool operator==(s_online_file_metadata const & lhs, s_online_file_metadata const & rhs)
{
    bool equal = lhs.general == rhs.general &&
        lhs.creation_history == rhs.creation_history &&
        lhs.modification_history == rhs.modification_history &&
        lhs.display == rhs.display;

    if (equal)
    {
        switch (lhs.general.type)
        {
        case _content_item_type_film:
        case _content_item_type_film_clip:
            equal = lhs.film == rhs.film;
            break;
        case _content_item_type_game_variant:
            equal = lhs.game_variant == rhs.game_variant;
            break;
        }
    }

    if (equal)
    {
        switch (lhs.general.gui_game_mode)
        {
        case _gui_game_mode_matchmaking_lobby:
            equal = lhs.matchmaking == rhs.matchmaking;
            break;
        case _gui_game_mode_map_editor_lobby:
            equal = lhs.forge == rhs.forge;
            break;
        }
    }

    if (equal)
    {
        switch (lhs.general.game_mode)
        {
        case _game_mode_campaign:
            equal = lhs.campaign == rhs.campaign;
            break;
        case _game_mode_survival:
            equal = lhs.firefight == rhs.firefight;
            break;
        case _game_mode_competitive:
            equal = lhs.multiplayer == rhs.multiplayer;
            break;
        }
    }

    return equal;
}

void online_file_metadata_set_defaults(s_online_file_metadata * metadata)
{
    assert_tag_debug_untracked_jul_11_2011(93, metadata);

    memset(metadata, 0, sizeof(*metadata));
    metadata->general.type = k_content_item_type_none;
    metadata->general.gui_game_mode = k_gui_game_mode_none;
    metadata->general.game_mode = _game_mode_none;
    metadata->general.game_engine_type = _game_engine_type_none;
    metadata->general.map_id = NONE;
}

bool online_file_general_metadata_valid(s_online_file_general_metadata const * general)
{
    assert_tag_debug_untracked_jul_11_2011(107, general);

    bool valid = true;
    valid &= general->type.in_range();
    valid &= general->gui_game_mode.in_range();
    valid &= general->game_mode.in_range();
    valid &= general->game_engine_type.in_range();

    return valid;
}

bool online_file_metadata_valid(s_online_file_metadata const * metadata)
{
    assert_tag_debug_untracked_jul_11_2011(123, metadata);

    s_online_file_general_metadata const * general = &metadata->general;
    bool valid = true;
    valid &= online_file_general_metadata_valid(general);

    if (valid)
    {
        if (general->game_mode == _game_mode_campaign)
        {
            s_content_item_campaign_metadata const * campaign = &metadata->campaign;
            valid &= content_item_campaign_metadata_valid(campaign);
        }
        else if (general->game_mode == _game_mode_survival)
        {
            s_content_item_firefight_metadata const * firefight = &metadata->firefight;
            valid &= content_item_firefight_metadata_valid(firefight);
        }
    }

    return valid;
}

void online_file_metadata_to_content_item_metadata(s_online_file_metadata const * in_metadata, s_content_item_metadata * out_metadata)
{
    assert_tag_debug_untracked_jul_11_2011(155, in_metadata);
    assert_tag_debug_untracked_jul_11_2011(156, out_metadata);

    content_item_metadata_set_defaults(out_metadata);

    s_online_file_general_metadata const * in_general = &in_metadata->general;
    s_content_item_general_metadata * out_general = &out_metadata->general;
    out_general->type = in_general->type;
    out_general->megalo_category_index = in_general->megalo_category_index;
    out_general->file_size = in_general->file_size;
    out_general->gui_game_mode = in_general->gui_game_mode;
    out_general->game_mode = in_general->game_mode;
    out_general->game_engine_type = in_general->game_engine_type;
    out_general->map_id = in_general->map_id;

    out_metadata->creation_history = in_metadata->creation_history;
    out_metadata->modification_history = in_metadata->modification_history;
    out_metadata->display = in_metadata->display;

    if (content_item_metadata_get_category(in_general->type) == _content_item_category_film)
    {
        out_metadata->film = in_metadata->film;
    }
    else if (in_general->type == _content_item_type_game_variant)
    {
        out_metadata->game_variant = in_metadata->game_variant;
    }

    if (in_general->gui_game_mode == _gui_game_mode_matchmaking_lobby)
    {
        out_metadata->matchmaking = in_metadata->matchmaking;
    }
    else if (in_general->gui_game_mode == _gui_game_mode_map_editor_lobby)
    {
        out_metadata->forge = in_metadata->forge;
    }

    if (in_general->game_mode == _game_mode_campaign)
    {
        out_metadata->campaign = in_metadata->campaign;
    }
    else if (in_general->game_mode == _game_mode_survival)
    {
        out_metadata->firefight = in_metadata->firefight;
    }
    else if (in_general->game_mode == _game_mode_competitive)
    {
        out_metadata->multiplayer = in_metadata->multiplayer;
    }
}

long online_file_metadata_get_game_engine_icon_index(s_online_file_metadata const * metadata)
{
    assert_tag_debug_untracked_jul_11_2011(214, metadata);

    long icon_index = NONE;
    if (metadata->general.type == _content_item_type_game_variant)
    {
        if (metadata->general.game_engine_type == _game_engine_type_custom)
        {
            icon_index = metadata->game_variant.icon_index;
        }
        else if (metadata->general.game_engine_type == _game_engine_type_sandbox)
        {
            icon_index = k_sandbox_game_engine_icon_index;
        }
        else if (metadata->general.game_engine_type == _game_engine_type_survival)
        {
            icon_index = k_survival_game_engine_icon_index;
        }
    }

    return icon_index;
}

/* ---------- private code */

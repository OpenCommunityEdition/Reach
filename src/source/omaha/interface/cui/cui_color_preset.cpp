/* ---------- headers */

#include "omaha\interface\cui\cui_color_preset.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\math\color_math.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_color_preset.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool cui_color_preset_get_named_preset(
    s_user_interface_shared_globals const * ui_shared_globals,
    long preset_name,
    argb_color * out_color)
{
    assert_tag_debug_untracked_jul_11_2011(18, out_color);

    bool result = false;

    if (ui_shared_globals != NULL && preset_name != 0 && preset_name != -1)
    {
        for (long index = 0; index < ui_shared_globals->color_presets.count; index++)
        {
            s_user_interface_color_preset const * preset =
                static_cast<s_user_interface_color_preset const *>(
                    tag_block_get_element_with_size(
                        &ui_shared_globals->color_presets,
                        index,
                        sizeof(s_user_interface_color_preset)));
            if (preset->name == preset_name)
            {
                *out_color = preset->color;
                result = true;
                break;
            }
        }
    }

    return result;
}

bool cui_color_preset_get_player_text_tint(
    s_user_interface_shared_globals const * ui_shared_globals,
    long color_index,
    argb_color * out_color)
{
    assert_tag_debug_untracked_jul_11_2011(48, out_color);

    bool result = false;

    if (ui_shared_globals != NULL && ui_shared_globals->color_lists.count != 0)
    {
        s_user_interface_color_list const * color_list =
            static_cast<s_user_interface_color_list const *>(
                tag_block_get_element_with_size(
                    &ui_shared_globals->color_lists,
                    0,
                    sizeof(s_user_interface_color_list)));
        if (color_index >= 0 && color_index < color_list->player_text_tint_colors.count)
        {
            *out_color = *static_cast<argb_color const *>(
                tag_block_get_element_with_size(
                    &color_list->player_text_tint_colors,
                    color_index,
                    sizeof(argb_color)));
            result = true;
        }
    }

    return result;
}

bool cui_color_preset_get_player_bitmap_tint(
    s_user_interface_shared_globals const * ui_shared_globals,
    long color_index,
    argb_color * out_color)
{
    assert_tag_debug_untracked_jul_11_2011(73, out_color);

    bool result = false;

    if (ui_shared_globals != NULL && ui_shared_globals->color_lists.count != 0)
    {
        s_user_interface_color_list const * color_list =
            static_cast<s_user_interface_color_list const *>(
                tag_block_get_element_with_size(
                    &ui_shared_globals->color_lists,
                    0,
                    sizeof(s_user_interface_color_list)));
        if (color_index >= 0 && color_index < color_list->player_bitmap_tint_colors.count)
        {
            *out_color = *static_cast<argb_color const *>(
                tag_block_get_element_with_size(
                    &color_list->player_bitmap_tint_colors,
                    color_index,
                    sizeof(argb_color)));
            result = true;
        }
    }

    return result;
}

bool cui_color_preset_get_team_text_tint(
    c_game_variant const * variant,
    s_user_interface_shared_globals const * ui_shared_globals,
    long team_index,
    argb_color * out_color)
{
    assert_tag_debug_untracked_jul_11_2011(99, out_color);

    e_multiplayer_team team = static_cast<e_multiplayer_team>(team_index);
    bool result = game_engine_variant_team_get_ui_text_tint_color_override(
        variant,
        team,
        true,
        out_color);

    if (!result && ui_shared_globals != NULL && ui_shared_globals->color_lists.count != 0)
    {
        s_user_interface_color_list const * color_list =
            static_cast<s_user_interface_color_list const *>(
                tag_block_get_element_with_size(
                    &ui_shared_globals->color_lists,
                    0,
                    sizeof(s_user_interface_color_list)));
        if (team_index >= 0 && team_index < color_list->team_text_tint_colors.count)
        {
            *out_color = *static_cast<argb_color const *>(
                tag_block_get_element_with_size(
                    &color_list->team_text_tint_colors,
                    team_index,
                    sizeof(argb_color)));
            result = true;
        }
    }

    return result;
}

bool cui_color_preset_get_team_bitmap_tint(
    c_game_variant const * variant,
    s_user_interface_shared_globals const * ui_shared_globals,
    long team_index,
    argb_color * out_color)
{
    assert_tag_debug_untracked_jul_11_2011(127, out_color);

    e_multiplayer_team team = static_cast<e_multiplayer_team>(team_index);
    bool result = game_engine_variant_team_get_ui_bitmap_tint_color_override(
        variant,
        team,
        true,
        out_color);

    if (!result && ui_shared_globals != NULL && ui_shared_globals->color_lists.count != 0)
    {
        s_user_interface_color_list const * color_list =
            static_cast<s_user_interface_color_list const *>(
                tag_block_get_element_with_size(
                    &ui_shared_globals->color_lists,
                    0,
                    sizeof(s_user_interface_color_list)));
        if (team_index >= 0 && team_index < color_list->team_bitmap_tint_colors.count)
        {
            *out_color = *static_cast<argb_color const *>(
                tag_block_get_element_with_size(
                    &color_list->team_bitmap_tint_colors,
                    team_index,
                    sizeof(argb_color)));
            result = true;
        }
    }

    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */

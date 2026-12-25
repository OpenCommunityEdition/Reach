#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_appearance.cpp"

/* ---------- headers */

#include <string.h>

#include "omaha\game\player_appearance.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\player_model_customization.h"
#include "omaha\math\random_math.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_randomize_player_appearance;
bool g_force_model_area[k_player_model_customization_area_count];
e_player_model_customization_area g_force_model_area_override[k_player_model_customization_area_count];

/* ---------- public code */

void player_appearance_initialize(s_player_appearance * player_appearance)
{
    memset(player_appearance, 0, sizeof(*player_appearance));
}

bool player_appearance_valid(s_player_appearance const * player_appearance)
{
    bool valid = true;

    for (long color_index = 0; color_index < NUMBEROF(player_appearance->change_color_index); color_index++)
    {
        valid = valid && player_appearance->change_color_index[color_index].in_range();
    }

    valid = valid && VALID_INDEX(player_appearance->player_model_choice, k_player_model_choice_count);
    valid = valid && VALID_INDEX(player_appearance->emblem_info.foreground_emblem_index, k_maximum_emblem_index);
    valid = valid && VALID_INDEX(player_appearance->emblem_info.background_emblem_index, k_maximum_emblem_index);

    for (e_player_model_customization_area area = static_cast<e_player_model_customization_area>(0); area < NUMBEROF(player_appearance->model_customization); ++area)
    {
        valid = valid && (player_appearance->model_customization[area] == NONE || VALID_INDEX(player_appearance->model_customization[area], k_maximum_player_customization_selections));
    }

    for (e_player_non_model_customization customization = static_cast<e_player_non_model_customization>(0); customization < NUMBEROF(player_appearance->non_model_customization); ++customization)
    {
        valid = valid && (player_appearance->non_model_customization[customization] == NONE || VALID_INDEX(player_appearance->non_model_customization[customization], k_maximum_player_customization_selections));
    }

    valid = valid && player_appearance->emblem_info.emblem_info_flags.valid();
    valid = valid && VALID_INDEX(player_appearance->emblem_info.primary_color_index, k_player_color_index_count);
    valid = valid && VALID_INDEX(player_appearance->emblem_info.secondary_color_index, k_player_color_index_count);
    valid = valid && VALID_INDEX(player_appearance->emblem_info.background_color_index, k_player_color_index_count);
    valid = valid && player_appearance->emblem_info.pad_06 == 0;

    return valid;
}

void player_appearance_randomize(s_player_appearance * player_appearance)
{
    s_player_model_customization_globals_definition const * customization_globals = customization_globals_try_and_get();

    assert_tag_debug_untracked_jul_11_2011(94, player_appearance_valid(player_appearance));

    if (customization_globals)
    {
        for (long color_index = 0; color_index < NUMBEROF(player_appearance->change_color_index); color_index++)
        {
            player_appearance->change_color_index[color_index] = static_cast<e_player_color_index>(_random_range(get_random_seed_address(), "player-model-customization-randomize-change-color-index", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 100, 0, k_player_color_index_count));
        }

        player_appearance->player_model_choice = static_cast<e_player_model_choice>(_random_range(get_random_seed_address(), "player-model-customization-randomize-model", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 103, 0, k_player_model_choice_count));
        player_appearance->emblem_info.foreground_emblem_index = static_cast<unsigned char>(_random_range(get_random_seed_address(), "player-model-customization-randomize-foreground-emblem-index", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 104, 0, k_maximum_emblem_index));
        player_appearance->emblem_info.background_emblem_index = static_cast<unsigned char>(_random_range(get_random_seed_address(), "player-model-customization-randomize-background-emblem-index", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 105, 0, k_maximum_emblem_index));

        for (e_player_model_customization_area area = static_cast<e_player_model_customization_area>(0); area < NUMBEROF(player_appearance->model_customization); area++)
        {
            player_appearance->model_customization[area] = static_cast<char>(_random_range(get_random_seed_address(), "player-model-customization-randomize-model-area", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 114, 0, k_maximum_player_customization_selections));
        }

        for (e_player_non_model_customization customization = static_cast<e_player_non_model_customization>(0); customization < NUMBEROF(player_appearance->non_model_customization); customization++)
        {
            player_appearance->non_model_customization[customization] = static_cast<char>(_random_range(get_random_seed_address(), "player-model-customization-randomize-non-model-area", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 124, 0, k_maximum_player_customization_selections));
        }

        for (long flag_index = 0; flag_index < k_emblem_info_flags_count; flag_index++)
        {
            player_appearance->emblem_info.emblem_info_flags.set(static_cast<e_emblem_info_flags>(flag_index), _random_boolean(get_random_seed_address(), "player-model-customization-randomize-emblem-flag", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 129));
        }

        player_appearance->emblem_info.primary_color_index = static_cast<e_player_color_index>(_random_range(get_random_seed_address(), "player-model-customization-randomize-primary-color-index", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 132, 0, k_player_color_index_count));
        player_appearance->emblem_info.secondary_color_index = static_cast<e_player_color_index>(_random_range(get_random_seed_address(), "player-model-customization-randomize-secondary-color-index", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 133, 0, k_player_color_index_count));
        player_appearance->emblem_info.background_color_index = static_cast<e_player_color_index>(_random_range(get_random_seed_address(), "player-model-customization-randomize-background-color-index", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 134, 0, k_player_color_index_count));

        player_appearance->flags.set(_player_appearance_female_voice_bit, _random_boolean(get_random_seed_address(), "player-model-customization-randomize-female-voice", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 136));
    }

    assert_tag_debug_untracked_jul_11_2011(140, player_appearance_valid(player_appearance));
}

void player_appearance_override_for_debug(s_player_appearance * player_appearance)
{
    if (g_randomize_player_appearance)
    {
        player_appearance_randomize(player_appearance);
    }

    for (e_player_model_customization_area area = static_cast<e_player_model_customization_area>(0); area < NUMBEROF(g_force_model_area); area++)
    {
        if (g_force_model_area[area])
        {
            player_appearance->model_customization[area] = static_cast<char>(g_force_model_area_override[area]);
        }
    }
}

void player_appearance_force_model_area(long area, long selection_name)
{
    s_player_customization_description description(static_cast<e_player_model_customization_area>(area));

    g_force_model_area_override[area] = static_cast<e_player_model_customization_area>(player_model_customization_get_player_customization_selection_index(&description, selection_name));
    g_force_model_area[area] = true;
}

void player_appearance_force_model_area_disable(long area)
{
    g_force_model_area[area] = false;
}

/* ---------- private code */


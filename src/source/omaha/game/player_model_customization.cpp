#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_model_customization.cpp"

/* ---------- headers */

#include "omaha\game\player_model_customization.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\game\survival_mode.h"
#include "omaha\main\main_game.h"
#include "omaha\models\model_definitions.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- definitions */

typedef c_flags_no_init<short, unsigned short, k_maximum_model_customization_region_permutations> t_hidden_region_flags;

/* ---------- prototypes */

long find_matching_customization_selection(s_tag_block const * selections, long selection_name);
void apply_customization_selection(s_model_customization_selection const * selection, s_object_placement_data * placement_data, bool male);
void apply_customization_selection(s_tag_block const * permutations, s_object_placement_data * placement_data, bool male);
void apply_customization_region_permutation(s_model_customization_player_region_permutation const * customization_region, s_object_placement_data * placement_data);

/* ---------- globals */

static s_tag_struct_legacy_vtable const customized_model_player_bits_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const customized_model_player_bits_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim customized_model_player_bits_block_struct_definition_vtable_shim(
    &customized_model_player_bits_block_struct_definition_legacy_vtable,
    &customized_model_player_bits_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const customized_model_selection_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const customized_model_selection_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim customized_model_selection_block_struct_definition_vtable_shim(
    &customized_model_selection_block_struct_definition_legacy_vtable,
    &customized_model_selection_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const player_model_customization_globals_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const player_model_customization_globals_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim player_model_customization_globals_struct_definition_vtable_shim(
    &player_model_customization_globals_struct_definition_legacy_vtable,
    &player_model_customization_globals_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_player_model_customization_globals_vtable;
s_tag_group_stream_definition legacy_player_model_customization_globals_stream_definition;
s_tag_group_sync_definition legacy_player_model_customization_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_player_model_customization_globals_vtable_shim(
    &legacy_player_model_customization_globals_vtable,
    &legacy_player_model_customization_globals_stream_definition,
    &legacy_player_model_customization_globals_xsync_declaration);

/* ---------- public code */

void player_model_customization_get_overrides_for_placement(s_player_appearance const * appearance, e_player_character_type character_type, s_object_placement_data * placement_data)
{
    assert_tag_debug_untracked_jul_11_2011(76, appearance!=NULL);
    assert_tag_debug_untracked_jul_11_2011(77, placement_data!=NULL);

    s_game_globals const * game_globals = scenario_try_and_get_game_globals();
    if (game_globals && character_type != _player_character_type_monitor)
    {
        s_player_model_customization_globals_definition const * customization_globals = game_globals->player_model_customization_globals.index != NONE
            ? static_cast<s_player_model_customization_globals_definition const *>(tag_get(PLAYER_MODEL_CUSTOMIZATION_GLOBALS_DEFINITION_TAG, game_globals->player_model_customization_globals.index))
            : NULL;
        if (customization_globals)
        {
            e_player_model_choice model_choice = appearance->player_model_choice;
            bool is_male = !appearance->flags.test(_player_appearance_female_voice_bit);
            if (player_character_type_is_spartan(character_type))
            {
                model_choice = _player_model_choice_spartan;
            }
            else if (player_character_type_is_elite(character_type))
            {
                model_choice = _player_model_choice_elite;
            }

            // Apply the selected model's defaults before the player's overrides.
            s_object_definition const * object_definition;
            s_model_definition const * model;
            {
                s_player_customization_choices const * choices = reinterpret_cast<s_player_customization_choices const *>(appearance->model_customization);
                object_definition = static_cast<s_object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, placement_data->definition_index));
                model = object_definition
                    ? static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, object_definition->model_definition_index))
                    : NULL;
                if (model)
                {
                    s_model_customization_player_region_permutation customization_region;
                    customization_region.permutation_name = -1;
                    for (long index = 0; index < model->runtime_regions.count; index++)
                    {
                        s_model_region const * region = static_cast<s_model_region const *>(tag_block_get_element_with_size(&model->runtime_regions, index, sizeof(s_model_region)));
                        customization_region.region_name = region->name;
                        apply_customization_region_permutation(&customization_region, placement_data);
                    }
                }

                {
                    s_tag_block const * defaults = NULL;
                    switch (model_choice)
                    {
                    case _player_model_choice_spartan:
                        defaults = &customization_globals->spartan_model_defaults;
                        break;
                    case _player_model_choice_elite:
                        defaults = &customization_globals->elite_model_defaults;
                        break;
                    }
                    if (defaults)
                    {
                        apply_customization_selection(defaults, placement_data, is_male);
                    }
                }

                switch (model_choice)
                {
                case _player_model_choice_spartan:
                    {
                        s_tag_block const * gender_selections;
                        if (is_male)
                        {
                            gender_selections = &customization_globals->male_spartan_selections;
                        }
                        else
                        {
                            gender_selections = &customization_globals->female_spartan_selections;
                        }
                        apply_customization_selection(gender_selections, placement_data, is_male);
                        break;
                    }
                }

                for (e_player_model_customization_area area = static_cast<e_player_model_customization_area>(0); area < k_player_model_customization_area_count; area++)
                {
                    bool apply_selection;
                    switch (model_choice)
                    {
                    case _player_model_choice_spartan:
                        apply_selection = area != _player_model_customization_area_elite;
                        break;
                    case _player_model_choice_elite:
                        apply_selection = area == _player_model_customization_area_elite;
                        break;
                    }
                    if (apply_selection)
                    {
                        if (VALID_INDEX(choices->model[area], customization_globals->model_selections[area].count))
                        {
                            s_model_customization_selection const * selection = static_cast<s_model_customization_selection const *>(tag_block_get_element_with_size(&customization_globals->model_selections[area], choices->model[area], sizeof(s_model_customization_selection)));
                            apply_customization_selection(selection, placement_data, is_male);
                        }
                        else
                        {
                            e_event_level level = _event_warning;
                            if (choices->model[area] == NONE)
                            {
                                level = _event_verbose;
                            }
                            generate_event(level, "networking:game:players: player model customization choice %d/%d is unavailable", area, choices->model[area]);
                        }
                    }
                }

                {
                    long effect_index = NONE;
                    s_tag_block const * armor_effects = NULL;
                    switch (model_choice)
                    {
                    case _player_model_choice_spartan:
                        effect_index = choices->non_model[_player_non_model_customization_spartan_armor_effect];
                        armor_effects = &customization_globals->spartan_armor_effect_selections;
                        break;
                    case _player_model_choice_elite:
                        effect_index = choices->non_model[_player_non_model_customization_elite_armor_effect];
                        armor_effects = &customization_globals->elite_armor_effect_selections;
                        break;
                    }
                    if (armor_effects && VALID_INDEX(effect_index, armor_effects->count))
                    {
                        s_model_customization_selection const * selection = static_cast<s_model_customization_selection const *>(tag_block_get_element_with_size(armor_effects, effect_index, sizeof(s_model_customization_selection)));
                        apply_customization_selection(selection, placement_data, is_male);
                    }
                    else if (armor_effects)
                    {
                        e_event_level level = _event_warning;
                        if (effect_index == NONE)
                        {
                            level = _event_verbose;
                        }
                        generate_event(level, "networking:game:players: %s armor effect choice %d was set but is unavailable",
                            model_choice == _player_model_choice_spartan ? "spartan" : "elite", effect_index);
                    }
                }
            }

        }
    }
}

long player_model_customization_get_player_customization_selection_index(s_player_customization_description const * description, long selection_name)
{
    long result = NONE;
    if (description->type == _player_customization_type_model)
    {
        result = player_model_customization_get_player_model_customization_selection_index(description->model_area, selection_name);
    }
    else if (description->type == _player_customization_type_non_model)
    {
        result = player_model_customization_get_player_non_model_customization_selection_index(description->non_model_customization, selection_name);
    }
    else if (description->type == _player_customization_type_visor)
    {
        result = player_model_customization_get_player_visor_customization_selection_index(selection_name);
    }
    return result;
}

long player_model_customization_get_player_customization_string_id(s_player_customization_description const * description, long selection_index)
{
    long result = NONE;
    if (description->type == _player_customization_type_model)
    {
        result = player_model_customization_get_player_model_customization_string_id(description->model_area, selection_index);
    }
    else if (description->type == _player_customization_type_non_model)
    {
        result = player_model_customization_get_player_non_model_customization_string_id(description->non_model_customization, selection_index);
    }
    else if (description->type == _player_customization_type_visor)
    {
        result = player_model_customization_get_player_visor_customization_string_id(selection_index);
    }
    return result;
}

long player_model_customization_get_player_model_customization_selection_index(e_player_model_customization_area area, long selection_name)
{
    long matched_index = NONE;
    s_player_model_customization_globals_definition const * customization_globals = customization_globals_try_and_get();
    if (customization_globals && VALID_INDEX(area, k_player_model_customization_area_count))
    {
        matched_index = find_matching_customization_selection(&customization_globals->model_selections[area], selection_name);
    }
    return matched_index;
}

long player_model_customization_get_player_model_customization_string_id(e_player_model_customization_area area, long selection_index)
{
    long selection_name = NONE;
    s_player_model_customization_globals_definition const * customization_globals = customization_globals_try_and_get();
    if (customization_globals && VALID_INDEX(area, k_player_model_customization_area_count)
        && VALID_INDEX(selection_index, customization_globals->model_selections[area].count))
    {
        s_model_customization_selection const * selection = static_cast<s_model_customization_selection const *>(tag_block_get_element_with_size(&customization_globals->model_selections[area], selection_index, sizeof(s_model_customization_selection)));
        selection_name = selection->name;
    }
    return selection_name;
}

long player_model_customization_get_player_non_model_customization_selection_index(e_player_non_model_customization customization, long selection_name)
{
    long matching_selection_index = NONE;
    s_player_model_customization_globals_definition const * customization_globals = customization_globals_try_and_get();
    if (customization_globals)
    {
        if (customization == _player_non_model_customization_spartan_armor_effect || customization == _player_non_model_customization_elite_armor_effect)
        {
            s_tag_block const * selections = NULL;
            if (customization == _player_non_model_customization_spartan_armor_effect)
            {
                selections = &customization_globals->spartan_armor_effect_selections;
            }
            else if (customization == _player_non_model_customization_elite_armor_effect)
            {
                selections = &customization_globals->elite_armor_effect_selections;
            }

            if (selections)
            {
                matching_selection_index = find_matching_customization_selection(selections, selection_name);
            }
        }
        else if (customization == _player_non_model_customization_spartan_voice)
        {
            s_survival_mode_globals_definition const * survival_globals;
            s_tag_block const * voices;
            {
                s_game_globals const * game_globals = scenario_try_and_get_game_globals();
                survival_globals = game_globals
                    ? (game_globals->survival_mode_globals.index != NONE
                        ? static_cast<s_survival_mode_globals_definition const *>(tag_get(SURVIVAL_MODE_GLOBALS_DEFINITION_TAG, game_globals->survival_mode_globals.index))
                        : NULL)
                    : NULL;
                voices = survival_globals ? &survival_globals->spartan_voices : NULL;
            }

            if (voices)
            {
                for (long index = 0; index < voices->count; index++)
                {
                    s_survival_spartan_voice const * voice = static_cast<s_survival_spartan_voice const *>(tag_block_get_element_with_size(&survival_globals->spartan_voices, index, sizeof(s_survival_spartan_voice)));
                    if (voice->name == selection_name)
                    {
                        matching_selection_index = index;
                        break;
                    }
                }
            }
        }
    }
    return matching_selection_index;
}

long player_model_customization_get_player_non_model_customization_string_id(e_player_non_model_customization customization, long selection_index)
{
    long selection_name = NONE;
    s_player_model_customization_globals_definition const * customization_globals = customization_globals_try_and_get();
    if (customization_globals && VALID_INDEX(customization, k_player_non_model_customization_count))
    {
        if (customization == _player_non_model_customization_spartan_armor_effect || customization == _player_non_model_customization_elite_armor_effect)
        {
            s_tag_block const * selections = NULL;
            if (customization == _player_non_model_customization_spartan_armor_effect)
            {
                selections = &customization_globals->spartan_armor_effect_selections;
            }
            else if (customization == _player_non_model_customization_elite_armor_effect)
            {
                selections = &customization_globals->elite_armor_effect_selections;
            }

            if (selections && VALID_INDEX(selection_index, selections->count))
            {
                s_model_customization_selection const * selection = static_cast<s_model_customization_selection const *>(tag_block_get_element_with_size(selections, selection_index, sizeof(s_model_customization_selection)));
                selection_name = selection->name;
            }
        }
        else if (customization == _player_non_model_customization_spartan_voice)
        {
            s_survival_mode_globals_definition const * survival_globals;
            s_tag_block const * voices;
            {
                s_game_globals const * game_globals = scenario_try_and_get_game_globals();
                survival_globals = game_globals
                    ? (game_globals->survival_mode_globals.index != NONE
                        ? static_cast<s_survival_mode_globals_definition const *>(tag_get(SURVIVAL_MODE_GLOBALS_DEFINITION_TAG, game_globals->survival_mode_globals.index))
                        : NULL)
                    : NULL;
                voices = survival_globals ? &survival_globals->spartan_voices : NULL;
            }

            if (voices && VALID_INDEX(selection_index, voices->count))
            {
                s_survival_spartan_voice const * voice = static_cast<s_survival_spartan_voice const *>(tag_block_get_element_with_size(&survival_globals->spartan_voices, selection_index, sizeof(s_survival_spartan_voice)));
                selection_name = voice->name;
            }
        }
    }
    return selection_name;
}

long player_model_customization_get_player_visor_customization_selection_index(long selection_name)
{
    long result = NONE;
    s_game_globals const * game_globals = scenario_try_and_get_game_globals();
    if (game_globals && selection_name != -1)
    {
        s_tag_block const * colors = &game_globals->visor_colors;
        for (long index = 0; index < colors->count; index++)
        {
            s_multiplayer_visor_color const * color = static_cast<s_multiplayer_visor_color const *>(tag_block_get_element_with_size(&game_globals->visor_colors, index, sizeof(s_multiplayer_visor_color)));
            if (color->name == selection_name)
            {
                result = index;
                break;
            }
        }
    }
    return result;
}

long player_model_customization_get_player_visor_customization_string_id(long selection_index)
{
    long result = NONE;
    s_game_globals const * game_globals = scenario_try_and_get_game_globals();
    if (game_globals && VALID_INDEX(selection_index, game_globals->visor_colors.count))
    {
        s_multiplayer_visor_color const * color = static_cast<s_multiplayer_visor_color const *>(tag_block_get_element_with_size(&game_globals->visor_colors, selection_index, sizeof(s_multiplayer_visor_color)));
        result = color->name;
    }
    return result;
}

/* ---------- private code */

s_player_model_customization_globals_definition const * customization_globals_try_and_get(void)
{
    s_player_model_customization_globals_definition const * customization_globals = NULL;
    if (main_game_loaded_map())
    {
        c_game_tag_defense_push_scope tag_defense(false);
        s_game_globals const * game_globals = scenario_try_and_get_game_globals();
        if (game_globals)
        {
            customization_globals = game_globals->player_model_customization_globals.index != NONE
                ? static_cast<s_player_model_customization_globals_definition const *>(tag_get(PLAYER_MODEL_CUSTOMIZATION_GLOBALS_DEFINITION_TAG, game_globals->player_model_customization_globals.index))
                : NULL;
        }
    }
    return customization_globals;
}

long find_matching_customization_selection(s_tag_block const * selections, long selection_name)
{
    long result = NONE;
    for (long index = 0; index < selections->count; index++)
    {
        s_model_customization_selection const * selection = static_cast<s_model_customization_selection const *>(tag_block_get_element_with_size(selections, index, sizeof(s_model_customization_selection)));
        if (selection->name == selection_name)
        {
            result = index;
            break;
        }
    }
    return result;
}

void apply_customization_selection(s_model_customization_selection const * selection, s_object_placement_data * placement_data, bool male)
{
    apply_customization_selection(&selection->region_permutations, placement_data, male);
}

void apply_customization_selection(s_tag_block const * permutations, s_object_placement_data * placement_data, bool male)
{
    for (long index = 0; index < permutations->count; index++)
    {
        s_model_customization_player_region_permutation const * permutation = static_cast<s_model_customization_player_region_permutation const *>(tag_block_get_element_with_size(permutations, index, sizeof(s_model_customization_player_region_permutation)));

        vassert_tag_debug_untracked_jul_11_2011(580,
            VALID_INDEX(placement_data->region_permutation_count, NUMBEROF(placement_data->region_permutations)),
            "VALID_INDEX( placement_data->model_customization_override_count, NUMBEROF(placement_data->model_customization_overrides))");

        if ((!permutation->flags.test(_model_customization_player_permutation_male_only_bit) || male)
            && (!permutation->flags.test(_model_customization_player_permutation_female_only_bit) || !male))
        {
            apply_customization_region_permutation(permutation, placement_data);
        }
    }
}

void apply_customization_region_permutation(s_model_customization_player_region_permutation const * customization_region, s_object_placement_data * placement_data)
{
    assert_tag_debug_untracked_jul_11_2011(596, customization_region);

    long customization_region_index = NONE;
    s_object_definition const * object_definition = static_cast<s_object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, placement_data->definition_index));
    s_model_definition const * model = object_definition
        ? static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, object_definition->model_definition_index))
        : NULL;
    if (model)
    {
        for (long index = 0; index < model->runtime_regions.count; index++)
        {
            s_model_region const * region = static_cast<s_model_region const *>(tag_block_get_element_with_size(&model->runtime_regions, index, sizeof(s_model_region)));
            if (region->name == customization_region->region_name)
            {
                customization_region_index = index;
                break;
            }
        }
    }

    if (VALID_INDEX(customization_region_index, k_maximum_model_customization_region_permutations))
    {
        // The hidden-region mask begins immediately after the 16 override pairs.
        if (customization_region->permutation_name == -1)
        {
            reinterpret_cast<t_hidden_region_flags *>(placement_data->pad_12C)->set(static_cast<short>(customization_region_index), true);
        }
        else
        {
            reinterpret_cast<t_hidden_region_flags *>(placement_data->pad_12C)->set(static_cast<short>(customization_region_index), false);

            long override_index = NONE;
            for (long index = 0; index < placement_data->region_permutation_count; index++)
            {
                if (placement_data->region_permutations[index].region_name == customization_region->region_name)
                {
                    override_index = index;
                    break;
                }
            }

            if (override_index == NONE && placement_data->region_permutation_count < NUMBEROF(placement_data->region_permutations))
            {
                override_index = placement_data->region_permutation_count;
                placement_data->region_permutation_count++;
            }

            if (VALID_INDEX(override_index, NUMBEROF(placement_data->region_permutations)))
            {
                placement_data->region_permutations[override_index].region_name = customization_region->region_name;
                placement_data->region_permutations[override_index].permutation_name = customization_region->permutation_name;
            }
            else
            {
                generate_event(_event_error, "apply_customization_region_permutation: can't apply customization - out of storage");
            }
        }
    }
    else
    {
        generate_event(_event_error, "apply_customization_region_permutation: tried to customize a region that doesn't exist");
    }
}

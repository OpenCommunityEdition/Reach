/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\ai\ai_globals.h"
#include "omaha\ai\ai_script.h"
#include "omaha\ai\ai.h"
#include "omaha\ai\squad_definitions.h"
#include "omaha\ai\squads.h"
#include "omaha\ai\wave_template_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_survival.h"
#include "omaha\game\survival_mode.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_field_locator.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\wave_template_definitions.cpp"

/* ---------- constants */

enum
{
    k_wave_template_group_tag = 'wave',
};

#define AI_INDEX_TYPE(index) (((index) & 0xE0000000) >> 29)

/* ---------- definitions */

/* ---------- prototypes */

void ai_place_wave_internal(
    long wave_template_index,
    long squad_group_index,
    long max_squad_count,
    bool place_in_limbo);

bool wave_template_squad_specification_valid(
    s_ai_wave_squad_definition const * squad_specification,
    bool check_min_count,
    bool check_max_count,
    short placed_count);

bool wave_template_squad_spawn_valid(
    s_ai_wave_squad_definition const * squad_specification,
    long squad_index);

/* ---------- globals */

char const * global_wave_placement_filter_strings[] =
{
    "None",
    "Heavy Infantry",
    "Boss Infantry",
    "Light Vehicle",
    "Heavy Vehicle",
    "Flying Infantry",
    "Flying Vehicle",
    "Bonus",
};

c_tag_struct_vtable<c_null_tag_vtable> wave_squad_specification_struct_struct_struct_vtable;
c_tag_group_vtable<c_null_tag_vtable> wave_template_vtable;
c_tag_struct_vtable<c_null_tag_vtable> wave_template_block_struct_struct_vtable;

static s_tag_reference_definition wave_squad_template_reference = { 0, 'sqtm' };

s_string_list_definition wave_placement_filter_enum =
{
    "wave_placement_filter_enum", NUMBEROF(global_wave_placement_filter_strings),
    global_wave_placement_filter_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 45 }
};

static s_tag_field wave_squad_specification_fields[] =
{
    { _field_tag_reference, "squad template^", &wave_squad_template_reference },
    { _field_struct, "spawn conditions", &ai_spawn_conditions_struct },
    { _field_short_integer, "weight#The relative weight given to this squad spawning" },
    { _field_explanation, "MIN/MAX SPAWN COUNTS",
        "When spawning a number of squads from this wave template, try and spawn at least the minimum number, "
        "and at most the maximum number. Once these min/max bounds have been met, probabilistic distribution will continue." },
    { _field_char_integer, "min spawn#Spawn AT LEAST this number of squads. Value of 0 means \"no minimum\"" },
    { _field_char_integer, "max spawn#Spawn NO MORE THAN this number of squads. Value of 0 means \"no maximum\"" },
    { _field_long_enum, "placement filter#Filter where this squad specification can spawn by matching this value "
        "with the values in squad definitions in the scenario", &wave_placement_filter_enum },
    { _field_terminator }
};

static s_tag_struct_definition wave_squad_specification_struct_struct =
{
    "wave_squad_specification_struct_struct", "wave_squad_specification_struct_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 52,
    { { 0x55990120, 0x27804544, 0x9145EB6F, 0xBFA6A0A3 } },
    wave_squad_specification_fields, sizeof(s_ai_wave_squad_definition), "sizeof(s_ai_wave_squad_definition)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &wave_squad_specification_struct_struct_struct_vtable
};

static s_tag_block_definition wave_squad_specification_struct =
{
    "wave_squad_specification_struct", "wave_squad_specification_struct",
    k_maximum_squad_specifications_per_wave, "k_max_squad_specifications_per_wave",
    &wave_squad_specification_struct_struct
};

static s_tag_field wave_template_fields[] =
{
    { _field_block, "squad specifications", &wave_squad_specification_struct },
    { _field_terminator }
};

static s_tag_struct_definition wave_template_block_struct =
{
    "wave_template_block_struct", "wave_template_block_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 83,
    { { 0xB82E4294, 0x71E441F2, 0x9CE4C7D4, 0x916B76B7 } },
    wave_template_fields, sizeof(s_ai_wave_template_definition), "sizeof(s_ai_wave_template_definition)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &wave_template_block_struct_struct_vtable
};

static s_tag_block_definition wave_template_block =
{
    "wave_template_block", "wave_template_block", 1, "1", &wave_template_block_struct
};

s_tag_group wave_template_group =
{
    "wave_template", 7, k_wave_template_group_tag, -1, 1, false,
    &wave_template_vtable, &wave_template_block
};

/* ---------- public code */

void ai_place_wave(long wave_template_index, long squad_group_index)
{
    ai_place_wave_internal(wave_template_index, squad_group_index, NONE, false);
}

void ai_place_wave2(long wave_template_index, long squad_group_index, long max_squad_count)
{
    ai_place_wave_internal(wave_template_index, squad_group_index, max_squad_count, false);
}

void ai_place_wave_in_limbo(long wave_template_index, long squad_group_index)
{
    ai_place_wave_internal(wave_template_index, squad_group_index, NONE, true);
}

void ai_place_wave_in_limbo2(long wave_template_index, long squad_group_index, long max_squad_count)
{
    ai_place_wave_internal(wave_template_index, squad_group_index, max_squad_count, true);
}

void ai_place_wave_internal(
    long wave_template_index,
    long squad_group_index,
    long max_squad_count,
    bool place_in_limbo)
{
    if (wave_template_index != NONE)
    {
        s_survival_mode_wave_template_definition const * wave_definition =
            survival_mode_get_wave_template_definition(wave_template_index);
        if (wave_definition != NULL && wave_definition->wave_template.index != NONE)
        {
            s_ai_wave_template_definition * wave_template_def = static_cast<s_ai_wave_template_definition *>(
                tag_get(k_wave_template_group_tag, wave_definition->wave_template.index));
            assert_tag_debug_untracked_jul_11_2011(175, wave_template_def);

            if (AI_INDEX_TYPE(squad_group_index) == _ai_index_squad_group)
            {
                c_static_stack<long, k_maximum_spawn_squads_per_wave> spawn_squads;
                short squad_spawn_count = 0;
                short min_count = 0;
                short max_squad_count_limit = 0;
                bool more_to_spawn = true;
                c_big_flags_typed_no_init<long, k_maximum_spawn_squads_per_wave> available_spawn_squads;
                available_spawn_squads.clear();
                short spec_counts[k_maximum_squad_specifications_per_wave];
                memset(spec_counts, 0, sizeof(spec_counts));
                squad_create_options create_options;
                squad_clear_create_options(&create_options);
                SET_FLAG(create_options.flags, 1, true);
                SET_FLAG(create_options.flags, 4, place_in_limbo);

                for (short spec_index = 0; spec_index < wave_template_def->squad_specifications.count; spec_index++)
                {
                    s_ai_wave_squad_definition * squad_specification = static_cast<s_ai_wave_squad_definition *>(
                        tag_block_get_element_with_size(
                            &wave_template_def->squad_specifications,
                            spec_index,
                            sizeof(s_ai_wave_squad_definition)));

                    if (wave_template_squad_specification_valid(squad_specification, false, false, 0))
                    {
                        if (min_count < 32767)
                        {
                            if (squad_specification->min_spawn_count <= 0)
                            {
                                min_count = 32767;
                            }
                            else
                            {
                                min_count += squad_specification->min_spawn_count;
                            }
                        }

                        if (max_squad_count_limit < 32767)
                        {
                            if (squad_specification->max_spawn_count <= 0)
                            {
                                max_squad_count_limit = 32767;
                            }
                            else
                            {
                                max_squad_count_limit += squad_specification->max_spawn_count;
                            }
                        }
                    }
                }

                {
                    ai_index_squad_iterator squad_iterator;
                    ai_index_squad_iterator_new(squad_group_index, &squad_iterator);
                    while (ai_index_squad_iterator_next(&squad_iterator) != NULL)
                    {
                        s_squad_definition * squad_definition = static_cast<s_squad_definition *>(
                            tag_block_get_element_with_size(
                                &global_scenario_get()->squads,
                                DATUM_INDEX_TO_ABSOLUTE_INDEX(squad_iterator.squad_index),
                                sizeof(s_squad_definition)));
                        if (!squad_definition->flags.test(_squad_flag_bit_8))
                        {
                            spawn_squads.push_back(squad_iterator.squad_index);
                        }
                    }
                }

                if (spawn_squads.count() > 0)
                {
                    available_spawn_squads.set_range(0, spawn_squads.count() - 1, true);
                }
                else
                {
                    more_to_spawn = false;
                    generate_event(
                        _event_error,
                        "ai:design: no valid squads to spawn wave %s",
                        string_id_get_string_const(wave_definition->name));
                }

                while (more_to_spawn)
                {
                    bool max_satisfied = (squad_spawn_count >= max_squad_count_limit);
                    bool min_met = (squad_spawn_count >= min_count) || max_satisfied;
                    short weight_total = 0;

                    more_to_spawn = false;

                    for (short spec_index = 0; spec_index < wave_template_def->squad_specifications.count; spec_index++)
                    {
                        s_ai_wave_squad_definition * squad_specification = static_cast<s_ai_wave_squad_definition *>(
                            tag_block_get_element_with_size(
                                &wave_template_def->squad_specifications,
                                spec_index,
                                sizeof(s_ai_wave_squad_definition)));

                        if (wave_template_squad_specification_valid(
                                squad_specification,
                                !min_met,
                                !max_satisfied,
                                spec_counts[spec_index]))
                        {
                            weight_total += squad_specification->spawn_weight;
                        }
                    }

                    if (weight_total > 0)
                    {
                        short dice_roll = _random_range(
                            get_random_seed_address(),
                            "wave-placement",
                            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                            283,
                            0,
                            weight_total);

                        for (short spec_index = 0; spec_index < wave_template_def->squad_specifications.count; spec_index++)
                        {
                            s_ai_wave_squad_definition * squad_specification = static_cast<s_ai_wave_squad_definition *>(
                                tag_block_get_element_with_size(
                                    &wave_template_def->squad_specifications,
                                    spec_index,
                                    sizeof(s_ai_wave_squad_definition)));

                            if (wave_template_squad_specification_valid(
                                    squad_specification,
                                    !min_met,
                                    !max_satisfied,
                                    spec_counts[spec_index]))
                            {
                                dice_roll -= squad_specification->spawn_weight;
                                if (dice_roll < 0)
                                {
                                    long target_squad_index = NONE;
                                    short stack_index = 0;
                                    c_big_flags_typed_no_init<long, k_maximum_spawn_squads_per_wave> matching_flags;
                                    matching_flags.clear();

                                    for (long * spawn_squad_num_ptr = spawn_squads.begin();
                                         spawn_squad_num_ptr != spawn_squads.end();
                                         spawn_squad_num_ptr++, stack_index++)
                                    {
                                        assert_tag_debug_untracked_jul_11_2011(309, *spawn_squad_num_ptr != NONE);
                                        if (wave_template_squad_spawn_valid(squad_specification, *spawn_squad_num_ptr))
                                        {
                                            matching_flags.set(stack_index, true);
                                        }
                                    }

                                    {
                                        c_big_flags_typed_no_init<long, k_maximum_spawn_squads_per_wave> combined_flags;
                                        combined_flags = matching_flags;
                                        combined_flags &= available_spawn_squads;
                                        if (combined_flags.count_set() > 0)
                                        {
                                            matching_flags = combined_flags;
                                        }
                                        else
                                        {
                                            generate_event(
                                                _event_error,
                                                "ai:design: not enough valid squads to spawn wave %s",
                                                string_id_get_string_const(wave_definition->name));
                                        }

                                        {
                                            short random_index = _random_range(
                                                get_random_seed_address(),
                                                "wave-spawn-squad",
                                                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                                                333,
                                                0,
                                                static_cast<short>(matching_flags.count_set()));

                                            while (random_index > 0)
                                            {
                                                matching_flags.set(matching_flags.get_lowest_bit_set(), false);
                                                random_index--;
                                            }

                                            long chosen_bit = matching_flags.get_lowest_bit_set();
                                            if (chosen_bit != NONE)
                                            {
                                                target_squad_index = spawn_squads[chosen_bit];
                                                available_spawn_squads.set(chosen_bit, false);
                                            }
                                        }
                                    }

                                    if (target_squad_index != NONE)
                                    {
                                        assert_tag_debug_untracked_jul_11_2011(354, squad_specification->squad_template.index!=NONE);
                                        create_options.squad_template_index = squad_specification->squad_template.index;
                                        squad_create(target_squad_index, &create_options);
                                        ai_global_state->last_placed_squad_index = target_squad_index;
                                    }
                                    else
                                    {
                                        generate_event(
                                            _event_error,
                                            "ai:design: could not find squad with filter %s to spawn squad specification in wave %s",
                                            global_wave_placement_filter_strings[squad_specification->placement_filter],
                                            string_id_get_string_const(wave_definition->name));
                                    }

                                    squad_spawn_count++;
                                    spec_counts[spec_index]++;
                                    more_to_spawn = (squad_spawn_count < max_squad_count);
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            else
            {
                generate_event(
                    _event_error,
                    "ai:design: ai_place_wave requires a squad group from which to select the potential spawning squads");
            }
        }
        else
        {
            generate_event(
                _event_error,
                "ai:design: ai_place_wave could not find the wave template %d",
                wave_template_index);
        }
    }
}

bool wave_template_squad_specification_valid(
    s_ai_wave_squad_definition const * squad_specification,
    bool check_min_count,
    bool check_max_count,
    short placed_count)
{
    bool valid = false;
    if (ai_test_spawn_conditions(&squad_specification->spawn_conditions) &&
        squad_specification->squad_template.index != NONE)
    {
        valid = true;
        if (squad_specification->min_spawn_count > 0 && check_min_count)
        {
            valid &= (placed_count < squad_specification->min_spawn_count);
        }
        if (squad_specification->max_spawn_count > 0 && check_max_count)
        {
            valid &= (placed_count < squad_specification->max_spawn_count);
        }
    }
    return valid;
}

bool wave_template_squad_spawn_valid(
    s_ai_wave_squad_definition const * squad_specification,
    long squad_index)
{
    scenario * active_scenario = global_scenario_get();
    s_squad_definition * squad_definition = static_cast<s_squad_definition *>(
        tag_block_get_element_with_size(
            &active_scenario->squads,
            DATUM_INDEX_TO_ABSOLUTE_INDEX(squad_index),
            sizeof(s_squad_definition)));
    return squad_definition->wave_placement_filter == squad_specification->placement_filter;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

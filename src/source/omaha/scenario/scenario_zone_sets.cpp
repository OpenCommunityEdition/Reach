#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_zone_sets.cpp"
/* ---------- headers */

#include "omaha\scenario\scenario_zone_sets.h"
#include "omaha\cseries\cseries.h"
#include "omaha\editor\editor_stubs.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool flags_are_subset_of(unsigned long flags, unsigned long subset_flags);

/* ---------- globals */

/* ---------- public code */

unsigned long scenario_zone_set_bsp_active_mask_get(long zone_set_index)
{
    return zone_set_index != NONE
        ? static_cast<s_scenario_zone_set const *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)))->bsp_zone_flags
        : 0;
}

unsigned long scenario_zone_set_designer_zone_required_mask_get(long zone_set_index)
{
    return scenario_use_designer_zones()
        ? (zone_set_index != NONE
            ? static_cast<s_scenario_zone_set const *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)))->required_designer_zone_flags
            : 0)
        : static_cast<unsigned long>((1LL << global_scenario_get()->designer_zones.count) - 1);
}

unsigned long scenario_zone_set_designer_zone_forbidden_mask_get(long zone_set_index)
{
    return scenario_use_designer_zones()
        ? (zone_set_index != NONE
            ? static_cast<s_scenario_zone_set const *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)))->forbidden_designer_zone_flags
            : 0)
        : 0;
}

unsigned long scenario_zone_set_cinematic_zone_required_mask_get(long zone_set_index)
{
    return zone_set_index != NONE
        ? static_cast<s_scenario_zone_set const *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)))->cinematic_zone_flags
        : 0;
}

unsigned long scenario_zone_set_get_valid_designer_zones(long zone_set_index, unsigned long designer_zone_mask)
{
    unsigned long allowed_designer_zone_flags = ~scenario_zone_set_designer_zone_forbidden_mask_get(zone_set_index);
    return allowed_designer_zone_flags & designer_zone_mask;
}

unsigned long scenario_zone_set_compute_new_designer_zone_mask(unsigned long active_designer_zone_mask, unsigned long designer_zones_to_activate, unsigned long designer_zones_to_deactivate)
{
    unsigned long new_designer_zone_mask = game_in_editor()
        ? static_cast<unsigned long>((1LL << global_scenario_get()->designer_zones.count) - 1) & ~designer_zones_to_deactivate
        : (active_designer_zone_mask | designer_zones_to_activate) & ~designer_zones_to_deactivate;
    return new_designer_zone_mask;
}

bool scenario_zone_set_switch_loads_anything(s_scenario_game_state const * scenario_game_state, long pending_zone_set_index)
{
    bool loading_anything = true;
    s_scenario_zone_set const * pending_zone_set = static_cast<s_scenario_zone_set const *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, pending_zone_set_index, sizeof(s_scenario_zone_set)));
    if (scenario_game_state->zone_set_index == pending_zone_set_index)
    {
        loading_anything = false;
    }
    else if (flags_are_subset_of(pending_zone_set->bsp_zone_flags, scenario_game_state->active_bsp_mask)
        && flags_are_subset_of(scenario_zone_set_get_valid_designer_zones(pending_zone_set_index, scenario_game_state->designer_zone_mask), scenario_game_state->designer_zone_mask)
        && flags_are_subset_of(pending_zone_set->cinematic_zone_flags, scenario_game_state->touched_cinematic_zone_mask))
    {
        loading_anything = false;
    }
    return loading_anything;
}

bool flags_are_subset_of(unsigned long flags, unsigned long subset_flags)
{
    return (flags & subset_flags) == flags;
}

long scenario_get_designer_zone_index_by_name(scenario const * scenario, char const * designer_zone_name)
{
    long result_designer_zone_index = NONE;
    long designer_zone_id = string_id_retrieve(designer_zone_name);
    if (designer_zone_id != -1)
    {
        for (long designer_zone_index = 0; designer_zone_index < scenario->designer_zones.count; designer_zone_index++)
        {
            s_scenario_designer_zone const * designer_zone = static_cast<s_scenario_designer_zone const *>(tag_block_get_element_with_size(&scenario->designer_zones, designer_zone_index, sizeof(s_scenario_designer_zone)));
            if (designer_zone->name == designer_zone_id)
            {
                result_designer_zone_index = designer_zone_index;
                break;
            }
        }
    }
    return result_designer_zone_index;
}

char const * scenario_get_designer_zone_name(scenario const * scenario, long designer_zone_index)
{
    s_scenario_designer_zone const * designer_zone = static_cast<s_scenario_designer_zone const *>(tag_block_get_element_with_size(&scenario->designer_zones, designer_zone_index, sizeof(s_scenario_designer_zone)));
    return string_id_get_string_const(designer_zone->name);
}

char const * scenario_get_cinematic_zone_name(scenario const * scenario, long cinematic_zone_index)
{
    s_cinematic_reference const * cinematic_reference = static_cast<s_cinematic_reference const *>(tag_block_get_element_with_size(&scenario->cinematics, cinematic_zone_index, sizeof(s_cinematic_reference)));
    return cinematic_reference->cinematic_reference.index != NONE
        ? tag_name_strip_path(tag_get_name(cinematic_reference->cinematic_reference.index))
        : "";
}

/* ---------- private code */

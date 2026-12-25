#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_portals.cpp"

/* ---------- headers */

#include "omaha\game\game_portals.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\location.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_definitions.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

s_portal_reference game_get_machine_door_portal_reference(
    long zone_set_index,
    long structure_bsp_index,
    long index)
{
    s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
    s_scenario_zone_set_pvs * zone_set_pvs = static_cast<s_scenario_zone_set_pvs *>(tag_block_get_element_with_size(&global_scenario_get()->zone_set_pvs, zone_set->zone_set_pvs_index, sizeof(s_scenario_zone_set_pvs)));
    s_structure_portal_device_map * portal_device_mapping = static_cast<s_structure_portal_device_map *>(tag_block_get_element_with_size(&zone_set_pvs->structure_portal_device_mapping_block, structure_bsp_index, sizeof(s_structure_portal_device_map)));

    s_portal_reference portal_reference;
    portal_reference_set(
        &portal_reference,
        structure_bsp_index,
        *static_cast<short *>(tag_block_get_element_with_size(&portal_device_mapping->game_portal_to_portal_map, index, sizeof(short))));
    return portal_reference;
}

long game_get_machine_door_portal_references_count(
    long zone_set_index,
    long structure_bsp_index)
{
    s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
    s_scenario_zone_set_pvs * zone_set_pvs = static_cast<s_scenario_zone_set_pvs *>(tag_block_get_element_with_size(&global_scenario_get()->zone_set_pvs, zone_set->zone_set_pvs_index, sizeof(s_scenario_zone_set_pvs)));
    s_structure_portal_device_map * portal_device_mapping = static_cast<s_structure_portal_device_map *>(tag_block_get_element_with_size(&zone_set_pvs->structure_portal_device_mapping_block, structure_bsp_index, sizeof(s_structure_portal_device_map)));

    return portal_device_mapping->game_portal_to_portal_map.count;
}

s_portal_reference game_get_occluding_portal_reference(
    long zone_set_index,
    long structure_bsp_index,
    long index)
{
    s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
    s_scenario_zone_set_pvs * zone_set_pvs = static_cast<s_scenario_zone_set_pvs *>(tag_block_get_element_with_size(&global_scenario_get()->zone_set_pvs, zone_set->zone_set_pvs_index, sizeof(s_scenario_zone_set_pvs)));
    s_structure_portal_device_map * portal_device_mapping = static_cast<s_structure_portal_device_map *>(tag_block_get_element_with_size(&zone_set_pvs->structure_portal_device_mapping_block, structure_bsp_index, sizeof(s_structure_portal_device_map)));

    s_portal_reference portal_reference;
    portal_reference_set(
        &portal_reference,
        structure_bsp_index,
        *static_cast<short *>(tag_block_get_element_with_size(&portal_device_mapping->occluding_portal_to_portal_map, index, sizeof(short))));
    return portal_reference;
}

long game_get_occluding_portal_references_count(
    long zone_set_index,
    long structure_bsp_index)
{
    s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
    s_scenario_zone_set_pvs * zone_set_pvs = static_cast<s_scenario_zone_set_pvs *>(tag_block_get_element_with_size(&global_scenario_get()->zone_set_pvs, zone_set->zone_set_pvs_index, sizeof(s_scenario_zone_set_pvs)));
    s_structure_portal_device_map * portal_device_mapping = static_cast<s_structure_portal_device_map *>(tag_block_get_element_with_size(&zone_set_pvs->structure_portal_device_mapping_block, structure_bsp_index, sizeof(s_structure_portal_device_map)));

    return portal_device_mapping->occluding_portal_to_portal_map.count;
}

void game_clear_machine_door_portal_indices_count(
    long zone_set_index)
{
    s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
    s_scenario_zone_set_pvs * zone_set_pvs = static_cast<s_scenario_zone_set_pvs *>(tag_block_get_element_with_size(&global_scenario_get()->zone_set_pvs, zone_set->zone_set_pvs_index, sizeof(s_scenario_zone_set_pvs)));

    tag_block_delete_all_elements(&zone_set_pvs->structure_portal_device_mapping_block);
    tag_block_resize(&zone_set_pvs->structure_portal_device_mapping_block, global_scenario_get()->structure_bsp_references.count);
}

bool game_add_machine_door_portal_index(
    long zone_set_index,
    long structure_bsp_index,
    long portal_index,
    unsigned short * out_game_portal_index)
{
    bool success = false;

    structure_bsp const * structure = global_structure_bsp_get(structure_bsp_index);
    s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
    s_scenario_zone_set_pvs * zone_set_pvs = static_cast<s_scenario_zone_set_pvs *>(tag_block_get_element_with_size(&global_scenario_get()->zone_set_pvs, zone_set->zone_set_pvs_index, sizeof(s_scenario_zone_set_pvs)));
    s_structure_portal_device_map * portal_device_mapping = static_cast<s_structure_portal_device_map *>(tag_block_get_element_with_size(&zone_set_pvs->structure_portal_device_mapping_block, structure_bsp_index, sizeof(s_structure_portal_device_map)));

    assert_tag_debug_untracked_jul_11_2011(96, VALID_INDEX(portal_index, structure->cluster_portals.count));
    assert_tag_debug_untracked_jul_11_2011(97, out_game_portal_index);

    long game_portal_index = tag_block_add_element(&portal_device_mapping->game_portal_to_portal_map);
    if (game_portal_index != NONE)
    {
        *out_game_portal_index = static_cast<unsigned short>(game_portal_index);
        *static_cast<short *>(tag_block_get_element_with_size(&portal_device_mapping->game_portal_to_portal_map, game_portal_index, sizeof(short))) = static_cast<short>(portal_index);
        success = true;
    }
    else
    {
        generate_event(_event_warning, "machine doors referenced too many portals: %d", k_maximum_game_portals_per_bsp);
    }

    return success;
}

void game_clear_occluding_portal_indices(
    long zone_set_index,
    long structure_bsp_index)
{
    s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
    s_scenario_zone_set_pvs * zone_set_pvs = static_cast<s_scenario_zone_set_pvs *>(tag_block_get_element_with_size(&global_scenario_get()->zone_set_pvs, zone_set->zone_set_pvs_index, sizeof(s_scenario_zone_set_pvs)));
    s_structure_portal_device_map * portal_device_mapping = static_cast<s_structure_portal_device_map *>(tag_block_get_element_with_size(&zone_set_pvs->structure_portal_device_mapping_block, structure_bsp_index, sizeof(s_structure_portal_device_map)));

    tag_block_delete_all_elements(&portal_device_mapping->occluding_portal_to_portal_map);
}

bool game_add_occluding_portal_index(
    long zone_set_index,
    long structure_bsp_index,
    long portal_index)
{
    bool success = false;

    s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(tag_block_get_element_with_size(&global_scenario_get()->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
    s_scenario_zone_set_pvs * zone_set_pvs = static_cast<s_scenario_zone_set_pvs *>(tag_block_get_element_with_size(&global_scenario_get()->zone_set_pvs, zone_set->zone_set_pvs_index, sizeof(s_scenario_zone_set_pvs)));
    s_structure_portal_device_map * portal_device_mapping = static_cast<s_structure_portal_device_map *>(tag_block_get_element_with_size(&zone_set_pvs->structure_portal_device_mapping_block, structure_bsp_index, sizeof(s_structure_portal_device_map)));
    structure_bsp const * structure = global_structure_bsp_get(structure_bsp_index);

    assert_tag_debug_untracked_jul_11_2011(136, VALID_INDEX(portal_index, structure->cluster_portals.count));

    long game_portal_index = tag_block_add_element(&portal_device_mapping->occluding_portal_to_portal_map);
    if (game_portal_index != NONE)
    {
        *static_cast<short *>(tag_block_get_element_with_size(&portal_device_mapping->occluding_portal_to_portal_map, game_portal_index, sizeof(short))) = static_cast<short>(portal_index);
        success = true;
    }
    else
    {
        generate_event(_event_warning, "we are generating too many occluding portals: %d", k_maximum_game_portals_per_bsp);
    }

    return success;
}

/* ---------- private code */


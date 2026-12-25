#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_sky.cpp"

/* ---------- headers */

#include <string.h>
#include "omaha\scenario\scenario_sky.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void scenario_sky_objects_initialize(void)
{
}

void scenario_sky_objects_dispose(void)
{
}

void scenario_sky_objects_initialize_for_new_map(void)
{
}

void scenario_sky_objects_dispose_from_old_map(void)
{
}

void c_scenerio_sky_objects_helper::create_sky_objects(scenario const * scenario)
{
    if (scenario)
    {
        for (long sky_index = 0; sky_index < scenario->sky_references.count; sky_index++)
        {
            create_sky_object(sky_index);
        }
    }
}

long c_scenerio_sky_objects_helper::create_sky_object(long sky_index)
{
    long object_index = NONE;
    s_scenario_sky_reference const * sky_reference = static_cast<s_scenario_sky_reference const *>(tag_block_get_element_with_size(&global_scenario_get()->sky_references, sky_index, sizeof(s_scenario_sky_reference)));

    if (sky_reference->sky.group_tag == 'scen')
    {
        long tag_index = sky_reference->sky.index;
        s_object_placement_data data;

        object_placement_data_new(&data, tag_index, NONE, NULL);
        data.object_identifier.create_from_sky(_object_type_scenery, sky_index);
        if (data.object_identifier.find_object_index() == NONE)
        {
            data.flags.set(_object_placement_flag_unknown6_bit, true);
            object_index = object_new(&data);
            if (object_index != NONE)
            {
                if (sky_reference->name_index != NONE)
                {
                    object_set_object_index_for_name_index(sky_reference->name_index, object_index);
                    static_cast<object_datum *>(object_get_and_verify_type(object_index, NONE))->object.name_index = sky_reference->name_index;
                }
            }
            else
            {
                generate_event(_event_error, "### Sky object creation failed. sky index: '%d'", sky_index);
            }
        }
    }
    else
    {
        generate_event(_event_error, "### Sky objects need to be scenery objects. sky index: '%d'", sky_index);
    }

    return object_index;
}

s_game_cluster_bit_vectors const * c_scenerio_sky_objects_helper::calculate_sky_object_cluster_visibility(long object_index, s_game_cluster_bit_vectors * cluster_visibility)
{
    scenario const * scenario = global_scenario_get();
    object_header_datum const * object_header = static_cast<object_header_datum const *>(datum_get(object_header_data, object_index));
    object_datum const * object = object_header->datum;

    memset(cluster_visibility, 0, sizeof(s_game_cluster_bit_vectors));
    for (long structure_bsp_index = global_structure_bsp_first_active_index_get(); structure_bsp_index != NONE; structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        structure_bsp const * structure_bsp = global_structure_bsp_get(structure_bsp_index);
        long scenario_sky_index = object->object.m_object_identifier.get_sky_identifier();

        assert_tag_debug_untracked_jul_11_2011(118, VALID_INDEX(scenario_sky_index, scenario->sky_references.count));
        for (long cluster_index = 0; cluster_index < structure_bsp->clusters.count; cluster_index++)
        {
            if (scenario_zone_set_structure_bsp_cluster_attached_sky_index_get(scenario, scenario_zone_set_index_get(), structure_bsp_index, cluster_index) == scenario_sky_index)
            {
                cluster_visibility->cluster_bitvectors.element(structure_bsp_index).set(cluster_index, true);
            }
        }
    }

    return cluster_visibility;
}

long scenario_cluster_get_attached_sky_reference_index(long scenario_index, long structure_bsp_index, long cluster_index)
{
    scenario const * scenario = static_cast<::scenario const *>(tag_get('scnr', scenario_index));
    scenario_structure_bsp_reference const * bsp_reference = static_cast<scenario_structure_bsp_reference const *>(tag_block_get_element_with_size(&scenario->structure_bsp_references, structure_bsp_index, sizeof(scenario_structure_bsp_reference)));
    structure_bsp const * structure_bsp = scenario_structure_bsp_get(scenario, structure_bsp_index);
    structure_cluster const * cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(&structure_bsp->clusters, cluster_index, sizeof(structure_cluster)));
    long result = cluster->sky_index == NONE ? NONE : (VALID_INDEX(cluster->sky_index, scenario->sky_references.count) ? cluster->sky_index : bsp_reference->default_sky_index);

    return result;
}

/* ---------- private code */
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\game_audibility_shim.cpp"

/* ---------- headers */

#include "omaha\sound\game_audibility_shim.h"

#include "omaha\cseries\cseries.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_audibility.h"
#include "omaha\tag_files\tag_groups.h"

#include <math.h>

/* ---------- constants */

enum
{
    SCENARIO_GROUP_TAG = 'scnr',
};

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_game_audibility::c_game_audibility(long scenario_index, long active_zone_set_index) :
    m_new_audibility(NULL)
{
    if (active_zone_set_index != NONE)
    {
        struct scenario const * scenario = static_cast<struct scenario const *>(tag_get(SCENARIO_GROUP_TAG, scenario_index));
        s_scenario_zone_set const * scenario_zone_set = static_cast<s_scenario_zone_set const *>(tag_block_get_element_with_size(&scenario->zone_sets, active_zone_set_index, sizeof(s_scenario_zone_set)));
        if (scenario_zone_set->new_audibility_index != NONE)
        {
            m_new_audibility = static_cast<s_game_audibility const *>(tag_block_get_element_with_size(&scenario->zone_set_audibility, scenario_zone_set->new_audibility_index, sizeof(s_game_audibility)));
            for (long bsp_index = 0; bsp_index < scenario->structure_bsp_references.count; bsp_index++)
            {
                s_game_audibility_bsp_mapping const * bsp_cluster_bounds = static_cast<s_game_audibility_bsp_mapping const *>(tag_block_get_element_with_size(&m_new_audibility->bsp_cluster_to_room_index_bounds, bsp_index, sizeof(s_game_audibility_bsp_mapping)));
                short const * index_storage = static_cast<short const *>(tag_block_get_range_with_size(&m_new_audibility->cluster_reference_to_room_index_storage, bsp_cluster_bounds->first_room_index_index, bsp_cluster_bounds->room_index_count, sizeof(short)));
                m_cluster_reference_to_room_index[bsp_index].set_elements(index_storage, bsp_cluster_bounds->room_index_count);
            }
        }
    }
}

bool c_game_audibility::valid(void) const
{
    return m_new_audibility != NULL;
}

void c_game_audibility::get_room_potential_door_set(s_cluster_reference room_cluster_reference, c_wrapped_flags * out_door_flags) const
{
    if (m_new_audibility != NULL)
    {
        long room_index = get_room_index(room_cluster_reference);
        audibility_get_room_potential_door_set(m_new_audibility, room_index, out_door_flags);
    }
    else
    {
        out_door_flags->clear();
    }
}

float c_game_audibility::get_cluster_distance(s_cluster_reference start_cluster_reference, s_cluster_reference end_cluster_reference) const
{
    float room_distance = 0.0f;
    if (m_new_audibility != NULL)
    {
        long start_room_index = get_room_index(start_cluster_reference);
        long end_room_index = get_room_index(end_cluster_reference);
        room_distance = audibility_get_room_distance(m_new_audibility, start_room_index, end_room_index);
    }
    return room_distance;
}

float c_game_audibility::get_room_distance(long start_room_index, long end_room_index) const
{
    float room_distance = 0.0f;
    if (m_new_audibility != NULL)
    {
        room_distance = audibility_get_room_distance(m_new_audibility, start_room_index, end_room_index);
    }
    return room_distance;
}

long c_game_audibility::get_room_index(s_cluster_reference room_cluster_reference) const
{
    long room_index = NONE;
    if (m_new_audibility != NULL)
    {
        room_index = m_cluster_reference_to_room_index[room_cluster_reference.cluster_index][room_cluster_reference.bsp_index];
    }
    return room_index;
}

void c_game_audibility::get_game_portal_index(long door_occluder_index, long * out_structure_bsp_index, long * out_game_portal_index) const
{
    audibility_door_occluder_to_game_portal_index(m_new_audibility, door_occluder_index, out_structure_bsp_index, out_game_portal_index);
}

long c_game_audibility::get_occluded_door_side_of_room(long door_occluder_index, s_cluster_reference room_cluster_reference) const
{
    long side_of_room = NONE;
    if (m_new_audibility != NULL)
    {
        c_wrapped_flags door_room_pas[2];
        audibility_get_door_room_pas(m_new_audibility, door_occluder_index, &door_room_pas[0], &door_room_pas[1]);
        long room_index = get_room_index(room_cluster_reference);
        if (door_room_pas[0].test(room_index))
        {
            side_of_room = 1;
        }
        else if (door_room_pas[1].test(room_index))
        {
            side_of_room = 0;
        }
    }
    return side_of_room;
}

void c_game_audibility::get_door_room_pas(long door_occluder_index, c_wrapped_flags * front_side_rooms, c_wrapped_flags * back_side_rooms) const
{
    if (m_new_audibility != NULL)
    {
        audibility_get_door_room_pas(m_new_audibility, door_occluder_index, front_side_rooms, back_side_rooms);
    }
    else
    {
        front_side_rooms->clear();
        back_side_rooms->clear();
    }
}

long c_game_audibility::get_closest_door_occluder_room_index_index(long door_occluder_index, long source_room_index)
{
    long room_index_index = NONE;
    if (m_new_audibility != NULL)
    {
        room_index_index = audibility_get_closest_door_portal_room_index_index(m_new_audibility, door_occluder_index, source_room_index);
    }
    return room_index_index;
}

long c_game_audibility::get_room_count(void) const
{
    long room_count = 0;
    if (m_new_audibility != NULL)
    {
        room_count = m_new_audibility->room_count;
    }
    return room_count;
}

bool c_game_audibility::get_room_ai_deafening(s_cluster_reference start_cluster_reference, s_cluster_reference end_cluster_reference) const
{
    bool deafening = false;
    if (m_new_audibility != NULL)
    {
        long start_room_index = get_room_index(start_cluster_reference);
        long end_room_index = get_room_index(end_cluster_reference);
        deafening = audibility_get_room_ai_deafening(m_new_audibility, start_room_index, end_room_index);
    }
    return deafening;
}

/* ---------- private code */

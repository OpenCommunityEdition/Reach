/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_sector_structures.cpp"

#include <math.h>

#include "omaha\ai\ai_sector_structures.h"
#include "omaha\ai\sector.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\scenario\scenario.h"

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

/* ---------- public code */

bool c_sector_ref::valid(void) const
{
    bool result = false;
    if (bsp_index != NONE)
    {
        scenario const * scenario = global_scenario_get();
        pathfinding_data const * pf_data = NULL;
        if (VALID_INDEX(bsp_index, scenario->ai_pathfinding_data.count) && global_structure_bsp_is_active(bsp_index))
            pf_data = static_cast<pathfinding_data const *>(tag_block_get_element_with_size(&scenario->ai_pathfinding_data, bsp_index, sizeof(pathfinding_data)));

        if (pf_data)
            result = VALID_INDEX(static_cast<unsigned short>(sector_index), pf_data->sectors.count);
    }
    return result;
}

bool c_hint_ref::valid(void) const
{
    scenario const * scenario = global_scenario_get();
    pathfinding_data const * pf_data = NULL;
    bool result = false;
    if (VALID_INDEX(m_structure_index, scenario->ai_pathfinding_data.count) && global_structure_bsp_is_active(m_structure_index))
        pf_data = static_cast<pathfinding_data const *>(tag_block_get_element_with_size(&scenario->ai_pathfinding_data, m_structure_index, sizeof(pathfinding_data)));

    if (pf_data)
        result = VALID_INDEX(m_hint_index, pf_data->pathfinding_hints.count);

    return result;
}

pathfinding_hint_data * c_hint_ref::get_hint(void) const
{
    pathfinding_data const * pf_data = pathfinding_data_get(m_structure_index);
    assert_tag_debug_untracked_jul_11_2011(91, pf_data);
    return static_cast<pathfinding_hint_data *>(tag_block_get_element_with_size(&pf_data->pathfinding_hints, m_hint_index, sizeof(pathfinding_hint_data)));
}

void c_hint_ref::set(short bsp_index, short hint_index)
{
    m_structure_index = bsp_index;
    m_hint_index = hint_index;
}

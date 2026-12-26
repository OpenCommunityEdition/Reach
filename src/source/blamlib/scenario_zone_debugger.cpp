/* ---------- headers */

#include "blamlib\scenario_zone_debugger.h"

#include "omaha\cseries\cseries.h"
#include "omaha\main\main.h"
#include "omaha\objects\object_placement.h"
#include "omaha\scenario\scenario.h"

/* ---------- public code */

void scenario_zone_debugger_initialize(void)
{
    long scenario_index = global_scenario_index_get();
    if (scenario_index != NONE)
    {
        scenario * definition = static_cast<scenario *>(tag_get('scnr', scenario_index));
        if (definition->designer_zone_debugger.count > 0)
        {
            unsigned long * designer_zone_mask = static_cast<unsigned long *>(tag_block_get_element_with_size(
                &definition->designer_zone_debugger, 0, sizeof(unsigned long)));
            *designer_zone_mask = global_designer_zone_active_mask_get();
        }
    }
}

void scenario_zone_debugger_update(void)
{
    long scenario_index = global_scenario_index_get();
    if (scenario_index != NONE)
    {
        scenario const * definition = static_cast<scenario const *>(tag_get('scnr', scenario_index));
        if (definition->designer_zone_debugger.count > 0)
        {
            unsigned long const * designer_zone_mask = static_cast<unsigned long const *>(tag_block_get_element_with_size(
                &definition->designer_zone_debugger, 0, sizeof(unsigned long)));
            main_set_active_designer_zone_mask(*designer_zone_mask);
        }
    }
}

void scenario_zone_debugger_synchronize(void)
{
    object_placement_synchronize_for_designer_zone_debugger(false);
}

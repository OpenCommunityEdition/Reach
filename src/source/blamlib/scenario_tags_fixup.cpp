/* ---------- headers */

#include "blamlib\scenario_tags_fixup.h"

#include "omaha\cseries\cseries.h"
#include "omaha\sound\game_sound.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_design_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- prototypes */

extern void physics_model_fixup(long tag_index, bool force);
extern void havok_collision_filter_fixup(long tag_index);
extern void biped_definition_fixup(long tag_index);
extern void scenery_definition_fixup(long tag_index);
extern void creature_definition_fixup(long tag_index);
extern void vehicle_definition_fixup(long tag_index);
extern void scenario_definition_fixup(long tag_index);
extern void structure_bsp_fixup(long tag_index);

extern void physics_model_teardown(long tag_index);
extern void biped_definition_teardown(long tag_index);
extern void creature_definition_teardown(long tag_index);
extern void vehicle_definition_teardown(long tag_index);

/* ---------- public code */

void scenario_tags_fixup(void)
{
}

void scenario_tags_teardown(void)
{
}

void scenario_tags_actually_fixup(void)
{
    tag_iterator iterator;
    long tag_index;

    tag_iterator_new(&iterator, NONE);
    while ((tag_index = tag_iterator_next(&iterator)) != NONE)
    {
        scenario_tag_single_fixup(tag_index);
    }
}

void scenario_tags_actually_teardown(void)
{
    tag_iterator iterator;
    long tag_index;

    tag_iterator_new(&iterator, NONE);
    while ((tag_index = tag_iterator_next(&iterator)) != NONE)
    {
        scenario_tag_single_teardown(tag_index);
    }
}

void scenario_tag_single_fixup(long tag_index)
{
    switch (tag_get_group_tag(tag_index))
    {
    case 'phmo':
        physics_model_fixup(tag_index, false);
        break;
    case 'hcfd':
        havok_collision_filter_fixup(tag_index);
        break;
    case 'bipd':
        biped_definition_fixup(tag_index);
        break;
    case 'scen':
        scenery_definition_fixup(tag_index);
        break;
    case 'crea':
        creature_definition_fixup(tag_index);
        break;
    case 'vehi':
        vehicle_definition_fixup(tag_index);
        break;
    case 'scnr':
        scenario_definition_fixup(tag_index);
        break;
    case 'sbsp':
        structure_bsp_fixup(tag_index);
        break;
    case STRUCTURE_DESIGN_TAG:
        structure_design_fixup(tag_index);
        break;
    }
}

void scenario_tag_single_teardown(long tag_index)
{
    switch (tag_get_group_tag(tag_index))
    {
    case 'phmo':
        physics_model_teardown(tag_index);
        break;
    case 'bipd':
        biped_definition_teardown(tag_index);
        break;
    case 'crea':
        creature_definition_teardown(tag_index);
        break;
    case 'vehi':
        vehicle_definition_teardown(tag_index);
        break;
    }
}

/* ---------- headers */

#include "omaha\effects\effect_scenery.h"
#include "omaha\sound\game_sound.h"

/* ---------- globals */

bool g_debug_objects_effect_scenery;

/* ---------- public code */

void effect_scenery_initialize_for_new_structure_bsp(long activating_structure_bsp_mask)
{
}

void effect_scenery_place(long scenario_index, struct s_scenario_effect_scenery * placement)
{
}

bool effect_scenery_new(long object_index, struct s_object_placement_data * placement_data, bool * out_of_objects)
{
    return true;
}

void effect_scenery_delete(long object_index)
{
}

bool effect_scenery_update(long object_index)
{
    return true;
}

void effect_scenery_preprocess_root_node_matrix(long object_index, real_matrix4x3 * root_node_matrix)
{
}

void effect_scenery_render_debug(long object_index)
{
}

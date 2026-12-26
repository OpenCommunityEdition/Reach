/* ---------- headers */

#include "omaha\ai\cs_scenario_definitions.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_tag_struct_vtable<c_cs_point_vtable> cs_point_block_struct_struct_vtable;

static s_tag_struct_legacy_vtable const cs_point_set_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cs_point_set_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cs_point_set_block_struct_definition_vtable_shim(
    &cs_point_set_block_struct_definition_legacy_vtable,
    &cs_point_set_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cs_script_data_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cs_script_data_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cs_script_data_block_struct_definition_vtable_shim(
    &cs_script_data_block_struct_definition_legacy_vtable,
    &cs_script_data_block_struct_definition_manual_fixup);

/* ---------- public code */

short cs_point_set_index_by_name(char const * name)
{
    scenario const * scene = global_scenario_try_and_get();
    short result = NONE;

    if (scene && scene->cs_script_data.count > 0)
    {
        cs_script_data * script_data = static_cast<cs_script_data *>(
            tag_block_get_element_with_size(&scene->cs_script_data, 0, sizeof(cs_script_data)));

        for (short index = 0; index < script_data->point_sets.count; index++)
        {
            cs_point_set * point_set = static_cast<cs_point_set *>(
                tag_block_get_element_with_size(&script_data->point_sets, index, sizeof(cs_point_set)));

            if (ascii_stricmp(point_set->name, name) == 0)
            {
                result = index;
                break;
            }
        }
    }

    return result;
}

short cs_point_index_by_name(cs_point_set const * point_set, char const * name)
{
    short result = NONE;

    for (short index = 0; index < point_set->points.count; index++)
    {
        cs_point * point = static_cast<cs_point *>(
            tag_block_get_element_with_size(&point_set->points, index, sizeof(cs_point)));

        if (ascii_stricmp(point->name, name) == 0)
        {
            result = index;
            break;
        }
    }

    return result;
}

bool c_cs_point_vtable::on_new_proc(void * data)
{
    cs_point * point = static_cast<cs_point *>(data);
    point->name_id = NONE;
    return true;
}

/* ---------- private code */

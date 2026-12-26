/* ---------- headers */

#include "omaha\ai\ai_utilities.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\ai\cs_scenario_definitions.h"
#include "omaha\ai\squad_definitions.h"
#include "omaha\ai\squads.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\player_mapping.h"
#include "omaha\physics\collisions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

#define AI_INDEX_TYPE(index) (((index) & 0xE0000000) >> 29)
#define SQUAD_DEFINITION_GET(index) static_cast<s_squad_definition *>(tag_block_get_element_with_size(&global_scenario_get()->squads, (index) & 0xFFFF, sizeof(s_squad_definition)))

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static char const * const k_ai_index_type_names[] =
{
    "null",
    "squad",
    "squad_group",
    "actor",
    "spawn_point",
    "spawn_formation",
    "task"
};

/* ---------- public code */

bool create_runtime_point_set(char const * name)
{
    bool result = false;
    scenario * scenario_ptr = global_scenario_get();
    if (scenario_ptr && scenario_ptr->cs_script_data.count > 0)
    {
        cs_script_data * script_data = cs_scenario_get_script_data(scenario_ptr);
        long point_set_index = tag_block_add_element(&script_data->point_sets);
        if (point_set_index != NONE)
        {
            cs_point_set * point_set = cs_get_point_set(point_set_index);
            point_set->editor_folder_index = NONE;
            point_set->flags = 0;
            csstrnzcpy(point_set->name, name, sizeof(point_set->name));
            point_set->bsp_index = NONE;
            point_set->manual_reference_frame = NONE;
            result = true;
        }
    }
    return result;
}

bool add_runtime_point_to_set(char const * point_set_name, char const * point_name, float x, float y, float yaw, float pitch)
{
    bool result = false;
    long point_set_index = cs_point_set_index_by_name(point_set_name);
    if (point_set_index != NONE)
    {
        cs_point_set * point_set = cs_get_point_set(point_set_index);
        long point_index = tag_block_add_element(&point_set->points);
        if (point_index != NONE)
        {
            cs_point * new_point = static_cast<cs_point *>(tag_block_get_element_with_size(&point_set->points, point_index, sizeof(cs_point)));
            new_point->facing.yaw = yaw;
            new_point->facing.pitch = pitch;
            new_point->sector.clear();
            csstrnzcpy(new_point->name, point_name, sizeof(new_point->name));
            new_point->name_id = string_id_get_from_string(point_name);

            // Trace down through the combined bounds of the active BSPs.
            {
                bool found = false;
                real_rectangle3d bounds;
                unsigned long active_bsp_mask = global_structure_bsp_active_mask_get();
                if (active_bsp_mask)
                {
                    bounds = *global_null_rectangle3d;
                    for (long bsp_index = 0; bsp_index < MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO; bsp_index++)
                    {
                        if (active_bsp_mask & FLAG(bsp_index))
                        {
                            structure_bsp const * bsp = global_structure_bsp_get(bsp_index);
                            real_rectangle3d_enclose_rectangle(&bounds, &bsp->world_bounds);
                            found = true;
                        }
                    }
                }
                if (found && x < bounds.x1 && x > bounds.x0 && y < bounds.y1 && y > bounds.y0)
                {
                    real_point3d origin;
                    real_point3d destination;
                    vector3d trace_vector;
                    set_real_point3d(&origin, x, y, bounds.z1);
                    set_real_point3d(&destination, x, y, bounds.z0 - 10.0f);
                    vector_from_points3d(&origin, &destination, &trace_vector);
                    collision_result collision;
                    new_point->sector = sector_from_vector(&origin, &trace_vector, &new_point->position, collision);
                    result = true;
                }
                else
                {
                    generate_event(_event_error, "ai: add_runtime_point_to_set:  point coordinates out of world bounds (%.3f,%.3f)(%.3f,%.3f)", bounds.x0, bounds.x1, bounds.y0, bounds.y1);
                }
            }
        }
    }
    else
    {
        generate_event(_event_error, "ai: add_runtime_point_to_set:  point set %s does not exist", point_set_name);
    }
    return result;
}

bool add_runtime_point_to_set_from_camera(char const * point_set_name, char const * point_name, float yaw, float pitch)
{
    bool result = false;
    long point_set_index = cs_point_set_index_by_name(point_set_name);
    if (point_set_index != NONE)
    {
        cs_point_set * point_set = cs_get_point_set(point_set_index);
        e_output_user_index user_index = player_mapping_first_active_output_user();
        if (VALID_INDEX(user_index, k_number_of_output_users))
        {
            s_observer_result const * observer = observer_try_and_get_camera(user_index);
            c_sector_ref sector;
            if (observer)
            {
                real_point3d position = observer->position;
                real_point3d destination;
                vector3d camera_vector;
                point_from_line3d(&position, &observer->forward, 20.0f, &destination);
                vector_from_points3d(&position, &destination, &camera_vector);
                collision_result collision;
                c_ai_point3d hit_point;
                sector = sector_from_vector(&position, &camera_vector, &hit_point, collision);
                result = sector.valid();
                if (result)
                {
                    long point_index = tag_block_add_element(&point_set->points);
                    if (point_index != NONE)
                    {
                        cs_point * point = static_cast<cs_point *>(tag_block_get_element_with_size(&point_set->points, point_index, sizeof(cs_point)));
                        point->facing.yaw = yaw;
                        point->facing.pitch = pitch;
                        point->position = hit_point;
                        point->sector = sector;
                        csstrnzcpy(point->name, point_name, sizeof(point->name));
                        point->name_id = string_id_get_from_string(point_name);
                    }
                    else
                    {
                        generate_event(_event_error, "ai: add_runtime_point_from_camera:  Could not add another point to pointset %s - is it possible that you have reached the limit", point_set_name);
                    }
                }
                else
                {
                    generate_event(_event_error, "ai: add_runtime_point_from_camera:  You can only add points to poinsets if they are in a pathfindable location");
                }
            }
            else
            {
                generate_event(_event_error, "ai: add_spawn_point_to_squad_from_camera: No observer for user index %s", user_index);
            }
        }
        else
        {
            generate_event(_event_error, "ai: add_spawn_point_to_squad_from_camera:  NO ACTIVE USER!!! bad...");
        }
    }
    else
    {
        generate_event(_event_error, "ai: add_runtime_point_to_set:  point set %s does not exist", point_set_name);
    }
    return result;
}

bool add_spawn_point_to_squad_from_pointref(char const * squad_name, char const * spawn_point_name, long cell_index, long point_ref)
{
    bool result = false;
    if (valid_point_ref(point_ref))
    {
        cs_point * point = static_cast<cs_point *>(tag_block_get_element_with_size(&cs_get_point_set((point_ref >> 16) & 0xFFFF)->points, point_ref & 0xFFFF, sizeof(cs_point)));
        result = add_spawn_point_to_squad(squad_name, spawn_point_name, cell_index, point->position.point());
    }
    else
    {
        generate_event(_event_error, "ai: add_spawn_point_to_squad_from_pointref:  point ref was invalid");
    }
    return result;
}

bool add_spawn_point_to_squad_from_camera(char const * squad_name, char const * spawn_point_name, long cell_index, float distance)
{
    bool result = false;
    e_output_user_index user_index = player_mapping_first_active_output_user();
    if (VALID_INDEX(user_index, k_number_of_output_users))
    {
        s_observer_result const * camera = observer_try_and_get_camera(user_index);
        if (camera)
        {
            real_point3d position = camera->position;
            point_from_line3d(&position, &camera->forward, distance, &position);
            result = add_spawn_point_to_squad(squad_name, spawn_point_name, cell_index, &position);
        }
        else
        {
            generate_event(_event_error, "ai: add_spawn_point_to_squad_from_camera: No observer for user index %s", user_index);
        }
    }
    else
    {
        generate_event(_event_error, "ai: add_spawn_point_to_squad_from_camera:  NO ACTIVE USER!!! bad...");
    }
    return result;
}

bool add_spawn_point_to_squad(char const * squad_name, char const * spawn_point_name, long cell_index, real_point3d const * position)
{
    bool result = false;
    if (!game_in_editor())
    {
        long squad_index = squad_get_by_name(global_scenario_get(), squad_name);
        if (squad_index != NONE)
        {
            s_squad_definition * squad = SQUAD_DEFINITION_GET(squad_index);
            if (squad)
            {
                if (VALID_INDEX(cell_index, squad->get_cell_count()))
                {
                    long spawn_point_index = tag_block_add_element(&squad->spawn_points);
                    if (spawn_point_index != NONE)
                    {
                        s_spawn_point_definition * spawn_point = static_cast<s_spawn_point_definition *>(tag_block_get_element_with_size(&squad->spawn_points, spawn_point_index, sizeof(s_spawn_point_definition)));
                        spawn_point_new(spawn_point);
                        spawn_point->cell_index = static_cast<short>(cell_index);
                        spawn_point->position.set(position);
                        spawn_point->name = string_id_new(spawn_point_name);
                        result = true;
                    }
                }
                else
                {
                    generate_event(_event_error, "ai: add_spawn_point_to_squad: You specified cell index %d, which is not in the valid range for squad %s (0-%d)", cell_index, squad_name, squad->get_cell_count());
                }
            }
        }
        else
        {
            generate_event(_event_error, "ai: add_spawn_point_to_squad: Squad %s does not exist!", squad_name);
        }
    }
    else
    {
        generate_event(_event_warning, "ai: add_spawn_point_to_squad cannot be used in an editor");
    }
    return result;
}

bool create_runtime_squad(char const * squad_name)
{
    bool result = false;
    if (!game_in_editor())
    {
        scenario * current_scenario = global_scenario_get();
        long new_squad_index = tag_block_add_element(&current_scenario->squads);
        if (new_squad_index != NONE)
        {
            s_squad_definition * squad = SQUAD_DEFINITION_GET(new_squad_index);
            long initial_zone_index = tag_block_add_element(&current_scenario->ai_zones);
            csstrnzcpy(squad->name, squad_name, sizeof(squad->name));
            squad->flags.set(_squad_is_runtime_bit, true);
            squad->team_index = 0;
            squad->parent_index = NONE;
            squad->initial_zone_index = static_cast<short>(initial_zone_index);
            squad->initial_objective_index = NONE;
            squad->initial_task_index = NONE;
            squad->editor_folder_index = NONE;
            squad->squad_template = 0;
            squad->squad_template_index = NONE;
            tag_block_resize(&squad->spawn_formations, 0);
            squad_new(squad);
            result = true;
        }
        else
        {
            generate_event(_event_error, "ai: create_runtime_squad: No more space in the ai_squads tag block!");
        }
    }
    else
    {
        generate_event(_event_error, "ai: create_runtime_squad: Cannot be used in SAPIEN. Must be in game!");
    }
    return result;
}

long add_cell_to_runtime_squad(char const * squad_name, long character_tag_index)
{
    long result = NONE;
    if (!game_in_editor())
    {
        scenario * scenario_ptr = global_scenario_get();
        long squad_index = squad_get_by_name(global_scenario_get(), squad_name);
        if (squad_index != NONE)
        {
            long character_palette_index = NONE;
            for (short index = 0; index < scenario_ptr->ai_character_palette.count; index++)
            {
                s_tag_reference * character = static_cast<s_tag_reference *>(tag_block_get_element_with_size(&scenario_ptr->ai_character_palette, index, sizeof(s_tag_reference)));
                if (character->index == character_tag_index)
                {
                    character_palette_index = index;
                    break;
                }
            }
            if (character_palette_index == NONE)
            {
                character_palette_index = tag_block_add_element(&scenario_ptr->ai_character_palette);
                if (character_palette_index != NONE)
                {
                    s_tag_reference * character = static_cast<s_tag_reference *>(tag_block_get_element_with_size(&scenario_ptr->ai_character_palette, character_palette_index, sizeof(s_tag_reference)));
                    character->group_tag = 'char';
                    character->index = character_tag_index;
                }
            }
            s_squad_definition * runtime_squad = SQUAD_DEFINITION_GET(squad_index);
            if (runtime_squad)
            {
                s_tag_block * cells = runtime_squad->get_designer_cell_block();
                long cell_index = tag_block_add_element(cells);
                if (cell_index != NONE)
                {
                    s_cell_definition * cell = runtime_squad->get_cell(cell_index);
                    if (tag_block_resize(&cell->character_types, 1))
                    {
                        s_cell_palette_choice * choice = static_cast<s_cell_palette_choice *>(tag_block_get_element_with_size(&cell->character_types, 0, sizeof(s_cell_palette_choice)));
                        choice->palette_index = static_cast<short>(character_palette_index);
                        choice->chance = 1;
                        cell->spawn_count = 1;
                        cell->major_upgrade = 3;
                        cell->vehicle_type = NONE;
                        result = cell_index;
                    }
                }
            }
        }
        else
        {
            generate_event(_event_error, "ai: add_cell_to_runtime_squad: Squad %s does not exist!", squad_name);
        }
    }
    else
    {
        generate_event(_event_error, "ai: add_cell_to_runtime_squad: Cannot be used in SAPIEN. Must be in game!");
    }
    return result;
}

bool set_squad_team_index(char const * squad_name, short team_index)
{
    bool result = false;
    if (!game_in_editor())
    {
        if (VALID_INDEX(team_index, 8))
        {
            long squad_index = squad_get_by_name(global_scenario_get(), squad_name);
            if (squad_index != NONE)
            {
                s_squad_definition * squad = SQUAD_DEFINITION_GET(squad_index);
                if (squad)
                {
                    squad->team_index = team_index;
                    result = true;
                }
            }
            else
            {
                generate_event(_event_error, "ai: set_squad_team_index: Squad %s does not exist!", squad_name);
            }
        }
        else
        {
            generate_event(_event_error, "ai: set_squad_team_index: Team index %d is invalid (max %d)!", team_index, 8);
        }
    }
    else
    {
        generate_event(_event_error, "ai: set_squad_team_index: Cannot be used in SAPIEN. Must be in game!");
    }
    return result;
}

bool set_spawn_point_variants(long ai_index, long actor_variant, long vehicle_variant)
{
    bool result = false;
    if (!game_in_editor())
    {
        if (AI_INDEX_TYPE(ai_index) == 4)
        {
            long squad_index = (ai_index >> 16) & 0x1FFF;
            long spawn_point_index = ai_index & 0xFF;
            if (squad_index != NONE)
            {
                s_squad_definition * squad = SQUAD_DEFINITION_GET(squad_index);
                if (VALID_INDEX(spawn_point_index, squad->spawn_points.count))
                {
                    s_spawn_point_definition * spawn_point = static_cast<s_spawn_point_definition *>(tag_block_get_element_with_size(&squad->spawn_points, spawn_point_index, sizeof(s_spawn_point_definition)));
                    spawn_point->vehicle_variant_name = vehicle_variant;
                    spawn_point->actor_variant_name = actor_variant;
                    result = true;
                }
                else
                {
                    generate_event(_event_error, "ai: set_spawn_point_variants: Spawn point %d out of bounds (0-%d)", spawn_point_index, squad->spawn_points.count - 1);
                }
            }
            else
            {
                generate_event(_event_error, "ai: set_spawn_point_variants: Could not resolve specified squad");
            }
        }
        else if (VALID_INDEX(AI_INDEX_TYPE(ai_index), NUMBEROF(k_ai_index_type_names)))
        {
            generate_event(_event_error, "ai: set_spawn_point_variants: You didn't specify a spawn point, you specified a %s!", k_ai_index_type_names[AI_INDEX_TYPE(ai_index)]);
        }
        else
        {
            generate_event(_event_error, "ai: set_spawn_point_variants: Someone added a new type of ai index - tell an AI engineer!");
        }
    }
    else
    {
        generate_event(_event_error, "ai: set_squad_team_index: Cannot be used in SAPIEN. Must be in game!");
    }
    return result;
}

long get_squad_cell_count(char const * squad_name)
{
    long result = NONE;
    if (!game_in_editor())
    {
        long squad_index = squad_get_by_name(global_scenario_get(), squad_name);
        if (squad_index != NONE)
        {
            s_squad_definition * squad = SQUAD_DEFINITION_GET(squad_index);
            result = squad->get_cell_count();
        }
        else
        {
            generate_event(_event_error, "ai: get_squad_cell_Count: Squad %s does not exist!", squad_name);
        }
    }
    return result;
}

bool set_cell_spawn_count(char const * squad_name, long cell_index, long count)
{
    bool result = false;
    if (!game_in_editor())
    {
        long squad_index = squad_get_by_name(global_scenario_get(), squad_name);
        if (squad_index != NONE)
        {
            s_squad_definition * squad = SQUAD_DEFINITION_GET(squad_index);
            s_tag_block * cells = squad->get_designer_cell_block();
            if (VALID_INDEX(cell_index, cells->count))
            {
                s_cell_definition * cell = squad->get_cell(cell_index);
                cell->spawn_count = static_cast<short>(count);
                result = true;
            }
            else
            {
                generate_event(_event_error, "ai: set_cell_spawn_count: Squad %s does not have cell index %d (0-%d)!", squad_name, cell_index, cells->count);
            }
        }
        else
        {
            generate_event(_event_error, "ai: set_cell_spawn_count: Squad %s does not exist!", squad_name);
        }
    }
    else
    {
        generate_event(_event_error, "ai: set_cell_spawn_count: Cannot be used in SAPIEN. Must be in game!");
    }
    return result;
}

bool set_spawn_point_weapons(long ai_index, long primary_weapon_tag_index, long secondary_weapon_tag_index)
{
    bool result = false;
    if (!game_in_editor())
    {
        if (AI_INDEX_TYPE(ai_index) == 4)
        {
            long squad_index = (ai_index >> 16) & 0x1FFF;
            long spawn_point_index = ai_index & 0xFF;
            if (squad_index != NONE)
            {
                scenario * scenario_ptr = global_scenario_get();
                long weapon_index = NONE;
                long secondary_weapon_index = NONE;
                for (short index = 0; index < scenario_ptr->weapon_palette.count; index++)
                {
                    s_tag_reference * entry = static_cast<s_tag_reference *>(tag_block_get_element_with_size(&scenario_ptr->weapon_palette, index, sizeof(s_tag_reference)));
                    if (entry->index == primary_weapon_tag_index)
                    {
                        weapon_index = index;
                        break;
                    }
                }
                if (weapon_index == NONE)
                {
                    weapon_index = tag_block_add_element(&scenario_ptr->weapon_palette);
                    if (weapon_index != NONE)
                    {
                        s_tag_reference * entry = static_cast<s_tag_reference *>(tag_block_get_element_with_size(&scenario_ptr->weapon_palette, weapon_index, sizeof(s_tag_reference)));
                        entry->group_tag = 'weap';
                        entry->index = primary_weapon_tag_index;
                    }
                }
                for (short index = 0; index < scenario_ptr->weapon_palette.count; index++)
                {
                    s_tag_reference * entry = static_cast<s_tag_reference *>(tag_block_get_element_with_size(&scenario_ptr->weapon_palette, index, sizeof(s_tag_reference)));
                    if (entry->index == secondary_weapon_tag_index)
                    {
                        secondary_weapon_index = index;
                        break;
                    }
                }
                if (secondary_weapon_index == NONE)
                {
                    secondary_weapon_index = tag_block_add_element(&scenario_ptr->weapon_palette);
                    if (secondary_weapon_index != NONE)
                    {
                        s_tag_reference * entry = static_cast<s_tag_reference *>(tag_block_get_element_with_size(&scenario_ptr->weapon_palette, secondary_weapon_index, sizeof(s_tag_reference)));
                        entry->group_tag = 'weap';
                        entry->index = secondary_weapon_tag_index;
                    }
                }
                if (weapon_index != NONE)
                {
                    s_squad_definition * squad = SQUAD_DEFINITION_GET(squad_index);
                    if (VALID_INDEX(spawn_point_index, squad->spawn_points.count))
                    {
                        s_spawn_point_definition * spawn_point = static_cast<s_spawn_point_definition *>(tag_block_get_element_with_size(&squad->spawn_points, spawn_point_index, sizeof(s_spawn_point_definition)));
                        spawn_point->initial_weapon = static_cast<short>(weapon_index);
                        spawn_point->initial_secondary_weapon = static_cast<short>(secondary_weapon_index);
                        result = true;
                    }
                    else
                    {
                        generate_event(_event_error, "ai: set_spawn_point_weapons: Spawn point %d out of bounds (0-%d)", spawn_point_index, squad->spawn_points.count - 1);
                    }
                }
                else
                {
                    generate_event(_event_error, "ai: set_spawn_point_weapons: Primary weapon not in scenario palette.");
                }
            }
            else
            {
                generate_event(_event_error, "ai: set_spawn_point_weapons: Could not resolve specified squad");
            }
        }
        else if (VALID_INDEX(AI_INDEX_TYPE(ai_index), NUMBEROF(k_ai_index_type_names)))
        {
            generate_event(_event_error, "ai: set_spawn_point_weapons: You didn't specify a spawn point, you specified a %s!", k_ai_index_type_names[AI_INDEX_TYPE(ai_index)]);
        }
        else
        {
            generate_event(_event_error, "ai: set_spawn_point_weapons: Someone added a new type of ai index - tell an AI engineer!");
        }
    }
    else
    {
        generate_event(_event_error, "ai: set_spawn_point_weapons: Cannot be used in SAPIEN. Must be in game!");
    }
    return result;
}

bool set_spawn_point_vehicle(long ai_index, long vehicle_tag_index)
{
    bool result = false;
    if (!game_in_editor())
    {
        if (AI_INDEX_TYPE(ai_index) == 4)
        {
            long squad_index = (ai_index >> 16) & 0x1FFF;
            long spawn_point_index = ai_index & 0xFF;
            if (squad_index != NONE)
            {
                s_squad_definition * squad_definition = SQUAD_DEFINITION_GET(squad_index);
                scenario * scenario_ptr = global_scenario_get();
                long vehicle_palette_index = NONE;
                for (short index = 0; index < scenario_ptr->vehicle_palette.count; index++)
                {
                    s_tag_reference * entry = static_cast<s_tag_reference *>(tag_block_get_element_with_size(&scenario_ptr->vehicle_palette, index, sizeof(s_tag_reference)));
                    if (entry->index == vehicle_tag_index)
                    {
                        vehicle_palette_index = index;
                        break;
                    }
                }
                if (vehicle_palette_index == NONE)
                {
                    vehicle_palette_index = tag_block_add_element(&scenario_ptr->vehicle_palette);
                    if (vehicle_palette_index != NONE)
                    {
                        s_tag_reference * entry = static_cast<s_tag_reference *>(tag_block_get_element_with_size(&scenario_ptr->vehicle_palette, vehicle_palette_index, sizeof(s_tag_reference)));
                        entry->group_tag = 'weap'; // The original uses the weapon group for new vehicle entries.
                        entry->index = vehicle_tag_index;
                    }
                }
                if (VALID_INDEX(spawn_point_index, squad_definition->spawn_points.count))
                {
                    s_spawn_point_definition * spawn_point = static_cast<s_spawn_point_definition *>(tag_block_get_element_with_size(&squad_definition->spawn_points, spawn_point_index, sizeof(s_spawn_point_definition)));
                    spawn_point->vehicle_type = static_cast<short>(vehicle_palette_index);
                    result = true;
                }
                else
                {
                    generate_event(_event_error, "ai: set_spawn_point_vehicle: Spawn point %d out of bounds (0-%d)", spawn_point_index, squad_definition->spawn_points.count - 1);
                }
            }
            else
            {
                generate_event(_event_error, "ai: set_spawn_point_vehicle: Could not resolve specified squad");
            }
        }
        else if (VALID_INDEX(AI_INDEX_TYPE(ai_index), NUMBEROF(k_ai_index_type_names)))
        {
            generate_event(_event_error, "ai: set_spawn_point_vehicle: You didn't specify a spawn point, you specified a %s!", k_ai_index_type_names[AI_INDEX_TYPE(ai_index)]);
        }
        else
        {
            generate_event(_event_error, "ai: set_spawn_point_vehicle: Someone added a new type of ai index - tell an AI engineer!");
        }
    }
    else
    {
        generate_event(_event_error, "ai: set_spawn_point_vehicle: Cannot be used in SAPIEN. Must be in game!");
    }
    return result;
}

/* ---------- private code */

/* ---------- headers */

#include "blamlib\scenario_munge.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool scenario_prune(
    long scenario_index,
    c_flags<e_scenario_prune_flags, unsigned long, k_number_of_scenario_prune_flags> flags)
{
    scenario * scenario_definition = static_cast<scenario *>(tag_get('scnr', scenario_index));

    if (flags.test(_scenario_prune_split_resources_bit))
    {
        tag_block_delete_all_elements(&scenario_definition->scenario_resources);
    }

    if (flags.test(_scenario_prune_all_bit) ||
        flags.test(_scenario_prune_keep_cutscenes_bit) ||
        flags.test(_scenario_prune_keep_object_names_bit) ||
        flags.test(_scenario_prune_keep_objects_bit) ||
        flags.test(_scenario_prune_keep_ai_bit) ||
        flags.test(_scenario_prune_keep_hs_bit))
    {
        tag_block_delete_all_elements(&scenario_definition->predicted_resources);
        tag_data_resize(&scenario_definition->editor_scenario_data, 0);
        tag_block_delete_all_elements(&scenario_definition->environment_objects);
        tag_block_delete_all_elements(&scenario_definition->bipeds);
        tag_block_delete_all_elements(&scenario_definition->biped_palette);
        tag_block_delete_all_elements(&scenario_definition->vehicles);
        tag_block_delete_all_elements(&scenario_definition->vehicle_palette);
        tag_block_delete_all_elements(&scenario_definition->equipment);
        tag_block_delete_all_elements(&scenario_definition->equipment_palette);
        tag_block_delete_all_elements(&scenario_definition->weapons);
        tag_block_delete_all_elements(&scenario_definition->weapon_palette);
        tag_block_delete_all_elements(&scenario_definition->terminals);
        tag_block_delete_all_elements(&scenario_definition->terminal_palette);
        tag_block_delete_all_elements(&scenario_definition->giants);
        tag_block_delete_all_elements(&scenario_definition->giant_palette);
        tag_block_delete_all_elements(&scenario_definition->map_variant_palettes);
        tag_block_delete_all_elements(&scenario_definition->soft_ceilings);
        tag_block_delete_all_elements(&scenario_definition->recorded_animations);
        tag_block_delete_all_elements(&scenario_definition->zone_set_switch_trigger_volumes);
        tag_block_delete_all_elements(&scenario_definition->enemy_forbid_influence);
        tag_block_delete_all_elements(&scenario_definition->enemy_bias_influence);
        tag_block_delete_all_elements(&scenario_definition->ally_bias_influence);
        tag_block_delete_all_elements(&scenario_definition->selected_ally_bias_influence);
        tag_block_delete_all_elements(&scenario_definition->dead_teammate_influence);
        tag_block_delete_all_elements(&scenario_definition->weapon_spawn_influencers);
        tag_block_delete_all_elements(&scenario_definition->vehicle_spawn_influencers);
        tag_block_delete_all_elements(&scenario_definition->projectile_spawn_influencers);
        tag_block_delete_all_elements(&scenario_definition->style_palette);
        tag_block_delete_all_elements(&scenario_definition->ai_squad_groups);
        tag_block_delete_all_elements(&scenario_definition->squads);
        tag_block_delete_all_elements(&scenario_definition->ai_zones);
        tag_block_delete_all_elements(&scenario_definition->ai_squad_patrols);
        tag_block_delete_all_elements(&scenario_definition->ai_mission_dialogue_scenes);
        tag_block_delete_all_elements(&scenario_definition->ai_character_palette);

        if (!flags.test(_scenario_prune_keep_ai_bit))
        {
            tag_block_delete_all_elements(&scenario_definition->ai_pathfinding_data);
        }

        tag_block_delete_all_elements(&scenario_definition->ai_user_hints);
        tag_block_delete_all_elements(&scenario_definition->ai_recording_references);

        if (!flags.test(_scenario_prune_keep_hs_bit))
        {
            tag_data_resize(&scenario_definition->hs_string_constants, 0);
            tag_block_delete_all_elements(&scenario_definition->scripts);
            tag_block_delete_all_elements(&scenario_definition->hs_globals);
            tag_block_delete_all_elements(&scenario_definition->hs_references);
            tag_block_delete_all_elements(&scenario_definition->hs_source_files);
            tag_block_delete_all_elements(&scenario_definition->cs_script_data);
            tag_block_delete_all_elements(&scenario_definition->hs_syntax_datums);
            tag_block_delete_all_elements(&scenario_definition->hs_unit_seats);
            tag_block_delete_all_elements(&scenario_definition->editor_folders);
        }

        if (!flags.test(_scenario_prune_keep_objects_bit) &&
            !flags.test(_scenario_prune_keep_object_names_bit))
        {
            tag_block_delete_all_elements(&scenario_definition->scenery);
            tag_block_delete_all_elements(&scenario_definition->scenery_palette);
        }

        if (!flags.test(_scenario_prune_keep_objects_bit))
        {
            tag_block_delete_all_elements(&scenario_definition->decals);
            tag_block_delete_all_elements(&scenario_definition->decal_palette);
            tag_block_delete_all_elements(&scenario_definition->crates);
            tag_block_delete_all_elements(&scenario_definition->crate_palette);
            tag_block_delete_all_elements(&scenario_definition->decorators);
            tag_block_delete_all_elements(&scenario_definition->creatures);
            tag_block_delete_all_elements(&scenario_definition->creature_palette);
        }

        if (!flags.test(_scenario_prune_keep_cutscenes_bit))
        {
            tag_block_delete_all_elements(&scenario_definition->cutscene_flags);
            tag_block_delete_all_elements(&scenario_definition->cutscene_camera_points);
            tag_block_delete_all_elements(&scenario_definition->cutscene_chapter_titles);
            tag_reference_clear(&scenario_definition->custom_object_names);
            tag_reference_clear(&scenario_definition->chapter_title_text);
        }

        if (scenario_definition->scenario_resources.count > 0)
        {
            s_scenario_split_resource * split_resource = static_cast<s_scenario_split_resource *>(
                tag_block_get_element_with_size(
                    &scenario_definition->scenario_resources,
                    0,
                    sizeof(s_scenario_split_resource)));

            split_resource->flags.set(_scenario_split_resource_dont_modify_path_on_save_bit, true);

            if (!flags.test(_scenario_prune_keep_hs_bit))
            {
                tag_block_delete_all_elements(&split_resource->hs_source_files);
                tag_block_delete_all_elements(&split_resource->ai_resources);

                if (flags.test(_scenario_prune_keep_cutscenes_bit))
                {
                    long source_file_index = tag_block_add_element(&split_resource->hs_source_files);
                    if (source_file_index != NONE)
                    {
                        s_tag_reference * source_file_reference = static_cast<s_tag_reference *>(
                            tag_block_get_element_with_size(
                                &split_resource->hs_source_files,
                                source_file_index,
                                sizeof(s_tag_reference)));
                        tag_reference_set(source_file_reference, 'hsc*', "globals\\global_scripts");
                    }
                    else
                    {
                        generate_event(_event_warning, "couldn't add global_scripts.scenario_hs_source_file, boo-urns!");
                    }

                    if (scenario_definition->type == _scenario_type_solo)
                    {
                        long extras_file_index = tag_block_add_element(&split_resource->hs_source_files);
                        if (extras_file_index != NONE)
                        {
                            s_tag_reference * extras_file_reference = static_cast<s_tag_reference *>(
                                tag_block_get_element_with_size(
                                    &split_resource->hs_source_files,
                                    extras_file_index,
                                    sizeof(s_tag_reference)));
                            tag_reference_set(extras_file_reference, 'hsc*', "globals\\global_extras");
                        }
                        else
                        {
                            generate_event(_event_warning, "couldn't add global_scripts.scenario_hs_source_file, boo-urns!");
                        }
                    }
                }
            }

            if (split_resource->references.count > 0)
            {
                s_scenario_resource_references * references = static_cast<s_scenario_resource_references *>(
                    tag_block_get_element_with_size(
                        &split_resource->references,
                        0,
                        sizeof(s_scenario_resource_references)));

                if (!flags.test(_scenario_prune_keep_objects_bit))
                {
                    tag_reference_clear(&references->scenery);
                    tag_reference_clear(&references->decorators);
                    tag_reference_clear(&references->decals);
                }

                tag_reference_clear(&references->bipeds);
                tag_reference_clear(&references->vehicles);
                tag_reference_clear(&references->equipment);
                tag_reference_clear(&references->weapons);

                if (!flags.test(_scenario_prune_keep_cutscenes_bit))
                {
                    tag_reference_clear(&references->cinematics);
                }

                tag_reference_clear(&references->creatures);
            }
        }

        tag_block_delete_all_elements(&scenario_definition->kill_trigger_volumes);
        tag_block_delete_all_elements(&scenario_definition->ai_orders);
        tag_block_delete_all_elements(&scenario_definition->ai_triggers);
        tag_block_delete_all_elements(&scenario_definition->spawn_data);
        tag_reference_clear(&scenario_definition->game_engine_strings);
        tag_block_delete_all_elements(&scenario_definition->ai_mission_dialogue);
        tag_reference_clear(&scenario_definition->objectives_reference);
        tag_block_delete_all_elements(&scenario_definition->shared_references);
        tag_block_delete_all_elements(&scenario_definition->ai_reference_frames);
        tag_block_delete_all_elements(&scenario_definition->objectives);
        tag_block_delete_all_elements(&scenario_definition->designer_zones);

        if (!flags.test(_scenario_prune_keep_cutscenes_bit))
        {
            tag_reference_clear(&scenario_definition->subtitles);
            tag_block_delete_all_elements(&scenario_definition->cinematics);
        }

        tag_block_delete_all_elements(&scenario_definition->override_player_representations);
    }

    if (flags.test(_scenario_prune_generate_single_bsp_zone_sets_bit))
    {
        unsigned long single_bsp_mask = 0;

        for (long zone_set_index = 0; zone_set_index < scenario_definition->zone_sets.count; zone_set_index++)
        {
            s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(
                tag_block_get_element_with_size(
                    &scenario_definition->zone_sets,
                    zone_set_index,
                    sizeof(s_scenario_zone_set)));

            if (count_bits(zone_set->bsp_zone_flags) == 1)
            {
                single_bsp_mask |= zone_set->bsp_zone_flags;
            }
        }

        if (count_bits(single_bsp_mask) < static_cast<unsigned long>(scenario_definition->structure_bsp_references.count / 2))
        {
            for (long bsp_index = 0; bsp_index < scenario_definition->structure_bsp_references.count; bsp_index++)
            {
                long new_zone_set_index = tag_block_add_element(&scenario_definition->zone_sets);
                if (new_zone_set_index != NONE)
                {
                    s_tag_reference const * structure_bsp_reference = global_structure_bsp_tag_reference_get(scenario_definition, bsp_index);
                    s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(
                        tag_block_get_element_with_size(
                            &scenario_definition->zone_sets,
                            new_zone_set_index,
                            sizeof(s_scenario_zone_set)));

                    zone_set->name = string_id_new(tag_name_strip_path(structure_bsp_reference->name));
                    zone_set->zone_set_pvs_index = NONE;
                    zone_set->bsp_zone_flags = 1 << bsp_index;
                    zone_set->required_designer_zone_flags = 0;
                    zone_set->forbidden_designer_zone_flags = 0;
                }
                else
                {
                    generate_event(
                        _event_warning,
                        "couldn't add zone sets for bsp #%d and above -- the scenario has too many zone sets",
                        bsp_index);
                    break;
                }
            }
        }
    }

    return true;
}

/* ---------- private code */

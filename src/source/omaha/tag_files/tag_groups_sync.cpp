#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_groups_sync.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_groups_sync.h"

#include "blamlib\tag_marker.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_globals.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\camera\camera_globals.h"
#include "omaha\camera\camera_scripting.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\progress.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\editor\editor_stubs.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\effects.h"
#include "omaha\game\game_engine_notifications.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_rumble.h"
#include "omaha\hs\hs.h"
#include "omaha\interface\chud\chud.h"
#include "omaha\interface\first_person_weapons.h"
#include "omaha\interface\user_interface.h"
#include "omaha\main\loading.h"
#include "omaha\main\main.h"
#include "omaha\main\main_game.h"
#include "omaha\main\main_time.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\objects\object_placement.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\breakable_surfaces.h"
#include "omaha\physics\havok.h"
#include "omaha\profiler\profiler_stopwatch.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_content_status.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\game_sound_deterministic.h"
#include "omaha\sound\game_sound_player_effects.h"
#include "omaha\sound\sound_manager.h"
#include "omaha\structures\structures.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_dependencies.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_resource_runtime.h"
#include "omaha\toolbox\tag_helpers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_time_xsync = false;
bool allow_restricted_active_zone_reloads = false;
bool force_xsync_memory_buyback = false;

static s_tag_groups_sync_globals g_tag_group_sync_globals;

/* ---------- public code */

void tag_files_sync_register_source(
    e_tag_files_sync_source source_type,
    c_tag_file_sync_source * sync_source)
{
    assert_tag_debug_untracked_jul_11_2011(99, g_tag_group_sync_globals.sync_sources[source_type]==NULL);
    g_tag_group_sync_globals.sync_sources[source_type] = sync_source;
}

void tag_files_sync_unregister_source(
    e_tag_files_sync_source source_type,
    c_tag_file_sync_source * sync_source)
{
    assert_tag_debug_untracked_jul_11_2011(109, g_tag_group_sync_globals.sync_sources[source_type]==sync_source);
    g_tag_group_sync_globals.sync_sources[source_type] = NULL;
}

void tag_groups_sync_initialize(void)
{
    tag_files_sync_register_source(_tag_files_sync_source_default, &g_tag_group_sync_globals.default_sync_source);
}

void tag_groups_sync_dispose(void)
{
    tag_files_sync_unregister_source(_tag_files_sync_source_default, &g_tag_group_sync_globals.default_sync_source);
}

void tag_groups_sync_reload_fake(char const * path)
{
    char name[256];
    unsigned long group_tag;

    if (path_to_tag_name_and_group(path, &group_tag, make_wrapped_array(name)))
    {
        long tag_index = tag_loaded_even_if_missing(group_tag, name);

        if (tag_index != NONE)
        {
            c_tag_marker reload_marker;

            tag_group_dependencies_mark_tag_for_reload(tag_index, &reload_marker);

            if (TEST_BIT(tag_get_group(tag_index)->flags, 2))
            {
                long scenario_index = global_scenario_index_get();

                if (scenario_index != NONE)
                {
                    output_message_color(global_real_argb_yellow, "tags:xsync: %s.%s is causing a map reset.", tag_get_name(tag_index), tag_group_get_name(group_tag));
                    generate_event(_event_warning, "tags:xsync: %s.%s is causing a map reset.", tag_get_name(tag_index), tag_group_get_name(group_tag));
                    tag_group_dependencies_mark_tag_for_reload(scenario_index, &reload_marker);
                }
            }

            g_tag_group_sync_globals.reload_requested = true;
        }
    }
}

void tag_groups_sync_reload_tags(void)
{
    unsigned long flags = FLAG(_tag_reload_in_place_bit);
    tag_iterator iterator;
    long tag_index;

    tag_iterator_new(&iterator, NONE);
    while ((tag_index = tag_iterator_next(&iterator)) != NONE)
    {
        if (tag_needs_reloading(tag_index))
        {
            unsigned long group_tag = tag_get_group_tag(tag_index);
            s_tag_group const * group = tag_group_get(group_tag);

            if (TEST_BIT(group->flags, 2) || (!allow_restricted_active_zone_reloads && TEST_BIT(group->flags, 17)))
            {
                output_message_color(global_real_argb_yellow, "tags:xsync: %s.%s is causing a map reset.", tag_get_name(tag_index), tag_group_get_name(group_tag));
                generate_event(_event_warning, "tags:xsync: %s.%s is causing a map reset.", tag_get_name(tag_index), tag_group_get_name(group_tag));
                SET_FLAG(flags, _tag_reload_map_reset_bit, true);
                SET_FLAG(flags, _tag_reload_in_place_bit, false);
            }

            if (TEST_BIT(group->flags, 3))
            {
                SET_FLAG(flags, _tag_reload_lights_reset_bit, true);
            }

            if (TEST_BIT(group->flags, 13))
            {
                SET_FLAG(flags, _tag_reload_structure_materials_bit, true);
            }

            if (TEST_BIT(group->flags, 23))
            {
                SET_FLAG(flags, _tag_reload_bsp_geometry_flags_bit, true);
            }

            if (havok_must_rebuild_environment_when_tag_of_this_group_changes(tag_index))
            {
                SET_FLAG(flags, _tag_reload_havok_environment_bit, true);
            }

            if (TEST_BIT(group->flags, 15))
            {
                SET_FLAG(flags, _tag_reload_scripts_bit, true);
            }

            if (TEST_BIT(group->flags, 16) || (allow_restricted_active_zone_reloads && TEST_BIT(group->flags, 17)))
            {
                SET_FLAG(flags, _tag_reload_active_zone_set_bit, true);
            }

            if (group_tag == 'stse')
            {
                SET_FLAG(flags, _tag_reload_structure_seams_bit, true);
            }
        }
    }

    restricted_region_lock_primary(8);
    restricted_region_lock_primary(2);
    tag_groups_sync_prepare_for_tag_reload(flags);
    if (TEST_BIT(flags, _tag_reload_in_place_bit))
    {
        tag_group_dependencies_reload_changed_tags(static_cast<e_tag_reload_stage>(0));
    }
    tag_groups_sync_recover_from_tag_reload(flags);
    restricted_region_unlock_primary(2);
    restricted_region_unlock_primary(8);
    main_time_reset();
}

void tag_groups_sync_prepare_for_tag_reload(unsigned long reload_flags)
{
    main_tag_sync_begin();

    if (game_in_progress())
    {
        sound_manager_prepare_for_tag_reload();
        rumble_clear_all_now();
    }

    if (game_in_progress())
    {
        c_tag_resources_game_lock game_lock;

        havok_prepare_for_tag_reload();
        user_interface_prepare_for_tag_reload();
        game_engine_prepare_for_tag_reload();
    }

    c_rasterizer::prepare_for_tag_reload();

    if (TEST_BIT(reload_flags, _tag_reload_in_place_bit))
    {
        tag_resources_prepare_for_tag_reload();
    }

    editor_prepare_for_tag_reload(TEST_BIT(reload_flags, _tag_reload_map_reset_bit) != 0);
}

void tag_groups_sync_recover_from_tag_reload(unsigned long reload_flags)
{
    main_tag_sync_end();

    if (game_in_progress())
    {
        main_status("last_tag_sync", "time %d", game_time_get());
    }
    else
    {
        main_status("last_tag_sync", "out of game");
    }

    progress_disable_callbacks(true);
    random_seed_allow_use();

    if (game_in_progress())
    {
        if (TEST_BIT(reload_flags, _tag_reload_in_place_bit))
        {
            global_scenario_handle_tag_reloads();
        }

        if (TEST_BIT(reload_flags, _tag_reload_structure_seams_bit) && scenario_content_status_needs_reload())
        {
            SET_FLAG(reload_flags, _tag_reload_map_reset_bit, true);
        }

        if (TEST_BIT(reload_flags, _tag_reload_map_reset_bit))
        {
            main_game_reload_map(scenario_zone_set_string_get());
        }
        else if (TEST_BIT(reload_flags, _tag_reload_active_zone_set_bit))
        {
            main_reload_active_zone_set();
        }

        if (TEST_BIT(reload_flags, _tag_reload_lights_reset_bit))
        {
            main_lights_reset();
        }

        if (TEST_BIT(reload_flags, _tag_reload_structure_materials_bit))
        {
            scenario_handle_invalid_structure_materials();
        }

        if (TEST_BIT(reload_flags, _tag_reload_bsp_geometry_flags_bit))
        {
            scenario_recalculate_all_bsp_geometry_flags();
        }

        if (!game_in_editor() && TEST_BIT(reload_flags, _tag_reload_scripts_bit) && !TEST_BIT(reload_flags, _tag_reload_map_reset_bit))
        {
            c_tag_resources_game_lock game_lock;

            hs_rebuild_and_compile(NULL, 0, true);
        }

        if (TEST_BIT(reload_flags, _tag_reload_in_place_bit))
        {
            c_tag_resources_game_lock game_lock;

            effects_globals_initialize_from_tags();
            structures_context_cache_initialize();
            game_sound_handle_tag_reloads();
            game_sound_deterministic_handle_tag_reload();
            game_sound_player_effects_handle_tag_reload();
            game_engine_handle_tag_changes();
            chud_handle_tag_changes();
            objects_handle_tag_changes();
            object_placement_handle_tag_changes();
            first_person_weapons_reset_animations();
            effects_handle_tag_changes();
            sound_manager_handle_tag_reload();
            cinematics_handle_tag_reload();
            scripted_camera_handle_tag_reload();
            camera_globals_initialize_from_tags();
            breakable_surfaces_handle_tag_reload();
        }
    }

    tag_groups_clear_changes(static_cast<e_tag_reload_stage>(0));

    if (game_in_progress())
    {
        c_tag_resources_game_lock game_lock;

        havok_recover_from_tag_reload(TEST_BIT(reload_flags, _tag_reload_havok_environment_bit) != 0);
    }

    editor_handle_tag_reload(TEST_BIT(reload_flags, _tag_reload_map_reset_bit) != 0);

    {
        c_tag_resources_game_lock game_lock;

        structures_context_cache_initialize();
    }

    progress_disable_callbacks(false);
    random_seed_disallow_use();
}

void tag_groups_sync_update_from_source(
    c_tag_file_sync_source * sync_source,
    c_tag_marker * reload_marker)
{
    assert_tag_debug_untracked_jul_11_2011(433, render_thread_is_halted_waiting_for_lock());
    assert_tag_debug_untracked_jul_11_2011(435, sync_source);
    assert_tag_debug_untracked_jul_11_2011(436, reload_marker);

    if (sync_source->any_changes())
    {
        sync_source->begin();

        c_tag_file_difference_iterator * difference_iterator = sync_source->get_difference_iterator();

        if (difference_iterator)
        {
            difference_iterator->reset();

            c_tag_marker marker;
            bool needs_map_reset = false;

            while (difference_iterator->next())
            {
                s_tag_files_sync_file sync_file;

                if (difference_iterator->get_changed_tag_file(&sync_file))
                {
                    generate_event(_event_verbose, "tags:xsync:changed_tag:%s: %s.%s", sync_source->get_name(), sync_file.name, tag_group_get_name(sync_file.group_tag));

                    long tag_index;

                    if ((tag_index = tag_loaded_even_if_missing(sync_file.group_tag, sync_file.name)) != NONE)
                    {
                        tag_group_dependencies_mark_tag_for_reload(tag_index, &marker);

                        if (TEST_BIT(tag_get_group(tag_index)->flags, 2))
                        {
                            output_message_color(global_real_argb_yellow, "tags:xsync: %s.%s is causing a map reset.", tag_get_name(tag_index), tag_group_get_name(sync_file.group_tag));
                            generate_event(_event_message, "tags:xsync: %s.%s is causing a map reset.", tag_get_name(tag_index), tag_group_get_name(sync_file.group_tag));
                            needs_map_reset = true;
                        }
                    }
                }
            }

            if (needs_map_reset)
            {
                long scenario_index = global_scenario_index_get();

                if (scenario_index != NONE)
                {
                    tag_group_dependencies_mark_tag_for_reload(scenario_index, &marker);
                }
            }

            sync_source->dispose_difference_iterator(difference_iterator);
        }

        sync_source->end();
    }
}

void tag_groups_sync_update(void)
{
    bool any_changes = false;

    for (long source_index = 0; source_index < k_tag_files_sync_source_count; source_index++)
    {
        c_tag_file_sync_source * sync_source = g_tag_group_sync_globals.sync_sources[source_index];

        if (sync_source)
        {
            sync_source->idle();
            if (sync_source->any_changes())
            {
                any_changes = true;
            }
        }
    }

    if (game_in_progress())
    {
        if (any_changes)
        {
            c_wait_for_render_thread wait_for_render_thread(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 520);
            c_stop_watch reload_stopwatch;

            tag_groups_sync_ensure_enough_memory();

            c_tag_marker reload_marker;

            for (long source_index = 0; source_index < k_tag_files_sync_source_count; source_index++)
            {
                c_tag_file_sync_source * sync_source = g_tag_group_sync_globals.sync_sources[source_index];

                if (sync_source)
                {
                    tag_groups_sync_update_from_source(sync_source, &reload_marker);
                }
            }

            tag_groups_sync_reload_tags();
            reload_stopwatch.hold();

            if (g_time_xsync)
            {
                float elapsed_seconds = reload_stopwatch.total_elapsed_time_in_seconds();

                generate_event(_event_message, "tags:xsync: total reload time %.2f seconds", elapsed_seconds);
            }
        }
        else if (g_tag_group_sync_globals.reload_requested)
        {
            c_wait_for_render_thread wait_for_render_thread(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 550);

            tag_groups_sync_ensure_enough_memory();
            tag_groups_sync_reload_tags();
        }

        g_tag_group_sync_globals.reload_requested = false;
    }
}

void tag_groups_sync_ensure_enough_memory(void)
{
    unsigned long const k_safe_xsync_free_size = 0x3000000;
    s_base_memory_information memory_info;

    base_memory_information_get(&memory_info);

    if (memory_info.free_bytes < k_safe_xsync_free_size || force_xsync_memory_buyback)
    {
        unsigned long buyback_size = force_xsync_memory_buyback ? 0x7fffffff : k_safe_xsync_free_size - memory_info.free_bytes;

        generate_event(_event_warning, "tags:xsync: need to buyback %d bytes to attempt to reload (if we crash, raise k_safe_xsync_free_size)", buyback_size);
        tag_resources_try_to_buyback_memory(buyback_size);
    }
}

/* ---------- private code */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_candy_monitor.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_candy_monitor.h"

#include <limits.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\cseries\location.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\items\items.h"
#include "omaha\items\weapons.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\models\damage_info.h"
#include "omaha\multithreading\threads.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\object_placement.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\render\render_debug.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

static float const k_object_moved_distance_squared = 0.25f;
static float const k_player_nearby_and_looking_at_object_abandonment_distance = 8.0f;
static float const k_player_very_nearby_object_abandonment_distance = 3.0f;

/* ---------- definitions */

/* ---------- prototypes */

long object_get_respawn_time_seconds(long map_variant_index);
long scenario_object_get_abandonment_time_seconds(long object_index);
bool scenario_object_is_significant(e_object_type object_type, long scenario_datum_index);
bool game_engine_object_is_dead(long object_index);
bool game_engine_object_is_vehicle_with_passengers(long object_index);
bool game_engine_object_has_been_disturbed(long object_index);
bool game_engine_object_has_been_abandoned(long object_index);
bool game_engine_object_being_used(long object_index);
bool game_engine_desires_garbage_collection(void);
bool game_engine_player_is_nearby(real_point3d const * point, float distance);
bool game_engine_any_player_nearby_and_looking_at_sphere(real_point3d const * sphere_center, float sphere_radius, float distance);
bool game_engine_player_is_looking_at_sphere(long player_index, real_point3d const * sphere_center, float sphere_radius);
bool game_engine_vehicle_has_passengers(long vehicle_index);
bool game_engine_object_is_useless_weapon(long object_index);

/* ---------- globals */

bool debug_objects_spawn_timers = false;

/* ---------- public code */

void game_engine_register_object(long object_index)
{
    object_header_datum const * object_header = DATUM_GET(object_header_data, object_header_datum, object_index);

    assert_tag_debug_untracked_jul_11_2011(121, object_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(122, !TEST_BIT(object_header->flags, _object_header_being_deleted_bit));

    if (game_is_authoritative() && current_game_engine() != NULL)
    {
        if (TEST_BIT(_object_mask_multiplayer_candy_monitored, object_get_type(object_index))
            && object_has_multiplayer_properties(object_index)
            && game_engine_desires_garbage_collection())
        {
            object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
            s_multiplayer_object_properties const * multiplayer_object = static_cast<s_multiplayer_object_properties const *>(object_header_block_get(object_index, &object->object.multiplayer));

            if (!multiplayer_object->flags.test(_candy_monitor_should_ignore_bit))
            {
                if (object->object.scenario_datum_index != NONE)
                {
                    long element_size;
                    s_tag_block * scenario_datums = scenario_get_object_type_scenario_datums(global_scenario_get(), object_get_type(object_index), &element_size);
                    s_scenario_object const * scenario_object = static_cast<s_scenario_object const *>(tag_block_get_element_with_size(scenario_datums, object->object.scenario_datum_index, element_size));

                    if (scenario_object->name_index != NONE)
                    {
                        generate_event(_event_error, "networking:objects: candy monitoring an object that is a named scenario object - please remove name from this object (object index 0x%x, description: %s, pos:%f, %f, %f.",
                            object_index,
                            object_describe(object_index),
                            object->object.relative_position.x,
                            object->object.relative_position.y,
                            object->object.relative_position.z);
                    }
                }

                if (object->object.map_variant_index != NONE || object->object.scenario_datum_index != NONE)
                {
                    game_engine_globals->candy_monitor_manager.monitor_object(object->object.map_variant_index, object_index);
                }
            }
        }
    }
}

void game_engine_unregister_map_variant_object(long map_variant_index)
{
    if (game_is_authoritative() && current_game_engine() != NULL)
    {
        if (map_variant_index != NONE)
        {
            c_candy_spawner * spawner = game_engine_globals->candy_monitor_manager.spawner_try_and_get(map_variant_index);

            if (spawner != NULL)
            {
                spawner->initialize();
            }
        }
    }
}

void game_engine_unregister_object(long object_index)
{
    if (game_is_authoritative() && current_game_engine() != NULL)
    {
        if (TEST_BIT(_object_mask_multiplayer_candy_monitored, object_get_type(object_index))
            && object_has_multiplayer_properties(object_index)
            && game_engine_desires_garbage_collection())
        {
            object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
            long map_variant_index = object->object.map_variant_index;

            game_engine_unregister_map_variant_object(map_variant_index);
        }
    }
}

void game_engine_candy_monitor_prepare_for_promotion_to_simulation_authority(void)
{
    assert_tag_debug_untracked_jul_11_2011(233, game_is_authoritative());
    assert_tag_debug_untracked_jul_11_2011(234, current_game_engine());

    game_engine_globals->candy_monitor_manager.initialize_for_new_map();
}

void game_engine_candy_monitor_debug_dump_state_to_disk(void)
{
    if (game_is_authoritative())
    {
        game_engine_globals->candy_monitor_manager.debug_dump_state_to_disk();
    }
}

long upload_game_engine_candy_monitor_dump_start(long maximum_file_count, s_file_reference * out_file_list)
{
    long file_count = 0;
    c_debug_output_path debug_output_path;
    s_file_reference file_reference;

    assert_tag_debug_untracked_jul_11_2011(264, out_file_list!=NULL);
    assert_tag_debug_untracked_jul_11_2011(265, maximum_file_count>=1);

    if (file_exists(file_reference_create_from_path(&file_reference, debug_output_path.get_path("candy_monitor_dump.txt"), false)))
    {
        file_reference_copy(&out_file_list[file_count++], &file_reference);
    }

    return file_count;
}

void game_engine_candy_monitor_manager_debug_render(void)
{
    if (debug_objects && debug_objects_spawn_timers && game_is_authoritative())
    {
        vassert_tag_debug_untracked_jul_11_2011(287, is_main_thread(), "candy monitor does not support multithreaded debug rendering (due to dependency on map variant), use render_thread_enable 0 as a temp work around.");

        game_engine_globals->candy_monitor_manager.debug_render();
    }
}

void c_candy_spawner::initialize(void)
{
    m_flags.clear();
    m_map_variant_index = NONE;
    m_last_object_spawned_index = NONE;
    m_respawn_timer_seconds = 0;
}

void c_candy_spawner::initialize(long spawned_object_index)
{
    s_multiplayer_object_properties const * multiplayer_properties = object_try_and_get_multiplayer(spawned_object_index);
    object_datum const * object = static_cast<object_datum const *>(object_get(spawned_object_index));

    assert_tag_debug_untracked_jul_11_2011(315, VALID_INDEX(object_get_type(spawned_object_index), k_object_types_count));
    assert_tag_debug_untracked_jul_11_2011(316, multiplayer_properties!=NULL);
    assert_tag_debug_untracked_jul_11_2011(317, object!=NULL);
    assert_tag_debug_untracked_jul_11_2011(318, object->object.map_variant_index!=NONE);

    m_flags.clear();
    m_flags.set(_initial_spawn_performed_bit, true);
    m_flags.set(_unique_spawn_object_bit, multiplayer_properties->flags.test(_unique_spawn_bit));
    m_flags.set(_respawn_timer_starts_on_death_bit, multiplayer_properties->spawn_timer_type == _timer_starts_on_death);
    m_flags.set(_respawn_timer_starts_on_disturbance_bit, multiplayer_properties->spawn_timer_type == _timer_starts_on_disturbance);
    m_map_variant_index = object->object.map_variant_index;
    m_last_object_spawned_index = spawned_object_index;
    m_respawn_timer_seconds = SHRT_MAX;
}

void c_candy_spawner::update(void)
{
    assert_tag_debug_untracked_jul_11_2011(335, game_is_authoritative());

    if (monitoring_something())
    {
        c_candy_monitor const * candy_monitor = get_last_object_spawned_index() != NONE
            ? game_engine_globals->candy_monitor_manager.monitor_try_and_get(get_last_object_spawned_index())
            : NULL;
        bool object_disturbed = (candy_monitor != NULL && candy_monitor->disturbed_from_initial_placement()) ? true : false;
        bool object_dead = (candy_monitor != NULL && game_engine_object_is_dead(candy_monitor->get_spawned_object_index())) ? true : false;
        bool update_respawn_timer = (candy_monitor == NULL
            || get_respawn_timer_seconds() != SHRT_MAX
            || (object_disturbed && respawn_timer_starts_on_disturbance())
            || (object_dead && respawn_timer_starts_on_death())) ? true : false;
        bool spawn_new_instance_of_object = false;
        bool quotas_demand_spawn = false;
        bool quotas_allow_spawning = false;

        if (update_respawn_timer)
        {
            respawn_timer_update();
        }

        if (m_map_variant_index != NONE)
        {
            if (candy_monitor == NULL || object_disturbed || object_dead)
            {
                quotas_allow_spawning = game_engine_globals->candy_monitor_manager.quotas_permit_spawn(m_map_variant_index, &quotas_demand_spawn);
            }

            if (quotas_allow_spawning)
            {
                spawn_new_instance_of_object = get_respawn_timer_seconds() <= 0 || quotas_demand_spawn;
            }

            if (spawn_new_instance_of_object)
            {
                game_engine_globals->candy_monitor_manager.try_to_spawn_new_object(m_map_variant_index, this);
            }
        }
    }
}

bool c_candy_spawner::respawn_timer_starts_on_disturbance(void) const
{
    return m_flags.test(_respawn_timer_starts_on_disturbance_bit);
}

bool c_candy_spawner::respawn_timer_starts_on_death(void) const
{
    return m_flags.test(_respawn_timer_starts_on_death_bit);
}

long c_candy_spawner::get_last_object_spawned_index(void) const
{
    return m_last_object_spawned_index;
}

short c_candy_spawner::get_respawn_timer_seconds(void) const
{
    return m_respawn_timer_seconds;
}

bool c_candy_spawner::monitoring_something(void) const
{
    return m_map_variant_index != NONE;
}

long c_candy_monitor::get_spawned_object_index(void) const
{
    return m_spawned_object_index;
}

bool c_candy_monitor::disturbed_from_initial_placement(void) const
{
    return m_disturbed_from_initial_placement;
}

void c_candy_spawner::respawn_timer_update(void)
{
    if (m_respawn_timer_seconds == SHRT_MAX)
    {
        assert_tag_debug_untracked_jul_11_2011(392, m_map_variant_index!=NONE);

        m_respawn_timer_seconds = static_cast<short>(object_get_respawn_time_seconds(m_map_variant_index));

        if (m_respawn_timer_seconds == 0)
        {
            initialize();
        }
    }
    else
    {
        m_respawn_timer_seconds = static_cast<short>(m_respawn_timer_seconds == SHRT_MIN ? SHRT_MIN : m_respawn_timer_seconds - 1);
    }
}

bool c_candy_spawner::spawn_object(bool only_spawn_if_safe)
{
    assert_tag_debug_untracked_jul_11_2011(412, game_is_authoritative());

    bool success = false;
    long object_definition_index = game_engine_get_runtime_map_variant()->get_variant_object_definition_index(m_map_variant_index, NULL);

    if (object_definition_index != NONE)
    {
        bool safe_to_spawn = true;

        if (only_spawn_if_safe)
        {
            s_object_definition const * definition = static_cast<s_object_definition const *>(tag_get('obje', object_definition_index));

            if (definition->object_type == _object_type_vehicle)
            {
                long interfering_object_indices[16];
                s_location location;
                real_point3d object_center;
                long interfering_object_count;

                game_engine_get_runtime_map_variant()->get_variant_object_spawn_location(m_map_variant_index, &object_center, NULL, NULL);
                point_from_line3d(&object_center, &definition->bounding_offset, 1.0f, &object_center);
                scenario_location_from_point(&location, &object_center);

                interfering_object_count = objects_in_sphere(1, _object_type_mask_biped, &location, &object_center, definition->bounding_radius, interfering_object_indices, NUMBEROF(interfering_object_indices));

                for (long interfering_object_index = 0; interfering_object_index < interfering_object_count; interfering_object_index++)
                {
                    unit_datum const * unit = static_cast<unit_datum const *>(object_get_and_verify_type(interfering_object_indices[interfering_object_index], _object_type_mask_unit));

                    if (unit->unit.time_of_death == NONE)
                    {
                        generate_event(_event_warning, "game_engine:candy_monitor: delaying spawning of %s because of object 0x%08X (%s) in the way",
                            tag_get_name(object_definition_index),
                            interfering_object_indices[interfering_object_index],
                            object_describe(interfering_object_indices[interfering_object_index]));
                        safe_to_spawn = false;
                        break;
                    }
                }
            }

            if (safe_to_spawn)
            {
                long new_object_index = game_engine_get_runtime_map_variant()->create_object(m_map_variant_index, true);

                if (new_object_index != NONE)
                {
                    object_datum * new_object = static_cast<object_datum *>(object_get(new_object_index));
                    s_multiplayer_object_properties const * multiplayer_object;

                    object_set_at_rest(new_object_index, false);

                    if (TEST_BIT(_object_type_mask_weapon, object_get_type(new_object_index)))
                    {
                        item_multiplayer_at_rest_state_initialize(new_object_index);
                    }

                    if (!object_has_multiplayer_properties(new_object_index))
                    {
                        generate_event(_event_critical, "game_engine:candy_monitor: Candy monitor respawned monitored object %s which has no multiplayer properties. Should it be monitored? ", object_describe(new_object_index));
                        assert_tag_debug_untracked_jul_11_2011(488, 0);
                    }

                    multiplayer_object = static_cast<s_multiplayer_object_properties const *>(object_header_block_get(new_object_index, &new_object->object.multiplayer));

                    m_flags.clear();
                    m_flags.set(_initial_spawn_performed_bit, true);

                    switch (multiplayer_object->spawn_timer_type)
                    {
                    case _timer_starts_on_death:
                        m_flags.set(_respawn_timer_starts_on_death_bit, true);
                        break;
                    case _timer_starts_on_disturbance:
                        m_flags.set(_respawn_timer_starts_on_disturbance_bit, true);
                        break;
                    }

                    m_last_object_spawned_index = new_object_index;
                    new_object->object.simulation_flags.set(_object_simulation_is_respawned_object_bit, true);
                    m_respawn_timer_seconds = SHRT_MAX;

                    generate_event(_event_verbose, "game_engine:candy_monitor: created new monitored object (#%ld)", new_object_index);

                    success = true;
                }
                else
                {
                    m_respawn_timer_seconds = 10;
                }
            }
            else
            {
                m_respawn_timer_seconds = 10;
            }
        }
    }

    return success;
}

void c_candy_spawner::debug_render(void) const
{
    if (monitoring_something() && game_engine_try_and_get_runtime_map_variant() != NULL)
    {
        s_variant_object_datum variant_object;

        game_engine_get_runtime_map_variant()->get_variant_object_datum(m_map_variant_index, &variant_object);

        if (variant_object.definition_index != NONE)
        {
            char debug_text[32];
            argb_color color;

            if (m_respawn_timer_seconds != SHRT_MAX)
            {
                csnzprintf(debug_text, sizeof(debug_text), "%d sec", m_respawn_timer_seconds);
            }
            else
            {
                csnzprintf(debug_text, sizeof(debug_text), "<idle>", m_respawn_timer_seconds);
            }

            set_real_argb_color(&color, 0.5f, 0.0f, 1.0f, 0.0f);
            render_debug_string_at_point(&variant_object.position, debug_text, &color);
        }
    }
}

void c_candy_monitor::initialize(long object_index)
{
    m_spawned_object_index = object_index;
    m_abandoned_seconds = 0;
    m_disturbed_from_initial_placement = false;
    memset(m_pad, 0, sizeof(m_pad));

    if (object_index != NONE)
    {
        m_abandonment_timeout = static_cast<short>(scenario_object_get_abandonment_time_seconds(object_index));
    }
    else
    {
        m_abandonment_timeout = c_multiplayer_candy_monitor_manager::k_insignificant_object_abandonment_threshold_seconds;
    }
}

void c_candy_monitor::update(void)
{
    assert_tag_debug_untracked_jul_11_2011(582, game_is_authoritative());

    if (monitoring_something())
    {
        long object_index = get_spawned_object_index();
        bool object_disturbed = disturbed_from_initial_placement() && !game_engine_is_object_being_edited(object_index, NULL) && !game_engine_sandbox_is_object_being_tracked(object_index);
        bool delete_spawned_object = false;

        if (!object_disturbed && game_engine_object_has_been_disturbed(object_index))
        {
            generate_event(_event_verbose, "game_engine:candy_monitor: monitored object (#%ld) has just been disturbed", object_index);
            set_disturbed_from_initial_placement(true);
            object_disturbed = true;
        }

        bool object_abandoned = ((object_disturbed && game_engine_object_has_been_abandoned(object_index)) || game_engine_object_is_useless_weapon(object_index)) ? true : false;
        bool update_abandonment_timer = get_abandoned_seconds() > 0 || object_abandoned;

        if (update_abandonment_timer)
        {
            abandoned_timer_update();
        }

        if (object_abandoned)
        {
            if (get_abandoned_seconds() >= m_abandonment_timeout)
            {
                generate_event(_event_verbose, "game_engine:candy_monitor: monitored abandoned object (#%ld) abandonment timer has met GC time (%ld>=%ld sec) - deleting object", object_index, get_abandoned_seconds(), m_abandonment_timeout);
                delete_spawned_object = true;
            }
        }
        else if (game_engine_object_being_used(object_index))
        {
            abandoned_timer_reset();
        }

        if (delete_spawned_object)
        {
            bool const fiery_destruction_death = false;

            delete_object(fiery_destruction_death);
            generate_event(_event_verbose, "game_engine:candy_monitor: deleting monitored object (#%ld)", object_index);
        }
    }
}

short c_candy_monitor::get_abandoned_seconds(void) const
{
    return m_abandoned_seconds;
}

void c_candy_monitor::set_disturbed_from_initial_placement(bool disturbed)
{
    m_disturbed_from_initial_placement = disturbed;
}

bool c_candy_monitor::monitoring_something(void) const
{
    return m_spawned_object_index != NONE;
}

void c_candy_monitor::abandoned_timer_update(void)
{
    m_abandoned_seconds = static_cast<short>(m_abandoned_seconds == SHRT_MAX ? SHRT_MAX : m_abandoned_seconds + 1);
}

void c_candy_monitor::abandoned_timer_reset(void)
{
    m_abandoned_seconds = 0;
}

void c_candy_monitor::delete_object(bool destroy)
{
    assert_tag_debug_untracked_jul_11_2011(649, game_is_authoritative());

    generate_event(_event_verbose, "game_engine:candy_monitor: deleting monitored object (#%ld)", m_spawned_object_index);

    if (destroy)
    {
        object_destroy_without_delayed_effects(m_spawned_object_index);
    }
    else
    {
        object_delete(m_spawned_object_index);
    }

    assert_tag_debug_untracked_jul_11_2011(662, m_spawned_object_index==NONE);
}

void c_candy_monitor::debug_render(void) const
{
    s_multiplayer_object_properties const * multiplayer_object = m_spawned_object_index != NONE
        ? static_cast<s_multiplayer_object_properties const *>(object_header_block_get(m_spawned_object_index, &static_cast<object_datum const *>(object_get(m_spawned_object_index))->object.multiplayer))
        : NULL;
    bool object_disturbed = multiplayer_object != NULL && disturbed_from_initial_placement();
    bool object_abandoned = object_disturbed && multiplayer_object != NULL && game_engine_object_has_been_abandoned(m_spawned_object_index);
    char debug_text[32];
    real_point3d position;
    argb_color color;

    if (object_abandoned)
    {
        csnzprintf(debug_text, sizeof(debug_text), "%d sec", m_abandoned_seconds);
    }
    else
    {
        csnzprintf(debug_text, sizeof(debug_text), "[idle]");
    }

    object_get_origin(m_spawned_object_index, &position);
    set_real_argb_color(&color, 0.5f, 1.0f, 1.0f, 1.0f);
    render_debug_string_at_point(&position, debug_text, &color);
}

void c_multiplayer_candy_monitor_manager::initialize_for_new_map(void)
{
    for (long spawner_index = 0; spawner_index < m_candy_spawners.get_count(); spawner_index++)
    {
        m_candy_spawners[spawner_index].initialize();
    }

    for (long candy_index = 0; candy_index < m_candy_monitors.get_count(); candy_index++)
    {
        m_candy_monitors[candy_index].initialize(NONE);
    }
}

void c_multiplayer_candy_monitor_manager::initialize_for_new_round(void)
{
}

void c_multiplayer_candy_monitor_manager::dispose_from_old_round(void)
{
    if (game_is_authoritative())
    {
        bool round_resets_map = true;

        if (round_resets_map)
        {
            map_reset();
        }
    }
    else
    {
        initialize_for_new_map();
    }
}

void c_multiplayer_candy_monitor_manager::map_reset(void)
{
    for (long candy_index = 0; candy_index < m_candy_monitors.get_count(); candy_index++)
    {
        if (m_candy_monitors[candy_index].monitoring_something())
        {
            bool const fiery_destruction_death = false;

            m_candy_monitors[candy_index].delete_object(fiery_destruction_death);
        }

        m_candy_monitors[candy_index].initialize(NONE);
    }

    for (long spawner_index = 0; spawner_index < m_candy_spawners.get_count(); spawner_index++)
    {
        m_candy_spawners[spawner_index].initialize();
    }
}

void c_multiplayer_candy_monitor_manager::update(void)
{
    if (game_is_authoritative() && current_game_engine() != NULL && current_game_engine()->desires_garbage_collection())
    {
        long ticks_per_second = game_tick_rate();
        long time_now = game_time_get();
        c_game_engine_scope_lock scope_lock;

        for (long spawner_index = 0; spawner_index < m_candy_spawners.get_count(); spawner_index++)
        {
            if (spawner_index % ticks_per_second == time_now % ticks_per_second)
            {
                m_candy_spawners[spawner_index].update();
            }
        }

        for (long candy_index = 0; candy_index < m_candy_monitors.get_count(); candy_index++)
        {
            if (candy_index % ticks_per_second == time_now % ticks_per_second)
            {
                m_candy_monitors[candy_index].update();
            }
        }
    }
}

void c_multiplayer_candy_monitor_manager::debug_render(void)
{
    assert_tag_debug_untracked_jul_11_2011(807, game_is_authoritative());

    c_game_engine_scope_lock scope_lock;

    for (long candy_index = 0; candy_index < m_candy_monitors.get_count(); candy_index++)
    {
        c_candy_monitor const * monitor = &m_candy_monitors[candy_index];

        if (monitor->monitoring_something())
        {
            if (debug_objects_type_mask == 0 || TEST_BIT(debug_objects_type_mask, object_get_type(monitor->get_spawned_object_index())))
            {
                monitor->debug_render();
            }
        }
    }

    for (long spawner_index = 0; spawner_index < m_candy_spawners.get_count(); spawner_index++)
    {
        c_candy_spawner const * spawner = &m_candy_spawners[spawner_index];

        if (spawner->monitoring_something())
        {
            spawner->debug_render();
        }
    }
}

void c_multiplayer_candy_monitor_manager::monitor_object(long map_variant_index, long object_index)
{
    object_header_datum const * object_header = DATUM_GET(object_header_data, object_header_datum, object_index);

    assert_tag_debug_untracked_jul_11_2011(845, !TEST_BIT(object_header->flags, _object_header_being_deleted_bit));
    assert_tag_debug_untracked_jul_11_2011(846, game_is_authoritative());
    assert_tag_debug_untracked_jul_11_2011(849, object_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(850, object_has_multiplayer_properties(object_index));

    if (TEST_BIT(_object_mask_multiplayer_candy_monitored, object_get_type(object_index)))
    {
        c_game_engine_scope_lock scope_lock;
        object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
        s_multiplayer_object_properties const * multiplayer_object = static_cast<s_multiplayer_object_properties const *>(object_header_block_get(object_index, &object->object.multiplayer));
        bool delete_object = multiplayer_object->flags.test(_not_initially_placed_bit);

        {
            c_candy_spawner * spawner = NULL;

            if (map_variant_index != NONE)
            {
                spawner = spawner_try_and_get(map_variant_index);

                if (spawner != NULL && delete_object)
                {
                    delete_object = false;
                }

                if (spawner == NULL)
                {
                    for (long spawner_index = 0; spawner_index < m_candy_spawners.get_count(); spawner_index++)
                    {
                        if (!m_candy_spawners[spawner_index].monitoring_something())
                        {
                            spawner = &m_candy_spawners[spawner_index];
                            spawner->initialize(object_index);
                            break;
                        }
                    }
                }

                if (spawner == NULL)
                {
                    generate_event(_event_error, "game_engine:candy_monitor: already tracking maximum number of multiplayer object spawners (%ld), this object's spawner (#%ld) will not be tracked!!", m_candy_spawners.get_count(), object_index);

                    if (delete_object)
                    {
                        delete_object = false;
                    }

                    debug_dump_state_to_disk();
                }
            }
        }

        {
            c_candy_monitor * monitor = NULL;

            for (long candy_index = 0; candy_index < m_candy_monitors.get_count(); candy_index++)
            {
                if (!m_candy_monitors[candy_index].monitoring_something())
                {
                    monitor = &m_candy_monitors[candy_index];
                    break;
                }
            }

            if (monitor != NULL)
            {
                monitor->initialize(object_index);

                if (delete_object && game_engine_object_is_vehicle_with_passengers(object_index))
                {
                    generate_event(_event_error, "game_engine:candy_monitor: almost deleted a vehicle with passengers!");
                    delete_object = false;
                }

                if (delete_object)
                {
                    bool const fiery_destruction_death = false;

                    monitor->delete_object(fiery_destruction_death);
                }
            }
            else
            {
                generate_event(_event_error, "game_engine:candy_monitor: already tracking maximum number of multiplayer objects (%ld), this object (#%ld) will not be tracked!!", m_candy_monitors.get_count(), object_index);
            }
        }
    }
    else
    {
        generate_event(_event_error, "game_engine:candy_monitor: tried to monitor untracked object type (object index= #%ld, type= %ld), object not tracked!!", object_index, object_get_type(object_index));
        debug_dump_state_to_disk();
    }
}

void c_multiplayer_candy_monitor_manager::detach_object(long object_index)
{
    if (game_is_authoritative() && object_index != NONE)
    {
        c_game_engine_scope_lock scope_lock;
        c_candy_monitor * monitor = monitor_try_and_get(object_index);

        if (monitor != NULL)
        {
            monitor->initialize(NONE);
        }

        for (long spawner_index = 0; spawner_index < m_candy_spawners.get_count(); spawner_index++)
        {
            if (m_candy_spawners[spawner_index].get_last_object_spawned_index() == object_index)
            {
                m_candy_spawners[spawner_index].set_last_spawned_object_index(NONE);
            }
        }
    }
}

void c_candy_spawner::set_last_spawned_object_index(long object_index)
{
    m_last_object_spawned_index = object_index;
}

long c_multiplayer_candy_monitor_manager::get_candy_monitor_object_definition_index(long map_variant_index)
{
    long object_definition_index = NONE;

    if (game_engine_try_and_get_runtime_map_variant() != NULL)
    {
        object_definition_index = game_engine_get_runtime_map_variant()->get_variant_object_definition_index(map_variant_index, NULL);
    }

    return object_definition_index;
}

long c_multiplayer_candy_monitor_manager::get_active_object_count(long map_variant_index, long object_definition_index)
{
    long count = 0;

    if (object_definition_index != NONE)
    {
        s_object_definition const * object_definition = static_cast<s_object_definition const *>(tag_get('obje', object_definition_index));
        e_object_type object_type = static_cast<e_object_type>(object_definition->object_type);

        if (VALID_INDEX(object_type, k_object_types_count))
        {
            c_object_iterator<object_datum> object_iterator;

            object_iterator.begin(FLAG(object_type), 0);
            while (object_iterator.next())
            {
                object_datum const * object = object_iterator.get_datum();

                if (object_definition_index == object->object.definition_index)
                {
                    long count_increment = 0;

                    if (object_has_multiplayer_properties(object_iterator.get_index()))
                    {
                        c_candy_monitor const * monitor = monitor_try_and_get(object_iterator.get_index());

                        if (monitor != NULL)
                        {
                            s_multiplayer_object_properties const * multiplayer_properties = static_cast<s_multiplayer_object_properties const *>(object_header_block_get(object_iterator.get_index(), &object->object.multiplayer));

                            if (multiplayer_properties->flags.test(_unique_spawn_bit))
                            {
                                count_increment = object->object.map_variant_index == map_variant_index;
                            }
                            else
                            {
                                count_increment = 1;
                            }
                        }
                        else
                        {
                            count_increment = 1;
                        }
                    }
                    else
                    {
                        count_increment = 1;
                    }

                    count += count_increment;
                }
            }
        }
    }

    return count;
}

bool c_multiplayer_candy_monitor_manager::quotas_permit_spawn(long map_variant_index, bool * quotas_demand_spawn)
{
    bool may_spawn_new_instance_of_object = false;

    if (game_engine_try_and_get_runtime_map_variant() != NULL)
    {
        c_map_variant const * active_map_variant = game_engine_get_runtime_map_variant();
        s_variant_object_datum variant_object;

        *quotas_demand_spawn = false;

        if (active_map_variant->get_variant_object_datum(map_variant_index, &variant_object) && variant_object.definition_index != NONE)
        {
            s_variant_quota const * object_quota = active_map_variant->get_object_quota_datum(variant_object.definition_index);
            long object_definition_index = active_map_variant->get_variant_object_definition_index(map_variant_index, NULL);
            long active_object_count = get_active_object_count(map_variant_index, object_definition_index);
            long quota_maximum = object_quota->maximum_count;
            long quota_minimum = object_quota->minimum_count;

            if (quota_minimum > 0)
            {
                *quotas_demand_spawn = active_object_count < quota_minimum;
                may_spawn_new_instance_of_object |= *quotas_demand_spawn;
            }

            if (quota_maximum > 0)
            {
                may_spawn_new_instance_of_object = active_object_count < quota_maximum;
            }
            else
            {
                may_spawn_new_instance_of_object = true;
            }
        }
    }

    return may_spawn_new_instance_of_object;
}

void c_multiplayer_candy_monitor_manager::try_to_spawn_new_object(long map_variant_index, c_candy_spawner * preferred_spawner)
{
    assert_tag_debug_untracked_jul_11_2011(1142, game_is_authoritative());

    c_game_engine_scope_lock scope_lock;
    c_candy_spawner * spawner = NULL;
    short longest_respawn_time = 0;
    long object_definition_index = get_candy_monitor_object_definition_index(map_variant_index);
    long spawner_index;

    for (spawner_index = 0; spawner_index < m_candy_spawners.get_count(); spawner_index++)
    {
        c_candy_spawner * test_spawner = &m_candy_spawners[spawner_index];

        if (test_spawner->monitoring_something()
            && test_spawner->get_respawn_timer_seconds() < longest_respawn_time
            && get_candy_monitor_object_definition_index(test_spawner->get_map_variant_index()) == object_definition_index)
        {
            spawner = test_spawner;
            longest_respawn_time = test_spawner->get_respawn_timer_seconds();
        }
    }

    if (spawner == NULL)
    {
        if (preferred_spawner != NULL)
        {
            spawner = preferred_spawner;
        }
        else
        {
            for (spawner_index = 0; spawner_index < m_candy_spawners.get_count(); spawner_index++)
            {
                if (!m_candy_spawners[spawner_index].monitoring_something())
                {
                    spawner = &m_candy_spawners[spawner_index];
                    break;
                }
            }
        }
    }

    if (spawner != NULL)
    {
        bool only_spawn_if_safe = true;
        bool success = spawner->spawn_object(only_spawn_if_safe);

        if (!success)
        {
            generate_event(_event_status, "game_engine:candy_monitor: spawning new object failed");
        }
    }
    else
    {
        generate_event(_event_warning, "game_engine:candy_monitor: unable to spawn new object, no availabe spawn tracker!");
    }
}

short c_candy_spawner::get_map_variant_index(void) const
{
    return static_cast<short>(m_map_variant_index);
}

c_candy_spawner * c_multiplayer_candy_monitor_manager::spawner_try_and_get(long map_variant_index)
{
    c_candy_spawner * spawner = NULL;

    for (long candy_spawner_index = 0; candy_spawner_index < m_candy_spawners.get_count(); candy_spawner_index++)
    {
        if (m_candy_spawners[candy_spawner_index].get_map_variant_index() == map_variant_index)
        {
            spawner = &m_candy_spawners[candy_spawner_index];
            break;
        }
    }

    return spawner;
}

c_candy_monitor * c_multiplayer_candy_monitor_manager::monitor_try_and_get(long object_index)
{
    c_candy_monitor * monitor = NULL;

    if (object_index != NONE)
    {
        for (long candy_index = 0; candy_index < m_candy_monitors.get_count(); candy_index++)
        {
            if (m_candy_monitors[candy_index].get_spawned_object_index() == object_index)
            {
                monitor = &m_candy_monitors[candy_index];
                break;
            }
        }
    }

    return monitor;
}

void c_multiplayer_candy_monitor_manager::debug_dump_state_to_disk(void) const
{
    static char last_dumped_scenario_name[256];
    char const * scenario_name = scenario_get_name();

    if (csstricmp(last_dumped_scenario_name, scenario_name) != 0)
    {
        strncpy(last_dumped_scenario_name, scenario_name, sizeof(last_dumped_scenario_name));

        char const * object_type_names[k_object_types_count] =
        {
            "biped",
            "vehicle",
            "weapon",
            "equipment",
            "garbage",
            "projectile",
            "scenery",
            "machine",
            "control",
            "sound_scenery",
            "crate",
            "creature",
            "giant",
            "effect_scenery"
        };
        c_debug_output_path debug_output_path;
        s_file_reference file_reference;
        unsigned long error_code;

        file_reference_create_from_path(&file_reference, debug_output_path.get_path("candy_monitor_dump.txt"), false);

        if (file_create(&file_reference) && file_open(&file_reference, 2, &error_code))
        {
            file_printf(&file_reference, "candy monitor dump for map '%s'\r\n", last_dumped_scenario_name);
            file_printf(&file_reference, "--------------------------------------------------\r\n");
            file_printf(&file_reference, "\r\nspawners:\r\n");

            for (long spawner_index = 0; spawner_index < m_candy_spawners.get_count(); spawner_index++)
            {
                file_printf(&file_reference, "#%ld: type= %s\t map_variant_index= %ld\tlast_spawned_object_index= #%ld\t\r\n",
                    spawner_index,
                    VALID_INDEX(object_get_type(m_candy_spawners[spawner_index].get_last_object_spawned_index()), k_object_types_count) ? object_type_names[object_get_type(m_candy_spawners[spawner_index].get_last_object_spawned_index())] : "<unknown>",
                    m_candy_spawners[spawner_index].get_map_variant_index(),
                    m_candy_spawners[spawner_index].get_last_object_spawned_index());
            }

            file_printf(&file_reference, "\r\nmonitored objects:\r\n");

            for (long candy_index = 0; candy_index < m_candy_monitors.get_count(); candy_index++)
            {
                long object_index = m_candy_monitors[candy_index].get_spawned_object_index();
                long object_type = (object_index != NONE && object_index != 0) ? object_get_type(object_index) : NONE;
                char const * object_type_name = VALID_INDEX(object_type, k_object_types_count) ? object_type_names[object_type] : "<unknown>";

                file_printf(&file_reference, "#%ld: object_index= #%ld\ttype= %s\r\n", candy_index, object_index, object_type_name);
            }

            file_printf(&file_reference, "--------------------------------------------------\r\n");
            file_close(&file_reference);
        }
        else
        {
            generate_event(_event_warning, "game_engine:candy_monitor:  couldn't open candy monitor dump file!");
        }
    }
}

/* ---------- private code */

long object_get_respawn_time_seconds(long map_variant_index)
{
    assert_tag_debug_untracked_jul_11_2011(1399, map_variant_index!=NONE);

    long respawn_time_seconds = 0;

    if (game_engine_try_and_get_runtime_map_variant() != NULL)
    {
        c_map_variant const * runtime_map_variant = game_engine_get_runtime_map_variant();
        s_variant_object_datum variant_object;

        runtime_map_variant->get_variant_object_datum(map_variant_index, &variant_object);

        long scenario_object_respawn_time_seconds = NONE;
        long object_definition_index = c_multiplayer_candy_monitor_manager::get_candy_monitor_object_definition_index(map_variant_index);
        s_object_definition const * definition = object_definition_index != NONE ? static_cast<s_object_definition const *>(tag_get('obje', object_definition_index)) : NULL;
        long object_definition_respawn_time_seconds = definition != NULL && definition->multiplayer_object.count > 0
            ? static_cast<s_multiplayer_object_properties_definition const *>(definition->multiplayer_object.address)->default_spawn_time_seconds
            : NONE;

        if (!variant_object.flags.is_clear())
        {
            respawn_time_seconds = variant_object.multiplayer_properties.spawn_time_in_seconds;
        }
        else if (scenario_object_respawn_time_seconds > 0)
        {
            respawn_time_seconds = scenario_object_respawn_time_seconds;
        }
        else if (object_definition_respawn_time_seconds > 0)
        {
            respawn_time_seconds = object_definition_respawn_time_seconds;
        }
        else
        {
            respawn_time_seconds = 0;
        }
    }

    return respawn_time_seconds;
}

long scenario_object_get_abandonment_time_seconds(long object_index)
{
    assert_tag_debug_untracked_jul_11_2011(1452, object_index!=NONE);

    object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
    e_object_type object_type = object->object.m_object_identifier.get_type();
    long scenario_datum_index = object->object.scenario_datum_index;
    long scenario_object_abandonment_time_seconds = NONE;

    if (scenario_datum_index != NONE)
    {
        s_scenario_multiplayer_object_properties const * multiplayer_properties = scenario_multiplayer_object_properties_try_and_get(object_type, scenario_datum_index);

        scenario_object_abandonment_time_seconds = multiplayer_properties != NULL ? multiplayer_properties->abandoned_time_seconds : NONE;
    }

    long object_definition_index = object->object.definition_index;
    s_object_definition const * definition = object_definition_index != NONE ? static_cast<s_object_definition const *>(tag_get('obje', object_definition_index)) : NULL;
    long object_definition_abandonment_time_seconds = definition != NULL && definition->multiplayer_object.count > 0
        ? static_cast<s_multiplayer_object_properties_definition const *>(definition->multiplayer_object.address)->default_abandoned_time_seconds
        : NONE;
    long abandonment_time_seconds;

    if (scenario_object_abandonment_time_seconds > 0)
    {
        abandonment_time_seconds = scenario_object_abandonment_time_seconds;
    }
    else if (object_definition_abandonment_time_seconds > 0)
    {
        abandonment_time_seconds = object_definition_abandonment_time_seconds;
    }
    else
    {
        abandonment_time_seconds = scenario_datum_index != NONE && scenario_object_is_significant(object_type, scenario_datum_index)
            ? SHRT_MAX
            : c_multiplayer_candy_monitor_manager::k_insignificant_object_abandonment_threshold_seconds;
    }

    return abandonment_time_seconds;
}

bool scenario_object_is_significant(e_object_type object_type, long scenario_datum_index)
{
    s_scenario_multiplayer_object_properties const * multiplayer_properties = scenario_multiplayer_object_properties_try_and_get(object_type, scenario_datum_index);
    bool significant = multiplayer_properties != NULL
        ? multiplayer_properties->abandoned_time_seconds > 0 || TEST_BIT(_object_mask_multiplayer_candy_monitored, object_type)
        : false;

    return significant;
}

bool game_engine_object_is_dead(long object_index)
{
    object_datum const * object = static_cast<object_datum const *>(object_get(object_index));

    return object->object.damage_flags.test(_object_dead_bit);
}

bool game_engine_object_is_item_in_inventory(long object_index)
{
    bool inventoried_item = false;

    if (object_index != NONE)
    {
        object_datum const * item = static_cast<object_datum const *>(object_get(object_index));

        if (TEST_BIT(_object_type_mask_weapon | _object_type_mask_equipment, item->object.m_object_identifier.get_type()) && item->item.in_unit_inventory)
        {
            inventoried_item = true;
        }
    }

    return inventoried_item;
}

bool game_engine_object_is_vehicle_with_passengers(long object_index)
{
    bool vehicle_with_passengers = false;

    if (object_index != NONE)
    {
        object_datum const * object = static_cast<object_datum const *>(object_get(object_index));

        if (object->object.m_object_identifier.get_type() == _object_type_vehicle && game_engine_vehicle_has_passengers(object_index))
        {
            vehicle_with_passengers = true;
        }
    }

    return vehicle_with_passengers;
}

bool game_engine_object_has_been_disturbed(long object_index)
{
    bool object_has_been_disturbed = false;

    if (object_index != NONE && !game_engine_is_object_being_edited(object_index, NULL) && !game_engine_sandbox_is_object_being_tracked(object_index))
    {
        if (game_engine_object_is_dead(object_index))
        {
            object_has_been_disturbed = true;
        }
        else if (game_engine_object_is_item_in_inventory(object_index))
        {
            object_has_been_disturbed = true;
        }
        else if (game_engine_object_is_useless_weapon(object_index))
        {
            object_has_been_disturbed = true;
        }
        else
        {
            real_point3d object_position;
            real_point3d placement_position;

            object_get_origin(object_index, &object_position);

            object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
            e_object_type object_type = object_get_type(object_index);
            ::scenario const * scenario = global_scenario_get();
            s_scenario_object const * scenario_object = scenario_object_try_and_get(scenario, object_type, object->object.scenario_datum_index);
            long map_variant_index = object->object.map_variant_index;

            if (map_variant_index == NONE)
            {
                if (scenario_object != NULL)
                {
                    placement_position = scenario_object->object.position;
                }
                else
                {
                    placement_position = object_position;
                }
            }
            else
            {
                s_variant_object_datum variant_object;

                if (game_engine_try_and_get_runtime_map_variant() != NULL)
                {
                    game_engine_get_runtime_map_variant()->get_variant_object_spawn_location(map_variant_index, &placement_position, NULL, NULL);
                }
            }

            if (distance_squared3d(&object_position, &placement_position) >= k_object_moved_distance_squared)
            {
                object_has_been_disturbed = true;
            }
        }
    }

    return object_has_been_disturbed;
}

bool game_engine_object_has_been_abandoned(long object_index)
{
    bool abandoned = false;

    if (object_index != NONE)
    {
        object_datum const * object = static_cast<object_datum const *>(object_get(object_index));

        if (object->object.parent_object_index == NONE)
        {
            bool object_dead = game_engine_object_is_dead(object_index);
            bool hidden = object_is_hidden(object_index);
            bool at_rest = object_is_at_rest(object_index);
            bool player_very_nearby = game_engine_player_is_nearby(&object->object.position, k_player_very_nearby_object_abandonment_distance);
            bool player_very_nearby_or_nearby_and_looking_at_object = player_very_nearby
                ? true
                : game_engine_any_player_nearby_and_looking_at_sphere(&object->object.position, object->object.object_bounding_radius, k_player_nearby_and_looking_at_object_abandonment_distance);

            switch (object_get_type(object_index))
            {
            case _object_type_biped:
                {
                    unit_datum const * unit = reinterpret_cast<unit_datum const *>(object);
                    bool unit_player_is_dead = object_dead || unit->unit.player_index == NONE;

                    if (unit_player_is_dead)
                    {
                        abandoned = true;
                    }
                }
                break;
            case _object_type_vehicle:
                {
                    bool vehicle_has_passengers = game_engine_vehicle_has_passengers(object_index);

                    if (at_rest && !vehicle_has_passengers && !player_very_nearby_or_nearby_and_looking_at_object)
                    {
                        abandoned = true;
                    }
                }
                break;
            case _object_type_weapon:
                if (!hidden && !player_very_nearby_or_nearby_and_looking_at_object)
                {
                    abandoned = true;
                }
                break;
            case _object_type_equipment:
                if (!hidden && !player_very_nearby_or_nearby_and_looking_at_object)
                {
                    abandoned = true;
                }
                break;
            case _object_type_projectile:
                assert_tag_debug_untracked_jul_11_2011(1699, !"why is a projectile being tracked by the candy monitor manager!?");
                break;
            case _object_type_scenery:
                if (!player_very_nearby_or_nearby_and_looking_at_object)
                {
                    abandoned = true;
                }
                break;
            case _object_type_machine:
                assert_tag_debug_untracked_jul_11_2011(1708, !"why is a machine being tracked by the candy monitor manager!?");
                break;
            case _object_type_control:
                break;
            case _object_type_sound_scenery:
                assert_tag_debug_untracked_jul_11_2011(1714, !"why is a sound scenery being tracked by the candy monitor manager!?");
                break;
            case _object_type_crate:
                if (!player_very_nearby_or_nearby_and_looking_at_object)
                {
                    abandoned = true;
                }
                break;
            case _object_type_creature:
                assert_tag_debug_untracked_jul_11_2011(1723, !"why is a creature being tracked by the candy monitor manager!?");
                break;
            case _object_type_giant:
                assert_tag_debug_untracked_jul_11_2011(1724, !"why is a giant being tracked by the candy monitor manager!?");
                break;
            case _object_type_effect_scenery:
                assert_tag_debug_untracked_jul_11_2011(1725, !"why is a effect scenery being tracked by the candy monitor manager!?");
                break;
            case _object_type_terminal:
                assert_tag_debug_untracked_jul_11_2011(1726, !"why is a terminal being tracked by the candy monitor manager!?");
                break;
            default:
                assert_tag_debug_untracked_jul_11_2011(1727, !"why is this unknown object type being tracked by the candy monitor manager!?");
                break;
            }
        }

        if (abandoned)
        {
            abandoned = !game_engine_is_object_being_edited(object_index, NULL);
        }
    }

    return abandoned;
}

bool game_engine_object_being_used(long object_index)
{
    bool object_being_used = false;

    if (object_index != NONE)
    {
        object_datum const * object = static_cast<object_datum const *>(object_get(object_index));

        if (object->object.parent_object_index != NONE)
        {
            object_being_used = true;
        }
        else
        {
            switch (object_get_type(object_index))
            {
            case _object_type_vehicle:
                object_being_used = game_engine_vehicle_has_passengers(object_index);
                break;
            case _object_type_weapon:
                object_being_used = object_is_hidden(object_index);
                break;
            case _object_type_equipment:
                object_being_used = object_is_hidden(object_index);
                break;
            }
        }
    }

    return object_being_used;
}

bool game_engine_desires_garbage_collection(void)
{
    return current_game_engine() != NULL && current_game_engine()->desires_garbage_collection();
}

bool game_engine_player_is_nearby(real_point3d const * point, float distance)
{
    float squared_distance = distance * distance;
    bool player_nearby = false;
    c_player_with_unit_iterator player_iterator;

    player_iterator.begin();
    while (player_iterator.next())
    {
        player_datum const * player = player_iterator.get_datum();

        if (player->unit_index != NONE)
        {
            object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(player->unit_index, _object_type_mask_unit));

            if (distance_squared3d(&unit->object.position, point) < squared_distance)
            {
                player_nearby = true;
                break;
            }
        }
    }

    return player_nearby;
}

bool game_engine_any_player_nearby_and_looking_at_sphere(real_point3d const * sphere_center, float sphere_radius, float distance)
{
    bool someone_nearby_and_looking_at_sphere = false;
    float squared_distance = distance * distance;
    c_player_with_unit_iterator player_iterator;

    player_iterator.begin();
    while (player_iterator.next())
    {
        player_datum const * player = player_iterator.get_datum();

        if (player->unit_index != NONE)
        {
            object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(player->unit_index, _object_type_mask_unit));

            if (distance_squared3d(&unit->object.position, sphere_center) < squared_distance
                && game_engine_player_is_looking_at_sphere(player_iterator.get_index(), sphere_center, sphere_radius))
            {
                someone_nearby_and_looking_at_sphere = true;
                break;
            }
        }
    }

    return someone_nearby_and_looking_at_sphere;
}

bool game_engine_player_is_looking_at_sphere(long player_index, real_point3d const * sphere_center, float sphere_radius)
{
    player_datum const * player = player_get(player_index);
    unit_datum const * unit = player->unit_index != NONE ? static_cast<unit_datum const *>(object_get_and_verify_type(player->unit_index, _object_type_mask_unit)) : NULL;
    bool looking_at_sphere = false;

    if (unit != NULL)
    {
        vector3d looking_vector = unit->unit.looking_vector;
        real_point3d unit_body_position;

        unit_get_body_position(player->unit_index, &unit_body_position);

        float distance = distance3d(&unit_body_position, sphere_center);

        if (fast_vector_intersects_sphere(&unit_body_position, scale_vector3d(&looking_vector, distance, &looking_vector), sphere_center, sphere_radius))
        {
            looking_at_sphere = true;
        }
    }

    return looking_at_sphere;
}

bool game_engine_vehicle_has_passengers(long vehicle_index)
{
    object_datum const * vehicle = static_cast<object_datum const *>(object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    unit_definition const * vehicle_definition = static_cast<unit_definition const *>(tag_get('vehi', vehicle->object.definition_index));
    long seat_index;

    for (seat_index = 0; seat_index < vehicle_definition->unit.seats.count; seat_index++)
    {
        if (unit_seat_filled(vehicle_index, static_cast<short>(seat_index)))
        {
            break;
        }
    }

    return seat_index != vehicle_definition->unit.seats.count;
}

bool game_engine_object_is_useless_weapon(long object_index)
{
    bool useless_weapon = false;

    if (TEST_BIT(_object_type_mask_weapon, object_get_type(object_index))
        && !weapon_can_be_fired(object_index)
        && !game_engine_object_is_item_in_inventory(object_index))
    {
        useless_weapon = true;
    }

    return useless_weapon;
}

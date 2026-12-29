#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\priority\\simulation_priority.cpp"

/* ---------- headers */

#include <string.h>

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\items\equipment.h"
#include "omaha\items\projectiles.h"
#include "omaha\main\main_game.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\replication\replication_event.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\simulation\game_interface\simulation_game_engine_player.h"
#include "omaha\simulation\game_interface\simulation_game_internal.h"
#include "omaha\simulation\priority\simulation_priority.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_event_definition.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_view_telemetry.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

enum
{
    k_simulation_priority_machine_count = 16,
};

/* ---------- definitions */

struct s_simulation_priority_globals
{
    long current_pass_machine_index;                                          // 0x00
    float current_pass_relevance_minimum;                                     // 0x04
    float current_pass_relevance_maximum;                                     // 0x08
    s_static_array<float, k_simulation_priority_machine_count> last_pass_relevance_minimum; // 0x0C
    s_static_array<float, k_simulation_priority_machine_count> last_pass_relevance_maximum; // 0x4C
    s_static_array<long, k_simulation_priority_machine_count> last_pass_count; // 0x8C
}; // 0xCC

struct s_entity_evaluate_update_inputs
{
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_flags; // 0x00
    unsigned long last_update_timestamp;                                      // 0x08
    s_simulation_view_telemetry_data const * telemetry_data;                  // 0x0C
}; // 0x10

class c_simulation_game_engine_player_entity_definition
{
public:
    static long game_engine_get_absolute_player_index_from_simulation_object_glue_index(long simulation_object_glue_index);
};

/* ---------- prototypes */

long simulation_calculate_transmission_period(float relevance, float high_relevance, float low_relevance, long minimum_period, long maximum_period);

inline unsigned char const * c_replication_outgoing_event::get_payload_data(void) const
{
    return m_payload_data;
}

inline unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

inline unsigned long network_time_get(void)
{
    unsigned long current_time;
    if (network_time_globals.clock_paused)
    {
        current_time = network_time_globals.time;
    }
    else
    {
        current_time = network_time_get_exact();
    }
    return current_time;
}

inline long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

inline long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

/* ---------- globals */

s_simulation_priority_globals g_priority_globals;

/* ---------- public code */

// Note: live source/omaha/memory/static_arrays.h (line 1813) copy-initializes
// `mask` and `result` instead of default-declaring then assigning. Matches
// the repo convention in content_overlapped_tasks.cpp (0x835C78F0).
template<>
c_flags_no_init<long, unsigned __int64, 64, s_default_enum_string_resolver>
c_flags_no_init<long, unsigned __int64, 64, s_default_enum_string_resolver>::get_flagged_inside_range(
    long first_bit,
    long last_bit) const
{
    assert_decomp(
        valid_bit(first_bit) && valid_bit(last_bit) && (first_bit <= last_bit),
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\static_arrays.h",
        1813);
    c_flags_no_init mask;
    mask = make_mask_from_range(first_bit, last_bit);
    c_flags_no_init result;
    result = *this & mask;
    return result;
}

void simulation_priority_initialize(void)
{
    memset(&g_priority_globals, 0, sizeof(g_priority_globals));
    g_priority_globals.current_pass_machine_index = NONE;
    g_priority_globals.last_pass_relevance_maximum.set_all(1.0f);
}

void simulation_priority_dispose(void)
{
}

void simulation_priority_pass_begin(long machine_index)
{
    g_priority_globals.current_pass_machine_index = machine_index;
    g_priority_globals.current_pass_relevance_minimum = 3.4028234663852886e+38f;
    g_priority_globals.current_pass_relevance_maximum = -3.4028234663852886e+38f;
    g_priority_globals.last_pass_count[g_priority_globals.current_pass_machine_index]++;
}

void simulation_priority_pass_end(long machine_index)
{
    assert_tag_debug_untracked_jul_11_2011(120, machine_index==g_priority_globals.current_pass_machine_index);
    if (g_priority_globals.current_pass_machine_index != NONE && g_priority_globals.current_pass_relevance_maximum > 0.0f)
    {
        g_priority_globals.last_pass_relevance_minimum[g_priority_globals.current_pass_machine_index] = g_priority_globals.current_pass_relevance_minimum;
        g_priority_globals.last_pass_relevance_maximum[g_priority_globals.current_pass_machine_index] = g_priority_globals.current_pass_relevance_maximum;
    }
}

float simulation_calculate_event_priority(
    c_simulation_event_definition * event_definition,
    c_replication_outgoing_event const * event,
    s_simulation_view_telemetry_data const * telemetry_data,
    float * out_relevance)
{
    float priority = 0.0f;
    float relevance = -1.0f;
    s_simulation_event_configuration const * event_configuration = NULL;
    long event_type = NONE;

    assert_tag_debug_untracked_jul_11_2011(143, event_definition);
    assert_tag_debug_untracked_jul_11_2011(144, event);
    assert_tag_debug_untracked_jul_11_2011(145, telemetry_data);

    event_type = event->get_type();
    event_configuration = network_configuration_get_event_configuration(event_type);

    if (event_configuration->weight > 0.0f)
    {
        priority = event_configuration->weight;
    }
    else
    {
        float relevance_range = 0.0f;
        relevance_range = event_configuration->max_relevance - event_configuration->min_relevance;
        if (relevance_range > 0.0f)
        {
            if (telemetry_data->provider->telemetry_of_client())
            {
                relevance = event_definition->calculate_relevance(event, telemetry_data, event_configuration->max_distance);
            }
            else
            {
                relevance = 1.0f;
            }
            relevance = simulation_priority_record_and_pin_relevance(relevance);
        }
        priority = event_configuration->min_relevance + relevance_range * relevance;
    }

    if (event->get_type() == _simulation_event_type_weapon_reload)
    {
        unsigned char const * payload = event->get_payload_data();
        if (*payload != 0)
        {
            priority -= 0.02f;
            priority = (priority > 0.0f) ? priority : 0.0f;
        }
    }

    if (out_relevance != NULL)
    {
        if (relevance != -1.0f)
        {
            *out_relevance = relevance;
        }
        else
        {
            *out_relevance = 1.0f;
        }
    }

    return priority;
}

float simulation_get_event_zero_relevance_distance(c_simulation_event_definition * event_definition)
{
    return network_configuration_get_event_zero_relevance_distance(event_definition->event_type());
}

float simulation_calculate_entity_creation_priority(
    s_simulation_entity const * entity,
    s_simulation_view_telemetry_data const * telemetry_data,
    float * out_relevance)
{
    s_simulation_entity_creation_configuration const * entity_config;
    float priority = 0.0f;
    float relevance = -1.0f;
    long object_index = simulation_object_glue_get_object_index(entity->simulation_object_glue_index);
    entity_config = NULL;
    e_simulation_entity_type entity_type = k_simulation_entity_type_none;

    assert_tag_debug_untracked_jul_11_2011(233, entity);
    assert_tag_debug_untracked_jul_11_2011(234, telemetry_data);

    if (out_relevance != NULL)
    {
        *out_relevance = -1.0f;
    }

    entity_type = entity->entity_type;
    entity_config = network_configuration_get_entity_creation_configuration(entity_type);

    if (simulation_entity_type_is_object(entity_type))
    {
        if (main_game_loaded_map())
        {
            c_game_tag_defense_push_scope scope(false);
            if (object_index != NONE && object_get_type(object_index) == _object_type_equipment && equipment_active_fraction(object_index) > 0.0f)
            {
                entity_config = network_configuration_get_entity_creation_configuration(_simulation_entity_type_projectile);
            }
        }
        else
        {
            static unsigned long s_last_warning_time = 0;
            if (system_milliseconds() > s_last_warning_time + 1000)
            {
                generate_event(_event_warning, "networking:simulation_calculate_entity_creation_priority: map is not loaded, cannot prioritize equipment.");
                s_last_warning_time = system_milliseconds();
            }
        }

        if (object_index != NONE)
        {
            if (static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(-1)))->object.simulation_flags.test(static_cast<e_object_simulation_flags>(3)))
            {
                entity_config = reinterpret_cast<s_simulation_entity_creation_configuration const *>(&get_network_configuration().simulation.entity_extra_pad);
            }
        }
    }

    if (entity_config->weight > 0.0f)
    {
        priority = entity_config->weight;
    }
    else
    {
        float relevance_range = 0.0f;
        relevance_range = entity_config->max_relevance - entity_config->min_relevance;
        relevance = simulation_calculate_entity_relevance(1, &entity->entity_index, entity_config->max_distance, telemetry_data, NULL);
        if (out_relevance != NULL)
        {
            *out_relevance = relevance;
        }
        relevance = simulation_priority_record_and_pin_relevance(relevance);
        priority = entity_config->min_relevance + relevance_range * relevance;
    }

    if (entity_type == _simulation_entity_type_projectile &&
        entity->simulation_object_glue_index != NONE &&
        object_index != NONE &&
        object_get_type(object_index) == _object_type_projectile)
    {
        projectile_datum * projectile = static_cast<projectile_datum *>(object_get_and_verify_type(object_index, _object_type_mask_projectile));
        if (projectile->damage_owner.owner_player_index != NONE)
        {
            long owner_absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(projectile->damage_owner.owner_player_index);
            bool owner_is_local = false;
            for (long player_index = 0; player_index < telemetry_data->number_of_players; player_index++)
            {
                if (telemetry_data->players[player_index].absolute_player_index == owner_absolute_player_index)
                {
                    owner_is_local = true;
                    break;
                }
            }
            if (owner_is_local)
            {
                priority = entity_config->max_relevance + 0.05f;
            }
        }
    }

    return priority;
}

void simulation_tweak_entity_update_priority_for_entity_controlled_by_remote_player(
    e_simulation_entity_type entity_type,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_flags,
    s_simulation_entity_update_configuration const * update_configuration,
    float * out_relevance,
    bool * out_override_priority,
    float * out_priority)
{
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> ignored_update_flags;
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> high_priority_update_flags;
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> remaining_update_flags;
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> priority_update_flags;

    ignored_update_flags.clear();
    ignored_update_flags.set(0, true);
    ignored_update_flags.set(2, true);
    ignored_update_flags.set(1, true);
    ignored_update_flags.set(3, true);

    high_priority_update_flags.clear();
    high_priority_update_flags.set(4, true);
    high_priority_update_flags.set(5, true);
    high_priority_update_flags.set(7, true);

    if (entity_type == _simulation_entity_type_biped)
    {
        ignored_update_flags.set(17, true);
        high_priority_update_flags.set(45, true);
        high_priority_update_flags.set(46, true);
        high_priority_update_flags.set(44, true);
        high_priority_update_flags.set(51, true);
    }
    else if (entity_type == _simulation_entity_type_vehicle)
    {
    }

    remaining_update_flags = update_flags & ~ignored_update_flags;
    priority_update_flags = remaining_update_flags & high_priority_update_flags;

    if (remaining_update_flags.is_clear())
    {
        *out_relevance = update_configuration->min_relevance;
    }
    else if (!priority_update_flags.is_clear())
    {
        *out_priority = update_configuration->extra_48;
        *out_override_priority = true;
    }
}

void simulation_tweak_entity_update_priority_for_game_engine_player(
    e_simulation_entity_type entity_type,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_flags,
    s_simulation_entity_update_configuration const * update_configuration,
    long simulation_object_glue_index,
    s_simulation_view_telemetry_data const * telemetry_data,
    long age,
    bool * out_override_priority,
    float * out_priority)
{
    if (!update_flags.get_flagged_inside_range(24, 28).is_clear() && age >= 100)
    {
        long absolute_player_index = c_simulation_game_engine_player_entity_definition::game_engine_get_absolute_player_index_from_simulation_object_glue_index(simulation_object_glue_index);
        for (long player_index = 0; player_index < telemetry_data->number_of_players; player_index++)
        {
            if (telemetry_data->players[player_index].absolute_player_index == absolute_player_index)
            {
                *out_priority = update_configuration->priority;
                *out_override_priority = true;
            }
        }
    }
}

float simulation_calculate_entity_update_priority(
    s_simulation_entity const * entity,
    s_entity_evaluate_update_inputs const * update_inputs,
    float * out_relevance,
    long * out_update_period)
{
    s_simulation_entity_update_configuration const * entity_config;
    float priority = 0.0f;
    float relevance = -1.0f;
    long update_period = NONE;
    long object_index = simulation_object_glue_get_object_index(entity->simulation_object_glue_index);
    entity_config = NULL;
    e_simulation_entity_type entity_type = entity->entity_type;
    bool is_game_object = simulation_entity_type_is_object(entity_type);

    assert_tag_debug_untracked_jul_11_2011(449, entity);
    assert_tag_debug_untracked_jul_11_2011(450, update_inputs);

    entity_config = network_configuration_get_entity_update_configuration(entity_type);

    if (is_game_object && object_index != NONE && object_get_type(object_index) == _object_type_equipment && equipment_active_fraction(object_index) > 0.0f)
    {
        entity_config = network_configuration_get_entity_update_configuration(_simulation_entity_type_projectile);
    }

    if (entity_config->unknown_00 > 0.0f)
    {
        priority = entity_config->unknown_00;
    }
    else
    {
        bool override_priority = false;
        float priority_bonus = 0.0f;
        long msec_since_update = network_time_since(update_inputs->last_update_timestamp);
        bool controlled_by_remote_player = false;
        c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_flags = update_inputs->update_flags;

        relevance = simulation_calculate_entity_relevance(
            1,
            &entity->entity_index,
            entity_config->max_distance,
            update_inputs->telemetry_data,
            &controlled_by_remote_player);

        if (controlled_by_remote_player)
        {
            simulation_tweak_entity_update_priority_for_entity_controlled_by_remote_player(
                entity_type,
                update_flags,
                entity_config,
                &relevance,
                &override_priority,
                &priority);
        }

        if (is_game_object && update_inputs->update_flags.test(9))
        {
            priority_bonus += entity_config->extra_40;
        }

        if (entity_type == _simulation_entity_type_biped && object_index != NONE)
        {
            object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(-1)));
            if (object->object.damage_flags.test(_object_dead_bit))
            {
                if (update_flags.test(11))
                {
                    priority_bonus += entity_config->extra_4C;
                }
                else
                {
                    priority_bonus += entity_config->extra_50;
                }
            }
        }

        if (get_current_game_engine_index() == 1 && is_game_object && game_engine_is_object_being_edited(object_index, NULL))
        {
            priority = entity_config->priority;
            override_priority = true;
        }

        if (game_in_progress())
        {
            if (entity_type == _simulation_entity_type_game_statborg && game_is_finished())
            {
                priority = entity_config->priority + 0.05f;
                override_priority = true;
            }
            if (entity_type == _simulation_entity_type_game_engine_player)
            {
                simulation_tweak_entity_update_priority_for_game_engine_player(
                    entity_type,
                    update_flags,
                    entity_config,
                    entity->simulation_object_glue_index,
                    update_inputs->telemetry_data,
                    msec_since_update,
                    &override_priority,
                    &priority);
            }
            if (entity_type == _simulation_entity_type_custom_engine &&
                (update_flags.test(5) || update_flags.test(6) || update_flags.test(7)))
            {
                priority = entity_config->high_angle_weight;
                override_priority = true;
            }
        }

        if (!override_priority)
        {
            relevance = simulation_priority_record_and_pin_relevance(relevance);
            update_period = simulation_calculate_transmission_period(
                relevance,
                entity_config->max_relevance,
                entity_config->min_relevance,
                entity_config->min_interval_ms,
                entity_config->max_interval_ms);

            if (msec_since_update < update_period)
            {
                float range = entity_config->high_velocity_weight - entity_config->low_velocity_weight;
                priority = entity_config->low_velocity_weight + range * relevance;
            }
            else
            {
                float range = entity_config->high_angle_weight - entity_config->low_angle_weight;
                priority = entity_config->low_angle_weight + range * relevance;

                if (msec_since_update > entity_config->update_interval_ms)
                {
                    if (((entity->entity_index & k_replication_entity_index_mask) & 15) == (g_priority_globals.last_pass_count[g_priority_globals.current_pass_machine_index] & 15))
                    {
                        priority = entity_config->priority;
                    }
                }
            }

            if (entity_type == _simulation_entity_type_vehicle)
            {
                if (entity->simulation_object_glue_index == NONE)
                {
                    generate_event(_event_warning, "networking:simulation_calculate_entity_update_priority: vehicle entity has no object_glue entity");
                }
                else if (object_index == NONE)
                {
                    generate_event(_event_warning, "networking:simulation_calculate_entity_update_priority: vehicle entity has unattached object_glue entity");
                }
                else
                {
                    vehicle_datum * vehicle = static_cast<vehicle_datum *>(object_get_and_verify_type(object_index, _object_type_mask_vehicle | _object_type_mask_biped | _object_type_mask_giant));
                    if (vehicle->motion_control_unit_index != NONE)
                    {
                        priority_bonus += entity_config->extra_54;
                    }
                }
            }
        }

        if (priority < 0.0f || priority > 1.0f)
        {
            generate_event(_event_warning, "Invalid priority in simulation_calculate_entity_update_priority.");
        }

        priority += priority_bonus;
        priority = real_pin_0_1(priority);
    }

    if (out_relevance != NULL)
    {
        *out_relevance = relevance;
    }

    if (out_update_period != NULL)
    {
        *out_update_period = update_period;
    }

    return priority;
}

long simulation_calculate_transmission_period(
    float relevance,
    float high_relevance,
    float low_relevance,
    long minimum_period,
    long maximum_period)
{
    long result;
    if (relevance >= high_relevance)
    {
        result = minimum_period;
    }
    else if (relevance <= low_relevance)
    {
        result = maximum_period;
    }
    else
    {
        result = static_cast<long>(static_cast<float>(maximum_period) - ((relevance - low_relevance) / (high_relevance - low_relevance)) * static_cast<float>(maximum_period - minimum_period));
    }
    return result;
}

float simulation_priority_record_and_pin_relevance(float relevance)
{
    float pinned_relevance = relevance;
    float relevance_floor = get_network_configuration().simulation.sub_0718.m_f32_074C;

    if (relevance > relevance_floor && g_priority_globals.last_pass_relevance_maximum[g_priority_globals.current_pass_machine_index] > 1.0f)
    {
        pinned_relevance = real_map_linear_intervals(
            relevance_floor,
            g_priority_globals.last_pass_relevance_maximum[g_priority_globals.current_pass_machine_index],
            relevance_floor,
            1.0f,
            relevance);
    }

    pinned_relevance = real_pin_0_1(pinned_relevance);

    assert_tag_debug_untracked_jul_11_2011(728, VALID_INDEX( g_priority_globals.current_pass_machine_index, g_priority_globals.last_pass_relevance_minimum.get_count()));

    if (relevance == -1.0f)
    {
        generate_event(_event_error, "WTFBBQ uninitialized relevance.  daldridge wants to know.");
    }

    g_priority_globals.current_pass_relevance_minimum = real_min(g_priority_globals.current_pass_relevance_minimum, relevance);
    g_priority_globals.current_pass_relevance_maximum = real_max(g_priority_globals.current_pass_relevance_maximum, relevance);

    return pinned_relevance;
}

/* ---------- private code */

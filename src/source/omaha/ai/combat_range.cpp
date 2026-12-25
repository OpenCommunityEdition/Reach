/* ---------- headers */

#include "omaha\ai\combat_range.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\character_definitions.h"
#include "omaha\cseries\cseries.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\object_types.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"

/* ---------- constants */

static float const k_default_ideal_fraction = 0.3f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_combat_range::place_actor(long actor_index)
{
    m_valid = false;

    if (!m_weapon_range_valid)
    {
        set_weapon_range_from_actor(actor_index);
    }

    if (m_weapon_range_valid)
    {
        m_range_max_firing = m_weapon_firing_range_max;
        m_range_max_outer = m_weapon_range_max;
        m_range_ideal = m_weapon_range_min + k_default_ideal_fraction * (m_weapon_range_max - m_weapon_range_min);
        m_range_min_inner = m_weapon_range_min;
        m_valid = true;
    }
    else
    {
        generate_event(_event_error, "ai: couldn't create combat range for actor");
    }

    return m_valid;
}

bool c_combat_range::set_weapon_range_from_actor(long actor_index)
{
    m_valid = false;
    m_weapon_range_valid = get_actor_weapon_bounds(
        actor_index,
        &m_weapon_range_min,
        &m_weapon_range_max,
        &m_weapon_firing_range_max);

    if (!m_weapon_range_valid)
    {
        generate_event(_event_error, "ai: failed to get weapon bounds for actor, he may not have a weapon properties block");
    }
    else if (m_weapon_range_max <= m_weapon_range_min)
    {
        generate_event(_event_warning, "ai: invalid weapon range for actor; the max range is less than or equal to the min range.");
        m_weapon_range_valid = false;
    }

    return m_weapon_range_valid;
}

bool c_combat_range::get_actor_weapon_bounds(
    long actor_index,
    float * range_min,
    float * range_max,
    float * firing_range_max)
{
    c_character_runtime_properties<c_character_weapon_properties_internal> weapon_properties;
    actor_datum const * actor = DATUM_GET(actor_data, actor_datum, actor_index);
    bool success = false;

    actor_weapon_properties_get(actor_index, weapon_properties);

    if (!weapon_properties.valid())
    {
        bool gunner_found = false;
        long vehicle_index = object_get_ultimate_parent(actor->meta.unit_index);
        c_multi_unit_passenger_iterator passenger_iterator;

        passenger_iterator.begin(vehicle_index);
        while (passenger_iterator.next())
        {
            object_datum const * passenger_unit = static_cast<object_datum const *>(
                object_get_and_verify_type(passenger_iterator.m_passenger_unit_index, _object_type_mask_unit));
            c_character_runtime_properties<c_character_weapon_properties_internal> temp_weapon_properties;

            if (passenger_unit->unit.m_unknown_1BC != NONE)
            {
                actor_weapon_properties_get(passenger_unit->unit.m_unknown_1BC, temp_weapon_properties);
            }
            else if (passenger_unit->unit.m_unknown_1CC != NONE)
            {
                long weapon_index = biped_get_current_weapon(passenger_iterator.m_passenger_unit_index);

                if (weapon_index != NONE)
                {
                    object_datum const * weapon = static_cast<object_datum const *>(
                        object_get_and_verify_type(weapon_index, _object_type_mask_weapon));

                    actor_weapon_properties_get(actor_index, weapon->object.definition_index, temp_weapon_properties);
                }
            }

            if (temp_weapon_properties.valid())
            {
                bool gunner = false;

                if (passenger_iterator.m_passenger_seat_index != NONE &&
                    passenger_iterator.m_passenger_parent_unit_index != NONE)
                {
                    object_datum const * passenger_parent = static_cast<object_datum const *>(
                        object_get_and_verify_type(passenger_iterator.m_passenger_parent_unit_index, _object_type_mask_unit));
                    unit_definition const * passenger_parent_def = unit_definition_get(passenger_parent->object.definition_index);
                    unit_seat const * seat = static_cast<unit_seat const *>(
                        tag_block_get_element_with_size(
                            &passenger_parent_def->unit.seats,
                            passenger_iterator.m_passenger_seat_index,
                            sizeof(unit_seat)));

                    gunner = seat->flags.test(_unit_seat_is_gunner_bit);
                }

                if (!weapon_properties.valid() ||
                    (gunner && !gunner_found) ||
                    weapon_properties.m_properties.maximum_firing_range > temp_weapon_properties.m_properties.maximum_firing_range)
                {
                    weapon_properties = temp_weapon_properties;
                }

                gunner_found = gunner_found || gunner;
            }
        }
    }

    if (weapon_properties.valid())
    {
        success = actor_get_weapon_bounds(
            actor_index,
            weapon_properties.get_properties(),
            range_min,
            range_max,
            firing_range_max);
    }
    else
    {
        c_character_runtime_properties<c_character_engage_properties_internal> engage_properties;

        actor_get_character_definition_properties<c_character_engage_properties_internal, k_character_engage_properties_offset>(
            actor_index,
            engage_properties);

        if (engage_properties.valid() &&
            engage_properties.m_properties.default_combat_range_min > 0.0f &&
            engage_properties.m_properties.default_combat_range_max > engage_properties.m_properties.default_combat_range_min &&
            engage_properties.m_properties.default_firing_range_max > 0.0f)
        {
            if (range_min != NULL)
            {
                *range_min = engage_properties.m_properties.default_combat_range_min;
            }

            if (range_max != NULL)
            {
                *range_max = engage_properties.m_properties.default_combat_range_max;
            }

            if (firing_range_max != NULL)
            {
                *firing_range_max = engage_properties.m_properties.default_firing_range_max;
            }

            success = true;
        }
    }

    return success;
}

float c_combat_range::get_actor_max_firing_range(long actor_index)
{
    float max_firing_range = 0.0f;

    get_actor_weapon_bounds(actor_index, NULL, NULL, &max_firing_range);

    return max_firing_range;
}

void c_combat_range::set_custom_weapon_range(float min_range, float max_range, float firing_range_max)
{
    m_weapon_range_min = min_range;
    m_weapon_range_max = max_range;
    m_weapon_firing_range_max = firing_range_max;
    m_weapon_range_valid = true;
    m_valid = false;
}

/* ---------- private code */

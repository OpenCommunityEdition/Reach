#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_map_variant_utilities.cpp"

/* ---------- headers */

#include "omaha\scenario\scenario_map_variant_utilities.h"
#include "omaha\cseries\cseries.h"
#include "baselib\system_time_xenon.h"
#include "blamlib\megalogamengine.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\sound\game_sound.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\main\levels.h"
#include "omaha\main\main_game.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long map_variant_value_pair_get_value_index(long property, long search_value)
{
    long result = NONE;
    s_object_properties_tag_block_definition const * property_values = get_sandbox_object_property_values();
    if (property_values)
    {
        for (short property_index = 0; property_index < property_values->count; property_index++)
        {
            s_object_property_values const * property_values_block = &property_values->elements[property_index];
            if (property_values_block->property == property)
            {
                for (long value_index = 0; value_index < property_values_block->allowed_values.count; value_index++)
                {
                    s_object_property_value const * value_pair = &property_values_block->allowed_values.elements[value_index];
                    if (value_pair && value_pair->value == search_value)
                    {
                        result = value_index;
                        break;
                    }
                }
                break;
            }
        }
        if (result == NONE)
        {
            long best_value = NONE;
            for (short property_index = 0; property_index < property_values->count; property_index++)
            {
                s_object_property_values const * property_values_block = &property_values->elements[property_index];
                if (property_values_block->property == property)
                {
                    for (long value_index = 0; value_index < property_values_block->allowed_values.count; value_index++)
                    {
                        s_object_property_value const * value_pair = &property_values_block->allowed_values.elements[value_index];
                        if (value_pair && value_pair->value < search_value && value_pair->value > best_value)
                        {
                            best_value = value_pair->value;
                            result = value_index;
                        }
                    }
                    break;
                }
            }
        }
    }
    return result;
}

long map_variant_value_pair_get_value_index(long property, real search_value)
{
    long result = NONE;
    s_object_properties_tag_block_definition const * property_values = get_sandbox_object_property_values();
    if (property_values)
    {
        for (short property_index = 0; property_index < property_values->count; property_index++)
        {
            s_object_property_values const * property_values_block = &property_values->elements[property_index];
            if (property_values_block->property == property && property_values_block->allowed_values.count > 1)
            {
                s_object_property_value const * value_pair = &property_values_block->allowed_values.elements[0];
                real min_value = static_cast<real>(value_pair->value);
                value_pair = &property_values_block->allowed_values.elements[1];
                real max_value = static_cast<real>(value_pair->value);
                assert_tag_debug_untracked_jul_11_2011(119, search_value>=min_value);
                assert_tag_debug_untracked_jul_11_2011(120, search_value<=max_value);
                result = static_cast<long>((search_value - min_value) / 0.5f);
                break;
            }
        }
    }
    return result;
}

real map_variant_value_pair_get_real(long property, long value_index)
{
    real result = 0.0f;
    if (value_index != NONE)
    {
        s_object_properties_tag_block_definition const * property_values = get_sandbox_object_property_values();
        if (property_values)
        {
            for (short property_index = 0; property_index < property_values->count; property_index++)
            {
                s_object_property_values const * property_values_block = &property_values->elements[property_index];
                if (property_values_block->property == property)
                {
                    s_object_property_value const * value_pair = property_values_block->allowed_values.elements;
                    assert_tag_debug_untracked_jul_11_2011(151, value_pair->type == _real_range_value);
                    real min_value = static_cast<real>(value_pair->value);
                    result = min_value + 0.5f * static_cast<real>(value_index);
                    break;
                }
            }
        }
    }
    return result;
}

long map_variant_value_pair_get_integer(long property, long value_index)
{
    long result = NONE;
    if (value_index != NONE)
    {
        s_object_properties_tag_block_definition const * property_values = get_sandbox_object_property_values();
        if (property_values)
        {
            for (short property_index = 0; property_index < property_values->count; property_index++)
            {
                s_object_property_values const * property_values_block = &property_values->elements[property_index];
                if (property_values_block->property == property)
                {
                    assert_tag_debug_untracked_jul_11_2011(180, VALID_INDEX(value_index,property_values_block->allowed_values.count));
                    s_object_property_value const * value_pair = &property_values_block->allowed_values.elements[value_index];
                    if (value_pair)
                    {
                        result = value_pair->value;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

long map_variant_value_pair_get_string_id(long property, long value_index)
{
    return NONE;
}

bool map_variant_compatible_with_game_variant(c_map_variant const * map_variant, c_game_variant const * game_variant)
{
    bool compatible = true;
    if (map_variant == NULL || game_variant == NULL)
    {
        // nothing to check against
    }
    else
    {
        if (game_variant->is_custom_variant() &&
            !check_multiplayer_object_bitvector_for_map(&game_variant->get_custom_variant()->get_game_engine()->m_object_types_used, map_variant->get_map_id()))
        {
            compatible = false;
        }
        else if (game_variant->get_game_engine_index() == _game_engine_type_custom)
        {
            if (map_variant->is_built_from_scenario())
            {
                compatible = game_variant->get_custom_variant()->allowed_on_default_map(map_variant->get_map_id());
            }
            else
            {
                c_game_engine_custom_variant const * custom_variant = game_variant->get_custom_variant();
                s_custom_game_engine_definition const * engine = custom_variant->get_game_engine();
                for (long filter_index = 0; filter_index < engine->m_object_filters.count(); filter_index++)
                {
                    c_object_filter const & filter = engine->m_object_filters.get_element(filter_index);
                    if (!filter.satisfied_by_map_variant(custom_variant, map_variant))
                    {
                        compatible = false;
                        break;
                    }
                }
            }
        }
    }
    return compatible;
}

bool check_multiplayer_object_bitvector_for_map(c_big_flags_typed_no_init<long, 2048> const * object_types, e_map_id map_id)
{
    bool success = true;
    s_level_datum level_data;
    success = levels_try_and_get_multiplayer_map(map_id, &level_data);
    if (success)
    {
        c_big_flags_typed_no_init<long, 2048> missing_object_types = *object_types;
        missing_object_types.and_not(&level_data.multiplayer_object_types);
        if (!missing_object_types.is_clear())
        {
            success = false;
            if (main_game_loaded_map())
            {
                c_game_tag_defense_push_scope tag_defense_scope(false);
                for (long object_type_index = 0; object_type_index < 2048; object_type_index++)
                {
                    if (missing_object_types.test(object_type_index))
                    {
                        long object_type_name = game_engine_get_multiplayer_object_type_name(object_type_index);
                        static unsigned long last_event_time = 0;
                        if (system_milliseconds() > last_event_time + 5000)
                        {
                            generate_event(_event_error, "megalogamengine: this script references object %s, which is not in this map", string_id_get_string_const(object_type_name));
                            last_event_time = system_milliseconds();
                        }
                    }
                }
            }
        }
    }
    else
    {
        static unsigned long last_event_time = 0;
        if (system_milliseconds() > last_event_time + 1000)
        {
            generate_event(_event_error, "megalogamengine: failed to get level data");
            last_event_time = system_milliseconds();
        }
        success = false;
    }
    return success;
}

/* ---------- private code */

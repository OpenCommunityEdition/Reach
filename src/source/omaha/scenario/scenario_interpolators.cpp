/* ---------- headers */

#include "omaha\scenario\scenario_interpolators.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\math\real_math.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

#include <math.h>
#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_interpolators.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void interpolator_print(long index, s_scenario_interpolator_state * state, s_scenario_interpolator_entry_definition const * entry);

/* ---------- globals */

s_tag_struct_legacy_vtable scenario_interpolator_data_block_struct_definition_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition scenario_interpolator_data_block_struct_definition_manual_fixup = { 0 };
static c_legacy_tag_struct_vtable_shim scenario_interpolator_data_block_struct_definition_vtable_shim(
    &scenario_interpolator_data_block_struct_definition_legacy_vtable,
    &scenario_interpolator_data_block_struct_definition_manual_fixup);

s_tag_struct_legacy_vtable scenario_interpolator_struct_definition_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition scenario_interpolator_struct_definition_manual_fixup = { 0 };
static c_legacy_tag_struct_vtable_shim scenario_interpolator_struct_definition_vtable_shim(
    &scenario_interpolator_struct_definition_legacy_vtable,
    &scenario_interpolator_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_interpolator_vtable =
{
    scenario_interpolator_postprocess,
    0,
    0,
    0,
};
s_tag_group_stream_definition legacy_scenario_interpolator_stream_definition = { 0 };
s_tag_group_sync_definition legacy_scenario_interpolator_xsync_declaration = { 0 };
c_legacy_tag_group_vtable_shim legacy_scenario_interpolator_vtable_shim(
    &legacy_scenario_interpolator_vtable,
    &legacy_scenario_interpolator_stream_definition,
    &legacy_scenario_interpolator_xsync_declaration);

t_restricted_allocation_manager<4, 0, 0, &__tls_set_g_scenario_interpolator_globals_allocator> g_scenario_interpolator_globals_allocator;

__declspec(thread) s_scenario_interpolator_state * g_scenario_interpolator_states;

/* ---------- public code */

void __tls_set_g_scenario_interpolator_globals_allocator(void * new_address)
{
    g_scenario_interpolator_states = static_cast<s_scenario_interpolator_state *>(new_address);
}

void scenario_interpolators_initialize(void)
{
    g_scenario_interpolator_states = static_cast<s_scenario_interpolator_state *>(
        g_scenario_interpolator_globals_allocator.reserve_memory(
            "scenario interpolator states",
            0,
            sizeof(s_scenario_interpolator_state) * k_maximum_interpolators_per_scenario,
            0));
    assert_tag_debug_untracked_jul_11_2011(126, g_scenario_interpolator_states);
}

void scenario_interpolators_dispose(void)
{
}

void scenario_interpolators_initialize_for_new_map(void)
{
    scenario * current_scenario = global_scenario_try_and_get();
    memset(g_scenario_interpolator_states, 0, sizeof(s_scenario_interpolator_state) * k_maximum_interpolators_per_scenario);
    if (current_scenario != 0 && current_scenario->scenario_interpolators.index != NONE)
    {
        scenario_interpolators_reset_state(current_scenario->scenario_interpolators.index);
    }
}

void scenario_interpolators_dispose_from_old_map(void)
{
}

void scenario_interpolators_reset_state(long tag_index)
{
    s_scenario_interpolator_tag_definition * definition = static_cast<s_scenario_interpolator_tag_definition *>(tag_get(k_scenario_interpolator_tag, tag_index));
    for (long index = 0; index < definition->interpolators.count; index++)
    {
        s_scenario_interpolator_state * state = &g_scenario_interpolator_states[index];
        s_scenario_interpolator_entry_definition * entry = static_cast<s_scenario_interpolator_entry_definition *>(
            tag_block_get_element_with_size(&definition->interpolators, index, sizeof(s_scenario_interpolator_entry_definition)));
        bool always_on = TEST_BIT(entry->flags, _scenario_interpolator_always_on_bit) != 0;

        state->start_time = (always_on & game_time_initialized()) ? game_time_get() : NONE;

        switch (entry->reset_value_type)
        {
        case _scenario_interpolator_reset_value_initial:
            state->active = true;
            state->value = 0.0f;
            break;
        case _scenario_interpolator_reset_value_final:
            state->active = true;
            state->value = 1.0f;
            break;
        case _scenario_interpolator_reset_value_custom:
            state->active = false;
            state->value = entry->reset_value;
            break;
        }
    }
}

void hs_interpolator_start(long interpolator_name)
{
    s_scenario_interpolator_state * state = 0;
    s_scenario_interpolator_entry_definition const * entry = 0;

    if (scenario_find_interpolator_data(interpolator_name, &state, &entry) != NONE)
    {
        state->start_time = game_time_get();
        state->active = true;
        switch (entry->start_value_type)
        {
        case _scenario_interpolator_start_value_initial:
            state->value = 0.0f;
            break;
        }
    }
    else
    {
        generate_event(_event_warning, "interpolator: interpolator \"%s\" not found in scenario", string_id_get_string_const(interpolator_name));
    }
}

void hs_interpolator_stop(long interpolator_name)
{
    s_scenario_interpolator_state * state = 0;
    s_scenario_interpolator_entry_definition const * entry = 0;

    if (scenario_find_interpolator_data(interpolator_name, &state, &entry) != NONE)
    {
        switch (entry->stop_value_type)
        {
        case _scenario_interpolator_stop_value_initial:
            state->active = true;
            state->value = 0.0f;
            break;
        case _scenario_interpolator_stop_value_final:
            {
                state->active = true;
                state->value = 1.0f;
                break;
            }
            break;
        case _scenario_interpolator_stop_value_current:
            {
                float current_time = game_time_get_safe_in_seconds();
                float value = state->value;
                value += (current_time - game_ticks_to_seconds(static_cast<float>(state->start_time))) / entry->duration;
                bool loops = TEST_BIT(entry->flags, _scenario_interpolator_loop_bit) != 0;
                if (loops)
                {
                    value = fmod(value, 1.0f);
                }
                else
                {
                    value = PIN(value, 0.0f, 1.0f);
                }
                state->active = true;
                state->value = value;
            }
            break;
        case _scenario_interpolator_stop_value_custom:
            state->active = false;
            state->value = entry->stop_value;
            break;
        default:
            break;
        }
        state->start_time = NONE;
    }
    else
    {
        generate_event(_event_warning, "interpolator: interpolator \"%s\" not found in scenario", string_id_get_string_const(interpolator_name));
    }
}

void hs_interpolator_stop_all(void)
{
    scenario * current_scenario = global_scenario_get();
    if (current_scenario != 0 && current_scenario->scenario_interpolators.index != NONE)
    {
        s_scenario_interpolator_tag_definition * definition = static_cast<s_scenario_interpolator_tag_definition *>(tag_get(k_scenario_interpolator_tag, current_scenario->scenario_interpolators.index));
        for (long index = 0; index < definition->interpolators.count; index++)
        {
            s_scenario_interpolator_entry_definition * entry = static_cast<s_scenario_interpolator_entry_definition *>(
                tag_block_get_element_with_size(&definition->interpolators, index, sizeof(s_scenario_interpolator_entry_definition)));
            hs_interpolator_stop(entry->name);
        }
    }
}

bool scenario_interpolator_is_active(long interpolator_name)
{
    s_scenario_interpolator_state * state = 0;
    s_scenario_interpolator_entry_definition const * entry = 0;
    bool active = false;

    if (scenario_find_interpolator_data(interpolator_name, &state, &entry) != NONE)
    {
        bool loops = TEST_BIT(entry->flags, _scenario_interpolator_loop_bit) != 0;
        active = state->start_time != NONE;
        if (!loops)
        {
            float current_time = game_time_get_safe_in_seconds();
            active = active && (current_time - game_ticks_to_seconds(static_cast<float>(state->start_time))) <= entry->duration;
        }
    }
    else
    {
        generate_event(_event_warning, "interpolator: interpolator \"%s\" not found in scenario", string_id_get_string_const(interpolator_name));
    }

    return active;
}

void hs_interpolator_dump_all(void)
{
    scenario * current_scenario = global_scenario_get();
    if (current_scenario != 0 && current_scenario->scenario_interpolators.index != NONE)
    {
        s_scenario_interpolator_tag_definition * definition = static_cast<s_scenario_interpolator_tag_definition *>(tag_get(k_scenario_interpolator_tag, current_scenario->scenario_interpolators.index));
        for (long index = 0; index < definition->interpolators.count; index++)
        {
            s_scenario_interpolator_entry_definition * entry = static_cast<s_scenario_interpolator_entry_definition *>(
                tag_block_get_element_with_size(&definition->interpolators, index, sizeof(s_scenario_interpolator_entry_definition)));
            s_scenario_interpolator_state * state = &g_scenario_interpolator_states[index];
            interpolator_print(index, state, entry);
        }
    }
}

void hs_interpolator_dump(long interpolator_name)
{
    s_scenario_interpolator_state * state = 0;
    s_scenario_interpolator_entry_definition const * entry = 0;
    long index = scenario_find_interpolator_data(interpolator_name, &state, &entry);
    if (index != NONE)
    {
        interpolator_print(index, state, entry);
    }
}

void scenario_interpolator_update(void)
{
    scenario * current_scenario = global_scenario_get();
    if (current_scenario != 0 && current_scenario->scenario_interpolators.index != NONE)
    {
        s_scenario_interpolator_tag_definition * definition = static_cast<s_scenario_interpolator_tag_definition *>(tag_get(k_scenario_interpolator_tag, current_scenario->scenario_interpolators.index));
        for (long index = 0; index < definition->interpolators.count; index++)
        {
            s_scenario_interpolator_entry_definition * entry = static_cast<s_scenario_interpolator_entry_definition *>(
                tag_block_get_element_with_size(&definition->interpolators, index, sizeof(s_scenario_interpolator_entry_definition)));
            s_scenario_interpolator_state * state = &g_scenario_interpolator_states[index];
            bool loops = TEST_BIT(entry->flags, _scenario_interpolator_loop_bit) != 0;
            if (state != 0)
            {
                float current_time = game_time_get_safe_in_seconds();
                if (!loops && state->start_time != NONE && current_time > game_ticks_to_seconds(static_cast<float>(state->start_time)) + entry->duration)
                {
                    hs_interpolator_stop(entry->name);
                }
            }
        }
    }
}

float scenario_interpolator_evaluate(long interpolator_name, bool * active)
{
    float return_value = 0.0f;
    assert_tag_debug_untracked_jul_11_2011(433, active);

    scenario * current_scenario = global_scenario_try_and_get();
    if (current_scenario != 0 && current_scenario->scenario_interpolators.index != NONE)
    {
        s_scenario_interpolator_tag_definition * interpolator_tag = static_cast<s_scenario_interpolator_tag_definition *>(tag_get(k_scenario_interpolator_tag, current_scenario->scenario_interpolators.index));
        long interpolator_index = interpolator_name - k_scenario_interpolator_first_string_id;
        if (interpolator_index >= 0 && interpolator_index < interpolator_tag->interpolators.count)
        {
            s_scenario_interpolator_entry_definition * entry = static_cast<s_scenario_interpolator_entry_definition *>(
                tag_block_get_element_with_size(&interpolator_tag->interpolators, interpolator_index, sizeof(s_scenario_interpolator_entry_definition)));
            s_scenario_interpolator_state * state = &g_scenario_interpolator_states[interpolator_index];
            bool loops = TEST_BIT(entry->flags, _scenario_interpolator_loop_bit) != 0;
            if (state != 0)
            {
                float current_time = game_time_get_safe_in_seconds();
                if (state->active)
                {
                    float value = 0.0f;
                    if (state->start_time != NONE)
                    {
                        value = (current_time - game_ticks_to_seconds(static_cast<float>(state->start_time))) / entry->duration;
                    }
                    else
                    {
                        value = state->value;
                    }
                    if (loops)
                    {
                        value = fmod(value, 1.0f);
                    }
                    else
                    {
                        value = PIN(value, 0.0f, 1.0f);
                    }
                    if (state->start_time != NONE &&
                        entry->start_value_type == _scenario_interpolator_start_value_current &&
                        _scenario_interpolator_start_value_current == entry->start_value_type)
                    {
                        value += state->value;
                    }
                    return_value = entry->function.evaluate_scalar(value, 0.0f);
                }
                else
                {
                    return_value = state->value;
                }
                if (loops)
                {
                    *active = state->start_time != NONE;
                }
                else
                {
                    *active = (current_time - game_ticks_to_seconds(static_cast<float>(state->start_time))) <= entry->duration;
                }
            }
            else
            {
                generate_event(
                    _event_message,
                    "interpolator: interpolator(#%d) (\"%s\", \"%s\") index: %d not found in scenario",
                    interpolator_index,
                    string_id_get_string_const(interpolator_name),
                    string_id_get_string_const(entry->name));
            }
        }
        else
        {
            generate_event(
                _event_message,
                "interpolator: interpolator index %d is greater than the number of interpolators found in the scenario (%d)",
                interpolator_index,
                interpolator_tag->interpolators.count);
        }
    }
    else
    {
        generate_event(_event_message, "interpolator: no interpolators in the scenario");
    }

    return return_value;
}

long scenario_find_interpolator_data(long interpolator_name, s_scenario_interpolator_state ** out_state, s_scenario_interpolator_entry_definition const ** out_definition)
{
    long result = NONE;

    if (interpolator_name != 0)
    {
        scenario * current_scenario = global_scenario_get();
        if (current_scenario != 0 && current_scenario->scenario_interpolators.index != NONE)
        {
            s_scenario_interpolator_tag_definition * definition = static_cast<s_scenario_interpolator_tag_definition *>(tag_get(k_scenario_interpolator_tag, current_scenario->scenario_interpolators.index));
            for (long index = 0; index < definition->interpolators.count; index++)
            {
                s_scenario_interpolator_entry_definition * entry = static_cast<s_scenario_interpolator_entry_definition *>(
                    tag_block_get_element_with_size(&definition->interpolators, index, sizeof(s_scenario_interpolator_entry_definition)));
                if (entry->name == interpolator_name)
                {
                    if (out_state != 0)
                    {
                        *out_state = &g_scenario_interpolator_states[index];
                    }
                    if (out_definition != 0)
                    {
                        *out_definition = entry;
                    }
                    result = index;
                    break;
                }
            }
        }
    }

    return result;
}

bool scenario_interpolator_entry_postprocess(long tag_index, void * address, bool for_editor)
{
    if (!for_editor)
    {
        s_scenario_interpolator_entry_definition * entry = static_cast<s_scenario_interpolator_entry_definition *>(address);
        if (entry->duration < k_real_epsilon)
        {
            entry->duration = 1.0f;
        }
    }
    return true;
}

char * scenario_interpolator_entry_format_proc(long tag_index, __int64 field_id, s_tag_block * block, long element_index, char * formatted_buffer, long formatted_buffer_size)
{
    s_scenario_interpolator_entry_definition * entry = static_cast<s_scenario_interpolator_entry_definition *>(tag_block_get_element(block, element_index));
    csnzprintf(formatted_buffer, formatted_buffer_size, "%ld. %s", element_index + 1, string_id_get_string_const(entry->name));
    return formatted_buffer;
}

bool scenario_interpolator_postprocess(long tag_index, bool for_editor)
{
    if (!for_editor)
    {
        scenario_interpolators_reset_state(tag_index);
    }
    return true;
}

/* ---------- private code */

static void interpolator_print(long index, s_scenario_interpolator_state * state, s_scenario_interpolator_entry_definition const * entry)
{
    bool active;
    generate_event(
        _event_warning,
        "scenario:interpolator: (%.3f) %s - on: %s start: %.3f fraction(?): %s -> %.3f duration: %.3f loop: %s always_on: %s value: %.3f",
        game_time_get_safe_in_seconds(),
        string_id_get_string_const(entry->name),
        scenario_interpolator_is_active(entry->name) ? "y" : "n",
        state->start_time != NONE ? game_ticks_to_seconds(static_cast<float>(state->start_time)) : -1.0f,
        state->active ? "y" : "n",
        state->active ? state->value : state->value,
        entry->duration,
        TEST_BIT(entry->flags, _scenario_interpolator_loop_bit) ? "y" : "n",
        TEST_BIT(entry->flags, _scenario_interpolator_always_on_bit) ? "y" : "n",
        scenario_interpolator_evaluate(index + k_scenario_interpolator_first_string_id, &active));
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

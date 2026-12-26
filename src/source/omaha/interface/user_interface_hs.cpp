/* ---------- headers */

#include "omaha\interface\user_interface_hs.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\hs\hs_runtime.h"
#include "omaha\hs\hs_scenario_definitions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

static char const k_source_file[] = "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_hs.cpp";

/* ---------- definitions */

/* ---------- prototypes */

hs_script const * find_script_by_name(long name, long * out_index);
long start_script(hs_script const * script, long index);
long get_thread_script_name(long thread_index);

/* ---------- globals */

/* ---------- public code */

c_hs_thread_handle::~c_hs_thread_handle(void)
{
    if (game_in_progress() && m_thread_index != NONE)
    {
        hs_thread_try_to_delete(m_thread_index, false);
        generate_event(_event_message, "ui:hs: trying to delete thread %d", m_thread_index);
    }
}

long c_hs_thread_handle::get_name(void) const
{
    return get_thread_script_name(m_thread_index);
}

void user_interface_hs_update(void)
{
    assert_decomp(game_is_ui_shell(), k_source_file, 41);

    long thread_index = NONE;
    s_hs_thread_iterator thread_iterator;
    hs_thread_iterator_new(&thread_iterator, true, true);
    while ((thread_index = hs_thread_iterator_next(&thread_iterator)) != NONE)
    {
        hs_thread * thread = hs_thread_get(thread_index);
        if (thread->type == _hs_thread_type_script && TEST_BIT(thread->flags, _hs_thread_terminated_bit))
        {
            generate_event(
                _event_message,
                "ui:hs: deleting terminated script \"%s\" (thread %d)",
                string_id_get_string_const(get_thread_script_name(thread_index)),
                thread_index);
            hs_thread_delete(thread_index, false);
        }
    }
}

long user_interface_start_hs_script_by_index(long index)
{
    assert_decomp(index != NONE, k_source_file, 65);

    scenario * current_scenario = global_scenario_get();
    long thread_index = NONE;
    if (current_scenario != NULL && VALID_INDEX(index, current_scenario->scripts.count))
    {
        hs_script const * script = static_cast<hs_script const *>(
            tag_block_get_element_with_size(&current_scenario->scripts, index, sizeof(hs_script)));
        thread_index = start_script(script, index);
    }
    else
    {
        generate_event(_event_error, "ui:hs: no scenario or invalid script index %d", index);
    }
    return thread_index;
}

long user_interface_start_hs_script_by_name(long name)
{
    long index = NONE;
    hs_script const * script = find_script_by_name(name, &index);
    long thread_index = NONE;
    if (script != NULL)
    {
        thread_index = start_script(script, index);
    }
    else
    {
        generate_event(_event_warning, "ui:hs: no such script \"%s\"", string_id_get_string_const(name));
    }
    return thread_index;
}

/* ---------- private code */

hs_script const * find_script_by_name(long name, long * out_index)
{
    struct scenario * global_scenario = global_scenario_get();
    hs_script const * found_script = NULL;
    for (long index = 0; index < global_scenario->scripts.count; ++index)
    {
        hs_script const * script = static_cast<hs_script const *>(
            tag_block_get_element_with_size(&global_scenario->scripts, index, sizeof(hs_script)));
        if (script != NULL && script->name == name)
        {
            found_script = script;
            if (out_index != NULL)
            {
                *out_index = index;
            }
            break;
        }
    }
    return found_script;
}

long start_script(hs_script const * script, long index)
{
    assert_decomp(script, k_source_file, 138);
    assert_decomp(index != NONE, k_source_file, 139);

    long thread_index = hs_runtime_script_begin(
        static_cast<short>(index),
        static_cast<e_hs_script_type>(script->script_type),
        _hs_thread_type_script);
    if (thread_index != NONE)
    {
        generate_event(
            _event_message,
            "ui:hs: started script %s (thread %d)",
            string_id_get_string_const(script->name),
            thread_index);
    }
    else
    {
        generate_event(
            _event_error,
            "ui:hs: failed to start script %s",
            string_id_get_string_const(script->name));
    }
    return thread_index;
}

long get_thread_script_name(long thread_index)
{
    long script_name = NONE;
    if (thread_index != NONE)
    {
        hs_thread * thread = hs_thread_try_and_get(thread_index);
        if (thread != NULL && thread->script_index != NONE)
        {
            hs_script const * script = static_cast<hs_script const *>(
                tag_block_get_element_with_size(&global_scenario_get()->scripts, thread->script_index, sizeof(hs_script)));
            script_name = script->name;
        }
    }
    return script_name;
}

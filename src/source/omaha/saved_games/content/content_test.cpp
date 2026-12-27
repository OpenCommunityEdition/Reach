#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\content\\content_test.cpp"

/* ---------- headers */

#include <new>
#include <string.h>
#include <xtl.h>

#include "omaha\saved_games\content\content_test.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\online\online_user_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

static long const k_content_test_max_open_items = k_content_test_max_items;

static s_test_pass_series const g_test_pass_series[4] =
{
    {
        "standard",
        2,
        {
            { { _enumerating, _opening, _closing } },
            { { _creating, _closing, _deleting } },
        },
    },
    {
        "create",
        1,
        {
            { { _creating, _closing } },
        },
    },
    {
        "enumerate",
        1,
        {
            { { _enumerating } },
        },
    },
    {
        "create_and_rename",
        1,
        {
            { { _creating, _closing, _renaming } },
        },
    },
};

/* ---------- definitions */

/* ---------- prototypes */

static void set_state(e_test_state new_state);
static void test_pass_proceed(void);
static e_test_state test_pass_get_current_state(void);

/* ---------- globals */

char const * test_state_names[k_test_state_count] =
{
    "_inactive",
    "_enumerating",
    "_opening",
    "_closing",
    "_creating",
    "_deleting",
    "_renaming",
    "_deactivating",
};

static s_content_test_globals content_test_globals;

/* ---------- public code */

void content_test_initialize(void)
{
    content_test_reset();
}

void content_test_dispose(void)
{
}

void content_test_update(void)
{
    s_content_test_globals * globals = content_test_globals_get();
    if (globals->state != _inactive)
    {
        bool test_pass_complete = false;
        switch (globals->state)
        {
            case _enumerating:
                switch (globals->substate)
                {
                    case 0:
                    {
                        c_flags<e_content_origin, unsigned char, k_content_origin_count> origins;
                        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types;
                        origins.set_all();
                        origins.set(_content_origin_downloaded, false);
                        types.set_all();
                        globals->enumerate_items_task.initialize(
                            origins,
                            types,
                            globals->enumerate_items_task.buffer,
                            sizeof(globals->enumerate_items_task.buffer));
                        if (content_submit_task(_controller_0, &globals->enumerate_items_task))
                        {
                            globals->substate = 1;
                        }
                        else
                        {
                            generate_event(_event_error, "content_test: failed to kick off enumerate_items().");
                        }
                    }
                    break;

                    case 1:
                        if (globals->enumerate_items_task.is_complete())
                        {
                            bool continuing = false;
                            if (globals->enumerate_items_task.is_complete_and_succeeded())
                            {
                                c_content_enumerate_items_task::s_results const * results = globals->enumerate_items_task.get_results();
                                generate_event(_event_status, "content_test: Enumeration pass completed successfully.");
                                generate_event(_event_status, "content_test: Enumeration got %d results.", results->result_count);
                                generate_event(
                                    _event_status,
                                    "content_test: Enumeration had more results available: %s.",
                                    results->more_results_available ? "YES" : "NO");
                                for (long index = 0; index < results->result_count; index++)
                                {
                                    generate_event(
                                        _event_verbose,
                                        "content_test: Enumeration result %d title \"%S\".",
                                        index,
                                        results->results[index].platform_handle.content_data.get()->szDisplayName);
                                }
                                globals->total_enumerated_items += results->result_count;
                                if (results->more_results_available && globals->first_enumeration)
                                {
                                    content_continue_enumerating_items(_controller_0, &globals->enumerate_items_task);
                                    continuing = true;
                                }
                                else
                                {
                                    test_pass_complete = true;
                                }
                            }
                            else
                            {
                                generate_event(_event_error, "content_test: enumeration completed but was a failure, rekicking");
                                globals->substate = 0;
                            }
                            if (!continuing)
                            {
                                globals->enumerate_items_task.dispose();
                                generate_event(
                                    _event_message,
                                    "content_test: Enumeration completed, total enumerated items %d.",
                                    globals->total_enumerated_items);
                            }
                        }
                        break;

                    default:
                        halt_tag_debug_untracked_jul_11_2011(337, "unreachable");
                        break;
                }
                break;

            case _opening:
                switch (globals->substate)
                {
                    case 0:
                    {
                        long open_count = int_min(globals->enumerate_items_task.get_results()->result_count, k_content_test_max_open_items);
                        if (open_count > 0)
                        {
                            for (long index = 0; index < open_count; index++)
                            {
                                globals->open_items_task.inputs[index].platform_handle =
                                    globals->enumerate_items_task.get_results()->results[index].platform_handle;
                                globals->open_items_task.inputs[index].container_path.clear();
                            }
                            globals->open_items_task.initialize(
                                globals->open_items_task.inputs.get_elements(),
                                open_count,
                                globals->open_items_task.buffer,
                                sizeof(globals->open_items_task.buffer));
                            if (content_submit_task(_controller_0, &globals->open_items_task))
                            {
                                globals->substate = 1;
                            }
                            else
                            {
                                generate_event(_event_error, "content_test: failed to kick off open items task.");
                            }
                        }
                        else
                        {
                            test_pass_complete = true;
                        }
                    }
                    break;

                    case 1:
                        if (globals->open_items_task.is_complete())
                        {
                            if (globals->open_items_task.is_complete_and_succeeded())
                            {
                                c_content_open_items_task::s_results const * results = globals->open_items_task.get_results();
                                generate_event(_event_message, "content_test: Opening completed successfully.");
                                generate_event(_event_message, "content_test: Opened %d items.", results->result_count);
                                for (long index = 0; index < results->result_count; index++)
                                {
                                    s_opened_content_item const * item = &results->results[index];
                                    s_content_item_metadata const * metadata = item->get_metadata();
                                    generate_event(
                                        _event_status,
                                        "content_test: Open item %d, title: \"%S\", valid: %s, corrupt: %s, valid_metadata: %s, name: \"%S\".",
                                        index,
                                        globals->open_items_task.inputs[index].platform_handle.content_data.get()->szDisplayName,
                                        item->valid() ? "yes" : "no",
                                        item->corrupt() ? "yes" : "no",
                                        metadata != NULL ? "yes" : "no",
                                        metadata != NULL ? metadata->display.name : L"Unknown, invalid metadata");
                                }
                                test_pass_complete = true;
                            }
                            else
                            {
                                generate_event(_event_error, "content_test: Opening failed! Retrying.");
                                globals->substate = 0;
                            }
                        }
                        break;
                }
                break;

            case _closing:
                switch (globals->substate)
                {
                    case 0:
                    {
                        long handle_count = 0;
                        if (globals->open_items_task.get_results()->result_count > 0)
                        {
                            long opened_count = globals->open_items_task.get_results()->result_count;
                            for (long index = 0; index < opened_count; index++)
                            {
                                if (globals->open_items_task.get_results()->results[index].valid())
                                {
                                    globals->close_items_task.platform_handles[handle_count] =
                                        globals->enumerate_items_task.get_results()->results[index].platform_handle;
                                    handle_count++;
                                }
                            }
                        }
                        if (globals->create_item_task.get_result()->opened_content_item.valid())
                        {
                            globals->close_items_task.platform_handles[handle_count] =
                                globals->create_item_task.get_result()->platform_handle;
                            handle_count++;
                        }
                        if (handle_count > 0)
                        {
                            generate_event(_event_message, "content_test: Closing %d items.", handle_count);
                            for (long index = 0; index < handle_count; index++)
                            {
                                generate_event(
                                    _event_message,
                                    "content_test: Closing item %d, title: \"%S\".",
                                    index,
                                    globals->close_items_task.platform_handles[index].content_data.get()->szDisplayName);
                            }
                            globals->close_items_task.initialize(
                                globals->close_items_task.platform_handles.get_elements(),
                                handle_count);
                            if (content_submit_task(_controller_0, &globals->close_items_task))
                            {
                                globals->substate = 1;
                            }
                            else
                            {
                                generate_event(_event_error, "content_test: failed to kick off close items task.");
                            }
                        }
                        else
                        {
                            test_pass_complete = true;
                        }
                    }
                    break;

                    case 1:
                        if (globals->close_items_task.is_complete())
                        {
                            if (globals->close_items_task.is_complete_and_succeeded())
                            {
                                test_pass_complete = true;
                            }
                            else
                            {
                                generate_event(_event_error, "content_test: Closing failed! Retrying.");
                                globals->substate = 0;
                            }
                        }
                        break;
                }
                break;

            case _creating:
                switch (globals->substate)
                {
                    case 0:
                    {
                        s_content_item_mini_metadata_input mini_metadata;
                        {
                            c_static_wchar_string<128> display_name;
                            long maximum_size = 12 * 1024 * 1024;
                            c_static_wchar_string<16> gamertag;
                            mini_metadata.initialize_to_defaults();
                            mini_metadata.type = _content_item_type_map_variant;
                            mini_metadata.activity = static_cast<e_gui_game_mode>(3);
                            mini_metadata.game_engine_type = static_cast<e_game_engine_type>(2);
                            mini_metadata.bound_to_profile = true;
                            online_user_get_gamertag(_controller_0, &gamertag);
                            wchar_string_to_ascii_string(
                                gamertag.get_string(),
                                mini_metadata.author_gamertag.get_buffer(),
                                mini_metadata.author_gamertag.max_length(),
                                NULL);
                            display_name.print(L"Content_test.cpp line %d", 632);
                            globals->create_item_task.initialize(&mini_metadata, &display_name, maximum_size);
                            if (content_submit_task(_controller_0, &globals->create_item_task))
                            {
                                globals->substate = 1;
                            }
                            else
                            {
                                generate_event(_event_error, "content_test: failed to kick off creation of item.");
                            }
                        }
                    }
                    break;

                    case 1:
                        if (globals->create_item_task.is_complete())
                        {
                            if (globals->create_item_task.is_complete_and_succeeded())
                            {
                                c_content_create_item_task::s_result const * result = globals->create_item_task.get_result();
                                generate_event(_event_message, "content_test: Creation completed successfully.");
                                generate_event(
                                    _event_message,
                                    "content_test: Created item w/ title \"%S\".",
                                    result->platform_handle.content_data.get_const()->szDisplayName);
                                test_pass_complete = true;
                            }
                            else
                            {
                                generate_event(_event_error, "content_test: Creation failed! Retrying.");
                                globals->substate = 0;
                            }
                        }
                        break;
                }
                break;

            case _deleting:
                switch (globals->substate)
                {
                    case 0:
                    {
                        c_content_create_item_task::s_result const * result = globals->create_item_task.get_result();
                        generate_event(
                            _event_message,
                            "content_test: Deleting item, title: \"%S\".",
                            result->platform_handle.content_data.get_const()->szDisplayName);
                        globals->delete_item_task.initialize(&result->platform_handle);
                        if (content_submit_task(_controller_0, &globals->delete_item_task))
                        {
                            globals->substate = 1;
                        }
                        else
                        {
                            generate_event(_event_error, "content_test: failed to kick off deletion of item.");
                        }
                    }
                    break;

                    case 1:
                        if (globals->delete_item_task.is_complete())
                        {
                            if (globals->delete_item_task.is_complete_and_succeeded())
                            {
                                generate_event(_event_message, "content_test: Deletion completed successfully.");
                                test_pass_complete = true;
                            }
                            else
                            {
                                generate_event(_event_error, "content_test: Deletion failed! Retrying.");
                                globals->substate = 0;
                            }
                        }
                        break;
                }
                break;

            case _renaming:
                switch (globals->substate)
                {
                    case 0:
                    {
                        c_static_wchar_string<128> new_name;
                        c_content_create_item_task::s_result const * result = globals->create_item_task.get_result();
                        new_name.print(L"Content_test.cpp line %d", 737);
                        generate_event(
                            _event_message,
                            "content_test: Renaming item, old title: \"%S\", new title \"%S\".",
                            result->platform_handle.content_data.get_const()->szDisplayName,
                            new_name.get_string());
                        globals->rename_item_task.initialize(2000, &result->platform_handle, &new_name, NULL, 0, NONE);
                        if (globals->rename_item_task.submit(_controller_0))
                        {
                            globals->substate = 1;
                        }
                        else
                        {
                            generate_event(_event_error, "content_test: failed to kick off renaming of item.");
                        }
                    }
                    break;

                    case 1:
                        if (globals->rename_item_task.is_complete())
                        {
                            if (globals->rename_item_task.is_complete_and_succeeded())
                            {
                                generate_event(_event_message, "content_test: renaming completed successfully.");
                                test_pass_complete = true;
                            }
                            else
                            {
                                generate_event(_event_error, "content_test: renaming failed! Retrying.");
                                globals->substate = 0;
                            }
                        }
                        break;
                }
                break;

            case _deactivating:
            {
                bool deactivation_complete = false;
                c_content_task * deactivating_task = NULL;
                switch (globals->deactivating_state)
                {
                    case _enumerating:
                        deactivating_task = &globals->enumerate_items_task;
                        break;
                    case _opening:
                        deactivating_task = &globals->open_items_task;
                        break;
                    case _closing:
                        deactivating_task = &globals->close_items_task;
                        break;
                    case _creating:
                        deactivating_task = &globals->create_item_task;
                        break;
                    case _deleting:
                        deactivating_task = &globals->delete_item_task;
                        break;
                    case _renaming:
                        deactivating_task = &globals->rename_item_task;
                        break;
                    default:
                        halt_tag_debug_untracked_jul_11_2011(807, "unreachable");
                        break;
                }
                assert_tag_debug_untracked_jul_11_2011(811, deactivating_task);
                if (globals->deactivating_substate == 1)
                {
                    deactivation_complete = deactivating_task->is_complete();
                }
                else if (globals->deactivating_substate == 0)
                {
                    deactivation_complete = true;
                }
                else
                {
                    halt_tag_debug_untracked_jul_11_2011(825, "unreachable");
                }
                if (deactivation_complete)
                {
                    set_state(_inactive);
                }
            }
            break;

            default:
                halt_tag_debug_untracked_jul_11_2011(837, "unreachable");
                break;
        }
        if (test_pass_complete)
        {
            test_pass_proceed();
        }
    }
}

bool s_opened_content_item::corrupt(void) const
{
    return reinterpret_cast<c_flags_no_init<e_opened_content_item_flag, unsigned char, k_opened_content_item_flag_count> const *>(m_unknown_000 + 4)->test(_opened_content_item_corrupt_bit);
}

s_content_item_metadata const * s_opened_content_item::get_metadata(void) const
{
    s_content_item_metadata const * metadata = NULL;
    if (reinterpret_cast<c_flags_no_init<e_opened_content_item_flag, unsigned char, k_opened_content_item_flag_count> const *>(m_unknown_000 + 4)->test(_opened_content_item_valid_bit) &&
        reinterpret_cast<c_flags_no_init<e_opened_content_item_flag, unsigned char, k_opened_content_item_flag_count> const *>(m_unknown_000 + 4)->test(_opened_content_item_valid_metadata_bit))
    {
        metadata = reinterpret_cast<s_content_item_metadata const *>(m_unknown_000 + 8);
    }
    return metadata;
}

void content_test_set_active(long test_pass_count)
{
    if (test_pass_count > 0)
    {
        content_test_set_active_test_pass("standard", test_pass_count);
    }
    else
    {
        content_test_try_to_deactivate();
    }
}

void content_test_set_active_test_pass(char const * series_name, long test_pass_count)
{
    s_content_test_globals * globals = content_test_globals_get();
    long series_index = NONE;
    for (long index = 0; index < NUMBEROF(g_test_pass_series); index++)
    {
        if (strcmp(g_test_pass_series[index].name, series_name) == 0)
        {
            series_index = index;
            break;
        }
    }
    if (test_pass_count > 0)
    {
        if (series_index != NONE)
        {
            if (globals->state == _inactive)
            {
                content_test_reset();
                globals->requested_test_pass_count = test_pass_count - 1;
                globals->current_test_pass_series = series_index;
                globals->current_test_pass = 0;
                globals->current_test_pass_stage = 0;
                set_state(test_pass_get_current_state());
                generate_event(_event_critical, "content_test: Beginning test pass '%s'.", series_name);
            }
            else
            {
                generate_event(_event_error, "content_test: failed to activate, not inactive.");
            }
        }
        else
        {
            generate_event(_event_error, "content_test: couldn't find named series.");
            for (long index = 0; index < NUMBEROF(g_test_pass_series); index++)
            {
                generate_event(_event_error, "content_test: series choice: \"%s\".", g_test_pass_series[index].name);
            }
        }
    }
    else
    {
        content_test_try_to_deactivate();
    }
}

bool content_test_get_active(void)
{
    s_content_test_globals * globals = content_test_globals_get();
    return globals->state != _inactive && globals->state != _deactivating;
}

s_content_test_globals * content_test_globals_get(void)
{
    return &content_test_globals;
}

void content_test_reset(void)
{
    s_content_test_globals * globals = content_test_globals_get();
    memset(globals, 0, sizeof(*globals));
    set_state(_inactive);
    globals->deactivating_state = _inactive;
    globals->deactivating_substate = 0;
    globals->first_enumeration = false;
    globals->total_enumerated_items = 0;
    globals->current_test_pass_series = NONE;
    globals->current_test_pass = NONE;
    globals->current_test_pass_stage = NONE;
    new (&globals->enumerate_items_task) c_test_enumerate_items_task();
    new (&globals->open_items_task) c_test_open_items_task();
    new (&globals->close_items_task) c_test_close_items_task();
    new (&globals->create_item_task) c_content_create_item_task();
    new (&globals->delete_item_task) c_content_delete_item_task();
    new (&globals->rename_item_task) c_content_rename_item_task();
    globals->stop_watch.reset();
}

void content_test_try_to_deactivate(void)
{
    s_content_test_globals * globals = content_test_globals_get();
    if (globals->state != _deactivating && globals->state != _inactive)
    {
        globals->deactivating_state = globals->state;
        globals->deactivating_substate = globals->substate;
        set_state(_deactivating);
    }
    else
    {
        generate_event(_event_error, "content_test: failed to deactivate, either inactive or deactivating.");
    }
}

/* ---------- private code */

static void set_state(e_test_state new_state)
{
    s_content_test_globals * globals = content_test_globals_get();
    generate_event(_event_status, "content_test: %s->%s", test_state_names[globals->state], test_state_names[new_state]);
    globals->state = new_state;
    globals->substate = 0;
    switch (globals->state)
    {
        case _enumerating:
            globals->first_enumeration = true;
            globals->total_enumerated_items = 0;
            break;
    }
}

static void test_pass_proceed(void)
{
    s_content_test_globals * globals = content_test_globals_get();
    assert_tag_debug_untracked_jul_11_2011(985, VALID_INDEX(globals->current_test_pass_series, NUMBEROF(g_test_pass_series)));
    assert_tag_debug_untracked_jul_11_2011(989, VALID_INDEX( globals->current_test_pass, g_test_pass_series[globals->current_test_pass_series].test_pass_count));
    assert_tag_debug_untracked_jul_11_2011(993, VALID_INDEX( globals->current_test_pass_stage, NUMBEROF(g_test_pass_series[globals->current_test_pass_series].test_passes[globals->current_test_pass_stage].test_states)));
    assert_tag_debug_untracked_jul_11_2011(996, test_pass_get_current_state() != _inactive);
    globals->current_test_pass_stage++;
    if (test_pass_get_current_state() == _inactive)
    {
        long next_test_pass = globals->current_test_pass + 1;
        long old_requested_test_pass_count = globals->requested_test_pass_count;
        long old_current_test_pass_series = globals->current_test_pass_series;
        float elapsed_seconds = globals->stop_watch.total_elapsed_time_in_seconds();
        content_test_reset();
        globals->current_test_pass = next_test_pass;
        globals->requested_test_pass_count = old_requested_test_pass_count;
        globals->current_test_pass_series = old_current_test_pass_series;
        if (VALID_INDEX(globals->current_test_pass, g_test_pass_series[globals->current_test_pass_series].test_pass_count))
        {
            globals->current_test_pass_stage = 0;
        }
        else if (globals->requested_test_pass_count > 0)
        {
            generate_event(
                _event_critical,
                "content_test: Test pass complete, %d remaining. %f seconds elapsed",
                globals->requested_test_pass_count,
                elapsed_seconds);
            globals->current_test_pass = 0;
            globals->current_test_pass_stage = 0;
            globals->requested_test_pass_count--;
        }
        else
        {
            generate_event(
                _event_critical,
                "content_test: Requested test passes completed. %f seconds elapsed.",
                elapsed_seconds);
            globals->current_test_pass = NONE;
            set_state(_inactive);
        }
    }
    if (VALID_INDEX(globals->current_test_pass, g_test_pass_series[globals->current_test_pass_series].test_pass_count))
    {
        assert_tag_debug_untracked_jul_11_2011(1044, VALID_INDEX( globals->current_test_pass_stage, NUMBEROF(g_test_pass_series[globals->current_test_pass_series].test_passes[globals->current_test_pass_stage].test_states)));
        set_state(test_pass_get_current_state());
    }
}

static e_test_state test_pass_get_current_state(void)
{
    s_content_test_globals * globals = content_test_globals_get();
    return g_test_pass_series[globals->current_test_pass_series].test_passes[globals->current_test_pass].test_states[globals->current_test_pass_stage];
}

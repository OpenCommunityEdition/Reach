/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include "omaha\saved_games\saved_game_files.h"
#include "omaha\saved_games\saved_game_files_internal.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\threadlib\async\async.h"
#include "omaha\cseries\async_io_windows.h"
#include "omaha\cseries\async_xoverlapped_memory.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\content\user_interface_content_tasks.h"
#include "omaha\interface\user_interface_text_parser.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\main\game_preferences.h"
#include "omaha\main\levels.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\saved_games\content\content_task.h"
#include "omaha\saved_games\game_state.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\unicode.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\saved_game_files.cpp"

/* ---------- constants */

enum
{
    k_saved_game_file_text_parser_screen_index = 'save',
    k_campaign_save_content_size = 0x00C00000,
    k_saved_game_file_copy_buffer_initial_size = 0x10000,
    k_saved_game_file_copy_buffer_minimum_size = 0x1000,
    k_saved_game_file_metadata_read_buffer_size = sizeof(s_blf_chunk_start_of_file) + 2 * sizeof(s_blf_chunk_content_header),
};

/* ---------- definitions */

/* ---------- prototypes */

void saved_film_manager_initialize(void);
void saved_film_manager_initialize_for_new_map(void);
void saved_film_manager_dispose_from_old_map(void);
void saved_film_manager_dispose(void);
bool saved_film_manager_get_last_recorded_film(char * out_filename, long filename_size, s_content_item_metadata * out_metadata);

void set_saved_game_file_text_parser_input(
    s_saved_game_file_text_parser_input * text_parser_input,
    e_controller_index controller_index,
    wchar_t const * map_variant_name,
    wchar_t const * game_variant_name,
    wchar_t const * campaign_map_name,
    e_campaign_difficulty_level difficulty);

bool open_content_item_blocking(
    e_controller_index controller_index,
    s_content_item_platform_handle const * platform_handle,
    s_static_string<256> const * container_path,
    s_opened_content_item * out_opened_content_item);
bool close_content_item_blocking(
    e_controller_index controller_index,
    s_content_item_platform_handle const * platform_handle);
bool create_content_item_blocking(
    e_controller_index controller_index,
    s_content_item_mini_metadata const * mini_metadata,
    wchar_t const * display_name,
    unsigned int maximum_size,
    s_opened_content_item * out_opened_content_item);
bool flush_content_item_blocking(
    e_controller_index controller_index,
    s_content_item_platform_handle const * platform_handle);

bool saved_game_read_metadata_from_open_file_internal(
    s_file_reference * file,
    s_content_item_metadata * out_metadata);
bool saved_game_write_metadata_to_open_file_internal(
    s_file_reference * file,
    s_content_item_metadata const * metadata,
    bool synchronize_contents);
bool saved_game_synchronize_contents_from_metadata(
    s_file_reference * file,
    s_content_item_metadata const * metadata,
    e_content_item_type content_type);

bool saved_game_files_parse_map_variant_name(s_saved_game_file_text_parser_input const * input, wchar_t * buffer, long buffer_length);
bool saved_game_files_parse_game_variant_name(s_saved_game_file_text_parser_input const * input, wchar_t * buffer, long buffer_length);
bool saved_game_files_parse_campaign_map_name(s_saved_game_file_text_parser_input const * input, wchar_t * buffer, long buffer_length);
bool saved_game_files_parse_campaign_difficulty(s_saved_game_file_text_parser_input const * input, wchar_t * buffer, long buffer_length);

bool read_campaign_save_file_blocking(
    e_controller_index controller_index,
    char const * filename,
    unsigned int file_offset,
    void * buffer,
    unsigned int buffer_size);

/* ---------- globals */

long g_campaign_save_tracker_test_content_item_exists = -1;
static long g_content_item_unique_name_number_seeds[k_content_item_type_count];
static bool g_content_item_unique_name_number_seeds_dirty;
static c_typed_opaque_data<c_saved_game_files_globals, 9604, 4> g_saved_game_files_globals;

/* ---------- public code */

c_enumerate_campaign_save_task::c_enumerate_campaign_save_task(void)
{
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origins;
    c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types;
    origins.set(_content_origin_user_created, true);
    types.set(_content_item_type_campaign_save, true);
    initialize(origins, types, m_results_buffer, k_results_buffer_size);
}

c_enumerate_campaign_save_task::~c_enumerate_campaign_save_task(void)
{
    assert_tag_debug_untracked_jul_11_2011(189, is_complete() || !in_progress());
    dispose();
}

c_campaign_save_tracker::c_campaign_save_tracker(void) :
    m_state(_state_none),
    m_desired_state(_state_none),
    m_controller_index(k_no_controller),
    m_controller_state(_content_controller_state_none),
    m_content_item_platform_handle(),
    m_content_item_exists(false)
{
    memset(&m_player_identifier, 0, sizeof(m_player_identifier));
    memset(&m_content_item_platform_handle, 0, sizeof(m_content_item_platform_handle));
    switch_state(_state_start);
}

c_campaign_save_tracker::~c_campaign_save_tracker(void)
{
    switch_state(_state_none);
}

bool c_campaign_save_tracker::get_content_item_exists(void) const
{
    bool exists = m_content_item_exists;
    if (g_campaign_save_tracker_test_content_item_exists != NONE)
    {
        exists = static_cast<bool>(g_campaign_save_tracker_test_content_item_exists);
    }
    return exists;
}

void c_campaign_save_tracker::set_controller_index(e_controller_index controller_index)
{
    assert_tag_debug_untracked_jul_11_2011(315, controller_index == k_no_controller || VALID_CONTROLLER(controller_index));
    if (controller_index != m_controller_index)
    {
        m_controller_index = controller_index;
        m_desired_state = _state_start;
    }
}

bool c_campaign_save_tracker::get_content_item_platform_handle(s_content_item_platform_handle * out_platform_handle) const
{
    bool result = false;
    if (m_content_item_exists)
    {
        memcpy(out_platform_handle, &m_content_item_platform_handle, sizeof(s_content_item_platform_handle));
        result = true;
    }
    return result;
}

bool c_campaign_save_tracker::delete_content_item(void)
{
    bool result = false;
    if (m_state == _state_finish && m_content_item_exists)
    {
        assert_tag_debug_untracked_jul_11_2011(347, m_desired_state == _state_finish);
        m_content_item_exists = false;
        switch_state(_state_deletion);
        result = true;
    }
    g_campaign_save_tracker_test_content_item_exists = -1;
    return result;
}

void c_campaign_save_tracker::update(void)
{
    bool controller_valid = VALID_CONTROLLER(m_controller_index);
    s_player_identifier player_identifier;
    memset(&player_identifier, 0, sizeof(player_identifier));
    e_content_controller_state controller_state = _content_controller_state_none;
    bool player_changed = false;
    bool controller_state_changed = false;

    if (controller_valid)
    {
        c_controller_interface * controller = controller_get(m_controller_index);
        assert_tag_debug_untracked_jul_11_2011(377, controller->is_signed_in_to_machine());
        controller->get_player_identifier(&player_identifier);
        controller_state = content_get_controller_state(m_controller_index);
    }

    player_changed = memcmp(&player_identifier, &m_player_identifier, sizeof(s_player_identifier)) != 0;
    memcpy(&m_player_identifier, &player_identifier, sizeof(s_player_identifier));
    controller_state_changed = controller_state != m_controller_state;
    m_controller_state = controller_state;

    if (player_changed || controller_state_changed)
    {
        m_desired_state = _state_start;
    }

    switch (m_state)
    {
    case _state_start:
        update_start();
        break;
    case _state_enumeration:
        update_enumeration();
        break;
    case _state_deletion:
        update_deletion();
        break;
    case _state_finish:
        update_finish();
        break;
    }
}

void c_campaign_save_tracker::enter_deletion(void)
{
    c_content_delete_item_task * task = m_delete_task.get();
    new (task) c_content_delete_item_task();
    task->initialize(&m_content_item_platform_handle);
}

void c_campaign_save_tracker::exit_enumeration(void)
{
    c_enumerate_campaign_save_task * task = m_enumerate_task.get();
    task->block_until_complete();
    task->~c_enumerate_campaign_save_task();
}

void c_campaign_save_tracker::exit_deletion(void)
{
    c_content_delete_item_task * task = m_delete_task.get();
    task->block_until_complete();
    task->~c_content_delete_item_task();
}

void c_campaign_save_tracker::update_start(void)
{
    if (VALID_CONTROLLER(m_controller_index) && m_controller_state == _content_controller_state_ready)
    {
        assert_tag_debug_untracked_jul_11_2011(447, controller_get(m_controller_index)->is_signed_in_to_machine());
        switch_state(_state_enumeration);
    }
}

void c_campaign_save_tracker::update_enumeration(void)
{
    c_enumerate_campaign_save_task * task = m_enumerate_task.get();
    if (task->is_complete())
    {
        if (m_desired_state != m_state)
        {
            switch_state(m_desired_state);
        }
        else
        {
            if (task->is_complete_and_succeeded())
            {
                c_content_enumerate_items_task::s_results const * results = task->get_results();
                if (results->result_count != 0)
                {
                    generate_event(_event_message, "saved_game_files:campaign_save_tracker: successfully enumerated save");
                    memcpy(&m_content_item_platform_handle, results->results, sizeof(s_content_item_platform_handle));
                    m_content_item_exists = true;
                }
                else
                {
                    generate_event(_event_message, "saved_game_files:campaign_save_tracker: no item enumerated");
                }
            }
            else
            {
                generate_event(_event_error, "saved_game_files:campaign_save_tracker: failed to enumerate");
            }
            switch_state(_state_finish);
        }
    }
    else if (!task->in_progress())
    {
        if (m_desired_state != m_state)
        {
            switch_state(m_desired_state);
        }
        else if (!content_submit_task(m_controller_index, task))
        {
            generate_event(_event_error, "saved_game_files:campaign_save_tracker: failed to submit enumerate task");
        }
    }
}

void c_campaign_save_tracker::update_deletion(void)
{
    c_content_delete_item_task * task = m_delete_task.get();
    if (task->is_complete())
    {
        if (m_desired_state != m_state)
        {
            switch_state(m_desired_state);
        }
        else
        {
            if (task->is_complete_and_succeeded())
            {
                memset(&m_content_item_platform_handle, 0, sizeof(m_content_item_platform_handle));
            }
            else
            {
                generate_event(_event_error, "saved_game_files:campaign_save_tracker: failed to delete");
                m_content_item_exists = true;
            }
            switch_state(_state_finish);
        }
    }
    else if (!task->in_progress())
    {
        if (m_desired_state != m_state)
        {
            switch_state(m_desired_state);
        }
        else if (!content_submit_task(m_controller_index, task))
        {
            generate_event(_event_error, "saved_game_files:campaign_save_tracker: failed to submit delete task");
        }
    }
}

void c_campaign_save_tracker::update_finish(void)
{
    if (m_desired_state != m_state)
    {
        switch_state(m_desired_state);
    }
}

void c_campaign_save_tracker::switch_state(e_state new_state)
{
    switch (m_state)
    {
    case _state_enumeration:
        exit_enumeration();
        break;
    case _state_deletion:
        exit_deletion();
        break;
    }

    m_desired_state = new_state;
    m_state = new_state;

    switch (m_state)
    {
    case _state_start:
        m_content_item_exists = false;
        break;
    case _state_enumeration:
        enter_enumeration();
        break;
    case _state_deletion:
        enter_deletion();
        break;
    }
}

void c_campaign_save_tracker::enter_enumeration(void)
{
    new (m_enumerate_task.get()) c_enumerate_campaign_save_task();
}

c_saved_game_files_globals::c_saved_game_files_globals(void) :
    m_campaign_save_tracker(),
    m_map_variant_name_parser(L"<map_variant_name", &m_text_parser_input, reinterpret_cast<t_magic_string_game_tag_parser_callback>(saved_game_files_parse_map_variant_name)),
    m_game_variant_name_parser(L"<game_variant_name", &m_text_parser_input, reinterpret_cast<t_magic_string_game_tag_parser_callback>(saved_game_files_parse_game_variant_name)),
    m_campaign_map_name_parser(L"<campaign_map_name", &m_text_parser_input, reinterpret_cast<t_magic_string_game_tag_parser_callback>(saved_game_files_parse_campaign_map_name)),
    m_campaign_difficulty_parser(L"<difficulty", &m_text_parser_input, reinterpret_cast<t_magic_string_game_tag_parser_callback>(saved_game_files_parse_campaign_difficulty))
{
    set_saved_game_file_text_parser_input(&m_text_parser_input, k_no_controller, NULL, NULL, NULL, static_cast<e_campaign_difficulty_level>(-1));
}

c_saved_game_files_globals::~c_saved_game_files_globals(void)
{
}

void set_saved_game_file_text_parser_input(
    s_saved_game_file_text_parser_input * text_parser_input,
    e_controller_index controller_index,
    wchar_t const * map_variant_name,
    wchar_t const * game_variant_name,
    wchar_t const * campaign_map_name,
    e_campaign_difficulty_level difficulty)
{
    text_parser_input->controller_index = controller_index;
    text_parser_input->map_variant_name = map_variant_name;
    text_parser_input->game_variant_name = game_variant_name;
    text_parser_input->campaign_map_name = campaign_map_name;
    text_parser_input->difficulty = difficulty;
}

void c_saved_game_files_globals::register_text_parsers(s_saved_game_file_text_parser_input const * text_parser_input)
{
    assert_tag_debug_untracked_jul_11_2011(652, text_parser_input);
    memcpy(&m_text_parser_input, text_parser_input, sizeof(s_saved_game_file_text_parser_input));
    user_interface_text_parser_register(&m_map_variant_name_parser, k_saved_game_file_text_parser_screen_index);
    user_interface_text_parser_register(&m_game_variant_name_parser, k_saved_game_file_text_parser_screen_index);
    user_interface_text_parser_register(&m_campaign_map_name_parser, k_saved_game_file_text_parser_screen_index);
    user_interface_text_parser_register(&m_campaign_difficulty_parser, k_saved_game_file_text_parser_screen_index);
}

void c_saved_game_files_globals::unregister_text_parsers(void)
{
    user_interface_text_parser_unregister(&m_map_variant_name_parser, k_saved_game_file_text_parser_screen_index);
    user_interface_text_parser_unregister(&m_game_variant_name_parser, k_saved_game_file_text_parser_screen_index);
    user_interface_text_parser_unregister(&m_campaign_map_name_parser, k_saved_game_file_text_parser_screen_index);
    user_interface_text_parser_unregister(&m_campaign_difficulty_parser, k_saved_game_file_text_parser_screen_index);
}

void c_saved_game_files_globals::update(void)
{
    e_controller_index active_controller = k_no_controller;
    if (game_is_ui_shell())
    {
        long signed_in_count = 0;
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            if (controller_get(controller_index)->is_signed_in_to_machine())
            {
                active_controller = controller_index;
                signed_in_count++;
            }
        }
        if (signed_in_count != 1)
        {
            active_controller = k_no_controller;
        }
    }
    else if (game_is_campaign())
    {
        active_controller = m_campaign_save_tracker.get_controller_index();
        if (VALID_CONTROLLER(active_controller))
        {
            c_controller_interface * controller = controller_get(active_controller);
            if (!controller->is_signed_in_to_machine())
            {
                active_controller = k_no_controller;
            }
        }
    }

    m_campaign_save_tracker.set_controller_index(active_controller);
    m_campaign_save_tracker.update();
}

e_controller_index c_campaign_save_tracker::get_controller_index(void) const
{
    return m_controller_index;
}

void saved_game_files_initialize(void)
{
    g_saved_game_files_globals.construct();
    for (long content_type = 0; content_type < k_content_item_type_count; content_type++)
    {
        g_content_item_unique_name_number_seeds[content_type] = global_preferences_get_content_item_unique_name_number_seed(static_cast<e_content_item_type>(content_type));
    }
    saved_film_manager_initialize();
}

void saved_film_manager_initialize(void)
{
}

void saved_game_files_initialize_for_new_map(void)
{
    saved_film_manager_initialize_for_new_map();
}

void saved_film_manager_initialize_for_new_map(void)
{
}

void saved_game_files_dispose_from_old_map(void)
{
    saved_film_manager_dispose_from_old_map();
}

void saved_film_manager_dispose_from_old_map(void)
{
}

void saved_game_files_dispose(void)
{
    saved_film_manager_dispose();
    g_saved_game_files_globals.destruct();
}

void saved_film_manager_dispose(void)
{
}

void saved_game_files_update(void)
{
    if (g_content_item_unique_name_number_seeds_dirty)
    {
        for (long content_type = 0; content_type < k_content_item_type_count; content_type++)
        {
            global_preferences_set_content_item_unique_name_number_seed(static_cast<e_content_item_type>(content_type), g_content_item_unique_name_number_seeds[content_type]);
        }
        g_content_item_unique_name_number_seeds_dirty = false;
    }
    g_saved_game_files_globals.get()->update();
}

bool saved_game_files_open_content_item_blocking(
    e_controller_index controller_index,
    s_content_item_platform_handle const * platform_handle,
    s_static_string<256> const * container_path,
    s_opened_content_item * out_opened_content_item)
{
    return open_content_item_blocking(controller_index, platform_handle, container_path, out_opened_content_item);
}

bool saved_game_files_close_content_item_blocking(
    e_controller_index controller_index,
    s_content_item_platform_handle const * platform_handle)
{
    return close_content_item_blocking(controller_index, platform_handle);
}

bool saved_game_files_controller_campaign_save_enumeration_in_progress(e_controller_index controller_index)
{
    c_campaign_save_tracker * tracker = g_saved_game_files_globals.get()->get_campaign_save_tracker();
    e_controller_index tracked_controller = tracker->get_controller_index();
    return (controller_index == tracked_controller || controller_index == k_any_controller) && tracker->is_busy();
}

bool c_campaign_save_tracker::is_busy(void) const
{
    return m_state == _state_enumeration || m_desired_state != m_state;
}

c_campaign_save_tracker * c_saved_game_files_globals::get_campaign_save_tracker(void)
{
    return &m_campaign_save_tracker;
}

bool saved_game_files_controller_campaign_save_exists(e_controller_index controller_index)
{
    c_campaign_save_tracker * tracker = g_saved_game_files_globals.get()->get_campaign_save_tracker();
    e_controller_index tracked_controller = tracker->get_controller_index();
    return (controller_index == tracked_controller || controller_index == k_any_controller) && tracker->get_content_item_exists();
}

void saved_game_files_delete_campaign_save(e_controller_index controller_index)
{
    c_campaign_save_tracker * tracker = g_saved_game_files_globals.get()->get_campaign_save_tracker();
    e_controller_index tracked_controller = tracker->get_controller_index();
    if (controller_index == tracked_controller || controller_index == k_any_controller)
    {
        if (!tracker->delete_content_item())
        {
            generate_event(_event_message, "saved_game_files:delete_campaign_save: tracker currently busy; cannot delete");
        }
    }
}

bool saved_game_files_get_tracked_campaign_save_owner(e_controller_index * out_controller_index, s_player_identifier * out_player_identifier)
{
    c_campaign_save_tracker * tracker = g_saved_game_files_globals.get()->get_campaign_save_tracker();
    if (out_controller_index != NULL)
    {
        *out_controller_index = tracker->get_controller_index();
    }
    if (out_player_identifier != NULL)
    {
        *out_player_identifier = *tracker->get_player_identifier();
    }
    return tracker->get_content_item_exists();
}

s_player_identifier const * c_campaign_save_tracker::get_player_identifier(void) const
{
    return &m_player_identifier;
}

bool saved_game_files_read_saved_game_state_header_blocking(e_controller_index controller_index, void * buffer, unsigned int buffer_size)
{
    return read_campaign_save_file_blocking(controller_index, "gamestate.hdr", 0, buffer, buffer_size);
}

bool saved_game_files_read_saved_game_state_blocking(e_controller_index controller_index, void * buffer, long buffer_size)
{
    return read_campaign_save_file_blocking(controller_index, "mmiof.bmf", 0, buffer, buffer_size);
}

void saved_game_files_write_saved_game_state_blocking(
    s_game_state_header const * header,
    long header_size,
    void const * buffer,
    long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(913, header);
    assert_tag_debug_untracked_jul_11_2011(914, buffer);

    long signed_in_controller_count = 0;
    if (game_state_header_valid_for_saving(header))
    {
        c_campaign_save_tracker * tracker = g_saved_game_files_globals.get()->get_campaign_save_tracker();
        e_controller_index controller_index = tracker->get_controller_index();
        for (e_controller_index index = first_controller(); index != k_no_controller; index = next_controller(index))
        {
            c_controller_interface * controller = controller_get(index);
            if (controller->is_signed_in_to_machine())
            {
                signed_in_controller_count++;
            }
        }

        if (VALID_CONTROLLER(controller_index))
        {
            c_controller_interface * controller = controller_get(controller_index);
            assert_tag_debug_untracked_jul_11_2011(947, controller->is_signed_in_to_machine());
            s_player_identifier player_identifier;
            controller->get_player_identifier(&player_identifier);
            if (player_identifier_exists_in_game_header(&player_identifier, header))
            {
                s_content_item_platform_handle platform_handle;
                s_opened_content_item opened_content_item;
                bool success = false;

                if (tracker->get_content_item_platform_handle(&platform_handle))
                {
                    success = open_content_item_blocking(controller_index, &platform_handle, NULL, &opened_content_item);
                    if (!success)
                    {
                        generate_event(_event_error, "saved_game_files:write_saved_game_state_blocking: failed to open campaign save content item");
                    }
                }
                else
                {
                    c_static_string<16> gamertag;
                    s_content_item_mini_metadata mini_metadata;
                    gamertag.set_wchar(controller->get_display_name());
                    mini_metadata.initialize_to_defaults();
                    mini_metadata.type = _content_item_type_campaign_save;
                    mini_metadata.*(&s_content_item_mini_metadata::activity) = _gui_game_mode_campaign_lobby;
                    mini_metadata.*(&s_content_item_mini_metadata::game_engine_type) = static_cast<e_game_engine_type>(3);
                    mini_metadata.map_id = 0;
                    mini_metadata.bound_to_profile = true;
                    (mini_metadata.*(&s_content_item_mini_metadata::author_gamertag)).set(static_cast<char const *>(gamertag));
                    success = create_content_item_blocking(controller_index, &mini_metadata, controller->get_display_name(), k_campaign_save_content_size, &opened_content_item);
                    if (!success)
                    {
                        generate_event(_event_error, "saved_game_files:write_saved_game_state_blocking: failed to create campaign save content item");
                    }
                }

                if (success)
                {
                    unsigned long error_code = 0;
                    s_static_string<256> header_path;
                    s_file_reference hdr_file;
                    header_path.set("gamestate.hdr");
                    content_build_file_reference(&opened_content_item, &header_path, &hdr_file);

                    s_static_string<256> mmiof_filename;
                    s_file_reference mmiof_ref;
                    mmiof_filename.set("mmiof.bmf");
                    content_build_file_reference(&opened_content_item, &mmiof_filename, &mmiof_ref);

                    file_delete(&hdr_file);
                    file_delete(&mmiof_ref);
                    flush_content_item_blocking(controller_index, &opened_content_item.platform_handle);

                    if (file_create(&hdr_file) && file_open(&hdr_file, _permission_write_bit, &error_code))
                    {
                        success = file_write(&hdr_file, header_size, header);
                        file_close(&hdr_file);
                    }

                    if (success)
                    {
                        success = false;
                        if (file_create(&mmiof_ref) && file_open(&mmiof_ref, _permission_write_bit, &error_code))
                        {
                            success = file_write(&mmiof_ref, buffer_size, buffer);
                            file_close(&mmiof_ref);
                        }
                    }

                    if (success)
                    {
                        generate_event(_event_message, "saved_game_files:write_saved_game_state_blocking: wrote saved game state for controller %d", controller_index);
                    }

                    if (!close_content_item_blocking(controller_index, &opened_content_item.platform_handle))
                    {
                        generate_event(_event_error, "saved_game_files:write_saved_game_state_blocking: failed to close content item");
                    }

                    tracker->reset();
                }

                if (c_player_profile_interface * profile = controller->get_player_profile_interface_writable())
                {
                    unsigned __int64 current_time = time(NULL);
                    e_campaign_game_mode game_mode = signed_in_controller_count > 1 ? _campaign_game_mode_coop : _campaign_game_mode_solo;
                    profile->set_last_campaign_played_time(game_mode, current_time, true);
                }
            }
        }
    }
    else
    {
        generate_event(_event_message, "saved_game_files:write_saved_game_state_blocking: game state header is not valid for saving; skipping");
    }
}

void c_campaign_save_tracker::reset(void)
{
    m_desired_state = _state_start;
}

s_content_item_metadata const * saved_game_files_find_metadata_in_buffer(
    s_blffile_saved_game_file const * buffer,
    unsigned int buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(1087, buffer);
    assert_tag_debug_untracked_jul_11_2011(1088, buffer_size);

    char const * position = reinterpret_cast<char const *>(buffer);
    long remaining_size = buffer_size;
    bool byte_swapped = false;
    long start_size = 0;
    s_content_item_metadata const * blf_metadata = NULL;

    if (network_blf_verify_start_of_file(position, remaining_size, &byte_swapped, &start_size))
    {
        char const * chunk_data = NULL;
        long chunk_data_size = 0;
        bool eof_found = false;
        position += start_size;
        remaining_size -= start_size;

        if (byte_swapped)
        {
            generate_event(_event_critical, "saved_game_files:find_metadata_in_buffer: byte swapping BLFs not supported");
        }
        else if (network_blf_read_for_known_chunk(
                     position,
                     remaining_size,
                     byte_swapped,
                     s_blf_chunk_content_header::k_chunk_type,
                     s_blf_chunk_content_header::k_version_major,
                     &start_size,
                     &chunk_data,
                     &chunk_data_size,
                     NULL,
                     &eof_found)
                 && chunk_data != NULL)
        {
            s_blf_chunk_content_header const * content_header = reinterpret_cast<s_blf_chunk_content_header const *>(chunk_data - sizeof(s_blf_header));
            blf_metadata = &content_header->metadata;
        }
        else
        {
            generate_event(_event_warning, "saved_game_files:find_metadata_in_buffer: failed to find content header chunk");
        }
    }
    else
    {
        generate_event(_event_warning, "saved_game_files:find_metadata_in_buffer: failed to verify BLF");
    }

    return blf_metadata;
}

bool saved_game_files_read_metadata_from_buffer(
    s_blffile_saved_game_file const * buffer,
    unsigned int buffer_size,
    s_content_item_metadata * out_metadata)
{
    assert_tag_debug_untracked_jul_11_2011(1136, buffer);
    assert_tag_debug_untracked_jul_11_2011(1137, buffer_size);
    assert_tag_debug_untracked_jul_11_2011(1138, out_metadata);

    s_content_item_metadata const * metadata = saved_game_files_find_metadata_in_buffer(buffer, buffer_size);
    bool result = false;
    if (metadata != NULL && content_item_metadata_valid(metadata))
    {
        *out_metadata = *metadata;
        result = true;
    }
    else
    {
        generate_event(_event_warning, "saved_game_files:read_metadata_from_buffer: metadata is not valid");
    }
    return result;
}

void * saved_game_files_copy_buffer_alloc(unsigned int * out_buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(1160, out_buffer_size);

    unsigned int allocation_size = k_saved_game_file_copy_buffer_initial_size;
    void * copy_buffer = overlapped_malloc_tracked(allocation_size, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1166);
    while (copy_buffer == NULL && allocation_size >= k_saved_game_file_copy_buffer_minimum_size)
    {
        allocation_size >>= 1;
        copy_buffer = overlapped_malloc_tracked(allocation_size, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1173);
    }

    *out_buffer_size = copy_buffer != NULL ? allocation_size : 0;
    return copy_buffer;
}

void saved_game_files_copy_buffer_free(void * buffer)
{
    if (buffer != NULL)
    {
        overlapped_free(buffer);
    }
}

char const * saved_game_files_get_extension_for_type(e_content_item_type content_type, bool exclude_dot)
{
    char const * extension;
    switch (content_type)
    {
    case _content_item_type_campaign_save:
        extension = ".bmf";
        break;
    case _content_item_type_screenshot:
        extension = ".shot";
        break;
    case _content_item_type_film:
        extension = ".film";
        break;
    case _content_item_type_film_clip:
        extension = ".clip";
        break;
    case _content_item_type_map_variant:
        extension = ".map";
        break;
    case _content_item_type_game_variant:
        extension = ".game";
        break;
    default:
        extension = NULL;
        break;
    }

    if (extension != NULL && exclude_dot)
    {
        extension++;
    }

    return extension;
}

bool saved_game_read_metadata_from_file_blocking(s_file_reference * file, s_content_item_metadata * out_metadata)
{
    bool succeeded = false;
    assert_tag_debug_untracked_jul_11_2011(1234, file!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1235, out_metadata!=NULL);

    unsigned long error_code;
    if (file_open(file, _permission_read_bit, &error_code))
    {
        succeeded = saved_game_read_metadata_from_open_file_internal(file, out_metadata) && content_item_metadata_valid(out_metadata);
        file_close(file);
    }
    else
    {
        generate_event(_event_warning, "saved_games: failed to open file for metadata retrieval");
    }

    return succeeded;
}

bool saved_game_write_metadata_to_file_blocking(
    s_file_reference * file,
    s_content_item_metadata const * metadata,
    bool synchronize_contents)
{
    bool succeeded = false;
    assert_tag_debug_untracked_jul_11_2011(1261, file!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1262, metadata!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1263, content_item_metadata_valid(metadata));

    unsigned long error_code;
    if (file_open(file, _permission_read_bit | _permission_write_bit, &error_code))
    {
        succeeded = saved_game_write_metadata_to_open_file_internal(file, metadata, synchronize_contents);
        file_close(file);
    }

    return succeeded;
}

void hs_saved_game_files_delete_saved_game_state_test(e_controller_index controller_index)
{
    saved_game_files_delete_campaign_save(controller_index);
}

s_async_task_id saved_game_files_save_last_film_to_debugging_hard_drive(
    e_controller_index controller_index,
    void * copy_buffer,
    unsigned long copy_buffer_size,
    c_synchronized_int32 * success,
    c_async_completion_flag * done)
{
    assert_tag_debug_untracked_jul_11_2011(1294, VALID_CONTROLLER(controller_index));
    assert_tag_debug_untracked_jul_11_2011(1295, copy_buffer!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1296, copy_buffer_size!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1297, success!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1298, done!=NULL);

    char last_film_path[256];
    s_async_task_id task_id = k_invalid_async_task_id;
    success->set(0);
    done->set(0);

    if (saved_film_manager_get_last_recorded_film(last_film_path, sizeof(last_film_path), NULL))
    {
        c_debug_output_path debug_path;
        char target_path[256];
        char base_filename[256];
        s_file_reference temp_file;

        _snprintf(target_path, sizeof(target_path), "%s%s", debug_path.get_root(), "saved_films\\");
        csstrnzcat(
            target_path,
            file_reference_get_filename(
                file_reference_create_from_path(&temp_file, last_film_path, false),
                base_filename,
                sizeof(base_filename)),
            sizeof(target_path));

        task_id = async_copy_file_from_existing_file(
            last_film_path,
            target_path,
            copy_buffer,
            copy_buffer_size,
            4,
            6,
            success,
            done);
    }
    else
    {
        generate_event(_event_warning, "saved_games: failed to get most recent saved film file");
    }

    return task_id;
}

bool saved_film_manager_get_last_recorded_film(char * out_filename, long filename_size, s_content_item_metadata * out_metadata)
{
    return false;
}

void saved_game_files_delete_last_film(void)
{
    char last_film_filename[256];
    if (saved_film_manager_get_last_recorded_film(last_film_filename, sizeof(last_film_filename), NULL))
    {
        s_file_reference file;
        if (file_delete(file_reference_create_from_path(&file, last_film_filename, false)))
        {
            generate_event(_event_message, "saved_games: last saved film file '%s' successfully removed", last_film_filename);
        }
        else
        {
            generate_event(_event_warning, "saved_games: failed to remove last saved film '%s'", last_film_filename);
        }
    }
}

bool saved_game_files_enumeration_in_progress(void)
{
    return levels_enumeration_in_progress();
}

bool saved_game_files_get_default_map_variant_save_name(
    e_controller_index controller_index,
    wchar_t const * map_variant_name,
    wchar_t * buffer,
    long buffer_size)
{
    s_saved_game_file_text_parser_input input;
    set_saved_game_file_text_parser_input(&input, controller_index, map_variant_name, NULL, NULL, static_cast<e_campaign_difficulty_level>(-1));
    bool result;
    {
        c_saved_game_files_scoped_text_parsers scoped_parsers(&input);
        result = user_interface_global_string_get_and_parse_xml(controller_index, k_saved_game_file_text_parser_screen_index, 0x00180000, buffer, buffer_size);
    }
    return result;
}

c_saved_game_files_scoped_text_parsers::c_saved_game_files_scoped_text_parsers(s_saved_game_file_text_parser_input const * text_parser_input)
{
    assert_tag_debug_untracked_jul_11_2011(729, text_parser_input);
    g_saved_game_files_globals.get()->register_text_parsers(text_parser_input);
}

c_saved_game_files_scoped_text_parsers::~c_saved_game_files_scoped_text_parsers(void)
{
    g_saved_game_files_globals.get()->unregister_text_parsers();
}

bool saved_game_files_get_default_map_variant_save_description(
    e_controller_index controller_index,
    wchar_t const * map_variant_name,
    wchar_t * buffer,
    long buffer_size)
{
    s_saved_game_file_text_parser_input input;
    set_saved_game_file_text_parser_input(&input, controller_index, map_variant_name, NULL, NULL, static_cast<e_campaign_difficulty_level>(-1));
    bool result;
    {
        c_saved_game_files_scoped_text_parsers scoped_parsers(&input);
        result = user_interface_global_string_get_and_parse_xml(controller_index, k_saved_game_file_text_parser_screen_index, 0x00180001, buffer, buffer_size);
    }
    return result;
}

bool saved_game_files_get_default_game_variant_save_name(
    e_controller_index controller_index,
    e_game_engine_type game_engine_type,
    wchar_t const * game_variant_name,
    wchar_t * buffer,
    long buffer_size)
{
    s_saved_game_file_text_parser_input input;
    set_saved_game_file_text_parser_input(&input, controller_index, NULL, game_variant_name, NULL, static_cast<e_campaign_difficulty_level>(-1));
    bool result;
    {
        c_saved_game_files_scoped_text_parsers scoped_parsers(&input);
        result = user_interface_global_string_get_and_parse_xml(controller_index, k_saved_game_file_text_parser_screen_index, 0x00180002, buffer, buffer_size);
    }
    return result;
}

bool saved_game_files_get_default_game_variant_save_description(
    e_controller_index controller_index,
    e_game_engine_type game_engine_type,
    wchar_t const * game_variant_name,
    wchar_t * buffer,
    long buffer_size)
{
    s_saved_game_file_text_parser_input input;
    set_saved_game_file_text_parser_input(&input, controller_index, NULL, game_variant_name, NULL, static_cast<e_campaign_difficulty_level>(-1));
    bool result;
    {
        c_saved_game_files_scoped_text_parsers scoped_parsers(&input);
        result = user_interface_global_string_get_and_parse_xml(controller_index, k_saved_game_file_text_parser_screen_index, 0x00180003, buffer, buffer_size);
    }
    return result;
}

bool saved_game_files_get_default_screenshot_save_name(
    e_controller_index controller_index,
    e_game_mode game_mode,
    e_gui_game_mode gui_game_mode,
    wchar_t const * map_name,
    wchar_t const * variant_name,
    e_campaign_difficulty_level difficulty,
    wchar_t * buffer,
    long buffer_size)
{
    s_saved_game_file_text_parser_input input;
    set_saved_game_file_text_parser_input(&input, controller_index, map_name, variant_name, map_name, difficulty);
    bool result = false;
    long string_id;
    {
        c_saved_game_files_scoped_text_parsers scoped_parsers(&input);
        string_id = 0;

        if (game_mode == _game_mode_campaign)
        {
            string_id = 0x00180008;
        }
        else if (game_mode == _game_mode_survival)
        {
            string_id = 0x0018000A;
        }
        else if (game_mode == _game_mode_multiplayer)
        {
            if (gui_game_mode == _gui_game_mode_multiplayer)
            {
                string_id = 0x00180006;
            }
            else if (gui_game_mode == _gui_game_mode_theater)
            {
                string_id = 0x0018000C;
            }
            else
            {
                string_id = 0x00180004;
            }
        }

        result = user_interface_global_string_get_and_parse_xml(controller_index, k_saved_game_file_text_parser_screen_index, string_id, buffer, buffer_size);
    }
    return result;
}

bool saved_game_files_get_default_screenshot_save_description(
    e_controller_index controller_index,
    e_game_mode game_mode,
    e_gui_game_mode gui_game_mode,
    wchar_t const * map_name,
    wchar_t const * variant_name,
    e_campaign_difficulty_level difficulty,
    wchar_t * buffer,
    long buffer_size)
{
    s_saved_game_file_text_parser_input input;
    set_saved_game_file_text_parser_input(&input, controller_index, map_name, variant_name, map_name, difficulty);
    bool result = false;
    long string_id;
    {
        c_saved_game_files_scoped_text_parsers scoped_parsers(&input);
        string_id = 0;

        if (game_mode == _game_mode_campaign)
        {
            string_id = 0x00180009;
        }
        else if (game_mode == _game_mode_survival)
        {
            string_id = 0x0018000B;
        }
        else if (game_mode == _game_mode_multiplayer)
        {
            if (gui_game_mode == _gui_game_mode_multiplayer)
            {
                string_id = 0x00180007;
            }
            else if (gui_game_mode == _gui_game_mode_theater)
            {
                string_id = 0x0018000D;
            }
            else
            {
                string_id = 0x00180005;
            }
        }

        result = user_interface_global_string_get_and_parse_xml(controller_index, k_saved_game_file_text_parser_screen_index, string_id, buffer, buffer_size);
    }
    return result;
}

bool saved_game_files_get_default_film_save_name(
    e_controller_index controller_index,
    e_game_mode game_mode,
    e_gui_game_mode gui_game_mode,
    wchar_t const * map_name,
    wchar_t const * variant_name,
    wchar_t * buffer,
    long buffer_size)
{
    if (!VALID_CONTROLLER(controller_index))
    {
        controller_index = first_controller();
    }

    s_saved_game_file_text_parser_input input;
    set_saved_game_file_text_parser_input(&input, controller_index, map_name, variant_name, map_name, static_cast<e_campaign_difficulty_level>(0));
    bool result = false;
    long string_id;
    {
        c_saved_game_files_scoped_text_parsers scoped_parsers(&input);
        string_id = 0;

        if (game_mode == _game_mode_campaign)
        {
            string_id = 0x00180012;
        }
        else if (game_mode == _game_mode_survival)
        {
            string_id = 0x00180013;
        }
        else if (game_mode == _game_mode_multiplayer)
        {
            if (gui_game_mode == _gui_game_mode_multiplayer)
            {
                string_id = 0x00180010;
            }
            else if (gui_game_mode == _gui_game_mode_theater)
            {
                string_id = 0x00180016;
            }
            else
            {
                string_id = 0x0018000E;
            }
        }

        result = user_interface_global_string_get_and_parse_xml(controller_index, k_saved_game_file_text_parser_screen_index, string_id, buffer, buffer_size);
    }
    return result;
}

bool saved_game_files_get_default_film_save_description(
    e_controller_index controller_index,
    e_game_mode game_mode,
    e_gui_game_mode gui_game_mode,
    wchar_t const * map_name,
    wchar_t const * variant_name,
    e_campaign_difficulty_level difficulty,
    wchar_t * buffer,
    long buffer_size)
{
    if (!VALID_CONTROLLER(controller_index))
    {
        controller_index = first_controller();
    }

    s_saved_game_file_text_parser_input input;
    set_saved_game_file_text_parser_input(&input, controller_index, map_name, variant_name, map_name, difficulty);
    bool result = false;
    long string_id;
    {
        c_saved_game_files_scoped_text_parsers scoped_parsers(&input);
        string_id = 0;

        if (game_mode == _game_mode_campaign)
        {
            string_id = 0x00180014;
        }
        else if (game_mode == _game_mode_survival)
        {
            string_id = 0x00180015;
        }
        else if (game_mode == _game_mode_multiplayer)
        {
            if (gui_game_mode == _gui_game_mode_multiplayer)
            {
                string_id = 0x00180011;
            }
            else if (gui_game_mode == _gui_game_mode_theater)
            {
                string_id = 0x00180017;
            }
            else
            {
                string_id = 0x0018000F;
            }
        }

        result = user_interface_global_string_get_and_parse_xml(controller_index, k_saved_game_file_text_parser_screen_index, string_id, buffer, buffer_size);
    }
    return result;
}

char const * saved_game_files_get_filename_for_type(e_content_item_type content_type)
{
    char const * filenames[k_content_item_type_count] =
    {
        NULL,
        "mmiof.bmf",
        "screen.shot",
        "feature.film",
        "snippet.clip",
        "sandbox.map",
        "variant",
        NULL,
    };

    return VALID_INDEX(content_type, k_content_item_type_count) ? filenames[content_type] : "<unknown>";
}

bool open_content_item_blocking(
    e_controller_index controller_index,
    s_content_item_platform_handle const * platform_handle,
    s_static_string<256> const * container_path,
    s_opened_content_item * out_opened_content_item)
{
    assert_tag_debug_untracked_jul_11_2011(1754, VALID_CONTROLLER(controller_index));
    assert_tag_debug_untracked_jul_11_2011(1755, platform_handle);
    assert_tag_debug_untracked_jul_11_2011(1756, out_opened_content_item);

    bool result = false;
    c_ui_content_open_item_task task(platform_handle, container_path);
    if (content_submit_task(controller_index, &task))
    {
        task.block_until_complete();
        if (task.is_complete_and_succeeded())
        {
            task.get_opened_item(out_opened_content_item);
            result = out_opened_content_item->m_flags.test(s_opened_content_item::_opened_content_item_valid_bit);
        }
    }

    return result;
}

void c_ui_content_open_item_task::get_opened_item(s_opened_content_item * out_opened_content_item) const
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h"
    assert_tag_debug_untracked_jul_11_2011(208, out_opened_content_item);
    assert_tag_debug_untracked_jul_11_2011(209, is_complete_and_succeeded());
    c_content_open_items_task::s_results const * results = get_results();
    assert_tag_debug_untracked_jul_11_2011(213, results->result_count);
    *out_opened_content_item = *results->results;
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
}

bool close_content_item_blocking(
    e_controller_index controller_index,
    s_content_item_platform_handle const * platform_handle)
{
    assert_tag_debug_untracked_jul_11_2011(1780, VALID_CONTROLLER(controller_index));
    assert_tag_debug_untracked_jul_11_2011(1781, platform_handle);

    bool result = false;
    c_content_close_items_task task;
    task.initialize(platform_handle, 1);
    if (content_submit_task(controller_index, &task))
    {
        task.block_until_complete();
        result = task.is_complete_and_succeeded();
    }

    return result;
}

bool create_content_item_blocking(
    e_controller_index controller_index,
    s_content_item_mini_metadata const * mini_metadata,
    wchar_t const * display_name,
    unsigned int maximum_size,
    s_opened_content_item * out_opened_content_item)
{
    assert_tag_debug_untracked_jul_11_2011(1827, VALID_CONTROLLER(controller_index));
    assert_tag_debug_untracked_jul_11_2011(1828, mini_metadata);
    assert_tag_debug_untracked_jul_11_2011(1829, display_name);
    assert_tag_debug_untracked_jul_11_2011(1830, out_opened_content_item);

    bool result = false;
    c_static_wchar_string<128> display_name_str;
    display_name_str.set(display_name);
    c_ui_content_create_item_task task(mini_metadata, &display_name_str, maximum_size);
    if (content_submit_task(controller_index, &task))
    {
        task.block_until_complete();
        if (task.is_complete_and_succeeded())
        {
            task.get_opened_item(out_opened_content_item);
            result = out_opened_content_item->m_flags.test(s_opened_content_item::_opened_content_item_valid_bit);
        }
    }

    return result;
}

void c_ui_content_create_item_task::get_opened_item(s_opened_content_item * out_opened_content_item) const
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_tasks.h"
    assert_tag_debug_untracked_jul_11_2011(156, out_opened_content_item);
    assert_tag_debug_untracked_jul_11_2011(157, is_complete_and_succeeded());
    memcpy(out_opened_content_item, &get_result()->opened_content_item, sizeof(s_opened_content_item));
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
}

bool flush_content_item_blocking(
    e_controller_index controller_index,
    s_content_item_platform_handle const * platform_handle)
{
    assert_tag_debug_untracked_jul_11_2011(1857, VALID_CONTROLLER(controller_index));
    assert_tag_debug_untracked_jul_11_2011(1858, platform_handle);

    bool result = false;
    c_content_flush_items_task task;
    task.initialize(platform_handle, 1);
    if (content_submit_task(controller_index, &task))
    {
        task.block_until_complete();
        result = task.is_complete_and_succeeded();
    }

    return result;
}

bool saved_game_read_metadata_from_open_file_internal(
    s_file_reference * file,
    s_content_item_metadata * out_metadata)
{
    bool result = false;
    unsigned char read_buffer[k_saved_game_file_metadata_read_buffer_size];

    if (file_set_position(file, 0, false) && file_read(file, sizeof(read_buffer), false, read_buffer))
    {
        char const * blf_ptr = reinterpret_cast<char const *>(read_buffer);
        bool byte_swapped;
        long header_bytes = 0;

        if (network_blf_verify_start_of_file(blf_ptr, sizeof(read_buffer) - static_cast<long>(blf_ptr - reinterpret_cast<char const *>(read_buffer)), &byte_swapped, &header_bytes))
        {
            char const * chunk_data = NULL;
            blf_ptr += header_bytes;

            if (network_blf_read_for_known_chunk(
                    blf_ptr,
                    sizeof(read_buffer) - static_cast<long>(blf_ptr - reinterpret_cast<char const *>(read_buffer)),
                    byte_swapped,
                    s_blf_chunk_content_header::k_chunk_type,
                    s_blf_chunk_content_header::k_version_major,
                    &header_bytes,
                    &chunk_data,
                    NULL,
                    NULL,
                    NULL)
                && chunk_data != NULL)
            {
                if (byte_swapped)
                {
                    generate_event(_event_critical, "saved_games: doesn't support byte swapping BLF files");
                }
                else
                {
                    s_content_item_metadata const * metadata = &reinterpret_cast<s_blf_chunk_content_header const *>(chunk_data - sizeof(s_blf_header))->metadata;
                    memcpy(out_metadata, metadata, sizeof(s_content_item_metadata));
                    result = content_item_metadata_valid(out_metadata);
                }
            }
            else
            {
                generate_event(_event_warning, "saved_games: failed to find blf chunk content header");
            }
        }
        else
        {
            generate_event(_event_warning, "saved_games: failed to verify start of blf file");
        }
    }
    else
    {
        generate_event(_event_warning, "saved_games: failed to read s_blffile_saved_game_file");
    }

    return result;
}

bool saved_game_write_metadata_to_open_file_internal(
    s_file_reference * file,
    s_content_item_metadata const * metadata,
    bool synchronize_contents)
{
    bool result = false;
    unsigned char read_buffer[k_saved_game_file_metadata_read_buffer_size];

    if (content_item_metadata_valid(metadata))
    {
        if (file_set_position(file, 0, false) && file_read(file, sizeof(read_buffer), false, read_buffer))
        {
            char const * blf_ptr = reinterpret_cast<char const *>(read_buffer);
            bool byte_swapped;
            long header_bytes = 0;

            if (network_blf_verify_start_of_file(blf_ptr, sizeof(read_buffer) - static_cast<long>(blf_ptr - reinterpret_cast<char const *>(read_buffer)), &byte_swapped, &header_bytes))
            {
                char const * chunk_data = NULL;
                blf_ptr += header_bytes;

                if (network_blf_read_for_known_chunk(
                        blf_ptr,
                        sizeof(read_buffer) - static_cast<long>(blf_ptr - reinterpret_cast<char const *>(read_buffer)),
                        byte_swapped,
                        s_blf_chunk_content_header::k_chunk_type,
                        s_blf_chunk_content_header::k_version_major,
                        &header_bytes,
                        &chunk_data,
                        NULL,
                        NULL,
                        NULL)
                    && chunk_data != NULL)
                {
                    if (byte_swapped)
                    {
                        generate_event(_event_critical, "saved_games: doesn't support byte swapping BLF files");
                    }
                    else
                    {
                        s_content_item_metadata * chunk_metadata = const_cast<s_content_item_metadata *>(&reinterpret_cast<s_blf_chunk_content_header const *>(chunk_data - sizeof(s_blf_header))->metadata);
                        memcpy(chunk_metadata, metadata, sizeof(s_content_item_metadata));

                        if (file_set_position(file, 0, false) && file_write(file, sizeof(read_buffer), read_buffer))
                        {
                            result = true;
                            if (synchronize_contents)
                            {
                                result = saved_game_synchronize_contents_from_metadata(file, metadata, metadata->general.type);
                            }
                        }
                        else
                        {
                            generate_event(_event_warning, "saved_games: failed to write s_blffile_saved_game_file");
                        }
                    }
                }
                else
                {
                    generate_event(_event_warning, "saved_games: failed to find blf chunk content header");
                }
            }
            else
            {
                generate_event(_event_warning, "saved_games: failed to verify start of blf file");
            }
        }
        else
        {
            generate_event(_event_warning, "saved_games: failed to read s_blffile_saved_game_file");
        }
    }
    else
    {
        generate_event(_event_warning, "saved_games: metadata is invalid");
    }

    return result;
}

bool saved_game_synchronize_contents_from_metadata(
    s_file_reference * file,
    s_content_item_metadata const * metadata,
    e_content_item_type content_type)
{
    vassert_tag_debug_untracked_jul_11_2011(2010, 0, "unreachable");
    return false;
}

bool saved_game_files_parse_map_variant_name(s_saved_game_file_text_parser_input const * input, wchar_t * buffer, long buffer_length)
{
    if (input->map_variant_name != NULL)
    {
        ustrnzcpy(buffer, input->map_variant_name, buffer_length);
    }
    else
    {
        buffer[0] = 0;
    }
    return true;
}

bool saved_game_files_parse_game_variant_name(s_saved_game_file_text_parser_input const * input, wchar_t * buffer, long buffer_length)
{
    if (input->game_variant_name != NULL)
    {
        ustrnzcpy(buffer, input->game_variant_name, buffer_length);
    }
    else
    {
        buffer[0] = 0;
    }
    return true;
}

bool saved_game_files_parse_campaign_map_name(s_saved_game_file_text_parser_input const * input, wchar_t * buffer, long buffer_length)
{
    if (input->campaign_map_name != NULL)
    {
        ustrnzcpy(buffer, input->campaign_map_name, buffer_length);
    }
    else
    {
        buffer[0] = 0;
    }
    return true;
}

bool saved_game_files_parse_campaign_difficulty(s_saved_game_file_text_parser_input const * input, wchar_t * buffer, long buffer_length)
{
    long id;
    switch (input->difficulty)
    {
    case _campaign_difficulty_level_easy:
        id = 341;
        break;
    case _campaign_difficulty_level_normal:
        id = 222;
        break;
    case _campaign_difficulty_level_hard:
        id = 342;
        break;
    case _campaign_difficulty_level_impossible:
        id = 343;
        break;
    default:
        id = 0;
        break;
    }

    bool result = user_interface_global_string_get_and_parse_xml(
        input->controller_index,
        k_saved_game_file_text_parser_screen_index,
        id,
        buffer,
        buffer_length);
    return result;
}

bool read_campaign_save_file_blocking(
    e_controller_index controller_index,
    char const * filename,
    unsigned int file_offset,
    void * buffer,
    unsigned int buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(2100, filename);
    assert_tag_debug_untracked_jul_11_2011(2101, buffer);
    assert_tag_debug_untracked_jul_11_2011(2102, buffer_size);

    c_campaign_save_tracker * tracker = g_saved_game_files_globals.get()->get_campaign_save_tracker();
    bool succeeded = false;
    if (controller_index == tracker->get_controller_index() && VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        assert_tag_debug_untracked_jul_11_2011(2112, controller->is_signed_in_to_machine());
        s_content_item_platform_handle platform_handle;
        s_opened_content_item opened_content_item;

        if (tracker->get_content_item_platform_handle(&platform_handle))
        {
            succeeded = open_content_item_blocking(controller_index, &platform_handle, NULL, &opened_content_item);
            if (!succeeded)
            {
                generate_event(_event_error, "saved_game_files:read_campaign_save_file_blocking: failed to open campaign save content item");
            }
        }

        if (succeeded)
        {
            s_static_string<256> filename_str;
            s_file_reference file;
            unsigned long error_code = 0;
            filename_str.set(filename);
            content_build_file_reference(&opened_content_item, &filename_str, &file);

            if (file_open(&file, _permission_read_bit, &error_code))
            {
                if (file_set_position(&file, file_offset, false))
                {
                    if (!file_read(&file, buffer_size, false, buffer))
                    {
                        generate_event(_event_error, "saved_game_files:read_campaign_save_file_blocking: failed to read from game state file (%s)", filename);
                    }
                }
                file_close(&file);
            }
            else
            {
                succeeded = false;
                generate_event(_event_error, "saved_game_files:read_campaign_save_file_blocking: failed to open game state file (%s)", filename);
            }

            if (!close_content_item_blocking(controller_index, &opened_content_item.platform_handle))
            {
                generate_event(_event_error, "saved_game_files:read_campaign_save_file_blocking: failed to close campaign save content item");
            }

            if (!succeeded)
            {
                tracker->delete_content_item();
            }
        }
    }

    return succeeded;
}

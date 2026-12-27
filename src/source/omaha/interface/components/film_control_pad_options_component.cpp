/* ---------- headers */

#include "omaha\interface\components\film_control_pad_options_component.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_memory.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_cui_component_type_film_control_pad_options = 0x0010006D,
    k_cui_component_category_film_control_pad_options = 9,
};

enum
{
    k_string_id_film_option_skip_back = 0x000205E0,
    k_string_id_film_option_skip_forward = 0x000205E1,
    k_string_id_film_option_take_screenshot = 0x000205E2,
    k_string_id_film_option_record_clip = 0x000205E5,
    k_string_id_film_option_pause = 0x000205E6,
    k_string_id_film_option_play = 0x000205E7,
    k_string_id_film_option_stop_recording = 0x000205E8,
    k_string_id_film_option_eject = 0x000205E9,
    k_string_id_film_option_replay = 0x000205EC,
    k_string_id_film_option_stop_preview = 0x000205ED,
};

enum
{
    k_cui_property_name_driving_controller_index = 0x000E01F0,
    k_cui_property_name_item_count = 0x000E032F,
    k_cui_property_name_item_enabled = 0x000E033E,
    k_cui_property_name_item_image_index = 0x000E034A,
    k_cui_property_name_item_name = 0x000E036B,
    k_cui_property_name_item_type = 0x000E03A1,
    k_cui_property_name_stopped_recording_event = 0x000E060B,
};

enum
{
    k_cui_property_flags_read_write = 1,
    k_cui_property_flags_read_only = 2,
};

#define FILM_CONTROL_PAD_OPTIONS_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\film_control_pad_options_component.cpp"

/* ---------- definitions */

/* ---------- prototypes */

bool saved_film_manager_can_replay_film(void);

/* ---------- globals */

static s_cui_object_property_table_entry g_film_control_pad_options_component_properties[] =
{
    {
        {
            k_cui_property_name_driving_controller_index,
            _cui_property_type_long,
            k_cui_property_flags_read_write,
            &g_controller_index_enum_table,
        },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_film_control_pad_options_component,
            c_film_control_pad_options_component::t_controller_index_enum,
            &c_film_control_pad_options_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_film_control_pad_options_component,
            c_film_control_pad_options_component::t_controller_index_enum,
            &c_film_control_pad_options_component::set_driving_controller_index>,
    },
    {
        {
            k_cui_property_name_item_count,
            _cui_property_type_long,
            k_cui_property_flags_read_only,
            NULL,
        },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_film_control_pad_options_component,
            long,
            &c_film_control_pad_options_component::get_item_count>,
        NULL,
    },
    {
        {
            k_cui_property_name_item_name,
            _cui_property_type_string_id,
            k_cui_property_flags_read_only,
            NULL,
        },
        cui_object_component_get_property_element_count<
            c_film_control_pad_options_component,
            &c_film_control_pad_options_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_film_control_pad_options_component,
            c_cui_string_id,
            &c_film_control_pad_options_component::get_item_count,
            &c_film_control_pad_options_component::get_item_name>,
        NULL,
    },
    {
        {
            k_cui_property_name_item_type,
            _cui_property_type_long,
            k_cui_property_flags_read_only,
            NULL,
        },
        cui_object_component_get_property_element_count<
            c_film_control_pad_options_component,
            &c_film_control_pad_options_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_film_control_pad_options_component,
            c_film_control_pad_options_component::t_option_enum,
            &c_film_control_pad_options_component::get_item_count,
            &c_film_control_pad_options_component::get_item_type>,
        NULL,
    },
    {
        {
            k_cui_property_name_item_image_index,
            _cui_property_type_long,
            k_cui_property_flags_read_only,
            NULL,
        },
        cui_object_component_get_property_element_count<
            c_film_control_pad_options_component,
            &c_film_control_pad_options_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_film_control_pad_options_component,
            long,
            &c_film_control_pad_options_component::get_item_count,
            &c_film_control_pad_options_component::get_item_image_index>,
        NULL,
    },
    {
        {
            k_cui_property_name_item_enabled,
            _cui_property_type_bool,
            k_cui_property_flags_read_only,
            NULL,
        },
        cui_object_component_get_property_element_count<
            c_film_control_pad_options_component,
            &c_film_control_pad_options_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_film_control_pad_options_component,
            bool,
            &c_film_control_pad_options_component::get_item_count,
            &c_film_control_pad_options_component::get_item_enabled>,
        NULL,
    },
    {
        {
            k_cui_property_name_stopped_recording_event,
            _cui_property_type_component_ptr,
            k_cui_property_flags_read_only,
            NULL,
        },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_film_control_pad_options_component,
            c_input_event_component *,
            &c_film_control_pad_options_component::get_stopped_recording_event>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_film_control_pad_options_component>::g_instance(
    g_film_control_pad_options_component_properties,
    NUMBEROF(g_film_control_pad_options_component_properties));

s_cui_component_description const c_cui_class_component_description<c_film_control_pad_options_component>::g_instance =
{
    NULL,
    k_cui_component_type_film_control_pad_options,
    k_cui_component_category_film_control_pad_options,
    cui_component_create<c_film_control_pad_options_component>,
    cui_component_clone<c_film_control_pad_options_component>,
    cui_component_destroy,
};

/* ---------- public code */

c_film_control_pad_options_component::c_film_control_pad_options_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_film_control_pad_options_component>::get(),
        c_cui_class_property_table<c_film_control_pad_options_component>::get_instance()),
    m_driving_controller_index(k_no_controller),
    m_item_count(0),
    m_stopped_recording_event(NULL),
    m_last_snippet_state(_saved_film_snippet_state_none)
{
    memset(m_items, 0, sizeof(m_items));
}

c_film_control_pad_options_component::c_film_control_pad_options_component(
    c_film_control_pad_options_component const & other) :
    c_cui_object_component(other),
    m_driving_controller_index(other.m_driving_controller_index),
    m_item_count(other.m_item_count),
    m_stopped_recording_event(NULL),
    m_last_snippet_state(_saved_film_snippet_state_none)
{
    memcpy(m_items, other.m_items, sizeof(m_items));
}

c_film_control_pad_options_component::~c_film_control_pad_options_component(void)
{
    if (m_stopped_recording_event != NULL)
    {
        ui_track_delete(m_stopped_recording_event);
    }
}

c_film_control_pad_options_component::t_controller_index_enum
c_film_control_pad_options_component::get_driving_controller_index(void) const
{
    return t_controller_index_enum(m_driving_controller_index);
}

void c_film_control_pad_options_component::set_driving_controller_index(
    t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

long c_film_control_pad_options_component::get_item_count(void) const
{
    return m_item_count;
}

c_cui_string_id c_film_control_pad_options_component::get_item_name(long element_index) const
{
    assert_decomp(VALID_INDEX(element_index, m_item_count), FILM_CONTROL_PAD_OPTIONS_FILE, 398);
    return c_cui_string_id(m_items[element_index].name);
}

c_film_control_pad_options_component::t_option_enum
c_film_control_pad_options_component::get_item_type(long element_index) const
{
    assert_decomp(VALID_INDEX(element_index, m_item_count), FILM_CONTROL_PAD_OPTIONS_FILE, 405);
    return m_items[element_index].type;
}

long c_film_control_pad_options_component::get_item_image_index(long element_index) const
{
    assert_decomp(VALID_INDEX(element_index, m_item_count), FILM_CONTROL_PAD_OPTIONS_FILE, 412);
    return m_items[element_index].image_index;
}

bool c_film_control_pad_options_component::get_item_enabled(long element_index) const
{
    assert_decomp(VALID_INDEX(element_index, m_item_count), FILM_CONTROL_PAD_OPTIONS_FILE, 419);
    return m_items[element_index].enabled;
}

c_input_event_component *
c_film_control_pad_options_component::get_stopped_recording_event(void) const
{
    return m_stopped_recording_event;
}

bool saved_film_manager_can_replay_film(void)
{
    return false;
}

/* ---------- private code */

void c_film_control_pad_options_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running)
    {
        update_items();

        e_saved_film_snippet_state snippet_state = saved_film_manager_get_snippet_state();
        if (m_last_snippet_state != 4 && snippet_state == 4)
        {
            c_cui_input_event input_event(
                static_cast<e_event_type>(0),
                m_driving_controller_index,
                static_cast<e_controller_component>(30),
                0);
            c_input_event_component::create_or_update(&m_stopped_recording_event, &input_event);
            if (m_stopped_recording_event != NULL)
            {
                m_stopped_recording_event->set_event_name(k_string_id_film_option_stop_recording);
            }
        }
        else if (m_stopped_recording_event != NULL)
        {
            ui_track_delete(m_stopped_recording_event);
            m_stopped_recording_event = NULL;
        }

        m_last_snippet_state = snippet_state;
    }
}

unsigned long c_film_control_pad_options_component::test_items(void)
{
    unsigned long items = 0;
    e_saved_film_snippet_state snippet_state = saved_film_manager_get_snippet_state();
    bool is_at_end = (saved_film_manager_get_ticks_remaining() == 0);
    bool is_playing = (saved_film_manager_get_playback_game_speed() > 0.0f);

    SET_FLAG(items, _option_skip_back, true);
    SET_FLAG(items, _option_skip_forward, true);
    SET_FLAG(items, _option_take_screenshot, true);
    SET_FLAG(items, _option_eject, true);
    SET_FLAG(items, _option_play, !is_at_end && is_playing);
    SET_FLAG(items, _option_pause, !is_at_end && !is_playing);
    SET_FLAG(items, _option_replay, is_at_end);

    switch (static_cast<long>(snippet_state))
    {
    case 0:
        SET_FLAG(items, _option_record_clip, true);
        break;
    case 3:
        SET_FLAG(items, _option_stop_recording, true);
        break;
    case 4:
        SET_FLAG(items, _option_stop_recording, true);
        break;
    case 6:
        SET_FLAG(items, _option_stop_preview, true);
        break;
    case 1:
    case 2:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        SET_FLAG(items, _option_record_clip, true);
        break;
    }

    return items;
}

unsigned long c_film_control_pad_options_component::test_enabled(void)
{
    unsigned long enabled = 0;
    e_saved_film_snippet_state snippet_state = saved_film_manager_get_snippet_state();
    bool can_revert_back = saved_film_manager_can_revert(_saved_film_revert_backwards);
    bool can_revert_forward = saved_film_manager_can_revert(_saved_film_revert_forwards);
    bool snippet_playable = (saved_film_manager_get_current_tick_estimate() > saved_film_manager_get_snippet_start_tick());

    bool is_busy = false;
    bool stop_recording_enabled = false;
    bool preview_stop = false;

    bool record_clip_enabled =
        game_in_progress() &&
        game_options_get()->field_F9BC == 1 &&
        player_mapping_output_user_active_count() == 1 &&
        saved_film_manager_get_snippet_start_tick() == NONE &&
        saved_film_manager_get_ticks_remaining() != 0 &&
        controller_get_first_non_guest_signed_in_controller() != k_no_controller;

    bool is_screenshot_enabled =
        game_in_progress() &&
        game_options_get()->field_F9BC == 1 &&
        player_mapping_output_user_active_count() == 1;

    bool replay_allowed = saved_film_manager_can_replay_film();

    switch (static_cast<long>(snippet_state))
    {
    case 3:
        stop_recording_enabled = true;
        is_busy = true;
        break;
    case 6:
        preview_stop = snippet_playable;
        is_busy = true;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 15:
        is_busy = true;
        break;
    default:
        break;
    }

    is_busy |=
        saved_film_manager_film_is_ended(NULL) ||
        simulation_aborted();

    SET_FLAG(enabled, _option_skip_back, can_revert_back && !is_busy);
    SET_FLAG(enabled, _option_skip_forward, can_revert_forward && !is_busy);
    SET_FLAG(enabled, _option_take_screenshot, is_screenshot_enabled && !is_busy);
    SET_FLAG(enabled, _option_eject, !is_busy);
    SET_FLAG(enabled, _option_play, !is_busy);
    SET_FLAG(enabled, _option_pause, !is_busy);
    SET_FLAG(enabled, _option_replay, replay_allowed && !is_busy);
    SET_FLAG(enabled, _option_record_clip, record_clip_enabled && !is_busy);
    SET_FLAG(enabled, _option_stop_recording, !is_busy || stop_recording_enabled);
    SET_FLAG(enabled, _option_stop_preview, snippet_playable && (!is_busy || preview_stop));

    return enabled;
}

void c_film_control_pad_options_component::update_items(void)
{
    unsigned long items = 0;
    unsigned long enabled = 0;

    items = test_items();
    enabled = test_enabled();

    clear_items();

    add_item(
        k_string_id_film_option_take_screenshot,
        _option_take_screenshot,
        0,
        TEST_BIT(enabled, _option_take_screenshot) != 0,
        TEST_BIT(items, _option_take_screenshot) != 0);
    add_item(
        k_string_id_film_option_record_clip,
        _option_record_clip,
        0,
        TEST_BIT(enabled, _option_record_clip) != 0,
        TEST_BIT(items, _option_record_clip) != 0);
    add_item(
        k_string_id_film_option_stop_recording,
        _option_stop_recording,
        1,
        TEST_BIT(enabled, _option_stop_recording) != 0,
        TEST_BIT(items, _option_stop_recording) != 0);
    add_item(
        k_string_id_film_option_stop_preview,
        _option_stop_preview,
        2,
        TEST_BIT(enabled, _option_stop_preview) != 0,
        TEST_BIT(items, _option_stop_preview) != 0);
    add_item(
        k_string_id_film_option_skip_back,
        _option_skip_back,
        0,
        TEST_BIT(enabled, _option_skip_back) != 0,
        TEST_BIT(items, _option_skip_back) != 0);
    add_item(
        k_string_id_film_option_pause,
        _option_pause,
        0,
        TEST_BIT(enabled, _option_pause) != 0,
        TEST_BIT(items, _option_pause) != 0);
    add_item(
        k_string_id_film_option_play,
        _option_play,
        1,
        TEST_BIT(enabled, _option_play) != 0,
        TEST_BIT(items, _option_play) != 0);
    add_item(
        k_string_id_film_option_replay,
        _option_replay,
        2,
        TEST_BIT(enabled, _option_replay) != 0,
        TEST_BIT(items, _option_replay) != 0);
    add_item(
        k_string_id_film_option_skip_forward,
        _option_skip_forward,
        0,
        TEST_BIT(enabled, _option_skip_forward) != 0,
        TEST_BIT(items, _option_skip_forward) != 0);
    add_item(
        k_string_id_film_option_eject,
        _option_eject,
        0,
        TEST_BIT(enabled, _option_eject) != 0,
        TEST_BIT(items, _option_eject) != 0);
}

void c_film_control_pad_options_component::clear_items(void)
{
    m_item_count = 0;
}

void c_film_control_pad_options_component::add_item(
    long name,
    e_option type,
    long image_index,
    bool enabled,
    bool visible)
{
    if (visible && m_item_count < NUMBEROF(m_items))
    {
        m_items[m_item_count].name = name;
        m_items[m_item_count].type = type;
        m_items[m_item_count].image_index = image_index;
        m_items[m_item_count].enabled = enabled;
        m_item_count++;
    }
}

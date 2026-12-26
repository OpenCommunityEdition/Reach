/* ---------- headers */

#include <string.h>

#include "omaha\interface\debug_menu\debug_menu_main.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "foundation\threadlib\async\async.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\async_spasm.h"
#include "omaha\game\player_control.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input.h"
#include "omaha\interface\debug_menu\debug_menu.h"
#include "omaha\interface\debug_menu\debug_menu_item.h"
#include "omaha\interface\debug_menu\debug_menu_parse.h"
#include "omaha\interface\debug_menu\debug_menu_scroll.h"
#include "omaha\main\console.h"
#include "omaha\interface\gui_screens\start_menu\gui_screen_start_menu.h"
#include "omaha\main\main.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\crc.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\dx9\rasterizer_dx9_dynamic_geometry.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\text\font_cache.h"
#include "omaha\units\units.h"

/* ---------- constants */

#define DEBUG_MENU_FILE_TAG "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_main.cpp"

#define DEBUG_MENU_ROUND_TO_LONG(x) static_cast<long>((x) + real_sgn(x) * 0.5f)
#define DEBUG_MENU_ABS(x) (((x) >= 0) ? (x) : -(x))
#define DEBUG_MENU_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define DEBUG_MENU_MAX(a, b) (((a) > (b)) ? (a) : (b))

long const k_debug_menu_reserved_size = 7168;

enum
{
    k_debug_menu_stack_size = 76800,
};

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ DEBUG_MENU_FILE_TAG

/* ---------- prototypes */

static void xor_buffers(void * dest, void const * source, long count);
static void debug_menu_update_current_gamepad_state(void);

/* ---------- globals */

s_debug_menu_globals g_debug_menu_globals;
c_static_stack<long, k_debug_menu_stack_size> g_debug_menu_stack;

/* ---------- private variables */

static argb_color const instance_debug_real_argb_grey       = { 1.0f, 0.55f, 0.65f, 0.57f };
static argb_color const instance_debug_real_argb_white      = { 1.0f, 0.95f, 0.95f, 0.89f };
static argb_color const instance_debug_real_argb_tv_white   = { 1.0f, 0.89f, 0.89f, 0.87f };
static argb_color const instance_debug_real_argb_tv_blue    = { 1.0f, 0.45f, 0.45f, 0.67f };
static argb_color const instance_debug_real_argb_tv_magenta = { 1.0f, 0.84f, 0.22f, 0.84f };
static argb_color const instance_debug_real_argb_tv_orange  = { 1.0f, 1.00f, 0.71f, 0.00f };
static argb_color const instance_debug_real_argb_tv_green   = { 1.0f, 0.22f, 0.81f, 0.22f };

argb_color const * debug_real_argb_grey = &instance_debug_real_argb_grey;
argb_color const * debug_real_argb_white = &instance_debug_real_argb_white;
argb_color const * debug_real_argb_tv_white = &instance_debug_real_argb_tv_white;
argb_color const * debug_real_argb_tv_blue = &instance_debug_real_argb_tv_blue;
argb_color const * debug_real_argb_tv_magenta = &instance_debug_real_argb_tv_magenta;
argb_color const * debug_real_argb_tv_orange = &instance_debug_real_argb_tv_orange;
argb_color const * debug_real_argb_tv_green = &instance_debug_real_argb_tv_green;

bool debug_menu_enabled = true;

/* ---------- public code */

c_main_menu::c_main_menu(void) :
    c_debug_menu_scroll(NULL, 24, "Main")
{
}

void debug_menu_draw_rect(short x0, short y0, short x1, short y1, float alpha, argb_color const * color)
{
    (void)alpha;

    int16_point2d points[4];
    set_point2d(&points[0], x0, y1);
    set_point2d(&points[1], x1, y1);
    set_point2d(&points[2], x1, y0);
    set_point2d(&points[3], x0, y0);
    rasterizer_quad_screenspace(points, real_argb_color_to_pixel32(color), NULL, 0, false);
}

bool debug_menu_get_active(void)
{
    return g_debug_menu_globals.m_active_menu != NULL;
}

void debug_menu_initialize(void)
{
}

void debug_menu_dispose(void)
{
}

e_async_completion debug_menu_initialize_for_new_map_parse_task(void * data)
{
    (void)data;

    g_debug_menu_globals.m_do_render = false;
    g_debug_menu_globals.m_main_menu = NULL;
    g_debug_menu_globals.m_active_menu = NULL;
    g_debug_menu_globals.m_main_menu = new c_main_menu();

    memset(&g_debug_menu_globals.m_last_gamepad, 0, sizeof(g_debug_menu_globals.m_last_gamepad));
    memset(&g_debug_menu_globals.m_current_gamepad, 0, sizeof(g_debug_menu_globals.m_current_gamepad));

    debug_menu_parse(debug_menu_get_main_menu(), "d:\\debug_menu_init.txt");
    debug_menu_parse(debug_menu_get_main_menu(), "d:\\debug_menu_user_init.txt");

    return _async_completion_retry;
}

void debug_menu_initialize_for_new_map(void)
{
    c_async_completion_flag completion_flag;
    int async_context = 0;
    s_async_task_id task_id = async_task_add(7, &async_context, 14, debug_menu_initialize_for_new_map_parse_task, &completion_flag);

    if (async_task_id_is_valid(task_id))
    {
        async_yield_until_done_internal(&completion_flag, false, false);

        long memory_before = debug_menu_memory_available();
        debug_menu_megalo_manager_add_if_necessary(debug_menu_get_main_menu());
        sandbox_menu_initialize_for_new_map();
        long memory_after = debug_menu_memory_available();
        long memory_used = memory_before - memory_after;

        if (memory_used > k_debug_menu_reserved_size)
        {
            generate_event(_event_error, "debug_menu: reserved size %d is not big enough (allocated %d, left %d) - if you don't increase reserved size then people with large custom debug menu files will crash", k_debug_menu_reserved_size, memory_used, memory_after);
        }
    }
    else
    {
        generate_event(_event_error, "debug_menu: failed to kick off async task to parse debug menu.");
    }
}

void debug_menu_dispose_from_old_map(void)
{
    if (g_debug_menu_globals.m_main_menu != NULL)
    {
        g_debug_menu_stack.resize(0);
        g_debug_menu_globals.m_main_menu = NULL;
    }
    g_debug_menu_globals.m_active_menu = NULL;
}

void debug_menu_update(void)
{
    static long profile_id = profiler_add_new_definition("debug_menu_update", 0, DEBUG_MENU_FILE_TAG, 219);
    c_profile_instance profile_instance(profile_id);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    debug_menu_update_current_gamepad_state();

    gamepad_state const & state = debug_menu_get_gamepad_state();
    if (state.button_frames[_gamepad_binary_button_left_thumb] == 0)
    {
        bool toggle_open = false;
        if (!debugging_system_has_focus())
        {
            toggle_open = input_key_frames_down(_key_home) == 1
                || (state.button_frames[_gamepad_binary_button_back] == 1 && state.button_frames[_gamepad_binary_button_start] != 0)
                || (state.button_frames[_gamepad_binary_button_back] != 0 && state.button_frames[_gamepad_binary_button_start] == 1);
        }
        else
        {
            toggle_open = input_key_frames_down(_key_home) == 1
                || state.button_frames[_gamepad_binary_button_back] == 1;
        }

        if (!debugging_system_has_focus() && !debug_menu_enabled)
        {
            toggle_open = false;
        }

        if (debugging_system_has_focus())
        {
            if (toggle_open)
            {
                debug_menu_close();
            }
        }
        else if (toggle_open)
        {
            debug_menu_open();
        }

        if (debug_menu_get_active())
        {
            debug_menu_get_active_menu()->update();
        }

        g_debug_menu_globals.m_do_render = true;
    }
    else
    {
        g_debug_menu_globals.m_do_render = false;
    }

    g_debug_menu_globals.m_last_gamepad = g_debug_menu_globals.m_current_gamepad;
}

void debug_menu_open(void)
{
    if (debug_menu_get_main_menu() != NULL)
    {
        if (!debug_menu_get_active())
        {
            debug_menu_set_active_menu(debug_menu_get_main_menu(), false);
            g_debug_menu_globals.open_menu_time = static_cast<long>(system_milliseconds());
            c_start_menu_screen_widget::close_start_menu();
        }
    }
}

void debug_menu_close(void)
{
    if (debug_menu_get_main_menu() != NULL)
    {
        if (debug_menu_get_active())
        {
            if (system_milliseconds() - static_cast<unsigned long>(g_debug_menu_globals.open_menu_time) > 100)
            {
                debug_menu_set_active_menu(NULL, false);
            }
        }
    }
}

void debug_menu_seek_to_menu(char const * menu_path)
{
    char buffer[1024];
    char const * current = buffer;
    c_debug_menu * menu = debug_menu_get_main_menu();

    assert_tag_debug_untracked_jul_11_2011(319, menu_path);

    csstrnzcpy(buffer, menu_path, sizeof(buffer));
    csstrnlwr(buffer, sizeof(buffer));

    while (current != NULL)
    {
        char const * dot = strstr(current, ".");
        long part_length = (dot != NULL) ? static_cast<long>(dot - current) : static_cast<long>(strlen(current));
        long name_checksum = static_cast<long>(fast_checksum_buffer(fast_checksum_new(), current, part_length));

        for (long index = 0; index < menu->get_num_items(); index++)
        {
            if (menu->get_item(static_cast<short>(index))->get_child() != NULL
                && menu->get_item(static_cast<short>(index))->get_child()->get_name_checksum() == name_checksum)
            {
                menu = menu->get_item(static_cast<short>(index))->get_child();
                break;
            }
        }

        if (dot != NULL)
        {
            current = dot + 1;
        }
        else
        {
            current = NULL;
        }
    }

    if (menu != NULL)
    {
        debug_menu_set_active_menu(menu, false);
    }
}

void render_debug_debug_menu_game(void)
{
    if (debug_menu_get_active())
    {
        debug_menu_get_active_menu()->game_render();
    }
}

void render_debug_debug_menu(void)
{
    static long profile_id = profiler_add_new_definition("render_debug_debug_menu", 0, DEBUG_MENU_FILE_TAG, 372);
    c_profile_instance profile_instance(profile_id);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    main_set_single_thread_request_flag(_single_threaded_for_user_request, debug_menu_get_active());

    if (restricted_region_locked_for_current_thread(1) && debug_menu_get_active() && g_debug_menu_globals.m_do_render)
    {
        c_font_cache_mt_safe font_cache;
        int16_point2d position;
        set_point2d(&position, 180, 60);
        debug_menu_get_active_menu()->render(&font_cache, position);
    }
}

gamepad_state const & debug_menu_get_gamepad_state(void)
{
    return g_debug_menu_globals.m_current_gamepad;
}

gamepad_state const & debug_menu_get_last_gamepad_state(void)
{
    return g_debug_menu_globals.m_last_gamepad;
}

c_debug_menu * debug_menu_get_active_menu(void)
{
    return g_debug_menu_globals.m_active_menu;
}

void debug_menu_set_active_menu(c_debug_menu * active_menu, bool dont_open)
{
    bool parent = g_debug_menu_globals.m_active_menu != NULL
        && active_menu != NULL
        && g_debug_menu_globals.m_active_menu->get_parent() != NULL
        && g_debug_menu_globals.m_active_menu->get_parent() == active_menu;

    c_debug_menu * old = g_debug_menu_globals.m_active_menu;
    g_debug_menu_globals.m_active_menu = active_menu;

    if (g_debug_menu_globals.m_active_menu != NULL)
    {
        if (!parent && !dont_open)
        {
            g_debug_menu_globals.m_active_menu->open();
        }
        g_debug_menu_globals.m_active_menu->notify_activated();
    }
    else if (old != NULL)
    {
        old->notify_closed();
    }

    for (short caption_index = 0; caption_index < DEBUG_MENU_NUM_GLOBAL_CAPTIONS; caption_index++)
    {
        debug_menu_set_caption(caption_index, "");
    }
}

void debug_menu_set_caption(short caption_index, char const * caption)
{
    assert_tag_debug_untracked_jul_11_2011(559, caption_index >= 0 && caption_index < DEBUG_MENU_NUM_GLOBAL_CAPTIONS);

    csstrnzcpy(g_debug_menu_globals.m_caption[caption_index], caption, sizeof(g_debug_menu_globals.m_caption[caption_index]));
}

char const * debug_menu_get_caption(short caption_index)
{
    assert_tag_debug_untracked_jul_11_2011(566, caption_index >= 0 && caption_index < DEBUG_MENU_NUM_GLOBAL_CAPTIONS);

    return g_debug_menu_globals.m_caption[caption_index];
}

long debug_menu_get_time(void)
{
    return DEBUG_MENU_ROUND_TO_LONG((static_cast<float>(system_milliseconds()) * 30.0f) / 1000.0f);
}

c_debug_menu * debug_menu_get_main_menu(void)
{
    return g_debug_menu_globals.m_main_menu;
}

void * debug_menu_malloc(long size)
{
    long stack_count = (size + 3) >> 2;
    g_debug_menu_stack.resize(g_debug_menu_stack.count() + stack_count);
    return g_debug_menu_stack.get(g_debug_menu_stack.count() - stack_count);
}

long debug_menu_memory_available(void)
{
    return (k_debug_menu_stack_size - g_debug_menu_stack.count()) * static_cast<long>(sizeof(long));
}

bool is_debug_menu_address(void * address)
{
    long * begin = g_debug_menu_stack.begin();
    long * end = g_debug_menu_stack.end();
    return address >= begin && address < end;
}

void c_debug_menu::game_render(void)
{
}

void c_debug_menu::notify_closed(void)
{
}

void c_debug_menu::notify_activated(void)
{
}

short c_debug_menu::get_value_width(void)
{
    return 0;
}

void c_debug_menu::notify_selection_closed(void)
{
}

void c_debug_menu::notify_selection_exited(void)
{
}

void c_debug_menu::notify_left(void)
{
}

void c_debug_menu::notify_right(void)
{
}

c_debug_menu * c_debug_menu::get_parent(void)
{
    return m_parent;
}

short c_debug_menu_scroll::get_num_items_to_render(void)
{
    return (get_num_items() > get_num_visible()) ? get_num_visible() : get_num_items();
}

/* ---------- private code */

static void xor_buffers(void * dest, void const * source, long count)
{
    for (long index = 0; index < count; index++)
    {
        static_cast<unsigned char *>(dest)[index] ^= static_cast<unsigned char const *>(source)[index];
    }
}

static void debug_menu_update_current_gamepad_state(void)
{
    gamepad_state const & last_input = debug_menu_get_last_gamepad_state();
    long const first_dpad = _gamepad_binary_button_dpad_up;
    long const end_button = _gamepad_binary_button_dpad_right;
    long left_magnitude_max = 0;
    long right_max = 0;

    memset(&g_debug_menu_globals.m_current_gamepad, 0, sizeof(g_debug_menu_globals.m_current_gamepad));

    int16_point2d left_stick;
    int16_point2d right_thumbstick;
    memset(&left_stick, 0, sizeof(left_stick));
    memset(&right_thumbstick, 0, sizeof(right_thumbstick));

    for (e_controller_index controller = first_controller(); controller != k_no_controller; controller = next_controller(controller))
    {
        gamepad_state const * gamepad = input_get_gamepad_state(static_cast<short>(controller));
        if (gamepad != NULL)
        {
            xor_buffers(&g_debug_menu_globals.m_current_gamepad, gamepad, sizeof(gamepad_state));

            long left_mag = DEBUG_MENU_MAX(DEBUG_MENU_ABS(gamepad->sticks[0].x), DEBUG_MENU_ABS(gamepad->sticks[0].y));
            long right_mag = DEBUG_MENU_MAX(DEBUG_MENU_ABS(gamepad->sticks[1].x), DEBUG_MENU_ABS(gamepad->sticks[1].y));

            if (left_mag > left_magnitude_max)
            {
                left_stick = gamepad->sticks[0];
                left_magnitude_max = left_mag;
            }
            if (right_mag > right_max)
            {
                right_thumbstick = gamepad->sticks[1];
                right_max = right_mag;
            }
        }
    }

    g_debug_menu_globals.m_current_gamepad.sticks[0] = left_stick;
    g_debug_menu_globals.m_current_gamepad.sticks[1] = right_thumbstick;

    for (long button_index = first_dpad; button_index <= end_button; button_index++)
    {
        long value;
        switch (button_index)
        {
        case _gamepad_binary_button_dpad_left:
            value = -g_debug_menu_globals.m_current_gamepad.sticks[0].x;
            break;
        case _gamepad_binary_button_dpad_right:
            value = g_debug_menu_globals.m_current_gamepad.sticks[0].x;
            break;
        case _gamepad_binary_button_dpad_down:
            value = -g_debug_menu_globals.m_current_gamepad.sticks[0].y;
            break;
        case _gamepad_binary_button_dpad_up:
            value = g_debug_menu_globals.m_current_gamepad.sticks[0].y;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(476, "unreachable");
            break;
        }

        value = (value > 0) ? value : 0;

        bool pressed;
        if (last_input.button_frames[button_index] != 0)
        {
            pressed = static_cast<float>(value) > (32767.0f * 0.7f);
        }
        else
        {
            pressed = static_cast<float>(value) > (32767.0f * 0.8f);
        }

        if (pressed)
        {
            g_debug_menu_globals.m_current_gamepad.button_frames[button_index] = static_cast<unsigned char>(
                DEBUG_MENU_MIN(g_debug_menu_globals.m_current_gamepad.button_frames[button_index] + pressed, 126));
        }
    }

    memset(g_debug_menu_globals.m_current_gamepad.sticks, 0, sizeof(g_debug_menu_globals.m_current_gamepad.sticks));
    memset(g_debug_menu_globals.m_current_gamepad.analog_buttons, 0, sizeof(g_debug_menu_globals.m_current_gamepad.analog_buttons));
    memset(g_debug_menu_globals.m_current_gamepad.analog_button_thresholds, 0, sizeof(g_debug_menu_globals.m_current_gamepad.analog_button_thresholds));
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
